"""Generate a clean Chinese A4 Contest PDF booklet directly from local problem folders."""

from __future__ import annotations

import argparse
import html
import json
import re
import subprocess
import tempfile
from pathlib import Path

REPO_ROOT = Path(__file__).resolve().parent.parent
DIST_DIR = REPO_ROOT / "dist"


def find_browser() -> Path:
    candidates = [
        Path(r"C:\Program Files (x86)\Microsoft\Edge\Application\msedge.exe"),
        Path(r"C:\Program Files\Microsoft\Edge\Application\msedge.exe"),
        Path(r"C:\Program Files\Google\Chrome\Application\chrome.exe"),
        Path(r"C:\Program Files (x86)\Google\Chrome\Application\chrome.exe"),
    ]
    for p in candidates:
        if p.exists():
            return p
    raise FileNotFoundError("Could not find Microsoft Edge or Google Chrome for PDF generation.")


def tex_to_html(tex: str) -> str:
    """Convert our clean Polygon Chinese LaTeX subset into KaTeX-ready HTML."""
    s = tex.strip()
    if not s:
        return ""

    math_blocks: list[str] = []

    def stash_math(match: re.Match[str]) -> str:
        math_blocks.append(match.group(0))
        return f"@@MATH{len(math_blocks) - 1}@@"

    s = re.sub(r"\$\$[\s\S]*?\$\$", stash_math, s)
    s = re.sub(r"\$[^$\n]+?\$", stash_math, s)

    s = html.escape(s)

    s = s.replace(r"\{", "@@LBRACE@@").replace(r"\}", "@@RBRACE@@")
    s = re.sub(r"\\texttt\{([^}]*)\}", r"<code>\1</code>", s)
    s = re.sub(r"\\t\{([^}]*)\}", r"<code>\1</code>", s)
    s = re.sub(r"\\textbf\{([^}]*)\}", r"<strong>\1</strong>", s)
    s = re.sub(r"\\emph\{([^}]*)\}", r"<em>\1</em>", s)
    s = s.replace(r"\#", "#").replace(r"\_", "_").replace(r"\%", "%")
    s = s.replace("@@LBRACE@@", "{").replace("@@RBRACE@@", "}")

    def replace_list(tag: str):
        def _repl(match: re.Match[str]) -> str:
            body = match.group(1)
            items = [it.strip() for it in re.split(r"\\item\b", body) if it.strip()]
            li_html = "".join(f"<li>{it}</li>" for it in items)
            return f"<{tag}>{li_html}</{tag}>"
        return _repl

    # Process innermost lists first so nested itemize inside enumerate renders cleanly
    for _ in range(3):
        prev = s
        s = re.sub(r"\\begin\{itemize\}((?:(?!\\begin\{(?:itemize|enumerate)\})[\s\S])*?)\\end\{itemize\}", replace_list("ul"), s)
        s = re.sub(r"\\begin\{enumerate\}((?:(?!\\begin\{(?:itemize|enumerate)\})[\s\S])*?)\\end\{enumerate\}", replace_list("ol"), s)
        if s == prev:
            break

    blocks = [b.strip() for b in re.split(r"\n\s*\n", s) if b.strip()]
    out_parts: list[str] = []
    for b in blocks:
        if (b.startswith("<ul>") and b.endswith("</ul>")) or (b.startswith("<ol>") and b.endswith("</ol>")):
            out_parts.append(b)
        else:
            out_parts.append(f"<p>{b.replace(chr(10), '<br>')}</p>")
    result = "\n".join(out_parts)

    for idx, mb in enumerate(math_blocks):
        safe_math = mb.replace("&", "&amp;").replace("<", "&lt;").replace(">", "&gt;")
        result = result.replace(f"@@MATH{idx}@@", safe_math)

    return result


def read_text(path: Path) -> str:
    return path.read_text(encoding="utf-8").strip() if path.exists() else ""


