# v12 实验工具（脚本与报告已入库，生成的输入集不入库）

- `ab.py`：交错 A/B。每个 (用例, 种子) 的所有配置放进同一个打乱队列，抵消机器负载。
  `python3 tmp/v12_tools/ab.py --cfg v11=/abs/bin_a --cfg v12=/abs/bin_b:ENV=V --seeds 1,2,3 --sets bench,hold,mixed --workers 5 --out tmp/v12_tools/ab.json`
  `--sets` 取 `bench`（bench/cases）、`hold`、`mixed`（本目录下 `hold/cases`、`mixed/cases`）或任意输入目录。二进制路径用绝对路径。
- `mksets.py OUTDIR`：在项目根目录运行，生成 `OUTDIR/hold`、`OUTDIR/mixed`（与 `run.py --holdout/--mixed` 同源）。用 `python3 tmp/v12_tools/mksets.py tmp/v12_tools`。
- `mkfresh.py OUTDIR SEED`：用 bench/gen.py 的各族以新种子生成一份数据（跳过 01–05、16、19、22、30）。
- 种子：`ab.py` 通过环境变量 `SEED` 传种子。求解器需临时改为
  `Rng rng(0x2291A20261217ULL ^ (u64)(N * 1000003 + M) ^ (u64)B ^ (getenv("SEED") ? (u64)atoll(getenv("SEED")) * 0x9E3779B97F4A7C15ULL : 0ULL));`
  （solution_readable.cpp 中 `main` 里的 `Rng rng(...)` 一行），另编译到 tmp，不要改动正式源码。
- `neon_oracle.cpp`、`neon_REPORT.md`：Neon 子代理写的模因算法原型与报告（报告中的路径指向已删除的 tmp/neon）。
