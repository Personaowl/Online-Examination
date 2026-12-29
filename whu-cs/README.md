# WHU CS Postgraduate Machine Test Archive (2015–2025)

武汉大学计算机学院 2015–2025 年统考复试 + 保研/夏令营机试真题 Polygon 制题与 Codeforces Group 搬运仓库。

## 目录结构

```text
whu/
├── docs/
│   └── whu_cs_machine_test_2015_2025.md   # 全网核验去重总清单与 4 场规划
├── include/
│   └── testlib.h                          # 官方 testlib.h（用于本地编译 validator/generator）
├── templates/
│   └── problem_template/                  # 标准单题工程模板
├── problems/
│   ├── contest1_2025/                     # Contest 1: 2025 统考复试 (6 题)
│   ├── contest2_2024/                     # Contest 2: 2024 统考 + 保研 (9 题)
│   ├── contest3_2022_2023/                # Contest 3: 2022–2023 保研 + 统考 (12 题)
│   └── contest4_2015_2019/                # Contest 4: 2015–2019 经典合集 (20–23 题)
├── scripts/
│   ├── polygon_api.py                     # Polygon API 客户端（SHA-512 签名 + .env）
│   ├── local_check.py                     # 本地编译、validator 校验、样例与对拍验证
│   ├── sync_problem.py                    # 一键创建/更新 Polygon 题目并打包
│   └── new_problem.py                     # 从模板快速新建单题目录
├── manifest.json                          # 题目与 Polygon problemId 映射索引
├── .env.example                           # Polygon API 凭证模板（复制为 .env 使用）
└── .gitignore
```

## 使用流程

### 1. 配置 Polygon API 凭证
复制 `.env.example` 为 `.env`，填入你在 `https://polygon.codeforces.com` (`Settings -> API keys`) 生成的 Key 和 Secret：

```bash
python scripts/polygon_api.py
```

看到 `Connected to Polygon!` 即表示凭证可用。

### 2. 新建题目目录
```bash
python scripts/new_problem.py contest1_2025 01_array_query \
  --polygon-name whu-2025-ky-array-query \
  --title "数组请求" \
  --tags "whu-cs,kaoyan,year-2025,data structures"
```

### 3. 本地编译、数据校验与对拍
```bash
# 校验单题
python scripts/local_check.py problems/contest1_2025/01_array_query

# 批量校验整场
python scripts/local_check.py problems/contest1_2025 --all
```

### 4. 预览与推送到 Polygon
```bash
# 先 dry-run 预览 API 调用（不消耗接口、不修改 Polygon）
python scripts/sync_problem.py problems/contest1_2025/01_array_query --dry-run

# 实际同步并提交工作副本 + 触发构建完整 Package
python scripts/sync_problem.py problems/contest1_2025/01_array_query --commit --build-package

# 批量同步整场
python scripts/sync_problem.py problems/contest1_2025 --all --commit --build-package
```

推送成功后，`manifest.json` 会自动记录每道题的 `polygon_id` 与同步时间。最后在 Polygon 网页端搜索前缀（如 `whu-2025-ky-`）全选拉入对应 Contest，再一键导入 Codeforces Group 即可。
