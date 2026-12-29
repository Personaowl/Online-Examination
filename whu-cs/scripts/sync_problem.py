"""Synchronize local WHU problem packages to Codeforces Polygon via API."""

from __future__ import annotations

import argparse
import datetime as dt
import json
import sys
from pathlib import Path
from typing import Any

from polygon_api import PolygonClient

REPO_ROOT = Path(__file__).resolve().parent.parent
MANIFEST_PATH = REPO_ROOT / "manifest.json"


def load_manifest() -> dict[str, Any]:
    if not MANIFEST_PATH.exists():
        return {"contests": {}, "problems": {}}
    return json.loads(MANIFEST_PATH.read_text(encoding="utf-8"))


def save_manifest(manifest: dict[str, Any]) -> None:
    MANIFEST_PATH.write_text(
        json.dumps(manifest, ensure_ascii=False, indent=2) + "\n",
        encoding="utf-8",
    )


def read_optional_text(path: Path) -> str:
    return path.read_text(encoding="utf-8") if path.exists() else ""


def collect_statements(problem_dir: Path) -> list[dict[str, str]]:
    stmts_root = problem_dir / "statements"
    results: list[dict[str, str]] = []
    if not stmts_root.exists():
        return results
    for lang_dir in sorted(p for p in stmts_root.iterdir() if p.is_dir()):
        title = read_optional_text(lang_dir / "title.txt").strip()
        legend = read_optional_text(lang_dir / "legend.tex")
        input_spec = read_optional_text(lang_dir / "input.tex")
        output_spec = read_optional_text(lang_dir / "output.tex")
        notes = read_optional_text(lang_dir / "notes.tex")
        tutorial = read_optional_text(lang_dir / "tutorial.tex")
        scoring_path = lang_dir / "scoring.tex"
        scoring = read_optional_text(scoring_path) if scoring_path.exists() else None
        if not title or not legend:
            raise ValueError(f"Statement {lang_dir} must contain non-empty title.txt and legend.tex")
        results.append(
            {
                "lang": lang_dir.name,
                "name": title,
                "legend": legend,
                "input": input_spec,
                "output": output_spec,
                "notes": notes,
                "tutorial": tutorial,
                "scoring": scoring,
            }
        )
    return results


def resolve_or_create_problem(
    client: PolygonClient,
    polygon_name: str,
    existing_id: int | None,
    dry_run: bool,
) -> int:
    if existing_id:
        print(f"  [problem] using existing problemId={existing_id} ({polygon_name})")
        return existing_id
    if dry_run:
        print(f"  [dry-run] problems.list(name={polygon_name!r}) -> problem.create if absent")
        return 0
    found = client.problems_list(name=polygon_name)
    for item in found:
        if item.get("name") == polygon_name:
            pid = int(item["id"])
            print(f"  [problem] found existing on Polygon: problemId={pid} ({polygon_name})")
            return pid
    created = client.problem_create(polygon_name)
    pid = int(created["id"])
    print(f"  [problem] created new problem on Polygon: problemId={pid} ({polygon_name})")
    return pid