def build_contest_html(contest_dir: Path, contest_title: str, subtitle: str) -> str:
    problem_dirs = sorted(p.parent for p in contest_dir.rglob("problem.json"))
    if not problem_dirs:
        raise ValueError(f"No problem.json found under {contest_dir}")

    toc_rows: list[str] = []
    sections: list[str] = []

    for idx, pdir in enumerate(problem_dirs):
        letter = chr(ord("A") + idx)
        cfg = json.loads((pdir / "problem.json").read_text(encoding="utf-8"))
        st_dir = pdir / "statements" / "chinese"
        title = read_text(st_dir / "title.txt") or pdir.name
        legend = tex_to_html(read_text(st_dir / "legend.tex"))
        input_spec = tex_to_html(read_text(st_dir / "input.tex"))
        output_spec = tex_to_html(read_text(st_dir / "output.tex"))
        scoring = tex_to_html(read_text(st_dir / "scoring.tex"))
        notes = tex_to_html(read_text(st_dir / "notes.tex"))
        tl = cfg.get("time_limit_ms", 1000) / 1000.0
        ml = cfg.get("memory_limit_mb", 256)
        tl_str = f"{int(tl)} 秒" if tl == int(tl) else f"{tl:.1f} 秒"

        toc_rows.append(
            f"<tr><td><strong>{letter}</strong></td><td>{html.escape(title)}</td>"
            f"<td>{tl_str} / {ml} MB</td><td>100 分</td></tr>"
        )

        samples_html = []
        tests_dir = pdir / "tests"
        sample_idx = 0
        for mt in cfg.get("manual_tests", []):
            if not mt.get("sample"):
                continue
            sample_idx += 1
            sin = html.escape(read_text(tests_dir / mt["input"]))
            sans = html.escape(read_text(tests_dir / mt["answer"])) if mt.get("answer") else ""
            samples_html.append(
                f"""
                <table class="sample-table">
                  <thead><tr><th>样例输入 #{sample_idx}</th><th>样例输出 #{sample_idx}</th></tr></thead>
                  <tbody><tr><td><pre>{sin}</pre></td><td><pre>{sans}</pre></td></tr></tbody>
                </table>
                """
            )

        scoring_block = f"<h3>子任务与评分</h3>{scoring}" if scoring else ""
        notes_block = f"<h3>说明</h3>{notes}" if notes else ""

        sections.append(
            f"""
            <section class="problem">
              <div class="problem-header">
                <h2>{letter}. {html.escape(title)}</h2>
                <div class="meta">时间限制：{tl_str} &nbsp;|&nbsp; 内存限制：{ml} MB &nbsp;|&nbsp; 标准输入 / 标准输出</div>
              </div>
              <div class="section-body">
                {legend}
                <h3>输入格式</h3>
                {input_spec}
                <h3>输出格式</h3>
                {output_spec}
                <h3>样例</h3>
                {''.join(samples_html)}
                {scoring_block}
                {notes_block}
              </div>
            </section>
            """
        )

    return f"""<!DOCTYPE html>
<html lang="zh-CN">
<head>
  <meta charset="utf-8" />
  <title>{html.escape(contest_title)}</title>
  <link rel="stylesheet" href="https://cdn.jsdelivr.net/npm/katex@0.16.11/dist/katex.min.css" />
  <script defer src="https://cdn.jsdelivr.net/npm/katex@0.16.11/dist/katex.min.js"></script>
  <script defer src="https://cdn.jsdelivr.net/npm/katex@0.16.11/dist/contrib/auto-render.min.js"
    onload="renderMathInElement(document.body, {{
      delimiters: [
        {{left: '$$', right: '$$', display: true}},
        {{left: '$', right: '$', display: false}}
      ],
      throwOnError: false
    }});"></script>
  <style>
    @page {{
      size: A4;
      margin: 18mm 16mm 18mm 16mm;
    }}
    body {{
      font-family: "Microsoft YaHei", "PingFang SC", "Noto Sans CJK SC", sans-serif;
      color: #1f2937;
      font-size: 10.5pt;
      line-height: 1.65;
      margin: 0;
    }}
    .cover {{
      text-align: center;
      padding: 28px 10px 24px;
      border-bottom: 2px solid #1e3a8a;
      margin-bottom: 22px;
    }}
    .cover h1 {{
      font-size: 15.5pt;
      color: #1e3a8a;
      margin: 0 0 8px;
    }}
    .cover .sub {{
      color: #4b5563;
      font-size: 11pt;
      margin-bottom: 18px;
    }}
    .toc-table {{
      width: 100%;
      border-collapse: collapse;
      margin: 14px auto 0;
      font-size: 10pt;
    }}
    .toc-table th, .toc-table td {{
      border: 1px solid #cbd5e1;
      padding: 7px 10px;
      text-align: left;
    }}
    .toc-table th {{
      background: #eff6ff;
      color: #1e3a8a;
    }}
    .problem {{
      page-break-before: always;
    }}
    .problem-header {{
      text-align: center;
      border-bottom: 1.5px solid #cbd5e1;
      padding-bottom: 8px;
      margin-bottom: 14px;
    }}
    .problem-header h2 {{
      font-size: 15.5pt;
      margin: 0 0 4px;
      color: #111827;
    }}
    .meta {{
      font-size: 9.5pt;
      color: #4b5563;
    }}
    h3 {{
      font-size: 11.5pt;
      color: #1e3a8a;
      margin: 14px 0 6px;
      border-left: 3.5px solid #2563eb;
      padding-left: 8px;
    }}
    p {{ margin: 6px 0; }}
    ul, ol {{ margin: 6px 0 8px 20px; padding: 0; }}
    li {{ margin: 3px 0; }}
    code {{
      font-family: Consolas, "Courier New", monospace;
      background: #f3f4f6;
      padding: 1px 4px;
      border-radius: 3px;
      font-size: 9.5pt;
    }}
    .sample-table {{
      width: 100%;
      border-collapse: collapse;
      margin: 8px 0 12px;
      table-layout: fixed;
    }}
    .sample-table th, .sample-table td {{
      border: 1px solid #94a3b8;
      vertical-align: top;
      padding: 6px 10px;
    }}
    .sample-table th {{
      background: #f8fafc;
      font-size: 9.5pt;
      text-align: left;
    }}
    .sample-table pre {{
      margin: 0;
      font-family: Consolas, "Courier New", monospace;
      font-size: 9.5pt;
      line-height: 1.4;
      white-space: pre-wrap;
      word-break: break-all;
    }}
  </style>
</head>
<body>
  <div class="cover">
    <h1>{html.escape(contest_title)}</h1>
    <div class="sub">{html.escape(subtitle)}</div>
    <table class="toc-table">
      <thead>
        <tr><th style="width: 10%;">题号</th><th>题目名称</th><th style="width: 24%;">时空限制</th><th style="width: 14%;">满分</th></tr>
      </thead>
      <tbody>
        {''.join(toc_rows)}
      </tbody>
    </table>
  </div>
  {''.join(sections)}
</body>
</html>
"""


