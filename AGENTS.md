# AGENTS.md — Codeforces 2291A 工作区指南

本目录用于开发、评测与维护 **Codeforces 2291A: Multi-Agent Collaboration Routing**（ICPC 2026 Online Challenge 2 powered by Huawei）的单文件 C++17 求解器。

## 1. 题目与硬性约束

- **评测限制**：单组输入，`5.0s`、`256 MB`、单线程 stdin/stdout、单文件 C++。
- **源码体积上限**：Codeforces 限制 **65,536 字节（64 KB）**。网页粘贴会将 `\n` 转为 `\r\n`，因此 `solution.cpp` 必须同时满足 **LF 与 CRLF 均严格 `< 65,536` 字节**（`bytes + lines < 65536`）。
- **核心模型**：
  - `1 <= N <= 500`，`0 <= M <= 5000` 条 DAG 有向边（`pos(u) < pos(v)`），位置窗口 `l_i <= pos(i) <= r_i`。
  - `Q_i, S_{i,j}, R_{i,j}` 为至多 3 位小数，求解器内按 `×1000` 存为精确整数；`S, R` 非对称。
  - 预算约束 `Cost <= B`（`B <= 10^15`，`Cost <= 6.36e13 << INT64_MAX`）。
  - 得分：`Points = 100 * quality * exp(-Cost/B) * exp(-0.002 * E)`（`U == 0` 时 `quality = 1`，否则 `(Q+G)/U`；非法/TLE/MLE/RE 记 0）。
- **题面来源**：已保存在本地 `Problem - A - Codeforces.html`。Codeforces 有 Cloudflare 挑战，**禁止**尝试绕过。

## 2. 目录结构与修改规范

| 路径 | 角色 | 修改规则 |
|---|---|---|
| `solution_readable.cpp` | **唯一可读源码真源**（144,631 B，2,846 行） | 所有算法/Bug 修改必须在此进行 |
| `solution.cpp` | **直接提交版**（64,509 B LF / 65,055 B CRLF，546 行） | 禁止手工编辑；必须由 `python3 bench/compress.py` 从 `solution_readable.cpp` 无损生成并验证等价性 |
| `solution` | `solution.cpp` 编译产物（默认 `TIME_LIMIT_SEC = 4.35`） | 修改源码后重编 |
| `local_scorer` | 官方评分器二进制 | 如需重编，从 `files/local_scorer.cpp` 编译 |
| `samples/` | 官方样例 `sample{1,2}.{in,out}` | 只读 |
| `bench/` | `compress.py`、`gen.py`、`run.py`、`manifest.json`、32 组 `cases/` 及 `*.json` 日志 | 可新增评测 JSON；勿随意覆盖既有基线 |
| `Problem - A - Codeforces.html`、`Problem - A - Codeforces_files/`、`files/local_scorer.cpp`、`problem-a-local_scorer.zip` | 原始文件 | **只读，严禁修改或删除** |

> **注**：无损压缩脚本已落盘至 `bench/compress.py`，修改 `solution_readable.cpp` 后直接运行 `python3 bench/compress.py` 即可重新生成 `solution.cpp` 并自动完成 `g++ -E -P` token 级双射等价校验。

## 3. 常用命令

