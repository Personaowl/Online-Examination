"""Local compilation, validator check, sample verification, and stress testing."""

from __future__ import annotations

import argparse
import json
import shlex
import subprocess
import sys
import tempfile
import time
from pathlib import Path

REPO_ROOT = Path(__file__).resolve().parent.parent
INCLUDE_DIR = REPO_ROOT / "include"


def compile_cpp(src: Path, out: Path, cxx: str = "g++") -> None:
    cmd = [cxx, "-std=gnu++20", "-O2", "-Wall", "-Wextra"]
    if INCLUDE_DIR.exists():
        cmd.extend(["-I", str(INCLUDE_DIR)])
    cmd.extend([str(src), "-o", str(out)])
    proc = subprocess.run(cmd, capture_output=True, text=True)
    if proc.returncode != 0:
        raise RuntimeError(f"Compile failed for {src}:\n{proc.stderr}")


def normalize_tokens(text: str) -> list[str]:
    return text.split()


def run_binary(
    exe: Path,
    stdin_text: str = "",
    args: list[str] | None = None,
    timeout_s: float = 10.0,
) -> tuple[str, float]:
    cmd = [str(exe)] + (args or [])
    t0 = time.perf_counter()
    proc = subprocess.run(
        cmd,
        input=stdin_text,
        capture_output=True,
        text=True,
        timeout=timeout_s,
    )
    elapsed_ms = (time.perf_counter() - t0) * 1000.0
    if proc.returncode != 0:
        raise RuntimeError(
            f"Execution failed ({exe.name}, rc={proc.returncode}):\n{proc.stderr}"
        )
    return proc.stdout, elapsed_ms


def expand_script_lines(script_path: Path) -> list[tuple[str, list[str], str]]:
    """Parse Polygon generator script lines of form: `gen arg1 arg2 > $`."""
    jobs: list[tuple[str, list[str], str]] = []
    if not script_path.exists():
        return jobs
    for line_no, raw in enumerate(script_path.read_text(encoding="utf-8").splitlines(), 1):
        line = raw.strip()
        if not line or line.startswith("#"):
            continue
        if ">" not in line:
            continue
        lhs, rhs = line.split(">", 1)
        tokens = shlex.split(lhs.strip())
        if not tokens:
            continue
        gen_name = tokens[0]
        gen_args = tokens[1:]
        jobs.append((gen_name, gen_args, f"script:{line_no} ({rhs.strip()})"))
    return jobs


