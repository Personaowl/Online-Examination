"""Scaffold a new local WHU problem directory from templates/problem_template."""

from __future__ import annotations

import argparse
import json
import shutil
from pathlib import Path

REPO_ROOT = Path(__file__).resolve().parent.parent
TEMPLATE_DIR = REPO_ROOT / "templates" / "problem_template"


def main() -> None:
    parser = argparse.ArgumentParser(description="Create a new problem folder from template.")
    parser.add_argument("contest", help="Contest directory under problems/, e.g. contest1_2025")
    parser.add_argument("slug", help="Problem folder name, e.g. 01_array_query")
    parser.add_argument("--polygon-name", required=True, help="Polygon short name, e.g. whu-2025-ky-array-query")
    parser.add_argument("--title", required=True, help="Chinese problem title")
    parser.add_argument("--tags", default="whu-cs", help="Comma-separated Polygon tags")
    parser.add_argument("--tl", type=int, default=1000, help="Time limit in ms (default: 1000)")
    parser.add_argument("--ml", type=int, default=256, help="Memory limit in MB (default: 256)")
    args = parser.parse_args()

    dest = REPO_ROOT / "problems" / args.contest / args.slug
    if dest.exists():
        raise SystemExit(f"Target directory already exists: {dest}")

    shutil.copytree(TEMPLATE_DIR, dest)

    cfg_path = dest / "problem.json"
    cfg = json.loads(cfg_path.read_text(encoding="utf-8"))
    cfg["polygon_name"] = args.polygon_name
    cfg["contest"] = args.contest
    cfg["time_limit_ms"] = args.tl
    cfg["memory_limit_mb"] = args.ml
    cfg["tags"] = [t.strip().lower() for t in args.tags.split(",") if t.strip()]
    cfg_path.write_text(json.dumps(cfg, ensure_ascii=False, indent=2) + "\n", encoding="utf-8")

    title_path = dest / "statements" / "chinese" / "title.txt"
    title_path.write_text(args.title.strip() + "\n", encoding="utf-8")

    print(f"Created problem scaffold at: {dest}")


if __name__ == "__main__":
    main()