```bash
# 编译缓存、中间文件、压测输出均放在本项目下
mkdir -p tmp
export TMPDIR="$PWD/tmp" PYTHONDONTWRITEBYTECODE=1

# 从 solution_readable.cpp 重新生成提交版并校验双射等价
python3 bench/compress.py

# 编译提交版（默认 TIME_LIMIT_SEC=4.35；快测用 -DTIME_LIMIT_SEC=1.8，超时压测用 0.08）
g++ -O2 -std=c++17 -Wall -Wextra -Wshadow solution.cpp -o solution

# 重编官方评分器
g++ -O2 -std=c++17 files/local_scorer.cpp -o local_scorer

# macOS 预热（重要：新编译的未签名二进制首次运行会被 Gatekeeper 拖慢约 1s，计时前必跑）
./solution < bench/cases/01_edge_n1_q0.in > /dev/null

# 单例运行与官方打分
./solution < samples/sample1.in > tmp/out && ./local_scorer samples/sample1.in tmp/out

# 全量 34 组基准评测（2 样例 + 32 bench），对比当前基线
python3 bench/run.py ./solution --workers 5 --timeout 10.0 \
  --json tmp/new_full.json --compare bench/macos_v11_full.json

# v10 额外验证集（需 NumPy），独立生成、评分和清理，不覆盖基准输入
python3 bench/run.py ./solution --holdout --workers 5 --timeout 10.0 --json tmp/new_holdout.json

# v11 混合约束开发集（需 NumPy，独立生成 25 组）
python3 bench/run.py ./solution --mixed --workers 5 --timeout 10.0 --json tmp/new_mixed.json

# 1.8s 快测（对比 v5.1 快测基线）与子集过滤
python3 bench/run.py tmp/sol_fast --workers 6 --timeout 8.0 \
  --json tmp/new_fast.json --compare bench/sol_v51_fast.json
python3 bench/run.py ./solution --filter 14_risk

# 检查提交体积（需 bytes + lines < 65536）
wc -lc solution.cpp

# 静态可移植性检查（要求全部 0 警告）
g++ -O2 -std=c++17 -Wall -Wextra -Wshadow -fsyntax-only solution.cpp
g++ -O2 -std=c++20 -Wall -Wextra -Wshadow -fsyntax-only solution.cpp
g++ -O2 -std=gnu++17 -D_GNU_SOURCE -Wall -Wextra -Wshadow -fsyntax-only solution.cpp
g++ -O2 -std=gnu++20 -D_GNU_SOURCE -Wall -Wextra -Wshadow -fsyntax-only solution.cpp
g++ -O2 -std=c++17 -Wall -Wextra -Wshadow -pedantic -fsyntax-only solution.cpp
g++ -O2 -std=c++17 -Wall -Wextra -Wshadow -fsigned-char -fsyntax-only solution.cpp

# UBSan + libc++ 硬化检查（注意：不要用 -fsanitize=address，本机 macOS 下 ASan 启动即 abort）
g++ -O1 -g -std=c++17 -fsanitize=undefined -fno-sanitize-recover=all \
  -D_LIBCPP_HARDENING_MODE=_LIBCPP_HARDENING_MODE_EXTENSIVE \
  -DTIME_LIMIT_SEC=0.12 solution.cpp -o tmp/sol_ubsan
```

## 4. 环境、压缩与可移植性注意

- **编译器差异**：本机为 macOS `arm64`，`g++` 实际为 **Apple Clang 16.0.0**（未安装 GNU GCC 13/14）。Codeforces 判题机为 GNU GCC，因此：
  - 保持显式标准头文件（含 `<cstdlib>` 给 `llabs`/`abs`），不使用 `<bits/stdc++.h>`、`__int128` 或未含 `<climits>` 的 `INT64_MAX`。
  - 始终使用 `std::move`（不要写未限定的 `move`）。
  - 避免全局变量名与 `using namespace std;` 下标准库符号冲突。
- **无损压缩硬规则**（`solution_readable.cpp` -> `solution.cpp`）：
  - **严格在 token 列表上替换**，严禁对源码做原始字符串 `.replace()`（易粘连相邻标识符）。
  - 必须使用纯标准 C++17 与纯 ASCII，禁止混淆解压/二进制块。
  - 所有 `#define` 必须放在**全部 `#include` 与 `#ifndef TIME_LIMIT_SEC ... #endif` 之后**，且不得重定义 C++ 关键字或标准库符号。
  - 禁用以 `_` 开头或含 `__` 的保留宏/标识符，禁用 `L, R, u, U, u8, I`，禁用 POSIX/glibc `<cmath>`/`<ctime>` 全局符号 `j0, j1, jn, y0, y1, yn, tm` 及 `unix, linux, WIN32`。
  - 封装 `for (int i = a; i < b; ++i)` 宏时，仅在 `b` 不含顶层低优先级运算符（优先级 `<=` 关系运算符，如 `&&, ||, ?:, ,`）时替换。
  - 每次生成后**必须**用 `g++ -E -P` 校验去头文件后的 token 级等价双射，并在确定性用例（`sample1, sample2, 01–05, 22, 30`）上确认与 `solution_readable.cpp` 输出一致。

## 5. 求解器关键不变量与历史踩坑

