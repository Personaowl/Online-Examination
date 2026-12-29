# Online-Examination

高校研究生复试 / 保研机试真题 Polygon 制题、本地全量校验与 Codeforces Group 搬运仓库。

## 已收录院校

- **[whu-cs/](whu-cs/)**：武汉大学计算机学院（2015–2025 考研复试 + 保研/夏令营机试真题）
  - **Contest 1（2025 考研，6 题）**：已完成本地校验、Polygon 推送打包及合并中文 PDF 题册（`whu-cs/dist/WHU_CS_2025_Statements.pdf`）
  - **Contest 2（2023–2024 考研 + 保研，12 题）**：已完成本地校验、Polygon 推送打包及合并中文 PDF 题册（`whu-cs/dist/WHU_CS_2023_2024_Statements.pdf`）
  - **Contest 3（2019–2022 考研 + 保研，13 题）**：已完成本地校验、Polygon 推送打包及合并中文 PDF 题册（`whu-cs/dist/WHU_CS_2019_2022_Statements.pdf`）
  - **Contest 4（2015–2018 经典真题，19 题）**：规划就绪，详见 [whu-cs/docs/whu_cs_machine_test_2015_2025.md](whu-cs/docs/whu_cs_machine_test_2015_2025.md)

## 使用说明

各院校子目录内提供独立的 `.env.example`（复制为 `.env` 填入 Polygon API 凭证，`.env` 已被 `.gitignore` 忽略）、`local_check.py` 本地编译校验脚本、`sync_problem.py` Polygon 同步脚本以及 `build_pdf.py` 合并中文 PDF 编译脚本。