def main() -> None:
    parser = argparse.ArgumentParser(description="Build a combined Chinese PDF booklet for a contest.")
    parser.add_argument("contest_dir", help="Path to contest directory, e.g. problems/contest1_2025")
    parser.add_argument("--title", default="武汉大学计算机学院 2025 年考研复试机试（猫头鹰版）")
    parser.add_argument("--subtitle", default="考试时长：120 分钟  |  IOI 子任务部分分制  |  标准输入输出")
    parser.add_argument("--out", default="", help="Output PDF path")
    args = parser.parse_args()

    contest_dir = Path(args.contest_dir).resolve()
    DIST_DIR.mkdir(parents=True, exist_ok=True)
    out_pdf = Path(args.out).resolve() if args.out else (DIST_DIR / f"{contest_dir.name}_statements.pdf")

    html_content = build_contest_html(contest_dir, args.title, args.subtitle)
    browser = find_browser()

    with tempfile.TemporaryDirectory(prefix="whu_pdf_") as tmp:
        html_path = Path(tmp) / "booklet.html"
        html_path.write_text(html_content, encoding="utf-8")
        cmd = [
            str(browser),
            "--headless=new",
            "--disable-gpu",
            "--no-sandbox",
            "--virtual-time-budget=8000",
            f"--print-to-pdf={out_pdf}",
            "--no-pdf-header-footer",
            html_path.as_uri(),
        ]
        proc = subprocess.run(cmd, capture_output=True, text=True, timeout=60)
        if proc.returncode != 0 or not out_pdf.exists():
            raise RuntimeError(f"PDF generation failed (rc={proc.returncode}):\n{proc.stderr}")

    print(f"Generated PDF booklet: {out_pdf} ({out_pdf.stat().st_size // 1024} KB)")


if __name__ == "__main__":
    main()