- **不变量**：
  - `try_best` 与 `try_best_chk` 在写入 `best_pi` 前必须经过 `eval_orig` 全量校验。
  - `FastIn` 在 `main()` 中保持 `static`，避免占用栈空间；`Dinic` 保持局部作用域后再递归。
  - `propagate` 循环条件必须保留 `it == 0 || elapsed_sec() < tcap`，防止输入读取卡顿跳过首轮传播。
  - `build_edf` 在 `no_constraints || no_win` 时跳过 `edf_check`（用 `min_element`）；其余情况每 4 次 oracle 检查 `elapsed_sec() > tcap`，且所有调用点必须传 `tcap`。
  - Phase 0 仅在 `st.cost <= B && try_best_chk(st.pi)` 时提前退出；`!inits[idx].ok` 直接走 `soft_feas_sa`。
  - 保留 `compute_sidney` 主阶段至少 `0.35s` 上限（否则 `18_cost_sidney_trap_dag` 可能失最优）。
  - `frontier_beam` 的每个前缀集合对每个新顶点只发出一次转移。`evp` 先在所有可能的末端取最优值，因此新集合与末端可以唯一确定旧集合。若改变这一点，需恢复对重复末端的合并。
  - v11 仅在 `hp || guide` 时每 32 层按剩余时间缩小束宽。对实际发生的剪枝必须保留 `cap` 标记，避免把启发式结果标为精确解。精确 DP 保持原宽度上限。
  - 退火中的三个切点按有向循环顺序重接，通过 `tsh` 计算代价并检查位置与 DAG 约束。超节点 DP 固定最外侧两条切边之外的前后缀，仅重排内段。
  - `am < 0` 独立探测优质入边构成的稀疏图，初始化时枚举可行起点，真实顶点每次最多扩展 12 个后继。其剪枝仅在该轮有效，失败后继续普通搜索。
  - `refine_band` 以同一半径收紧所有位置窗口，保证活跃点数不超过 64。反向搜索或超时后也必须恢复窗口。参考前缀差异只影响剪枝。重接 5 或 7 条边时，`Rewire` 必须排除子环并通过 `try_best_chk` 校验。
  - **CF GCC 13 编译速度不变量**（防止 CF `C++20 (GCC 13-64)` 出现 `Compilation process timed out.`）：
    - 使用命名 `namespace sol`（勿改回匿名 `namespace {}`），并在大/中层非热叶函数上保留 `NOINL`（GCC 下展开为 `__attribute__((noinline, noclone))`），避免 GCC `-O2` 将全文件跨函数 mega-inline / IPA-CP 克隆进 `main()`。
    - 保持 `build_edf`、`solve_parametric_dp` 为普通函数指针接口（勿改回函数模板），保持 `sort`/`nth_element` 统一复用 `pair<double, int>` 默认 `<`，不引入 `<queue>`，保持 `main()` / `phase_ap` / `run_lns` 分块拆函数。
    - 压缩器 `bench/compress.py` 保持宏嵌套深度 `<= 3` 与单行长度 `<= 280` 字符，且短语宏不得在函数式循环宏调用 `fn(...)` 内部起止。
  - **已验证无效或曾导致回退的做法（勿重引入）**：
    - 用 `std(w)` 替代 `top_edge_gain`（在稀疏的 `14_risk_planted_safe` 上偏小约 10 倍）。
    - 放大 `win_pen` 或将 `phase_ap` 7 轮无约束二分用于受约束场景（耗尽 `ap_cap`）。
    - 在遍历 `inits` 时调用 `add_c`（迭代器失效）；或在 `cand_3opt` 中遗漏 `p < a` 分支。
    - 写法 `(cond ? arr1 : arr2)[expr]`（对固定大小数组做三元下标会触发 GCC 13 `-fsanitize=undefined` 误报/寄存器破坏，改用先取指针再下标）。
    - v10 移除了 `supernode_lns` 的旧束搜索分支，仅保留至多 13 段的精确 DP。若恢复旧分支，`oke`/`rw` 循环中遗漏 `j != W` 会越界读取 `en[W]`。
    - 重引入已验证低收益/拖慢 ILS 的模块：`build_multi_fragment`、`hungarian_indep`/`lns_indep_hung`、停滞期 `Corridor-RW`、`ruin_recreate`、`phase_ap_cutplane`、`small_dp`、`dag_closure_move`、`repair_ap_cand` 中的盲目 `try_rot` 旋转。
    - `frontier_beam` 中 `use_pav` 分支依赖 `cu`/`nu`（必须保证 `nu = wd || us || up`）；`phase_beam_p0` 必须保留 `bwm` 内存硬顶（`~96 MB`）防 `pnd`/`ppr` MLE；宽前沿 `max_br` 保持 `12`、`hall_tight <= 14`。

## 6. 修改后的最小验证清单

