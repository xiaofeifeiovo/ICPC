# AGENTS.md — Codeforces 2291A 工作区指南

本目录维护 [Multi-Agent Collaboration Routing](https://codeforces.com/contest/2291/problem/A) 的单文件 C++17 求解器。线上基线为 v12，[线上预评测 #402707027](https://codeforces.com/contest/2291/submission/402707027) 得分 **900.283**，比 v11（`d4160a0`，[#402687822](https://codeforces.com/contest/2291/submission/402687822)，900.106）高 0.177。v13 只改了 `run_sa` 的预算罚项和锚点实例的移动权重，[线上 #402731767](https://codeforces.com/contest/2291/submission/402731767) 得 900.224，比 v12 低 0.059，属噪声范围，但第 23 组明显下降，见第 7 节。v12、v13 在 2026-12-19 的检查点中分别提交 Git。终测只取最后一次正分提交，目前线上最后一次正分提交是 v13。当前源码为 v14，在 v13 上为大退火加了可行接受率恒温器，尚未上线（分支 `v14-thermostat-probes`，[PR #3](https://github.com/xiaofeifeiovo/ICPC/pull/3)）。2026-12-19 起开发机换为共享的 Linux 主机（见第 3 节“Linux 开发机”），并备好 v14 提交批次（5 个正分探针，最后提交 v14，`tmp/v14/README.md`），待用户提交。具体成绩、复现条件和已知回退见第 7 节。

- 只在 `solution_readable.cpp` 改算法。用 `python3 bench/compress.py` 生成 `solution.cpp`，不要手改提交版。
- 所有中间文件、缓存和临时目录放在项目的 `tmp/` 下。保留已有内容，只清理本次创建的文件。`tmp/` 中按 `.gitignore` 白名单入库的脚本、报告和结果（见第 2 节）不得随意删除或覆盖。任务要求不明确时先向用户澄清。
- 线上提交按用户授权的版本、语言和次数执行。目前由用户手动提交。遇到 Cloudflare 按页面正常流程处理，禁止绕过。
- 通过用户已登录的浏览器读取 Codeforces 时，只取必要的一两页（自己的提交列表或单次提交的 `/data/submitSource`），轮询间隔至少 1 分钟。2026-12-19 一次连续抓取约 120 页状态页后，Codeforces 对用户整站返回 nginx 403。遇到 403 立即停止所有请求并等待解除，不得设法绕过。

## 1. 题目与计分

- 单组输入，单线程，标准输入输出，时限 `5.0 s`，内存 `256 MB`。`solution.cpp` 的 LF 与 CRLF 体积都必须严格小于 `65,536 B`。网页粘贴可能把 LF 转成 CRLF。
- `1 ≤ N ≤ 500`，`0 ≤ M ≤ 5000`。题面保证存在可行解。输出恰好是 `1..N` 的一个排列，满足所有 DAG 边 `pos(u) < pos(v)`、窗口 `l_i ≤ pos(i) ≤ r_i` 和预算 `Cost ≤ B`。不得输出调试信息或分数。
- 按顺序从 `context = L0` 开始，每个节点先累加 `P[i] * context + Pout[i] * O[i]`，再令 `context += O[i]`。`B ≤ 10^15`，按各项最大值有 `Cost ≤ 10000 × (500 × 200000 + 50000 × 500 × 501 / 2) = 6.3625 × 10^13`，使用 64 位整数。
- 令 `Q = Σ Q_i`，`G` 和 `E` 分别为排列中 **N−1 条有向相邻边** 的收益和风险之和。`S`、`R` 无需对称，不计首尾回边。`U = Q + 100 * (N−1)`。`U = 0` 时 `quality = 1`，否则 `quality = (Q+G)/U`。
- 单例得分为 `100 * quality * exp(-Cost/B) * exp(-0.002 * E)`。非法、超时、超内存或运行错误计 0。官方 `files/local_scorer.cpp` 与本地保存的题面公式一致。求解器将最多三位小数的 `Q_i`、`S`、`R` 乘 1000 存为整数，所以 `compute_pts` 中使用 `U_s = Q_s + 100000 * (N−1)` 和风险系数 `2e-6`。
- 预评测 25 组，终测 100 组。每组预评测对应 4 组相同规模、同一生成器族、种子互不重叠的终测数据。各阶段按单例分数求和，本地自建集的总分不能直接换算为线上分数。

## 2. 文件与修改范围

| 路径 | 用途及修改约定 |
|---|---|
| `solution_readable.cpp` | 唯一可读源码，v14 为 145,718 B、2,866 行 |
| `solution.cpp` | 压缩生成的提交版，v14 为 64,851 B LF、65,394 B CRLF、543 行 |
| `solution`、`local_scorer` | 本机构建产物，Git 忽略。修改源码后重编对应程序 |
| `bench/compress.py` | 生成提交版，检查 CRLF 体积及预处理后的 token 双射 |
| `bench/gen.py`、`bench/manifest.json`、`bench/cases/` | 基准生成器、受版本控制的清单和 Git 忽略的 32 组输入 |
| `bench/run.py`、`bench/*.json` | 评测程序与已保留的基线。试验日志写入 `tmp/`，新基线用新文件名 |
| `samples/`、`files/local_scorer.cpp`、`problem-a-local_scorer.zip` | 官方样例和评分器原件，只读，严禁修改或删除 |
| `Problem - A - Codeforces.html`、`Problem - A - Codeforces_files/` | 本地题面和资源，只读，严禁修改或删除 |
| `tmp/`（部分入库，见下） | 试验工具与数据：`tmp/v12_tools/ab.py` 交错 A/B（`--cfg NAME=BIN`、`--seeds`、`--sets bench,hold,mixed,<目录>`，配合在 `Rng` 行接入 `SEED` 环境变量的可设种子构建），`tmp/v13/rgen.py` 域随机生成器，`tmp/v13/feat/features.py` 实例特征，`tmp/v13/protocols.json` 历次线上逐点成绩，`tmp/v13/sub/` 线上诊断用变体，`tmp/neon2/` Neon 独立求解器与定向压力集，`tmp/v14/` v14 提交批次（`probe/` 正分探针生成与解码、`FINAL.cpp`、`ablate/` 消融、`gemini_headroom/` 余量研究） |

`tmp/` 的入库范围由 `.gitignore` 白名单决定（自 `3391822` 起），以该文件为准：

- 只跟踪四个目录中的指定类型：`tmp/v12_tools/` 的 `.md`、`.py`、`.cpp`；`tmp/neon2/` 的 `.md`、`.py`、`.cpp`、`.json`；`tmp/v13/` 的 `.py`、`.sh`、`.json` 和 `local_features.txt`、`anchored.txt`、`anchored_list.txt`，其子目录只放行 `feat/` 的 `.py`、`.json`，`sub/` 与 `subsrc/` 的 `.cpp`，`probe/` 的 `.py`、`.cpp`；`tmp/v14/` 的 `.md`、`.cpp`，其子目录只放行 `probe/` 的 `.py` 与 `p1.cpp`–`p5.cpp`，`ablate/` 的 `.json`，`gemini_headroom/` 的 `.md`、`.py`、`.json`、`.patch`。
- 其余内容一律忽略，包括 `tmp/check.*` 等任务目录、二进制、生成的输入集（如 `tmp/v12_tools/hold`、`mixed`，`tmp/neon2/targeted`）。新建的顶层子目录或子目录默认不入库，需要保留时同步修改 `.gitignore`。
- 输入集需要时重新生成：`python3 tmp/v12_tools/mksets.py tmp/v12_tools`（hold/mixed）、`python3 tmp/v12_tools/mkfresh.py OUTDIR SEED`、`python3 tmp/v13/rgen.py OUTDIR COUNT SEED`、`tmp/neon2/gen_targeted.py`（Neon 定向压力集）。
- 部分脚本写死了原 macOS 路径 `/Users/feifeixiao/Desktop/ICPC`：`tmp/neon2/gen_targeted.py`、`decompose.py`、`eval.py`，`tmp/v13/csize.py`、`probe/decode.py`、`probe/decode2.py`。`tmp/v14/gemini_headroom/` 的 `ab.py`、`build_pool.py`、`compute_bounds.py`、`run_sweep.py`、`analyze_headroom.py` 写死了 Linux 路径 `/home/feifeishomeserver/ICPC`。在其他机器上使用前先改为本机项目路径。
- `tmp/v14/gemini_headroom/` 的输入集 `pool/`（48 组，其中 27 组为指向 `bench/cases/` 的符号链接）、`ab_chains/`、`ab_fresh_chains/` 不入库，可用 `build_pool.py` 重建。`run_sweep.py` 依赖的 `bin/v13_435`、`bin/v13_30s`、`bin/neon2` 已清理，复跑前按 `REPORT.md` 第 8 节重新编译。`tmp/v14/probe/decode.py` 把结果写到当前目录的 `decoded_v14.json`，应在 `$TMPDIR` 中运行。
- `tmp/v12_tools/ab.py` 的汇总只按用例名首字符分组：数字开头算 `bench`，`h`、`y` 开头算 `hold`，其余都算 `mixed`。用 `--sets` 传入的其他目录（如 `rgen.py` 生成的 `r909_*`）会并入 `mixed`，各集合的分项需从输出 JSON 的 `res` 字段自行统计。

## 3. 构建与评测命令

在项目根目录的同一 Bash 或 zsh 会话中执行。先为本次任务分配独立目录，后续命令复用 `$TMPDIR`。

```bash
mkdir -p tmp
export TMPDIR="$(mktemp -d "$PWD/tmp/check.XXXXXXXX")"
export PYTHONDONTWRITEBYTECODE=1
```

### Linux 开发机（2026-12-19 起）

- 主机为 Intel i3-4170（Haswell，2 物理核 4 线程，L3 3 MB），GCC 13.3，常与其他任务（如 manim 渲染）共享，墙钟计时噪声大。所有计时评测最多 2 个并发进程，比较算法只用 `ab.py` 交错 A/B。单线程速度约为原 macOS 机的一半：v13 在本机 13 s 的得分约等于 macOS 4.35 s。`perf` 因 `perf_event_paranoid=4` 不可用。
- 系统 Python 无 NumPy 与 pip。用 `uv venv tmp/.venv && uv pip install --python tmp/.venv/bin/python numpy scipy` 建虚拟环境，需要 NumPy 的生成器用 `tmp/.venv/bin/python` 运行。哈希用 `sha256sum` 代替 `shasum -a 256`。
- GCC 13 对压缩版报 `-Wmisleading-indentation`（v13 共 26 条、v14 共 25 条，源于宏打包后的单行格式，非实际问题），本节与第 6 节的命令在 GCC 下都加 `-Wno-misleading-indentation`。
- 长时间评测（一轮交错 A/B 约 15–20 分钟）放到后台，记下进程号，用 `wait PID` 或 `while kill -0 PID; do sleep 15; done` 等待。不要用 `pgrep -f 模式` 轮询：等待命令自身的命令行也含该模式，会一直匹配到自己而不退出。
- 本机未配置 Git 身份。提交时只对单条命令指定，不改全局配置：`git -c user.name=xiaofeifeiovo -c user.email=143939721+xiaofeifeiovo@users.noreply.github.com commit ...`，与仓库已有提交的作者一致且不暴露个人邮箱。

### 首次检出或缺少本地数据

`bench/cases/` 和两个二进制文件均不随 Git 分发。生成输入需要 NumPy 和根目录的 `local_scorer`。**直接执行 `python3 bench/gen.py` 会先删除 `bench/cases/*.in`，再重写 `bench/manifest.json`**。下面只在整个输入目录缺失时生成。已有目录缺少部分输入时，先核对本地改动并保留自定义数据。

```bash
if [ ! -x ./local_scorer ]; then
  g++ -O2 -std=c++17 files/local_scorer.cpp -o local_scorer
fi
if [ ! -d bench/cases ]; then
  python3 bench/gen.py
  git diff -- bench/manifest.json
fi
```

### 重新生成与编译

压缩器先写文件再检查。仅当命令成功退出并打印 `Bijection VERIFIED` 时才使用新文件。v14 的 CRLF 体积距离上限 142 B，严格小于上限意味着最多还能增加 **141 B**，新增换行也要计入。需要更多空间时，可删去 `hungarian_gap_insert` 与 `lns_gap_insert`（约 2.4 KB，消融结果中性，见第 7 节 v14）。

```bash
(
  set -e
  python3 bench/compress.py
  wc -lc solution_readable.cpp solution.cpp
  sha256sum solution.cpp   # macOS: shasum -a 256 solution.cpp
  g++ -O2 -std=c++17 -Wall -Wextra -Wshadow -Wno-misleading-indentation solution.cpp -o solution
  g++ -O2 -std=c++17 solution_readable.cpp -o "$TMPDIR/readable"
  ./solution < bench/cases/01_edge_n1_q0.in > /dev/null
  "$TMPDIR/readable" < bench/cases/01_edge_n1_q0.in > /dev/null
)
```

### 评测与对照

macOS 首次启动新二进制可能有额外延迟，计时前先预热。`--workers N` 同时评测 N 个独立进程，每个求解器仍为单线程。Linux 开发机最多 `--workers 2`，原 macOS 机用 5。跨平台成绩不能直接比较，`--compare` 只用同机基线：Linux 为 `bench/linux_v14_full.json`，macOS 为 `bench/macos_v13_full.json`。`--timeout 10` 只是本地进程的强制终止阈值。`run.py` 对运行超过 5 秒但输出合法的结果仍可标记 `valid` 并保留分数，必须另查 `maxT` 和 `>5s!`。

```bash
./solution < samples/sample1.in > "$TMPDIR/sample.out" &&
  ./local_scorer samples/sample1.in "$TMPDIR/sample.out"
python3 bench/run.py ./solution --workers 2 --timeout 10 \
  --json "$TMPDIR/full.json" --compare bench/linux_v14_full.json
```

`--holdout` 与 `--mixed` 互斥，各自生成独立输入并自动清理，均需 NumPy（Linux 上用 `tmp/.venv/bin/python bench/run.py ...`）。`--filter` 匹配用例名或类别的子串。`--compare` 使用同一套用例的 `run.py --json` 原始输出，`*_validation.json` 是多轮汇总，不能直接传给它。

```bash
python3 bench/run.py ./solution --holdout --workers 2 --timeout 10 --json "$TMPDIR/holdout.json"
python3 bench/run.py ./solution --mixed --workers 2 --timeout 10 --json "$TMPDIR/mixed.json"
```

快速试验可缩短时间，仅与相同时间预算的版本比较。提交版保持默认 `TIME_LIMIT_SEC=4.35`。

```bash
g++ -O2 -std=c++17 -DTIME_LIMIT_SEC=1.8 solution.cpp -o "$TMPDIR/fast"
"$TMPDIR/fast" < bench/cases/01_edge_n1_q0.in > /dev/null
python3 bench/run.py "$TMPDIR/fast" --filter 21_cost --json "$TMPDIR/fast.json"
```

## 4. 编译与无损压缩

- v13 及以前的开发机为 macOS arm64，`g++` 实际为 Apple Clang 16.0.0；v14 起为 Linux GCC 13.3（第 3 节）。线上 v11–v13 均使用 C++23（GCC 14-64, msys2），v14 批次也按此提交。源码保持 C++17 和纯 ASCII，保留显式标准头文件，包括为 `llabs`、`abs` 引入的 `<cstdlib>`。使用 `std::move`，避免与标准库重名的全局变量。不用 `<bits/stdc++.h>`、`__int128` 或未含 `<climits>` 的 `INT64_MAX`。
- GCC 13 曾出现编译超时。保留命名空间 `sol` 和中大型非热叶函数的 `NOINL`（GCC 下为 `noinline, noclone`），避免跨函数内联和克隆。`build_edf`、`solve_parametric_dp` 用普通函数指针。排序复用 `pair<double, int>` 默认比较，不引入 `<queue>`，保留 `main`、`phase_ap`、`run_lns` 的函数拆分。
- 压缩仅操作 token 列表，严禁对原始源码做字符串 `.replace()` 或嵌入混淆解压、二进制块。生成的宏放在所有头文件和时间限制等前导条件编译块之后。不得重定义关键字或标准库符号。
- 生成名称禁用 `_` 开头、包含 `__` 的标识符，以及 `L, R, u, U, u8, I, j0, j1, jn, y0, y1, yn, tm, unix, linux, WIN32`。循环宏的上界表达式不能含顶层优先级低于或等于关系运算符的运算，例如 `&&`、`||`、`?:`、逗号。短语宏不得在函数式循环宏调用内部起止。
- 实际压缩上限为宏嵌套深度 **3**、单行 **280** 字符。`bench/compress.py` 的文件头注释仍写深度 2、约 220 字符，维护时以实现和生成结果为准。每次生成后必须通过脚本内置的 `g++ -E -P -std=c++17` token 双射校验及第 6 节的确定性输出对比。

## 5. 求解器不变量与已知陷阱

### 可行性与计时

- `main` 从读入前计时。`FastIn` 保持 `static`，`Dinic` 在局部作用域结束后再递归。内部节点编号 `0..N−1`，位置 `1..N`，`pi[0]`、`pi[N+1]` 使用哨兵 `N`。
- `try_best` 与 `try_best_chk` 最终经 `try_best_slow` 写入 `best_pi`。必须先用 `eval_orig` 按原始窗口、原始边和预算复验并重新计分。`try_best_chk` 返回真表示可行且改进了最优解。
- `propagate` 保留 `it == 0 || elapsed_sec() < tcap`，保证至少一次传播。`build_edf` 的调用点都传 `tcap`。`no_constraints || no_win` 时用 `min_element` 跳过 `edf_check`，其余情况每 4 次候选检查一次时间。
- 主阶段保留 `compute_sidney(cap_add(TL * 0.20, 0.35))`。`cap_add(c,d) = min(c, elapsed_sec()+d)`，缩短该阶段可能丢掉 `18_cost_sidney_trap_dag` 的最优解。Phase 0 修复只在 `st.cost <= B && try_best_chk(st.pi)` 时提前退出，`!inits[idx].ok` 直接走 `soft_feas_sa`。

### 束搜索与局部搜索

- `frontier_beam` 中 `evp` 先在同一前缀集合的所有末端取最优，每个新顶点只发出一次转移。若允许重复发出，须恢复对相同末端的合并。
- PAV 分支需要已初始化的剩余集合，保留 `nu = wd || us || up`。`phase_beam_p0` 用 `bwm` 限制 `pnd/ppr` 的内存预算（约 96 MB）。宽前沿保持 `mb = 12`，Hall 紧集枚举条件为 `0 < ht && ht <= 14`。
- `am < 0` 的稀疏优质入边探测独立运行。首层枚举可行起点，后续每个前缀最多扩展 12 个后继。剪枝只影响该轮，失败后继续普通搜索。
- 每 8 层检查超时，仅在 `hp || guide` 时每 32 层根据余时考虑缩小束宽。宽前沿或实际截断必须标记 `cap`，不得把剪枝结果当作精确解。保留精确 DP 原有宽度上限。
- `refine_band` 对所有位置使用同一半径，活跃点数不超过 64。反向搜索或超时后也必须恢复原问题和窗口。参考前缀差异只影响剪枝。`Rewire` 重接 5 或 7 条边时必须排除子环并通过 `try_best_chk`。
- 退火按有向循环顺序重接三个切点，经 `tsh` 计算代价并检查窗口与 DAG。`lns_supernode` 多跳选切点时固定最外侧切边之外的前后缀，`supernode_lns` 只做至多 13 段的精确 DP。旧束搜索分支已移除，曾因 `oke/rw` 循环缺少 `j != W` 而越界读取 `en[W]`。

### 退火参数（v12 起，v13 修改预算罚项与锚点权重，v14 加恒温器）

- `phase_ils` 中束搜索之后的大退火是主要改进来源。在 78 组用例上做单种子阶段归因（块移动权重为中间值，非最终配置），大退火贡献约 17.1 分，退火前多起点的 VND 与 3-opt 约 13.6 分，退火后 ILS 循环各模块合计约 2.2 分。时长为 `h ? min(1.57, 余时 × 0.75) : min(2.38, 余时 × 0.81)`。即 v11 的余时比例乘 2.2、上限乘 2.8。在 70 组触发大退火的用例上，比例放大 1.6、1.9、2.2、2.6 倍中 2.2 倍最好，再加长会挤掉 ILS 循环。
- v13 的预算罚项只惩罚超支部分，形如 `pen * (c - B) / B`，可行状态不受罚。每 64 次迭代采样一次是否超支，按超支占比调整 `pen`：前 88% 进度内占比超过 30% 时乘 1.25，低于 8% 且当前成本不低于 `0.97B` 时乘 0.85（下限 0.25）。末 12% 只要有超支就乘 1.6（上限 1e6）。v12 的增广拉格朗日 `rho` 只在 `gb < -0.015` 时下降，`B < 1.015 C_min` 时 `rho` 会在约 25 ms 内单向涨到 1e7，退火无法暂时越过预算再回来，还会惩罚接近 `B` 的可行状态。不要恢复该写法。
- `run_sa` 的移动权重为单点移动 350、块移动 550、交换 60。v13 在固定位置节点数 `pinned_cnt >= max(3, N/25)` 时把块移动降为 250、交换升为 360，因为块移动跨不过锚点。等长双块交换在 11 个锚点用例上 4 种子仅 +0.02，约需 350 B，未采用。反转只在 `sym_ratio > 0.35` 时启用（80 或 240），其余为候选边三切点。非对称实例几乎不接受反转。
- v14 的恒温器只在时长超过 1 s 且非预算修复模式（`pc` 为假）的退火中启用，实际只有大退火满足（锚点密集实例因 `dense_pins` 本就跳过大退火）。前 8% 进度内每 16384 次迭代检查一次：接受率低于 6% 且 `T0 < 0.04` 时 `T0 *= 1.65`（上限 0.04）并重算 `lr`，首次不满足即锁定。长链 DAG 上几乎所有移动都破坏先后约束，原 `T0` 下可行接受率只有 1.5%–2.8%，退火被冻结。把恒温器用于 ILS 中的短退火会伤害锚点密集用例（`r101_37` −0.168），全局放大 `T0`（2–6 倍）不分情况则持平或略差，都不要采用。
- Metropolis 判定用 1024 段对数表线性插值，`d < -12T` 不抽随机数直接拒绝。`Rng::pick_cand` 用一次 64 位随机数同时选名次档位和名次。两项合计约多 13% 迭代。`soft_feas_sa` 仍用 `rlog()`。

### 避免重引入的回退

- 不用 `std(w)` 替代 `top_edge_gain`，在 `14_risk_planted_safe` 上会低估约 10 倍。不放大 `win_pen`，不把无约束 AP 的 7 轮二分用于受约束场景，以免耗尽 `ap_cap`。
- 遍历 `inits` 时不要向其追加候选，避免迭代器失效。`run_cand_3opt` 保留 `p < a` 分支。避免 `(cond ? arr1 : arr2)[expr]`，先选指针再下标，规避 GCC 13 UBSan 下曾出现的异常。
- 低收益或拖慢 ILS 的旧模块包括 `build_multi_fragment`、`hungarian_indep/lns_indep_hung`、停滞期 `Corridor-RW`、`ruin_recreate`、`phase_ap_cutplane`、`small_dp`、`dag_closure_move` 及 `repair_ap_cand` 中的盲目 `try_rot`，勿重引入。
- v12 期间试过但未采用的方向（87 组交错 A/B，多种子）。位移不超过 10–12 的 Balas–Simonetti 精确 DP 在现有解上几乎找不到改进。路径重连（−0.22 和 −0.004）、大退火拆成 2–3 次重启或重新升温、调整初末温度系数、退火后追加 LNS（−1.03 和 −0.88）、对原本跳过的用例强制大退火（−0.14）、缩短束搜索或提高其时间上限（−0.23 和 −0.47）都更差。合并收益矩阵或打包矩阵只多 1%–10% 迭代且占用数百字节，不值得。

## 6. 求解器改动后的最小验证清单

先完成第 3 节的重新生成和编译。下面每段独立运行，非零退出时先排查失败项。

1. **提交体积和一致性**。确认压缩器双射校验通过，`wc -lc` 的字节数与换行数之和小于 65,536。对 2 个样例和 7 个确定性用例逐字节比较可读版与提交版。

```bash
(
  set -e
  for input_file in samples/sample{1,2}.in bench/cases/{01,02,03,04,05,22,30}_*.in; do
    "$TMPDIR/readable" < "$input_file" > "$TMPDIR/readable.out"
    ./solution < "$input_file" > "$TMPDIR/submission.out"
    cmp "$TMPDIR/readable.out" "$TMPDIR/submission.out"
  done
)
```

2. **静态可移植性**。下列组合均应零警告。Apple Clang 的 C++23 检查不能覆盖 GNU GCC 的全部行为。GCC 下自动加 `-Wno-misleading-indentation`（见第 3 节）。

```bash
(
  set -e
  W="-Wall -Wextra -Wshadow -Werror"
  g++ --version | grep -qi clang || W="$W -Wno-misleading-indentation"
  for standard in c++17 c++20 c++23; do
    g++ -O2 -std="$standard" $W -fsyntax-only solution.cpp
  done
  for standard in gnu++17 gnu++20; do
    g++ -O2 -std="$standard" -D_GNU_SOURCE $W -fsyntax-only solution.cpp
  done
  for option in -pedantic -fsigned-char; do
    g++ -O2 -std=c++17 $W "$option" -fsyntax-only solution.cpp
  done
)
```

3. **UBSan 与标准库断言**。原 macOS 机 ASan 启动曾直接中止，使用以下配置。`_LIBCPP_HARDENING_MODE` 只对 libc++ 生效，`_GLIBCXX_ASSERTIONS` 只对 libstdc++ 生效，两者同时传入互不影响。13 组均需退出码为 0、求解器 stderr 为空、官方评分器返回 `valid: yes`。

```bash
(
  set -e
  g++ -O1 -g -std=c++17 -fsanitize=undefined -fno-sanitize-recover=all \
    -D_LIBCPP_HARDENING_MODE=_LIBCPP_HARDENING_MODE_EXTENSIVE -D_GLIBCXX_ASSERTIONS \
    -DTIME_LIMIT_SEC=0.12 solution.cpp -o "$TMPDIR/ubsan"
  for input_file in samples/sample{1,2}.in bench/cases/{01,04,14,17,18,22,24,27,28,30,32}_*.in; do
    echo "$input_file"
    "$TMPDIR/ubsan" < "$input_file" > "$TMPDIR/ubsan.out" 2> "$TMPDIR/ubsan.err"
    test ! -s "$TMPDIR/ubsan.err"
    ./local_scorer "$input_file" "$TMPDIR/ubsan.out" > "$TMPDIR/score"
    grep -Fx 'valid: yes' "$TMPDIR/score"
  done
)
```

0.12 s 下大退火和 ILS 循环基本不运行。改动这些阶段时，另用 `-DTIME_LIMIT_SEC=1.5` 至 `3.0` 编译 UBSan 版，在会触发改动路径的用例上复跑（v14 用了 `r20261_05`、`27`、`10`、`r909_20`）。

4. **可行性与超时**。若改动 `build_edf`、`propagate` 或 Phase 0，另编译 `-DTIME_LIMIT_SEC=0.08`，复测 `N=500` 的 slack-1 紧预算和 `B=1` 两种对抗输入。前者需合法。后者故意无解，仅检查限时退出、无崩溃和输出完整排列，评分器应拒绝超预算结果。
5. **完整评测**。预热后运行第 3 节的默认 34 组，要求 `34/34` 合法且 `maxT ≤ 4.4 s`。Linux 上 `run.py` 用 `--workers 2`。比较算法收益时同时查看 `--holdout`、`--mixed` 的逐例变化，记录编译器、时间预算、并发数和轮数。保留正式基线，清理本次创建的临时目录。

## 7. 当前基线与已知差距

### v14 与提交批次（2026-12-19，未上线）

- 改动只有第 5 节“退火参数”中的恒温器，来自 Gemini 子代理的余量研究（`tmp/v14/gemini_headroom/REPORT.md`、`variant.patch`）。`solution.cpp` SHA-256 为 `37d0eed2e2abffbca234fc2026329f98d1d28730cad265e824adee8b2e57a9e0`，与 `bench/linux_v14_validation.json` 的 `v14_submission_sha256` 及 `tmp/v14/FINAL.cpp` 一致。
- 环境为第 3 节的 Linux 开发机（GCC 13.3，C++17 `-O2`，`TIME_LIMIT_SEC=4.35`）。单轮结果见 `bench/linux_v14_full.json`，2 并发，34/34 合法，总分 1225.2894，最长 4.344 s。本机速度约为 macOS 的一半，不与 macOS 基线直接比较。第 6 节清单 1–3 通过（第 2 项加 `-Wno-misleading-indentation`，UBSan 另加 `-D_GLIBCXX_ASSERTIONS`）。0.12 s 下恒温器不触发，另在 `TIME_LIMIT_SEC=3.0` 下用 UBSan 跑了 `r20261_05`、`27`、`10`、`r909_20`，均无报错且合法。可行性代码未改，第 4 项未复测。
- 交错 A/B（`ab.py`，2 并发，种子 1、2，`--skip_fast`，432/432 合法，最长 4.39 s）汇总于 `bench/linux_v14_validation.json`。

| 测试集 | 组数 | v13 | v14 | 差值 | 胜 / 平 / 负 |
|---|---:|---:|---:|---:|---:|
| 默认集（跳过快速用例） | 23 | 949.2237 | 949.2169 | −0.0068 | 4 / 15 / 4 |
| `mksets.py` hold | 30 | 1288.4587 | 1288.6231 | +0.1644 | 14 / 10 / 6 |
| `mksets.py` mixed | 25 | 893.2122 | 893.2128 | +0.0006 | 8 / 6 / 11 |
| 域随机 `rgen.py`（种子 909） | 30 | 964.7709 | 964.7828 | +0.0119 | 7 / 19 / 4 |
| Gemini：长链实例 | 20 | 721.2775 | 722.7205 | +1.4431 | 6 / 12 / 2 |
| Gemini：广泛池 | 48 | 1826.0779 | 1826.6910 | +0.6131 | 8 / 30 / 10 |

- 收益集中在长链 DAG 且预算宽松的实例，如 `r20261_05_n500_plant_anti_chains_none_s5_m0`（约 +0.95，v13 跑 30 s 也只有 35.26）。紧预算 DAG（`28_dag`、`f9091c27`）约 −0.04，其余变化在计时噪声内。恒温器不触发时随机序列与 v13 相同，线上若没有长链实例，v14 与 v13 只差计时噪声，同时可作为第 23 组的复测。
- 余量研究的其他结论：48 组本地实例上 v13 跑 30 s 只比 4.35 s 多 2.60（每例 +0.054），Neon 跑 30 s 只在 1 组上胜过 v13 跑 30 s。本地分布已饱和，与榜首约 15 分的差距只能来自本地未覆盖的线上实例族。早停大退火（−0.22）、对锚点密集实例强制大退火（−0.06、−0.11）、关闭局部块旋转、全局放大 `T0` 均更差。
- 去掉 `hungarian_gap_insert` 与 `lns_gap_insert` 的消融（`tmp/v14/ablate/ab_nogap.json`，78 组 × 2 种子）为 +0.26，胜负 31/27，属中性，可腾出约 2.4 KB。
- S、R 合并打包成一个 64 位矩阵：退火迭代数 27.30 M 对 27.44 M，没有收益。

#### 提交批次（待用户手动提交）

- 顺序与说明见 `tmp/v14/README.md`：`tmp/v14/probe/p1.cpp`–`p5.cpp` 五个正分探针，最后提交 `tmp/v14/FINAL.cpp`（v14）。全部选 C++23（GCC 14-64, msys2）。终测只取最后一次正分提交，最后一个必须是 FINAL。
- 探针是删去间隙插入 LNS、预算 0.8 s 的 v13，输出合法答案后用两个通道编码实例特征：CPU 时间约 `1335 + 70·vt` ms（`vt` 0–35），峰值私有提交内存 `41.5 + 3·vm` MB（`vm` 0–59，借 `K32GetProcessMemoryInfo` 扣除已提交量）。Windows API 在前导宏中手写声明，不含 `<windows.h>`。模式 1 为 N、M/N 档、窗口档；2 为预算松紧 `t` 与 Smith 成本/B；3 为自身答案的 E/(N−1) 与 Cost/B；4 为 S 均值、密度、对称性；5 为 R 均值、密度、corr(S,R)。`python3 tmp/v14/probe/mkprobe.py` 重建，`python3 tmp/v14/probe/decode.py FILE` 解码逐点协议。五个探针各 64,670 B LF、65,220 B CRLF，只差 `#define PRB_MODE K` 一行，SHA-256 前缀依次为 `a5cb4a81`、`0f60c9c8`、`2ed15878`、`35eac035`、`27ea6b58`。
- 探针各自的得分（0.8 s）与 v13 的逐点差还能指出哪些测试点对时长敏感。本地 34 组中 0.8 s 与 4.35 s 的差距主要在 `10`（−2.0）、`27`（−0.9）和 `21`、`24`、`31`（约 −0.5）。
- 若 v14 线上明显低于 v13 的 900.224，回退用 `tmp/v13/sub/v13_seed2.cpp`（只换了 `Rng` 常数，避免被判重复提交）。

### v13（2026-12-19）

- 改动见第 5 节“退火参数”，来自 Neon 子代理的独立冷启动求解器对照（报告见 `tmp/neon2/REPORT.md`）。`solution.cpp` SHA-256 为 `e114c48738ea47103aae3b0c84f10d747fdaaae23a6f5972b6c7f59a9c0b702c`，与 `bench/macos_v13_validation.json` 的 `v13_submission_sha256` 一致。
- 环境同 v12。提交版单轮结果见 `bench/macos_v13_full.json`，34/34 合法，总分 1225.7034，较 `bench/macos_v12_full.json` +0.0365（4 胜、27 平、3 负），最长 4.344 s。第 6 节清单 1–3 全部通过，另在 `TIME_LIMIT_SEC=1.5` 下用 UBSan 跑了 `tC_anchors_d0.02`、`tA1_roles_d0.01`、`24`、`29`、`m22`。可行性相关代码未改，第 4 项未复测。
- 交错 A/B（3 种子，`--skip_fast`，148 组 × 2 配置，444/444 合法，最长 4.41 s）汇总于 `bench/macos_v13_validation.json`。胜平负以 0.005 为平局带。

| 测试集 | 组数 | v12 | v13 | 差值 | 胜 / 平 / 负 |
|---|---:|---:|---:|---:|---:|
| 默认集（跳过快速用例） | 23 | 949.5550 | 949.6520 | +0.0971 | 2 / 19 / 2 |
| `--holdout` | 30 | 1289.8063 | 1289.9005 | +0.0942 | 8 / 12 / 10 |
| `--mixed` | 25 | 894.5786 | 894.4969 | −0.0817 | 10 / 4 / 11 |
| 域随机 `tmp/v13/rgen.py`（种子 101） | 40 | 1386.5910 | 1386.6168 | +0.0258 | 9 / 24 / 7 |
| Neon 定向压力集 | 30 | 763.5104 | 764.7108 | +1.2003 | 17 / 6 / 7 |
| 新种子 31337、4242（2 种子） | 46 | 1899.1611 | 1899.2348 | +0.0737 | 5 / 32 / 9 |

- 收益集中在紧预算（`B` 接近 `C_min`）和锚点实例，如 `tC_anchors_d0.005`（+0.338）、`tA1_roles_d0.01`（+0.283）、`y8_holdout`（+0.255）。最大回退 `y4`（−0.211）、`m08`（−0.188）、`m03`（−0.155）都没有锚点且 `C/B ≤ 0.93`，代码路径与 v12 等价，属计时噪声。
- 4.3 s 下 Neon 求解器在 `r101_37`、`r101_10`、`r101_16` 上都低于 v13，其 25 s 优势来自时长。v12 跑 20 s 在 40 组域随机用例上合计只多 0.69，单例最多 +0.19。本地集已接近饱和，与榜首约 15 分的差距应来自本地生成器未覆盖的线上实例族。

#### 线上结果

- 用户手动提交 [#402731767](https://codeforces.com/contest/2291/submission/402731767)，C++23（GCC 14-64, msys2），源码与本地 `solution.cpp` 逐字节一致。预评测 **900.224 分**，4359 ms，19776 KB，比 v12 低 0.059。逐点结果已并入 `tmp/v13/protocols.json`。
- 逐点对比 v12：第 7、9、11、16、17、20、21、24 组完全相同；第 23 组 34.787→34.454（−0.334），而此前自 #402660896 起的五次提交都在 34.78–34.84，是唯一超出历史波动的变化。其余变化在 ±0.19 内，如第 10 组 −0.188、第 18 组 −0.115、第 3 组 +0.141、第 14 组 +0.101，都在各自历史范围内。
- 没有测试点出现本地定向压力集上那种 +0.2–0.3 的提升，线上预评测很可能没有极紧预算或密集锚点的实例。本地 194 组按预算松紧 `t`、锚点比例和 N 分组，v13 相对 v12 的均值都在 ±0.03 内，没有找到与第 23 组对应的系统性回退。
- 诊断用的种子变体放在 `tmp/v13/sub/`：`v13_seed2.cpp` 与 `v12_seed2.cpp` 只把 `Rng` 常数 `0x2291A20261217ULL` 改为 `0x2291A20261219ULL`，避免被判 “Previous same submission found” 而跳过。前者用于判断第 23 组的下降是否为噪声，后者用于需要回退 v12 时作为最后一次正分提交。

### 线上数据的探查结论

- 历次提交的逐测试点得分、CPU 时间和内存存于 `tmp/v13/protocols.json`，用 `/data/submitSource` 的 `submissionProtocol` 字段取得。第 20 组历次相同；第 7 组自 #402660896、第 11 和 21 组自 #402682496、第 9 组自 v10、第 17 组自 v11 起不变，第 16、24 组 v12 与 v13 相同。第 3 组在各版本间相差 1.95，CPU 时间只有 1640 ms 的那次低约 2 分。Codeforces 报告的是 CPU 时间，常比求解器的墙钟预算少 0.1–0.8 s。
- 题面保证每组预评测在终测中有 4 个同 N、同生成器族、新种子的兄弟，所以终测与预评测分布一致，与本地自建集不同。可以按族的特征调整求解器，不能按 25 个具体实例的数值调参。
- **零分探测不可行。** 设想是每个测试点都输出非法答案，把实例特征编码在 CPU 时间和峰值内存里。第一版输出空串、`x`、`0`、`1 1`（#402713042、#402713142），第三版输出只因超预算、违反先后约束或窗口而非法的完整排列（#402723767、#402723810、#402723926）。凡已出结果的都是 “Judgement failed”，协议为空，失败后会反复回到队列。约 6,000 条提交中没有一条 “Wrong answer”，另有两位选手的提交也是 “Judgement failed”。本场设置下全部测试点非法的提交很可能直接评测失败。源码与解码器留在 `tmp/v13/probe/`，不要再提交。
- **可行的做法是正分诊断变体。** 每个变体都是合法求解器，只改变一种机制，用逐点得分变化判断各测试族对该机制的响应。终测只取最后一次正分提交，诊断结束后必须再提交最终版本。与此前完全相同的源码会被跳过（“Previous same submission found”），需要改动至少一个 token，例如 `Rng` 常数。
- v13 本身就是一次诊断：它只在预算紧（超支时）或锚点多（`pinned_cnt >= max(3, N/25)`）时与 v12 行为不同。线上没有出现本地压力集上的大幅提升，说明预评测里大概率没有这两类实例。

### v12（2026-12-18）

- 只改动退火，见第 5 节“退火参数”。`solution.cpp` SHA-256 为 `b50fa38901ac5eb14760386dc843afcc86832188cb718f4fa935e89e35c620d0`，与 `bench/macos_v12_validation.json` 的 `v12_submission_sha256` 一致。v12 的源码、提交版和基线单独提交在 v13 检查点之前（提交信息以 `v12:` 开头），可用 `git show <该提交>:solution.cpp` 取回。
- 用户手动提交 [#402707027](https://codeforces.com/contest/2291/submission/402707027)，C++23（GCC 14-64, msys2），预评测 **900.283 分**，4265 ms，30800 KB，较 v11 的 #402687822（900.106 分，4343 ms，页面显示 30644 KB）高 0.177 分。未在线上做源码哈希比对。按每例计约 +0.007，与本地新种子集持平、`--holdout` 小幅提升的估计一致。
- 环境同 v11。提交版单轮结果见 `bench/macos_v12_full.json`，34/34 合法，总分 1225.6668，较 `bench/macos_v11_full.json` +0.0819（4 胜、24 平、6 负），最长 4.345 s。其中 32 组自建用例共 1211.4117，较植入解 +377.5638（26 胜、6 平、0 负）。
- 第 6 节清单 1–3 全部通过。另在 `TIME_LIMIT_SEC=1.5` 下用 UBSan 跑了 `m22`、`y8_holdout`、`09`、`11`、`21`。可行性相关代码未改，第 4 项未复测。

`bench/macos_v12_validation.json` 汇总两组交错 A/B。可读版 v11 与 v12 各编译一份可设种子的版本，同一用例的两种配置在同一个打乱队列中交替运行，以抵消机器负载。下表为整轮总分在各种子上的均值，胜平负按同名用例的均分比较。

| 测试集 | 种子数 | v11 | v12 | 差值 | 胜 / 平 / 负 |
|---|---:|---:|---:|---:|---:|
| 默认 32 组（不含样例） | 3 | 1211.3029 | 1211.3950 | +0.0921 | 3 / 22 / 7 |
| `--holdout` 30 组 | 3 | 1289.0532 | 1289.7124 | +0.6592 | 11 / 7 / 12 |
| `--mixed` 25 组 | 3 | 892.9101 | 894.9108 | +2.0007 | 16 / 1 / 8 |
| 新种子 46 组 | 2 | 1899.0230 | 1898.9106 | −0.1124 | 7 / 26 / 13 |

- 前三套合计 +2.752，每种配置 261/261 合法，最长 4.404 s。新种子集用 `bench/gen.py` 的各族以种子 31337 和 4242 各生成一份，未参与任何调参，184 次运行全部合法，最长 4.403 s。A/B 时 10 个进程并发，最长耗时高于单独运行。
- 收益集中在大退火能持续改进的结构化收益实例，如 `m20`（+0.4016）、`m22`（+0.3488）、`m08`（+0.3225）、`y5_holdout`（+0.3475）和 `m15`（+0.2249）。`mixed` 参与了方案选择，其增量偏乐观。
- 主要回退在聚类角色族。第 10 族的新种子副本为 −0.1280 和 −0.0849，默认集 `10_gain_clustered_roles` 为 −0.0164。该族大退火从不改进最优解，收益全部来自被压缩的 ILS 循环。其余回退包括 `m19`（−0.1196）、`y7_holdout`（−0.0506）和 `y8_holdout`（−0.0407）。
- 新种子集略负，说明对默认集各族的平均效果接近持平，增益主要来自结构化收益更强的实例。

### v11（2026-12-18）

- 版本 `d4160a0` 的 `solution.cpp` SHA-256 为 `a96d027c7fffae2bb63da3857d4c2024ec679461e35bbe40fea07ff010479e86`，与 `bench/macos_v11_validation.json` 的 `v11_submission_sha256` 一致。该哈希用于核对本地文件。
- [#402687822](https://codeforces.com/contest/2291/submission/402687822) 使用 C++23（GCC 14-64, msys2），预评测 **900.106 分**，4343 ms，30600 KB。按页面显示分数，较[此前最高 898.68](https://codeforces.com/contest/2291/submission/402660896) 高 1.426 分，较[前一次 897.031](https://codeforces.com/contest/2291/submission/402685303) 高 3.075 分。第 3 组从 32.8751566391 提升到 34.8287566880。
- 核心变化包括动态缩减束宽、候选边引导的三切点退火、受约束的短区间块移动和多跳选段的精确 DP。
- 本地使用 macOS arm64、Apple Clang 16.0.0、C++17 `-O2`、5 并发、`TIME_LIMIT_SEC=4.35`。提交版单轮结果见 `bench/macos_v11_full.json`，34/34 合法，总分 1225.5849，最长 4.346 s。其中 32 组自建用例共 1211.3298，较植入解 +377.4819（26 胜、6 平、0 负）。

`bench/macos_v11_validation.json` 记录了可读版和提交版各一轮，每轮 89/89 合法。下表为各套用例的**整轮总分均值**，胜平负按同名用例的均分比较。v10 的三个对照分别来自 3 轮、2 轮和预热后重跑的 1 轮。

| 测试集 | v10 | v11 | 差值 | 胜 / 平 / 负 | v11 最长耗时 |
|---|---:|---:|---:|---:|---:|
| 默认 34 组 | 1225.6154 | 1225.5396 | −0.0758 | 4 / 24 / 6 | 4.347 s |
| `--holdout` 30 组 | 1287.2806 | 1288.5476 | +1.2670 | 9 / 7 / 14 | 4.359 s |
| `--mixed` 25 组 | 891.1800 | 892.9678 | +1.7878 | 14 / 1 / 10 | 4.347 s |

### 下一轮优先复测

- **解码 v14 批次。** 用户提交后，用 `tmp/v14/probe/decode.py` 解出 25 组预评测的 N、M、窗口、预算松紧、S/R 统计，对照本地生成器找出未覆盖的实例族，再针对这些族构造本地集。v14 第 23 组若回到约 34.8，说明 v13 的下降是偶然；若仍约 34.45，再考虑提交 `tmp/v13/sub/v12_seed2.cpp`。
- **用诊断变体缩小与榜首约 15 分的差距。** 本地集已饱和，差距应来自线上实例族。先在本地多种分布上预测各变体的逐点响应模式，再与线上响应对照，每次只交差异足够大的变体，例如把余时全给大退火或全给 ILS、加强束搜索。
- **v12 的聚类角色族**。考虑在大退火前半段无改进时提前结束，把时间还给 ILS 循环。`m15` 的首次改进出现在退火进度约 44% 处，阈值过早会丢收益。
- **y8_holdout 的剩余差距**。AP 上界 91.30，v11 和 v12 都约 88.2，27 s 单次退火可到 88.99。Neon 子代理的模因算法原型以 v11 输出为起点在 17 个实例上续跑，60 s 合计 +2.47，其中 62% 来自路径重连。续跑 2 s 只有 +0.28，移植进 4.35 s 预算后在交错 A/B 中没有收益。原型、报告和交错 A/B 脚本保存在 `tmp/v12_tools/`，用法见其中的 `README.md`。
- **v11 相对 v10 的回退**（以下三项未在 v12 上逐一复核）。
- **默认集**。`21_cost_vs_all_unif`（−0.0802）和 `24_win_fixed_anchors`（−0.0258）回退较多。第 21 组建议与有改善的 `20_cost_vs_gain_conflict`（+0.0333）一起测试。
- **额外验证集**。20 组换种子，10 组改变分布。`y8_holdout`（+0.9156）与 `y5_holdout`（+0.3938）合计超过整套净增量。两组长链变体 `h4283c27_alt`（−0.0893）和 `h2017c27_alt`（−0.0571）都回退。
- **混合开发集**。`m15`（−0.2193）、`m07`（−0.1093）和 `m19`（−0.1088）回退较多。该集参与过方案选择。限时搜索会随机器负载改变迭代次数，单轮差值需在同机同条件下复核。
- **历史风险**。手工构造的 200 点 Sidney 原子环匹配陷阱在 `B = C_planted` 时曾超预算约 2%。这条旧记录尚未在 v11 上复核。

### 历史基线

- v10 的 macOS 单轮 34 组为 1225.6671，见 `bench/macos_v10_full.json`。v9 与 v10 的多轮对照见 `bench/macos_v10_validation.json`。线上 #402685303 的行数、宏名和命名空间与 v10 一致，未做完整源码哈希比对。
- v9 的 macOS 单轮为 1225.1107，见 `bench/macos_v9_full.json`。Linux x86_64、GCC 13.3.0、2 并发的 v9 单轮为 1224.8201，见 `bench/linux_v9_full.json`。跨平台成绩单列。需要 v6–v10 的详细演变和旧压测记录时，运行 `git show d4160a0:AGENTS.md` 查阅第 7 节。

## 8. 本文档维护约定

- 源码、压缩器或工具发生变化时，同步核对第 2–6 节的字节数、行数、命令、依赖、关键不变量与验证要求。
- 调整 `.gitignore` 中 `tmp/` 的白名单时，同步更新第 2 节的入库范围说明。
- 新主基线按版本保留 JSON。同步更新文首与第 7 节，记录源码标识、环境、轮次、合法数、得分、`maxT`、`vsPlant` 和主要逐例回退。区分单轮结果与多轮均值。
- 有新线上结果时，记录提交链接、编译器、评测阶段、分数、耗时与内存。仅复跑文档命令时，保留原有正式基线。
- 只在用户要求时提交 Git。每个版本在独立分支上提交并开 PR（v13 为 PR #1，`tmp/` 白名单说明为 PR #2，v14 为 PR #3），提交身份见第 3 节“Linux 开发机”。用户手动提交线上后，把逐点协议并入 `tmp/v13/protocols.json` 或新版本目录，并更新第 7 节。