def sync_one(
    problem_dir: Path,
    client: PolygonClient,
    manifest: dict[str, Any],
    dry_run: bool = False,
    commit: bool = False,
    build_package: bool = False,
) -> None:
    problem_dir = problem_dir.resolve()
    cfg = json.loads((problem_dir / "problem.json").read_text(encoding="utf-8"))
    polygon_name: str = cfg["polygon_name"]
    src_dir = problem_dir / "src"
    tests_dir = problem_dir / "tests"

    rel_path = str(problem_dir.relative_to(REPO_ROOT)).replace("\\", "/")
    entry = manifest.setdefault("problems", {}).get(polygon_name, {})
    existing_id = entry.get("polygon_id") or cfg.get("polygon_id")

    print(f"=== Syncing {polygon_name} ({rel_path}) ===")
    pid = resolve_or_create_problem(client, polygon_name, existing_id, dry_run=dry_run)

    # 1. Info (TL / ML / IO)
    tl_ms = int(cfg.get("time_limit_ms", 1000))
    ml_mb = int(cfg.get("memory_limit_mb", 256))
    interactive = bool(cfg.get("interactive", False))
    if dry_run:
        print(f"  [dry-run] problem.updateInfo(TL={tl_ms}ms, ML={ml_mb}MB, interactive={interactive})")
    else:
        client.problem_update_info(
            pid,
            time_limit=tl_ms,
            memory_limit=ml_mb,
            input_file=cfg.get("input_file", "stdin"),
            output_file=cfg.get("output_file", "stdout"),
            interactive=interactive,
        )
        print(f"  [info] TL={tl_ms}ms, ML={ml_mb}MB")

    # 2. Statements (+ Chinese CJKutf8 PDF template if chinese statement exists)
    statements = collect_statements(problem_dir)
    has_chinese = any(st["lang"] == "chinese" for st in statements)
    cjk_ftl = REPO_ROOT / "templates" / "resources" / "statements.ftl"
    if has_chinese and cjk_ftl.exists():
        if dry_run:
            print("  [dry-run] problem.saveFile(resource, statements.ftl) [CJKutf8 PDF support]")
        else:
            client.problem_save_file(
                pid,
                "resource",
                "statements.ftl",
                cjk_ftl.read_text(encoding="utf-8"),
                check_existing=False,
            )
            print("  [resource] statements.ftl (CJKutf8 Chinese PDF enabled)")
    for st in statements:
        if dry_run:
            print(f"  [dry-run] problem.saveStatement(lang={st['lang']}, name={st['name']!r})")
        else:
            client.problem_save_statement(
                pid,
                lang=st["lang"],
                name=st["name"],
                legend=st["legend"],
                input_spec=st["input"],
                output_spec=st["output"],
                notes=st["notes"],
                tutorial=st["tutorial"],
                scoring=st["scoring"],
            )
            print(f"  [statement] saved lang={st['lang']} ({st['name']})")

    # 3. Validator
    val_name = cfg.get("validator")
    if val_name:
        val_code = (src_dir / val_name).read_text(encoding="utf-8")
        if dry_run:
            print(f"  [dry-run] problem.saveFile(source, {val_name}) + problem.setValidator({val_name})")
        else:
            client.problem_save_file(pid, "source", val_name, val_code, check_existing=False)
            client.problem_set_validator(pid, val_name)
            print(f"  [validator] {val_name}")

    # 4. Checker (standard `std::...` or custom source file)
    checker = cfg.get("checker", "std::ncmp.cpp")
    if checker.startswith("std::"):
        if dry_run:
            print(f"  [dry-run] problem.setChecker({checker})")
        else:
            client.problem_set_checker(pid, checker)
            print(f"  [checker] standard {checker}")
    else:
        chk_code = (src_dir / checker).read_text(encoding="utf-8")
        if dry_run:
            print(f"  [dry-run] problem.saveFile(source, {checker}) + problem.setChecker({checker})")
        else:
            client.problem_save_file(pid, "source", checker, chk_code, check_existing=False)
            client.problem_set_checker(pid, checker)
            print(f"  [checker] custom {checker}")

    # 5. Generators
    for gen_file in cfg.get("generators", []):
        gen_code = (src_dir / gen_file).read_text(encoding="utf-8")
        if dry_run:
            print(f"  [dry-run] problem.saveFile(source, {gen_file})")
        else:
            client.problem_save_file(pid, "source", gen_file, gen_code, check_existing=False)
            print(f"  [generator] {gen_file}")

    # 6. Solutions
    for sol in cfg.get("solutions", []):
        sol_file = sol["file"]
        sol_tag = sol.get("tag", "OK")
        sol_code = (src_dir / sol_file).read_text(encoding="utf-8")
        if dry_run:
            print(f"  [dry-run] problem.saveSolution({sol_file}, tag={sol_tag})")
        else:
            client.problem_save_solution(pid, sol_file, sol_code, tag=sol_tag, check_existing=False)
            print(f"  [solution] {sol_file} ({sol_tag})")

    # 7. Enable points / groups if configured
    testset = cfg.get("testset", "tests")
    test_groups = cfg.get("test_groups", [])
    enable_points = bool(cfg.get("enable_points", bool(test_groups)))
    if enable_points:
        if dry_run:
            print("  [dry-run] problem.enablePoints(enable=True)")
        else:
            client.problem_enable_points(pid, enable=True)
            print("  [points] enabled")
    if test_groups:
        if dry_run:
            print(f"  [dry-run] problem.enableGroups(testset={testset}, enable=True)")
        else:
            client.problem_enable_groups(pid, testset=testset, enable=True)
            print(f"  [groups] enabled on {testset}")

    # 8. Manual & sample tests
    for idx, test_entry in enumerate(cfg.get("manual_tests", []), 1):
        test_index = int(test_entry.get("index", idx))
        in_text = (tests_dir / test_entry["input"]).read_text(encoding="utf-8")
        use_in_stmt = bool(test_entry.get("sample", False))
        desc = test_entry.get("description")
        t_group = test_entry.get("group")
        t_points = test_entry.get("points")
        if dry_run:
            print(
                f"  [dry-run] problem.saveTest(idx={test_index}, file={test_entry['input']}, "
                f"sample={use_in_stmt}, group={t_group}, points={t_points})"
            )
        else:
            client.problem_save_test(
                pid,
                test_index=test_index,
                test_input=in_text,
                testset=testset,
                use_in_statements=use_in_stmt,
                check_existing=False,
                description=desc,
                test_group=t_group,
                test_points=t_points,
            )
            print(f"  [test] #{test_index} {test_entry['input']} (sample={use_in_stmt}, group={t_group}, pts={t_points})")

    # 9. Generator script
    script_file = cfg.get("script")
    if script_file and (problem_dir / script_file).exists():
        script_text = (problem_dir / script_file).read_text(encoding="utf-8")
        if dry_run:
            lines = [ln for ln in script_text.splitlines() if ln.strip() and not ln.strip().startswith("#")]
            print(f"  [dry-run] problem.saveScript({script_file}, {len(lines)} lines)")
        else:
            client.problem_save_script(pid, source=script_text, testset=testset)
            print(f"  [script] {script_file}")

    # 10. Configure test groups & generated test points
    for grp in test_groups:
        g_name = str(grp["name"])
        g_indices = [int(x) for x in grp.get("tests", [])]
        g_points_policy = grp.get("points_policy", "COMPLETE_GROUP")
        g_feedback_policy = grp.get("feedback_policy", "COMPLETE")
        g_deps = grp.get("dependencies", [])
        g_total_points = grp.get("points")
        if dry_run:
            print(
                f"  [dry-run] group={g_name} tests={g_indices} policy={g_points_policy} "
                f"pts={g_total_points} deps={g_deps}"
            )
        else:
            if g_indices:
                client.problem_set_test_group(pid, test_group=g_name, test_indices=g_indices, testset=testset)
            client.problem_save_test_group(
                pid,
                group=g_name,
                testset=testset,
                points_policy=g_points_policy,
                feedback_policy=g_feedback_policy,
                dependencies=g_deps,
            )
            if g_total_points is not None and g_indices:
                # Assign group score onto test(s) via saveTest if points_policy == EACH_TEST or COMPLETE_GROUP
                if g_points_policy == "EACH_TEST":
                    per_test = float(g_total_points) / len(g_indices)
                    for ti in g_indices:
                        client.problem_save_test(
                            pid, test_index=ti, testset=testset, test_group=g_name, test_points=per_test
                        )
                else:
                    # COMPLETE_GROUP: Polygon awards sum(testPoints in group) iff all tests in group pass
                    client.problem_save_test(
                        pid, test_index=g_indices[0], testset=testset, test_group=g_name, test_points=float(g_total_points)
                    )
                    for ti in g_indices[1:]:
                        client.problem_save_test(
                            pid, test_index=ti, testset=testset, test_group=g_name, test_points=0.0
                        )
            print(f"  [group] {g_name}: tests={g_indices}, policy={g_points_policy}, pts={g_total_points}")

    # 9. Tags
    tags = cfg.get("tags", [])
    if tags:
        if dry_run:
            print(f"  [dry-run] problem.saveTags({', '.join(tags)})")
        else:
            client.problem_save_tags(pid, tags)
            print(f"  [tags] {', '.join(tags)}")

    # 10. Optional commit & build package
    if commit:
        if dry_run:
            print("  [dry-run] problem.commitChanges()")
        else:
            client.problem_commit_changes(pid, message=f"Sync {polygon_name}")
            print("  [commit] committed working copy")

    if build_package:
        if dry_run:
            print("  [dry-run] problem.buildPackage(full=True, verify=True)")
        else:
            client.problem_build_package(pid, full=True, verify=True)
            print("  [package] build triggered on Polygon")

    if not dry_run:
        manifest["problems"][polygon_name] = {
            "polygon_id": pid,
            "contest": cfg.get("contest", ""),
            "path": rel_path,
            "tags": tags,
            "last_synced_utc": dt.datetime.now(dt.timezone.utc).strftime("%Y-%m-%dT%H:%M:%SZ"),
        }
        save_manifest(manifest)
    print()


def main() -> None:
    if hasattr(sys.stdout, "reconfigure"):
        sys.stdout.reconfigure(line_buffering=True)
    parser = argparse.ArgumentParser(description="Push local problem(s) to Codeforces Polygon.")
    parser.add_argument("target", help="Problem directory (or contest directory with --all)")
    parser.add_argument("--all", action="store_true", help="Sync all problem directories under target")
    parser.add_argument("--dry-run", action="store_true", help="Preview API operations without calling Polygon")
    parser.add_argument("--commit", action="store_true", help="Call problem.commitChanges after syncing")
    parser.add_argument("--build-package", action="store_true", help="Trigger full package build on Polygon")
    args = parser.parse_args()

    target = Path(args.target)
    if args.all:
        dirs = sorted(p.parent for p in target.rglob("problem.json"))
    else:
        dirs = [target]

    if not dirs:
        print(f"No problem.json found under {target}")
        sys.exit(1)

    client = PolygonClient()
    manifest = load_manifest()
    for pdir in dirs:
        sync_one(
            pdir,
            client=client,
            manifest=manifest,
            dry_run=args.dry_run,
            commit=args.commit,
            build_package=args.build_package,
        )


if __name__ == "__main__":
    main()