def check_problem(problem_dir: Path, cxx: str = "g++", run_script: bool = True) -> bool:
    problem_dir = problem_dir.resolve()
    cfg_path = problem_dir / "problem.json"
    if not cfg_path.exists():
        print(f"[ERROR] Missing {cfg_path}")
        return False

    cfg = json.loads(cfg_path.read_text(encoding="utf-8"))
    src_dir = problem_dir / "src"
    tests_dir = problem_dir / "tests"
    tl_ms = int(cfg.get("time_limit_ms", 1000))

    print(f"=== Checking {problem_dir.name} ({cfg.get('polygon_name', 'unnamed')}) ===")
    with tempfile.TemporaryDirectory(prefix="whu_chk_") as tmp:
        tmp_dir = Path(tmp)

        # 1. Compile validator, std, optional brute, generators
        validator_exe: Path | None = None
        val_name = cfg.get("validator")
        if val_name:
            val_src = src_dir / val_name
            validator_exe = tmp_dir / "validator.exe"
            print(f"  [compile] {val_name}")
            compile_cpp(val_src, validator_exe, cxx=cxx)

        std_entry = next(
            (s for s in cfg.get("solutions", []) if s.get("tag") == "MA"),
            None,
        )
        if not std_entry:
            print("[ERROR] No main solution (tag=MA) configured in problem.json")
            return False
        std_exe = tmp_dir / "std.exe"
        print(f"  [compile] {std_entry['file']} (MA)")
        compile_cpp(src_dir / std_entry["file"], std_exe, cxx=cxx)

        brute_exe: Path | None = None
        for sol in cfg.get("solutions", []):
            if sol.get("stress_reference"):
                brute_exe = tmp_dir / "brute.exe"
                print(f"  [compile] {sol['file']} (stress reference)")
                compile_cpp(src_dir / sol["file"], brute_exe, cxx=cxx)
                break

        gen_exes: dict[str, Path] = {}
        for gen_file in cfg.get("generators", []):
            gen_stem = Path(gen_file).stem
            gen_exe = tmp_dir / f"{gen_stem}.exe"
            print(f"  [compile] {gen_file}")
            compile_cpp(src_dir / gen_file, gen_exe, cxx=cxx)
            gen_exes[gen_stem] = gen_exe

        checker_exe: Path | None = None
        checker_cfg = cfg.get("checker", "std::ncmp.cpp")
        if checker_cfg and not checker_cfg.startswith("std::"):
            checker_exe = tmp_dir / "checker.exe"
            print(f"  [compile] {checker_cfg} (custom checker)")
            compile_cpp(src_dir / checker_cfg, checker_exe, cxx=cxx)

        def compare_outputs(in_text: str, out_text: str, ans_text: str) -> bool:
            if checker_exe is None:
                return normalize_tokens(out_text) == normalize_tokens(ans_text)
            fin = tmp_dir / "_in.txt"
            fout = tmp_dir / "_out.txt"
            fans = tmp_dir / "_ans.txt"
            fin.write_text(in_text, encoding="utf-8")
            fout.write_text(out_text, encoding="utf-8")
            fans.write_text(ans_text, encoding="utf-8")
            proc = subprocess.run([str(checker_exe), str(fin), str(fout), str(fans)], capture_output=True, text=True)
            return proc.returncode == 0

        # 2. Validate & run manual/sample tests
        for test_entry in cfg.get("manual_tests", []):
            in_path = tests_dir / test_entry["input"]
            in_text = in_path.read_text(encoding="utf-8")
            if validator_exe:
                run_binary(validator_exe, stdin_text=in_text)
            out_text, ms = run_binary(std_exe, stdin_text=in_text, timeout_s=max(5.0, tl_ms / 1000.0 * 3))
            ans_name = test_entry.get("answer")
            status = f"{ms:.1f} ms"
            if ans_name and (tests_dir / ans_name).exists():
                expected = (tests_dir / ans_name).read_text(encoding="utf-8")
                if not compare_outputs(in_text, out_text, expected):
                    print(f"  [FAIL] {in_path.name}: output mismatch vs {ans_name}")
                    print(f"    expected: {expected.strip()[:200]}")
                    print(f"    got:      {out_text.strip()[:200]}")
                    return False
                status += " | MATCH"
            if brute_exe and test_entry.get("check_brute", True):
                brute_out, _ = run_binary(brute_exe, stdin_text=in_text)
                if not compare_outputs(in_text, brute_out, out_text):
                    print(f"  [FAIL] {in_path.name}: std != brute")
                    return False
                status += " | BRUTE OK"
            print(f"  [test] {in_path.name:<20} OK ({status})")

        # 3. Execute generator script tests
        script_file = cfg.get("script")
        stress_max_idx = int(cfg.get("stress_max_script_index", 5))
        if run_script and script_file:
            jobs = expand_script_lines(problem_dir / script_file)
            max_ms = 0.0
            brute_checked = 0
            for idx_offset, (gen_name, gen_args, label) in enumerate(jobs, 1):
                if gen_name not in gen_exes:
                    print(f"  [ERROR] Unknown generator '{gen_name}' in {label}")
                    return False
                gen_in, _ = run_binary(gen_exes[gen_name], args=gen_args)
                if validator_exe:
                    run_binary(validator_exe, stdin_text=gen_in)
                std_out, ms = run_binary(std_exe, stdin_text=gen_in, timeout_s=max(5.0, tl_ms / 1000.0 * 3))
                max_ms = max(max_ms, ms)
                if brute_exe and idx_offset <= stress_max_idx:
                    brute_out, _ = run_binary(brute_exe, stdin_text=gen_in, timeout_s=10.0)
                    if not compare_outputs(gen_in, brute_out, std_out):
                        print(f"  [FAIL] {label} ({gen_name} {' '.join(gen_args)}): std != brute")
                        return False
                    brute_checked += 1
            print(
                f"  [script] {len(jobs)} generated tests validated & solved "
                f"(brute-checked: {brute_checked}, max std time: {max_ms:.1f} ms / TL {tl_ms} ms)"
            )

    print("  [PASS] All local checks passed!\n")
    return True


def main() -> None:
    if hasattr(sys.stdout, "reconfigure"):
        sys.stdout.reconfigure(line_buffering=True)
    parser = argparse.ArgumentParser(description="Locally compile, validate, and test a problem.")
    parser.add_argument("target", help="Problem directory (or contest directory with --all)")
    parser.add_argument("--all", action="store_true", help="Check every problem subdirectory under target")
    parser.add_argument("--no-script", action="store_true", help="Skip generator script execution")
    parser.add_argument("--cxx", default="g++", help="C++ compiler command (default: g++)")
    args = parser.parse_args()

    target = Path(args.target)
    if args.all:
        dirs = sorted(p.parent for p in target.rglob("problem.json"))
    else:
        dirs = [target]

    if not dirs:
        print(f"No problem.json found under {target}")
        sys.exit(1)

    ok = True
    for pdir in dirs:
        if not check_problem(pdir, cxx=args.cxx, run_script=not args.no_script):
            ok = False
    sys.exit(0 if ok else 1)


if __name__ == "__main__":
    main()