1. 全标准 0 警告编译（含 `gnu++17/20 -D_GNU_SOURCE`、`-pedantic`、`-fsigned-char`）。
2. `wc -lc solution.cpp` 确认 LF 与 CRLF 均 `< 65,536` 字节；若改动了源码，完成 `g++ -E -P` 等价校验。
3. UBSan + `_LIBCPP_HARDENING_MODE_EXTENSIVE` 覆盖 `sample1, sample2` 与 `01, 04, 14, 17, 18, 22, 24, 27, 28, 30, 32`（0 错误、空 stderr、全 `valid: yes`）。
4. 若触及 `build_edf` / `propagate` / Phase 0，在 `-DTIME_LIMIT_SEC=0.08` 下复测 `N=500` slack-1 对抗用例（含紧预算与强制耗尽 Phase 0 的 `B=1`）。
5. 预热后跑完 34 组 `bench/run.py`（`34/34` 合法、`maxT <= 4.4s`）。仅清理本次在项目 `tmp/` 下生成的中间文件。

## 7. 当前基线与已知差距

- **当前 v11 基线**（2026-12-18，macOS arm64，Apple Clang 16.0.0，C++17 -O2，5 并发，`TIME_LIMIT_SEC=4.35`，宏深度 3，最长行 280，CRLF 余量 481 B）
  - Codeforces 2291A [#402687822](https://codeforces.com/contest/2291/submission/402687822) 使用 C++23（GCC 14-64, msys2），25 组预评测合计 900.106 分，4343 ms，30600 KB。按页面显示分数，比此前最高 #402660896（898.68）高 1.426 分，比上一次 #402685303（897.031）高 3.075 分。其中第 3 组从 32.8751566391 升至 34.8287566880。终测使用不同随机种子，取最后一次正分提交。
  - 提交版结果见 `bench/macos_v11_full.json`。34/34 合法，总分 1225.5849，最长 4.346s。32 组自建用例共 1211.3298，较植入解 +377.4819（26 胜、6 平、0 负）。
  - `bench/macos_v11_validation.json` 记录可读版、压缩版各一轮。89 组每轮全部合法，最长 4.359s。原 34 组均值 1225.5396（较 v10 三轮均值 -0.0758），额外 30 组均值 1288.5476（较 v10 两轮均值 +1.2670），混合 25 组均值 892.9678（较 v10 预热后重跑一轮 +1.7878）。额外 30 组的提升集中在 y5、y8。混合开发集参与过选型，不能由此推断线上分数。
  - v11 增加束宽动态缩减、候选边引导的三切点退火、受约束的短区间块移动、以多跳切点选段的精确 DP。保留 4.35s 搜索上限。

- **历史 v10 基线**（2026-12-18，macOS arm64，Apple Clang 16.0.0，C++17 -O2，5 并发，单进程单线程，`TIME_LIMIT_SEC=4.35`，宏深度 3，最长行 280，CRLF 余量 926 B）
  - 首轮结果见 `bench/macos_v10_full.json`。34/34 合法，总分 1225.6671，均分 36.0490，最长 4.348s。32 组自建用例合计 1211.4120，较植入解 +377.5640（26 胜、6 平、0 负）。同机重编的 `bench/macos_v9_full.json` 首轮总分 1225.1107。
  - `bench/macos_v10_validation.json` 留存各轮逐例得分。原 34 组三轮均值从 1225.1429 升至 1225.6154（+0.4725，11 胜、21 平、2 负）。`--holdout` 的 20 组换种子和 10 组不同分布数据，两轮均值从 1283.4686 升至 1287.2806（+3.8120，22 胜、3 平、5 负），最长 4.356s。每轮均全部合法。两套测试均使用本地评分器，不能据此换算线上得分。
  - v10 增加稀疏优质边探测、围绕当前最优解的双向限宽搜索、有向 5/7 边重接和密集固定位置下的额外成本搜索。取消重复的末端哈希表，以全路径限宽搜索取代原来的子区间束搜索。14、24、27、32 四组单独测得最大 RSS 为 38.9 MiB。
  - 旧版 Linux 结果仅作历史参考。本机未验证 v10 的 GNU GCC 编译耗时。线上 #402685303 的源码行数、宏名和命名空间与 v10 一致，未做完整源码哈希比对。

- **历史 v9 基线**（2026-12-18，`bench/linux_v9_full.json`，Linux x86_64 GCC 13.3.0 / i3-4170 `--workers 2`，`TIME_LIMIT_SEC = 4.35`，`solution.cpp` 64,828 B LF / 65,372 B CRLF，544 行，`max_depth = 3`）：
  - `ALL-34`：`34/34` 合法，`sum = 1224.8201`，`mean = 36.0241`，`maxT = 4.344s`，`meanT = 2.950s`（较 `bench/linux_v8_full.json` `1224.5151` **`+0.3050`**，较 `bench/linux_v7_full.json` `1221.6604` **`+3.1597`**，较 `bench/linux_v6_full.json` `1218.4290` **`+6.3911`**）。
  - `BENCH-32`：`32/32` 合法，`sum = 1210.5650`，`vsPlant = +376.7170`（`25W/6T/1L`，planted `833.8479`，`UB = 1488.78`）；在 21 组真实/对抗压测集（`S1–S21`）上 `21/21` 合法、`698.3576`（较 v8 `694.5867` **`+3.7709`**，`11W/8T/2L`），55 组总计 **`+4.0759`**。
  - 确定性/精确用例：`sample1, sample2, 01–05, 16, 19, 22, 30`（`0.002–0.258s`，其中 `19_cost_dense_dag_tight` 在 `0.258s` 证全局最优 `23.6078`），以及达精确 UB 的 `18_cost_sidney_trap_dag`（`18.5042`）。
  - v9 核心改进：
    - 关键修复：修复 `frontier_beam` `use_pav` 未初始化 `rem` UB（`nu = wd || us || up`）、`phase_beam_p0` `bwm` `96 MB` MLE 硬顶、精确 `rev_smith_cost` 的 `cost_matters` 判定、翻转不变 `build_pav_from_sid()`（`C0 + P[u]*rO` 与 `sid_cost`），以及 `compute_meet_cost()` 统一基于 `sid_ord` 与窗口截断 `base[u]`。
    - 束搜索提速与扩展：`Bits::hit` 早退 + 增量位图 `ci_str`/`ci_rdy`/`ci_rsm`/`ci_rsd` 消除扫描开销 + 稀疏 Hall 检查 + 自适应 PAV `pm` + 启用无约束 `edge_matters && cost_matters` 束搜索快探（`bw1=180` + `0.992L` 早退）与受约束纯代价 `ma<=64` 精确/宽束搜索 + `26_dag_layered_pipeline` `0.975L` 早退。
    - 分段 AP 与稀疏 DAG 修复：`O(N)` Hall 块（`tag=50`）与 DAG 分层（`tag=56`）内置 `K=2` Smith 二分（`tag+2`）+ `repair_ap_cand`（`O(1)/步` 边权+代价最优拓扑前/后移修复 + `ratio_repair` + `edf_ap_guide`）+ 稀疏 DAG（`M<=N && no_win && !has_pav_diff`）`phase_ap_bands` + 受约束 `lns_band_ap` 多 `mm` 轮换。
    - ILS/VND/SA 精进：SA 后近预算 `ratio_repair`（`B < C <= 1.04B`）、对称 TSP 专项（`sym_ratio > 0.70` 解除 `apw`、VND 候选 2-opt、`perturb` 2/3 Double-Bridge）、`soft_feas_sa` 违规节点靶向交换，剔除被 `lns_merge_dp` 严格覆盖的 `dag_closure_move` 与负收益 `try_rot`，并通过无损类型别名/内联辅助函数将体积压缩至 `65,372` B CRLF（`164 B` 余量）。
  - 编译耗时与峰值内存（Linux GCC 13.3.0 `-O2 -std=c++20`）：编译 `10.23s`（RSS `344 MB`）；`32_all3_balanced_n500_b.in` 运行峰值 RSS `24.1 MB`（`<< 256 MB`）。
  - 历史进度（Linux `4.35s` `ALL-34`）：`v6 1218.4290` -> `v7 1221.6604` -> `v8 1224.5151` -> **`v9 1224.8201`**（前序 macOS `1.8s` `BENCH-32`：`v1 1197.0199` -> `v6 1203.8743`）。
- **已知差距 / 潜在改进点**：
  - v10 在 `14_risk_planted_safe` 三次均为 66.0458（植入解 66.0422）。该例贡献了原 34 组均值增量中的 0.3675 分。额外验证集中 `y1` 贡献 2.6868 分，收益较集中。
  - 原 34 组中的 `27_dag_long_chains` 三轮平均回退 0.0459 分，`10_gain_clustered_roles` 回退 0.0073 分。额外验证集的最大回退为 `y8` 的 0.3041 分。
  - 极端手工构造的 200 点 Sidney 原子环匹配陷阱且严格 `B = C_planted` 时，修复前压测启发式可能仍超预算约 2%（已保证不会在 `build_edf` 超时）。

## 8. 本文档维护约定

每次在本目录完成以下变更时，同步更新 `AGENTS.md`：
- 刷新 `solution.cpp` 字节数/行数或落盘新的压缩/工具脚本；
- 产生新的主基线（更新第 7 节的 JSON 路径、分数、`maxT` 与 `vsPlant`）；
- 新增或修正关键不变量、已知陷阱、验证要求或环境变量。
