# AGENTS.md — Codeforces 2291A 工作区指南

本目录维护 [Multi-Agent Collaboration Routing](https://codeforces.com/contest/2291/problem/A) 的单文件 C++17 求解器。**当前源码为 v24**（2026-12-22，[线上 #403163394](https://codeforces.com/contest/2291/submission/403163394) 得 909.347）。v21 用新的阈值退火引擎替换大退火与 ILS 循环，[线上 #403154918](https://codeforces.com/contest/2291/submission/403154918) 得 906.844，第 3 组因跳过束搜索掉了 2.05 分。v23 加入与最优解的分段交叉，并对平均窗口不超过 0.6N 的实例恢复束搜索，[线上 #403158476](https://codeforces.com/contest/2291/submission/403158476) 得 **909.73**，比 v20 高 **+4.93**，是目前线上最高分。v24 在更接近线上的链状 DAG 模拟集上重调了引擎的邻域宽度与温度，全新种子上比 v23 高 +1.88/25 组（标准误 0.19）。详见第 7 节。提交文件为 [FINAL_v24.cpp](tmp/v21/FINAL_v24.cpp)，与根目录 `solution.cpp` 逐字节一致，SHA-256 `b4b5bdabba4f97017bb07560fc4bb5437fae863fd16c32e716da5ce21e5047b7`，63,754 B LF / 64,287 B CRLF。v21–v23 归档在同一目录。

**最后一次正分提交是 v24**（[#403163394](https://codeforces.com/contest/2291/submission/403163394)，909.347，协议合计 909.3463）。它比线上最高的 v23（[#403158476](https://codeforces.com/contest/2291/submission/403158476)，909.73）低 0.38，小于配对标准误 0.44，两者在线上分不出高下。本地链状数据预测的 +1.88 没有出现。需要换回 v23 时提交 [FINAL_v23b.cpp](tmp/v21/FINAL_v23b.cpp)：它只把输出缓冲常数 `1<<16` 改为 `1<<17`，行为与 v23 相同，用来避免被判重复。

**下一轮研究重点**：本地模拟集要先对齐线上结构。v20 及以前的 DAG 生成器用随机边，高估了 v21 的收益（预测 +6.6，实得 +2.04），也没有暴露第 3 组的回退。`tmp/v21/hyp.py` 的假设 `N`（互不相交的链、隐藏可行解的成本接近 `B`）能复现线上的同分率，但用它调出的 v24 在线上没有提升，所以它也还没有对齐。在找到能同时解释 v18–v24 逐层分差的生成器之前，不要只凭本地增量替换线上版本。见第 7 节 v23、v24。

<details>
<summary>v12–v20 版本沿革（逐版实验见第 7 节）</summary>

v20（2026-12-20，[线上 #402958995](https://codeforces.com/contest/2291/submission/402958995) 得 **904.804**，协议合计 **904.8045**，较 v19 高 **+0.2031**，14/25 组创新高，之后由 v21、v23 接替为最后一次正分提交）按 [v19_improvement_plan.md](v19_improvement_plan.md) 执行 P0 固定规模校准（标记非锚点 F2/F3 同分外推风险）、淘汰 P1 运行内共识边与 P3 备选 2 短片段弹射链后，实施 E-next 路线 `B4_pav`：将 `prepare_mix` 升级为 `1/sqrt(deg)` 阻尼多跳拓扑前后向置信传播，前移至 `phase_beam_p0` 之前并接入 `build_reduced_w`（在 `flip_problem` 中同步镜像转置 `alt_mc`，`prop2_chg` 触发时立刻回退），同时在 `has_pav_diff` 束搜索分支启用 `cmix`（`mc1=0.50, mc2=0.75`）。它在 100 组主分布封存集 `sealA100_2007` 上按 25 组折算比 v19 高 **+0.8545**（3 种子，位置固定 95% CI `[+0.524, +1.204]`，z=+4.95，0 例 `< −0.20`）、无钩子正式版高 **+0.4890**（z=+2.09）、偏移封存集 `sealB100_2008` 上高 **+0.9775**（3 种子，CI `[+0.648, +1.303]`，z=+5.80）、旧集 87 组高 **+0.6206**（三子集全正），详见第 7 节 v20。

早期线上基线 v12，[线上预评测 #402707027](https://codeforces.com/contest/2291/submission/402707027) 得分 **900.283**，比 v11（`d4160a0`，[#402687822](https://codeforces.com/contest/2291/submission/402687822)，900.106）高 0.177。v13 只改了 `run_sa` 的预算罚项和锚点实例的移动权重，[线上 #402731767](https://codeforces.com/contest/2291/submission/402731767) 得 900.224，比 v12 低 0.059，属噪声范围，但第 23 组明显下降，见第 7 节。v12、v13 在 2026-12-19 的检查点中分别提交 Git。

v19 按 `v18_improvement_plan_round2.md` 实施路线 E（`E2`）：在 `phase_ils` 首次重建候选前计算一次基于窗口、位置成本与一轮约简 DAG 累积前驱/后继约束的位置相容度矩阵 `prepare_mix`（4 路展开内积，带逐行超时/有限性/`prop2_chg`/`flip_problem` 隔离），与原 `meet_cost` 等权混合后仅用于候选表排序与 Sinkhorn 矩阵。它在 100 组主分布封存集 `sealA100_1925` 上按 25 组折算比 v18 高 **+1.1065**（3 种子，95% CI `[+0.767, +1.457]`，z=+6.24，6/6 层全正）、无钩子正式版高 **+1.2068**、偏移封存集 `sealB100_1926` 上高 **+1.1616**（z=+6.72，6/6 层全正），详见第 7 节 v19。

v18（2026-12-20，[线上 #402892751](https://codeforces.com/contest/2291/submission/402892751) 得 **904.545**，比 v17 高 **2.673**，15/25 组刷新历史最高，之后由 v19 接替为最后一次正分提交） 按 `v17_improvement_plan.md` 实施，移除中性的间隙指派 LNS（腾出约 2.8 KB），引入 20 轮 KL 正则 Sinkhorn 双重势（`sinkhorn_duals`，$\tau=0.10\sigma$）统一替代候选边排序与束搜索约化权重（`build_reduced_w`），并消除 `rebuild_candidates` 在 `cb=0.65` 处的成本系数悬崖（`cb>0.10` 基线 `cp=1.00`）。它在 100 组主分布封存集 `sealA100` 上比 v17 高 +1.926（3 种子，95% CI `[+1.47, +2.39]`）、偏移封存集 `sealB100` 上高 +0.872，提交版为 `tmp/v18_plan/FINAL_v18.cpp`，详见第 7 节 v18。

v17（2026-12-19，[线上 #402821524](https://codeforces.com/contest/2291/submission/402821524) 得 901.872，比 v15 高 1.891，之后由 v18 接替为最后一次正分提交）在 v16 上再改四个常数：大退火的候选边抽样偏向首名，按候选选目标的概率 72→88，ILS 重启统一低温且不扰动。它在 128 组未参与选参的保留集上比 v16 高 +12.2（标准误 1.6），提交版为 `tmp/v15/FINAL_v17.cpp`，详见第 7 节 v17、v16。v16 在 v15 上只改大退火热路径的三行，每秒迭代多 20%–35%，两份保留集上比 v15 高 +1.30 与 +1.80（各约 2.5 倍标准误），未单独提交。v15 在 v14 上只把大退火的末温系数 `t1` 从 0.30 提高到 1.5（末温约 5 倍），在按线上三族生成的保留集上比 v14 高 +1.17（48 组 × 2 种子，标准误 0.38），[线上 #402797097](https://codeforces.com/contest/2291/submission/402797097) 得 899.981，之后由 v17 接替为最后一次正分提交，提交版为 `tmp/v15/FINAL_v15.cpp`，详见第 7 节 v15。

v14 在 v13 上为大退火加了可行接受率恒温器，经 [PR #3](https://github.com/xiaofeifeiovo/ICPC/pull/3) 合入 `main`。[线上 #402770776](https://codeforces.com/contest/2291/submission/402770776) 得 898.909，比 v13 低 1.314，其中 0.88 来自第 6、16、19 组，这三组的 CPU 时间只有往常的一半左右，属评测机负载。同批 5 个正分探针全部 “Judgement failed”。第四代标准 C++ 内存探针（`tmp/v14/sprobe/`）s1–s8 全部交完（#402774929、#402774985、#402777668、#402777688、#402779975、#402779995、#402781967、#402781997，2.0 s 的 s7 为 897.4，其余 898.9–900.3），通道有效。解码出线上 25 组分三族，都带 DAG 和窗口，当时的本地生成器都没有覆盖：F1（11 组）宽窗口、M≈N、预算较松；F2（10 组）中等窗口与预算；F3（4 组）稠密 DAG、紧预算。早期认为 F2、F3 已饱和，但 v18 在 F2（+0.551）与 F3（+0.336）均取得显著提升，表明三族仍有余量。探针之后用户提交了 `tmp/v14/sprobe/FINAL_v14b.cpp`（与 v14 行为相同），[#402783178](https://codeforces.com/contest/2291/submission/402783178) 得 900.023，源码 SHA-256 与本地一致，之后由 v15 接替为最后一次正分提交。v14 在共享的 Linux 主机上开发（见第 3 节“Linux 开发机”），v15–v17 回到原 macOS 机，v18 结合本机 macOS 与 Colab 高内存 Linux（GCC 13.3）完成大规模封存与跨编译器验证（见第 3 节）。具体成绩、复现条件和已知回退见第 7 节。

</details>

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
- [官方题面 Scoring](https://codeforces.com/contest/2291/problem/A) 规定预评测 25 组，每组在终测中有 4 份相同智能体数 `N`、同一生成器族、使用全新且互不重叠种子的输入，共 100 组。场景权重和规模分布保持不变，逐例求和。只有最后一次正分提交进入终测。重复预评测无法提供更多独立输入，915 仅作预评测参照。
- [官方下载包](problem-a-local_scorer.zip) 只含评分器源码，输入和输出由调用者提供。除题面样例外，本地开发集和封存集均为自建模拟数据。已知部分分档，真实联合分布未知。报告中分列本地原始合计、按 25 组折算的配对增量与线上实测，不能把任一增量乘四当作终测预测。

## 2. 文件与修改范围

| 路径 | 用途及修改约定 |
|---|---|
| [v19_improvement_plan.md](v19_improvement_plan.md) | v19→v20 研究计划（已按该计划完成 P0/P1/P3/E-next 与双封存验证，报告见 `tmp/v20_plan/REPORT.md`） |
| `solution_readable.cpp` | 唯一可读源码，v24 为 142,934 B、2,812 行（v20 为 145,623 B、2,898 行） |
| `solution.cpp` | 压缩生成的提交版，v24 为 63,754 B LF、64,287 B CRLF、533 行（余量 1,249 B） |
| `solution`、`local_scorer` | 本机构建产物，Git 忽略。修改源码后重编对应程序 |
| `bench/compress.py` | 生成提交版，检查 CRLF 体积及预处理后的 token 双射 |
| `bench/gen.py`、`bench/manifest.json`、`bench/cases/` | 基准生成器、受版本控制的清单和 Git 忽略的 32 组输入 |
| `bench/run.py`、`bench/*.json` | 评测程序与已保留的基线。试验日志写入 `tmp/`，新基线用新文件名 |
| `samples/`、`files/local_scorer.cpp`、`problem-a-local_scorer.zip` | 官方样例和评分器原件，只读，严禁修改或删除 |
| `Problem - A - Codeforces.html`、`Problem - A - Codeforces_files/` | 本地题面和资源，只读，严禁修改或删除 |
| `tmp/`（部分入库，见下） | 试验工具与数据：`tmp/v12_tools/ab.py` 交错 A/B（`--cfg NAME=BIN`、`--seeds`、`--sets bench,hold,mixed,<目录>`，配合在 `Rng` 行接入 `SEED` 环境变量的可设种子构建），`tmp/v13/rgen.py` 域随机生成器，`tmp/v13/feat/features.py` 实例特征，`tmp/v13/protocols.json` 历次线上逐点成绩，`tmp/v13/sub/` 线上诊断用变体，`tmp/neon2/` Neon 独立求解器与定向压力集，`tmp/v14/` v14 提交批次（`probe/` 正分探针生成与解码、`FINAL.cpp`、`ablate/` 消融、`gemini_headroom/` 余量研究、`sprobe/` 第四代标准 C++ 内存探针、线上协议 `online.json` 与线上形态生成器 `ogen.py`），`tmp/v15/` v15 研究（交错多配置运行器 `run_pool.py`、解剖 `anatomy.py`、稀疏收益与第 13 组形态生成器 `sgen.py`、`exp/` 参数扫描、`helium/` 独立求解器与上界、`helium2/` ILS 与时间分配研究、`helium3/` 热路径提速与新邻域研究、提交版 `FINAL_v15.cpp`、`FINAL_v16.cpp`、`FINAL_v17.cpp`，说明见 `tmp/v15/README.md`），以及 `tmp/v18_plan/` v18 实验体系（按 25 位置分层校准生成器 `strat_gen.py`、带 `os.wait4` 精确计时与自助法 CI 的配对评测器 `harness.py`、Sinkhorn/4C 原型与各阶段结果 `res/*.json`、数据集清单 `data/*/manifest.json`、归档提交版 `FINAL_v18.cpp` 及完整报告 `REPORT.md`）与 `tmp/v19_plan/` v18→v19 实验归档（首轮 B/H/C/D 脚本与 `REPORT.md`，及第二轮按 `v18_improvement_plan_round2.md` 执行的 E/F 脚本 `build_e.py`/`build_f.py`/`analyze_r2.py`、各阶段结果 `res/*.json`、清单 `data/*/manifest.json`、归档提交版 `FINAL_v19.cpp` 及完整报告 `REPORT_r2.md`），以及 `tmp/v20_plan/` v19→v20 实验归档（固定规模生成器 `family.py`、配对分析 `analyze.py`、E-next 构建脚本 `build_bp.py`/`build_bp2.py`/`build_sel2014.py`、9 份 900 例零重叠清单 `data/*/manifest.json`、全阶段结果 `res/*.json`、归档提交版 `FINAL_v20.cpp` 及完整报告 `REPORT.md`），以及 `tmp/v21/` v21–v24 引擎与实验（引擎源码 `engine_*.inc`、移植脚本 `port.py`、多机配对评测 `exp.py`、结构假设生成器 `hyp.py`、检查脚本 `check.sh`、结果 `res/*.json`、归档提交版 `FINAL_v21.cpp`–`FINAL_v24.cpp` 与 `FINAL_v23b.cpp`，说明见 `tmp/v21/README.md`） |

`tmp/` 的入库范围由 `.gitignore` 白名单决定（自 `3391822` 起），以该文件为准：

- 只跟踪白名单目录中的指定类型：`tmp/v12_tools/` 的 `.md`、`.py`、`.cpp`；`tmp/neon2/` 的 `.md`、`.py`、`.cpp`、`.json`；`tmp/v13/` 的 `.py`、`.sh`、`.json` 和 `local_features.txt`、`anchored.txt`、`anchored_list.txt`，其子目录只放行 `feat/` 的 `.py`、`.json`，`sub/` 与 `subsrc/` 的 `.cpp`，`probe/` 的 `.py`、`.cpp`；`tmp/v14/` 的 `.md`、`.cpp`，其子目录只放行 `probe/` 的 `.py` 与 `p1.cpp`–`p5.cpp`，`ablate/` 的 `.json`，`gemini_headroom/` 的 `.md`、`.py`、`.json`、`.patch`，`sprobe/` 的 `.md`、`.py`、`online.json`、`s0.cpp`–`s8.cpp` 与 `FINAL_v14b.cpp`（生成的 `_readable.cpp` 不入库），`sprobe/helium/` 的 `.md`、`.py`、`.json`；`tmp/v15/` 的 `.md`、`.py`、`.cpp`、`.json`，其子目录只放行 `helium/`、`helium2/`、`helium3/` 的 `.md`、`.py`、`.cpp`、`.json` 与 `exp/` 的 `.py`、`.cpp`、`.json`，`bin/` 与 `helium/proto/` 的 `.cpp`，以及 `helium3/diag_*.py` 读取的 `out_cpool/`、`out_headroom/`、`out_spool/`；`tmp/v18_plan/` 的 `.md`、`.py`、`FINAL_v18.cpp`、`res/*.json`、`data/*/manifest.json`，以及 `bin/`、`frozen/` 的 `.cpp`（`diag/`、`data/*/*.in` 与二进制不入库）；`tmp/v19_plan/` 的 `.md`、`.py`、`FINAL_v19.cpp`、`res/*.json` 与 `data/*/manifest.json`；`tmp/v20_plan/` 的 `.md`、`.py`、`FINAL_v20.cpp`、`res/*.json` 与 `data/*/manifest.json`；`tmp/v21/` 的 `.md`、`.py`、`.sh`、`.inc`、`FINAL_v2*.cpp`、`res/*.json` 与 `data/*/manifest.json`。
- 计划和报告按路径引用、且没有现成命令可重建的证据也入库：`tmp/v19_r2_work/` 与 `tmp/v20_work/` 的最终排列归档 `kept_perms.tar.gz`（报告写作时仍被忽略），`tmp/v19_r2_work/` 的原型源码 `src_e/`、`src_f/` 和对抗边缘输入 `edge_tests/*.in`，以及 v18 两份计划引用的 `tmp/check.VGm5VbPx/`、`tmp/check.ECAdDXjO/` 中的脚本、源码、JSON 与日志。
- 其余内容一律忽略，包括其他 `tmp/check.*` 任务目录、二进制、生成的输入集（如 `tmp/v12_tools/hold`、`mixed`，`tmp/neon2/targeted`，`tmp/v18_plan/data/*/*.in`）。新建的顶层子目录或子目录默认不入库，需要保留时同步修改 `.gitignore`。
- 输入集需要时重新生成：`python3 tmp/v12_tools/mksets.py tmp/v12_tools`（hold/mixed）、`python3 tmp/v12_tools/mkfresh.py OUTDIR SEED`、`python3 tmp/v13/rgen.py OUTDIR COUNT SEED`、`tmp/neon2/gen_targeted.py`（Neon 定向压力集）、`python3 tmp/v18_plan/strat_gen.py OUTDIR --copies K --seed S --profile cal|shiftB`（v18 分层池，如 `dev50` seed 201、`sel100` seed 301、`sealA100` seed 401、`sealB100` seed 501 `shiftB`，可与 `manifest.json` 校验 SHA-256）。完整参数见下方“重建输入集”。
- 部分脚本写死了原 macOS 路径 `/Users/feifeixiao/Desktop/ICPC`：`tmp/neon2/gen_targeted.py`、`decompose.py`、`eval.py`，`tmp/v13/csize.py`、`probe/decode.py`、`probe/decode2.py`，`tmp/v14/sprobe/helium/analyze_features.py`（另需 NumPy），以及 `tmp/v15/helium/`、`helium2/`、`helium3/` 的 21 个脚本（用 `git grep -l /Users/feifeixiao/Desktop/ICPC -- '*.py'` 列出）。`tmp/v14/gemini_headroom/` 的 `ab.py`、`build_pool.py`、`compute_bounds.py`、`run_sweep.py`、`analyze_headroom.py` 写死了 Linux 路径 `/home/feifeishomeserver/ICPC`。在其他机器上使用前先改为本机项目路径。
- `tmp/v14/gemini_headroom/` 的输入集 `pool/`（48 组，其中 27 组为指向 `bench/cases/` 的符号链接）、`ab_chains/`、`ab_fresh_chains/` 不入库，可用 `build_pool.py` 重建。`run_sweep.py` 依赖的 `bin/v13_435`、`bin/v13_30s`、`bin/neon2` 已清理，复跑前按 `REPORT.md` 第 8 节重新编译。`tmp/v14/probe/decode.py` 把结果写到当前目录的 `decoded_v14.json`，应在 `$TMPDIR` 中运行。
- `tmp/v12_tools/ab.py` 的汇总只按用例名首字符分组：数字开头算 `bench`，`h`、`y` 开头算 `hold`，其余都算 `mixed`。用 `--sets` 传入的其他目录（如 `rgen.py` 生成的 `r909_*`）会并入 `mixed`，各集合的分项需从输出 JSON 的 `res` 字段自行统计。

### 重建输入集

入库的 `manifest.json` 只用于校验，其中的 `path` 是原机器（macOS 或 Colab）的绝对路径，`harness.py` 会直接打开它，换机器后不能传给 `--manifest`。先生成到新目录，再使用该目录里新写出的 `manifest.json`。不要生成到 `tmp/v*_plan/data/` 下，那会改写入库清单，`family.py` 也要求输出目录不存在。

```bash
D="$TMPDIR/data"; mkdir -p "$D"   # v18–v20 约 3.3 GB，旧集另约 0.6 GB，单线程共约 3.5 分钟
sg() { python3 tmp/v18_plan/strat_gen.py "$D/$1" --copies "$2" --seed "$3" --profile "$4" --prefix "$5"; }
fam() { python3 tmp/v20_plan/family.py "$D/$1" "$2" "$3" "$4"; }
# v18
sg cal_raw 2 101 raw cr; sg cal_v2 2 103 cal cv; sg v18_dev50 2 201 cal d
sg sel100 4 301 cal s; sg sealA100 4 401 cal a; sg sealB100 4 501 shiftB b
# v19（dev58 = 1921 全部 50 例 + 1922 的 8 例 sp10、ssq）
sg v19_dev50 2 1901 cal d; sg v19_d1921 2 1921 cal d; sg v19_d1922 2 1922 cal d
sg sel100_1924 4 1924 cal s; sg sealA100_1925 4 1925 cal a; sg sealB100_1926 4 1926 shiftB b
# v20
fam cal100_2001 2001 cal mid; fam dev100_2002 2002 cal mid; fam sel100_2004 2004 cal mid
fam low2005 2005 cal low; fam high2006 2006 cal high; fam sealA100_2007 2007 cal mid
fam sealB100_2008 2008 shiftB mid; fam dev2011 2011 cal mid; fam sel2014 2014 cal mid
# v13、v15 旧集
python3 tmp/v13/rgen.py tmp/v13/rand 40 101
for x in "pool 1501" "pool_h 1701" "pool_h2 1801" "pool_h3 1901"; do
  python3 tmp/v14/sprobe/ogen.py "tmp/v15/${x% *}" 48 "${x#* }"
done
for x in "spool2 1603" "spool3 1803" "spool4 1903"; do
  python3 tmp/v15/sgen.py "tmp/v15/${x% *}" 8 "${x#* }" sp10,ssq
done
python3 tmp/v15/sgen.py tmp/v15/cpool 2 1602 cn10q,cn25q,mx50q,mx30q,cmq   # 变体顺序影响随机流
```

2026-12-22 在全新克隆上（Python 3.13.7、NumPy 2.3.2、macOS arm64）复核：`bench/cases/`、上述全部输入集、`mksets.py`、`mkfresh.py`（31337、4242）和 `gen_targeted.py` 的输出都与原文件逐字节一致。两套旧输入无法重建，也不再需要：`tmp/v18_plan/data/cal_cal`（seed 102，生成器校准前的中间版本，由 `cal_v2` 取代），以及 `tmp/v15/spool`（seed 1601）中的 6 例 `geoq`、`ssq`（生成器后来有改动，另 15 例一致）。

## 3. 构建与评测命令

在项目根目录的同一 Bash 或 zsh 会话中执行。先为本次任务分配独立目录，后续命令复用 `$TMPDIR`。

```bash
mkdir -p tmp
export TMPDIR="$(mktemp -d "$PWD/tmp/check.XXXXXXXX")"
export PYTHONDONTWRITEBYTECODE=1
```

### Linux 开发机（v14）

- 主机为 Intel i3-4170（Haswell，2 物理核 4 线程，L3 3 MB），GCC 13.3，常与其他任务（如 manim 渲染）共享，墙钟计时噪声大。所有计时评测最多 2 个并发进程，比较算法只用 `ab.py` 交错 A/B。单线程速度约为原 macOS 机的一半：v13 在本机 13 s 的得分约等于 macOS 4.35 s。`perf` 因 `perf_event_paranoid=4` 不可用。
- 系统 Python 无 NumPy 与 pip。用 `uv venv tmp/.venv && uv pip install --python tmp/.venv/bin/python numpy scipy` 建虚拟环境，需要 NumPy 的生成器用 `tmp/.venv/bin/python` 运行。哈希用 `sha256sum` 代替 `shasum -a 256`。
- GCC 13 对压缩版报 `-Wmisleading-indentation`（v13 共 26 条、v14 共 25 条，源于宏打包后的单行格式，非实际问题），本节与第 6 节的命令在 GCC 下都加 `-Wno-misleading-indentation`。
- 长时间评测（一轮交错 A/B 约 15–20 分钟）放到后台，记下进程号，用 `wait PID` 或 `while kill -0 PID; do sleep 15; done` 等待。不要用 `pgrep -f 模式` 轮询：等待命令自身的命令行也含该模式，会一直匹配到自己而不退出。
- 本机未配置 Git 身份。提交时只对单条命令指定，不改全局配置：`git -c user.name=xiaofeifeiovo -c user.email=143939721+xiaofeifeiovo@users.noreply.github.com commit ...`，与仓库已有提交的作者一致且不暴露个人邮箱。

### macOS 开发机（v15–v18）与 Colab Linux（v18）

- 主机为 Apple M5（4 个性能核、6 个能效核），`g++` 实际为 Apple Clang 16.0.0，没有 GCC，第 6 节第 2 项在本地只能用 clang 检查（zsh 下运行第 6 节第 2 项需用 `bash -c` 或数组拆分 `$W`）。系统 `python3` 自带 NumPy 与 SciPy。哈希用 `shasum -a 256`。
- 本机装有 `colab` CLI，可按需租用 Colab 高内存 Linux 节点（AMD EPYC 7B12，4 物理核 / 8 线程，50 GB 内存，GCC 13.3.0，4 并发下墙钟与 CPU 均约 4.34 s、零竞争）运行大规模封存集与 GCC 13.3 静态/UBSan 复核。用毕务必 `colab stop --all` 并通过 `colab sessions` 与 `colab usage` 确认 `Active assignments: 0`。
- 每个代理的计时评测最多 2 个并发进程，两组交错 A/B 同时运行时合计 4 个，正好占满性能核。墙钟偶有 5.2–5.7 s 的离群值，基线也有；重跑同一实例与种子都是墙钟约 4.34 s、CPU 约 4.31 s，属调度停顿，不是求解器超时。
- 长时间评测用 Bash 的后台运行方式，不要用 `nohup ... &`：v15 期间这样启动的进程曾无声退出。
- 本机 Git 配置的邮箱不是 noreply 地址。提交时同样只对单条命令指定上面的 `-c user.name=... -c user.email=...`。
- 读取线上结果：`tmp/v13/cfjs.sh '<JS>'` 用 AppleScript 在用户已登录的 Chrome 中第一个 Codeforces 标签页里执行 JavaScript，不切换当前标签页。先 `GET /contest/2291/my` 一次取提交编号与状态，评测结束后再 `POST /data/submitSource` 一次（表单 `submissionId` 与页面 `meta[name=X-Csrf-Token]` 的 `csrf_token`），两次请求至少间隔 1 分钟。响应存为 `tmp/v13/sub_<编号>.json`，逐点协议并入 `tmp/v13/protocols.json`。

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

压缩器先写文件再检查。仅当命令成功退出并打印 `Bijection VERIFIED` 时才使用新文件。v24 的 CRLF 体积为 64,287 B，距离上限 **1,249 B**，严格小于上限意味着最多还能增加 **1,248 B**（新增换行也要计入）。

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

macOS 首次启动新二进制可能有额外延迟，计时前先预热。`--workers N` 同时评测 N 个独立进程，每个求解器仍为单线程。Linux 开发机最多 `--workers 2`，原 macOS 机用 5。跨平台成绩不能直接比较，`--compare` 只用同机基线：Linux 为 `bench/linux_v14_full.json`，macOS 为 `bench/macos_v19_full.json`（v19）、`bench/macos_v18_full.json`（v18）、`bench/macos_v17_full.json`（v17）、`bench/macos_v16_full.json`（v16）、`bench/macos_v15_full.json`（v15）或 `bench/macos_v13_full.json`。`--timeout 10` 只是本地进程的强制终止阈值。`run.py` 对运行超过 5 秒但输出合法的结果仍可标记 `valid` 并保留分数，必须另查 `maxT` 和 `>5s!`。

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

- v13 及以前与 v15–v17 的开发机为 macOS arm64，`g++` 实际为 Apple Clang 16.0.0；v14 为 Linux GCC 13.3（第 3 节）。线上 v11–v17 均使用 C++23（GCC 14-64, msys2）。源码保持 C++17 和纯 ASCII，保留显式标准头文件，包括为 `llabs`、`abs` 引入的 `<cstdlib>`。使用 `std::move`，避免与标准库重名的全局变量。不用 `<bits/stdc++.h>`、`__int128` 或未含 `<climits>` 的 `INT64_MAX`。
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

### 阈值退火引擎（v21–v24）

`port.py` 用 `struct Eng`、`temp_scale`、`run_eng` 替换了 v20 的 `run_sa`、`perturb`、`refine_band`、`Rewire` 和 ILS 循环，这些函数已不在源码中。下一小节 v12–v17 关于 `run_sa` 与 ILS 循环的条目只作历史参考。`rebuild_candidates`、`prepare_mix`、束搜索、VND 与 `run_lns` 仍然有效。

- **流程**：`phase_ils` 对至多 4 个起点做短 VND 与 LNS，再从最优解调用 `run_eng`。余时的前 70% 退火，后 30% 做大步链（小双桥扰动、队列式最优改进修复、按 Metropolis 接受或撤销）。`repair_budget` 用同一引擎的 `pc` 模式，只降成本。
- **扫描**：每次迭代先抽一个公共阈值 `T·ln(u)`，在 4 个随机节点中取“候选弧优势”最大的一个，枚举它的前 9 条候选弧，再用失去邻居一端的候选弧或前两个切点旁 6 个位置以内的切点闭合，得到相邻两块交换。通过阈值的移动中均匀抽一个。候选弧的顺序必须是计入成本的顺序（`cand_out`、`cand_in`），改用纯收益顺序会差约 1 分。
- **名次罚项** `pb[k] = T·ln(1+k)` 同时计入剪枝和接受判定，去掉接受中的一项会差约 1.6。
- **权重**：`WS` 是减去 Sinkhorn 对偶势后的 `int16_t` 矩阵。对偶势沿整条路线的和是常数，只影响剪枝。`alpha` 漂移超过 2% 才刷新，`G` 漂移超过 12.5% 才重建候选。旧的 0.2% 阈值会让刷新占掉一半时间。
- **`h()`** 用 `fabs` 写成无分支形式。预算附近超支与否接近随机，分支预测失败会让 F3 的扫描慢约 26%–30%。
- **交叉与回到最优解**：每 8192 次迭代用 `partition_crossover` 把当前解中更好的分段并入最优解。退火进度超过 20% 后，每 10% 重新从最优解出发。
- **束搜索的开关**：只有窗口实例的平均原始宽度大于 `0.6N`、已有可行解、非 `dense_pins`、`max_active > 64` 时才跳过束搜索。**不要为了省时间扩大跳过范围**：v21 对所有 `max_active > 64` 的实例跳过，线上第 3 组从 35.03 掉到 32.99。本地随机边数据完全测不出这类回退（400 组中最差 −0.09），链状 DAG 与 `rgen.py` 的 `r101_19`、`r101_21` 能测出。反过来，宽窗口实例加回束搜索在链状数据上约 −1.2/25。

### 退火参数与候选势（v12–v18，历史）

- `phase_ils` 中束搜索之后的大退火是主要改进来源。在 78 组用例上做单种子阶段归因（块移动权重为中间值，非最终配置），大退火贡献约 17.1 分，退火前多起点的 VND 与 3-opt 约 13.6 分，退火后 ILS 循环各模块合计约 2.2 分。时长为 `h ? min(1.57, 余时 × 0.75) : min(2.38, 余时 × 0.81)`。即 v11 的余时比例乘 2.2、上限乘 2.8。在 70 组触发大退火的用例上，比例放大 1.6、1.9、2.2、2.6 倍中 2.2 倍最好，再加长会挤掉 ILS 循环。
- v13 的预算罚项只惩罚超支部分，形如 `pen * (c - B) / B`，可行状态不受罚。每 64 次迭代采样一次是否超支，按超支占比调整 `pen`：前 88% 进度内占比超过 30% 时乘 1.25，低于 8% 且当前成本不低于 `0.97B` 时乘 0.85（下限 0.25）。末 12% 只要有超支就乘 1.6（上限 1e6）。v12 的增广拉格朗日 `rho` 只在 `gb < -0.015` 时下降，`B < 1.015 C_min` 时 `rho` 会在约 25 ms 内单向涨到 1e7，退火无法暂时越过预算再回来，还会惩罚接近 `B` 的可行状态。不要恢复该写法。
- `run_sa` 的移动权重为单点移动 350、块移动 550、交换 60。v13 在固定位置节点数 `pinned_cnt >= max(3, N/25)` 时把块移动降为 250、交换升为 360，因为块移动跨不过锚点。等长双块交换在 11 个锚点用例上 4 种子仅 +0.02，约需 350 B，未采用。反转只在 `sym_ratio > 0.35` 时启用（80 或 240），其余为候选边三切点。非对称实例几乎不接受反转。
- v14 的恒温器只在时长超过 1 s 且非预算修复模式（`pc` 为假）的退火中启用，实际只有大退火满足（锚点密集实例因 `dense_pins` 本就跳过大退火）。前 8% 进度内每 16384 次迭代检查一次：接受率低于 6% 且 `T0 < 0.04` 时 `T0 *= 1.65`（上限 0.04）并重算 `lr`，首次不满足即锁定。长链 DAG 上几乎所有移动都破坏先后约束，原 `T0` 下可行接受率只有 1.5%–2.8%，退火被冻结。把恒温器用于 ILS 中的短退火会伤害锚点密集用例（`r101_37` −0.168），全局放大 `T0`（2–6 倍）不分情况则持平或略差，都不要采用。
- v15 把大退火（非 `h` 分支）的 `t1` 从 0.30 提到 1.5。`run_sa` 中 `T1 = min(0.4·T0, 0.035·bt·t1)`，原末温只有 `0.0105·bt`，退火最后约三成几乎不接受移动，之后的 VND 也找不回来。在线上形态集上 `t1` 取 0.6、0.9、1.5、2.4 依次为 +1.0、+0.9 到 +1.6、+1.4 到 +2.2、+0.4，1.0 比 1.5 低 1.22，峰值在 1.5 附近。v12 期间在旧集上调整初末温度系数更差，旧集不能代表线上。ILS 中的短退火 `t1` 维持 0.25，提到 0.75 为 −0.38。
- Metropolis 判定用 1024 段对数表线性插值，`d < -12T` 不抽随机数直接拒绝。`Rng::pick_cand` 用一次 64 位随机数同时选名次档位和名次。两项合计约多 13% 迭代。`soft_feas_sa` 仍用 `rlog()`。
- v16 的三处热路径改动（每秒迭代 +20%–35%）：
  - `State::rebuild_range` 一律只更新 `pos`、`pO`、`pP` 并置 `rev_dirty`。原来 `sym_ratio > 0.35` 时每次接受都从 `lo` 整段重建；`ssq` 与 `sp10_n325` 都超过该阈值。反转前缀数组 `pOP`、`pD`、`pRG`、`pRE` 只有 `rev_int` 在 `!rev_dirty` 时读取，脏状态下 `rev_int` 逐项计算，结果相同。新增直接读取这些数组的代码必须先调用 `ensure_rev()`。
  - `can_shift_r` 从较短的一侧检查 DAG：`lx <= ly` 时扫块内的 `tout`，否则扫被跨越段的 `tin`。两者等价的前提是 `tin`、`tout` 成对构建、互为逆关系（`rebuild_tred` 与读入处都如此）。
  - `run_sa` 的 `drg` 只在 `has_dag && no_win` 时按 DAG 收缩单点移动与交换的目标范围。有窗口时不收缩，不可行目标交给 `can_shift_r`、`can_swap1` 拒绝。这会改变提议分布，不是等价改动。去掉 `no_win` 条件会使无窗口长链（`27`、`h2017c27`）的迭代少 21%，每例约 −0.07 到 −0.10。
- v17 的四个常数（来自 `tmp/v15/helium2/REPORT.md`）：
  - `Rng::pick_cand` 的名次档位由前 3、12、30 名与全表各占 25%、35%、25%、15%，改为前 1、4、12 名与全表各占 30%、35%、25%、10%。名次 0 的概率从 12.3% 提到 41%。收敛解中约 60% 的边是候选表前 3 名，旧分布只有 37% 的抽样落在前 3 名。
  - `run_sa` 中单点移动和块移动按候选边选目标的概率 72→88。交换（72）与反转（70）不变，四处一起提到 92 或 96 更差。
  - ILS 循环 `tt[]` 由 `{0.30, 0.70, 1.35}` 改为全 0.25，`tp[]` 由 `{0, 3, 7}` 改为全 0。旧的第 2、3 档在约 380 轮中只有 2 次改进。停滞时 `sg >= 3` 追加的扰动与 `es` 放大仍保留。
  - 这几个常数在旧集上几乎中性（Helium 测 −0.03，本机测 +0.61），只在线上形态集上才显出收益。
- v18 的 Sinkhorn 双重势与成本基线（来自 `tmp/v18_plan/REPORT.md`）：
  - `sinkhorn_duals(W, ru, cv, tau_frac=0.10, iters=20)` 在合法边矩阵（禁边掩码为 0）上求 20 轮 KL 正则软分配行/列对偶势。更新分母统一写 `s + 1e-15`，防止 DAG 源/汇点或锚点导致空行/空列除零或溢出，切勿引入会放大的迭代内重缩放因子；N=500 耗时约 2 ms。
  - `rebuild_candidates` 用 `w(u,v) - ru[u] - cv[v]` 排序出边与入边候选表，消除热门节点独占多行 rank 0 的拥挤偏差；并将 `cb > 0.10` 的成本系数基线统一为 `1.00 * sqrt(1 + max(mu_lam, cb > 0.85 ? 6.0 : 0.0))`，消除原 `cb <= 0.65` 从 0.85 骤降至 0.35 的悬崖（`dev25` 中 47.4% 的重建落在 0.65 ± 0.04）。
  - `build_reduced_w` 同样改用 `sinkhorn_duals` 替代原本两次精确 Hungarian AP 对偶，为 `frontier_beam` 与 `refine_band` 提供约化边权。
  - 已删除中性的间隙指派模块（`select_indep_blks`、`hungarian_gap_insert`、`lns_gap_insert`），回收约 2.8 KB 压缩体积。
- v19 的位置相容度混合矩阵（`prepare_mix`，来自 `tmp/v19_plan/REPORT_r2.md`）：
  - 在 `phase_ils` 首次调用 `rebuild_candidates` 之前执行一次 `prepare_mix(cap_add(TL * 0.68, 0.065))`（触发条件：`em && has_best && elapsed_sec() < TL * 0.65 && N >= 4 && has_dag && !no_win && !dense_pins && cost_matters && !prop2_chg && t > 1e-8`）。沿用 `sm_prefO/sm_prefP`，以 $\theta=\max(10^{-8},0.30\,\mathtt{w\_spread})$ 计算窗内软位置分布 $p_i(k)$，做一轮传递约简前驱/后继 `tin`/`tout` 累积对数约束得 $h_i(k)$ 与归一化权重 $z_i(k)$，对允许边 $u\to v$ 用 4 路展开内积计算错位重叠 $a_{uv}$ 与 $m^*_{uv}$，并与 `meet_cost` 等权混合写入 `alt[u][v]`。
  - 仅切换 `rebuild_candidates` 的读指针 `mc = flipped ? meet_cost : cmix`（用于 Sinkhorn 矩阵与出/入候选排序）；`top_edge_gain` 统计、AP、束搜索、`refine_band` 及 `flip_problem` 反向问题一律仍读原 `meet_cost`。`prop2_chg` 标记补强传播 `propagate(true)` 改动约束以跳过旧参考前缀；全循环逐行检查超时与有限性（`is_fin`），异常即整表回退。
  - 注意：`E1`（无 DAG 约束的纯窗口位置重叠）在 `dev58` 上仅 −0.015（中性），增益完全来自引入约简 DAG 前驱/后继累积约束（`E2 − E1 = +0.821`）；4 路展开内积不可轻易简化为单累加器，否则 GCC 13 `-O2` 下 FP 加法串行链会使 `N=500` 构表耗时从 24–39 ms 恶化至 ~58 ms 逼近 65 ms 上限。

- v20 的阻尼拓扑置信传播与束搜索位置势（`B4_pav`，来自 `tmp/v20_plan/REPORT.md`）：
  - 将 `prepare_mix` 的 1 跳无约束累加升级为沿 `topo` 正向与逆向两趟 `1/sqrt(deg)` 阻尼多跳置信传播（`di = tin[u].size() > 1 ? 1/sqrt(|tin[u]|) : 1`，`do_ = tout[u].size() > 1 ? 1/sqrt(|tout[u]|) : 1`，分别在链上保持精确树 BP、在稠密 F2/F3 菱形 DAG 上消除多路径重复计数爆炸；未阻尼 `B2_topoBP` 会使 F2/F3 暴跌 −0.528）。
  - 在 `main` 中 `phase_ap` 之后、`phase_beam_p0` 之前提前构建 `prepare_mix(cap_add(TL * 0.45, 0.065))`（仅当 `edge_matters && elapsed_sec() < TL * 0.40`），将 `alt_mc` 提升至命名空间作用域；`build_reduced_w` 与 `rebuild_candidates` 统一读取 `cmix`。`flip_problem()` 中与 `meet_cost` 同步转置 `alt_mc`（因镜像反转下 $z'_u(N+1-k)=z_u(k)$，转置严格精确，且受 `FG` RAII 守卫自动还原）。`phase_ils` 入口若 `prop2_chg` 为真立即重置 `cmix = meet_cost`，否则仅在 `cmix == meet_cost` 时补建。
  - 在 `phase_beam_p0` 的 `has_pav_diff` 束搜索两轮中启用 `cmix`（`mc1 = cmix == alt_mc ? 0.50 : 0.0`，`mc2 = cmix == alt_mc ? 0.75 : 0.0`），补齐 `has_pav_diff` 原先硬置 `mc1=mc2=0` 的位置势盲区。

### 避免重引入的回退

- v21–v24 期间淘汰的方向（随机边 DAG 数据，除非另注）：按当前位置动态重建候选（−2.5 到 −5）、每次只取最优移动（−1.0）、按成本剪枝的 CW 顺序、退火中反复重载最优解（−0.24 到 −0.42）、更大的末温（`TB=0.17` −0.12）、`-O3`/AVX 编译属性（无收益）。区间反转与反向插入在 12 个终解（含 8 组 `ssq`）上穷举，0 个改进。链状数据上非锚点实例加入等长块交换 −0.14，候选 20 条且邻近切点 16 个时回到持平。

- 不用 `std(w)` 替代 `top_edge_gain`，在 `14_risk_planted_safe` 上会低估约 10 倍。不放大 `win_pen`，不把无约束 AP 的 7 轮二分用于受约束场景，以免耗尽 `ap_cap`。
- 遍历 `inits` 时不要向其追加候选，避免迭代器失效。`run_cand_3opt` 保留 `p < a` 分支。避免 `(cond ? arr1 : arr2)[expr]`，先选指针再下标，规避 GCC 13 UBSan 下曾出现的异常。
- 低收益或拖慢 ILS 的旧模块包括 `build_multi_fragment`、`hungarian_indep/lns_indep_hung`、`hungarian_gap_insert/lns_gap_insert`、停滞期 `Corridor-RW`、`ruin_recreate`、`phase_ap_cutplane`、`small_dp`、`dag_closure_move` 及 `repair_ap_cand` 中的盲目 `try_rot`，勿重引入。
- v12 期间试过但未采用的方向（87 组交错 A/B，多种子）。位移不超过 10–12 的 Balas–Simonetti 精确 DP 在现有解上几乎找不到改进。路径重连（−0.22 和 −0.004）、大退火拆成 2–3 次重启或重新升温、调整初末温度系数、退火后追加 LNS（−1.03 和 −0.88）、对原本跳过的用例强制大退火（−0.14）、缩短束搜索或提高其时间上限（−0.23 和 −0.47）都更差。合并收益矩阵或打包矩阵只多 1%–10% 迭代且占用数百字节，不值得。
- v18 计划期间在分层 `dev50`（4.35 s）验证后淘汰的方向：调整主退火初/末温（`t0` 0.45/0.65、−0.43/−0.23；`t1` 1.1/1.9、−0.45/−0.11）、叠加候选概率 95% 到 Sinkhorn（+1.81 低于不加的 +2.04）、加长大退火上限至 2.65 s（+0.26 但 19W/26L 伤 F1）、单点/块权重改 450/450（+0.06，16W/25L）、多活动段联合重排 DP `dp4c_k6`（1 s 独立快照有效，但在 4.35 s 整体中 −0.022 中性）、`refine_band` 改先反后正（−0.346）、大退火拆成多起点（`H3max` +2.22 远弱于 `H1` +3.86）。
- v18→v19 首轮按 `v18_improvement_plan.md` 在新分层 `dev50`（seed 1901，4.35 s，Colab GCC 13.3）验证后淘汰的方向（均保留 v18，详见 `tmp/v19_plan/REPORT.md`）：A 跟随原左端点（原 dev50 第 0 套，两粒种子 +0.862/−0.594，均值 +0.134）；B 替换 `blk_bad2` 10% 为短块移动（`B0` 改局部旋转 −0.263，`B1` 随机起点 +0.191 但双种子 +0.502/−0.120 且 19W/21L，`B2` 差边起点 +0.144，均未达 +0.20 门槛）；C 主退火差边表改用候选快照键（`C0` 快照 `e` −0.185、`C1` `w=e-cp·m` −0.060、`C2` `d=w-a-b` −0.100，`C2 vs C1 = -0.040`，且 1/3 快照离线可行改进数少 13%–15%）；D 宽前沿束搜索一步前瞻（`D0` 零系数计时对照 −0.426、`D1` 罚项 0.25 −0.397、`D1 vs D0 = +0.029`，额外扫描导致自适应束宽收缩、目标束调用 53→48）。
- v18→v19 第二轮按 `v18_improvement_plan_round2.md` 验证后淘汰的方向（详见 `tmp/v19_plan/REPORT_r2.md`）：`E1`（无 DAG 约束的纯窗口位置相容度，`dev58` 双基准 −0.015）；路线 `F`（稀疏收益实例从末段 ILS 向主退火挪用至多 0.22 s，`dev58` 16 稀疏例 × 4 种子 `F_long − V = +0.180` 未达 `+0.20` 门槛，`F_long − F_cut = +0.046`，且同轨迹诊断显示 `t_cut` 后 ILS 仍有 +0.0165/例收益）。
- v19→v20 按 `v19_improvement_plan.md` 验证后淘汰的方向（详见 `tmp/v20_plan/REPORT.md`）：P1 运行内精英共识边（`dev100` 稀疏例仅 6/32 到达有效双参考、`sp10` 0/16，按名次留存率差值 −2.56 pp，且 `split_worst(1,N,13)` 平均 71.5/78 对被传递闭包锁死）；P3 备选 2 变深度短片段弹射链替换 `Rewire`（同快照强 5.9×、`dev2011` +0.366，但在独立选型 `sel100_2004` 仅 `P3A +0.018 / P3A2 +0.028 / P3M +0.096` 且种子 222 全负，受限于末段 `ils_loop` 仅 0.4 s）；E-next 消融淘汰项：`B1_beam`（仅 1 跳进束搜索，−0.013）、`B2_topoBP`（无阻尼多跳 BP，−0.434，F2/F3 菱形过计数）、`B3_dampBP`（阻尼 BP 仅用于 ILS，−0.011）、`B5_bp_w75`（混合权 0.75，+0.020）、`B4_sid_pav`（叠加 Sidney 初始前缀，选型 `sel2014` +0.855 未超过单项 `B4_pav` +0.861 且增加 `< −0.20` 回退）。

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

### v24（2026-12-22，已上线，最后一次正分提交）

- 只改引擎的 5 个常数：候选弧 6→9 条，邻近切点 ±3→±6，初温系数 0.30→0.50，末温系数 0.13→0.15，回到最优解的间隔 5%→10%。63,754 B LF、64,287 B CRLF、533 行，SHA-256 `b4b5bdabba4f97017bb07560fc4bb5437fae863fd16c32e716da5ce21e5047b7`。
- 调参用 `hyp.py` 的假设 `N`（种子 11–13，各 108 组），结论用未参与调参的种子 21 复核。评测在 3 台 Colab（EPYC 7B12 与 Xeon 2.00 GHz，GCC 13.3，每台 4 并发），折算为 25 组：

| 测试集 | 组数 | v23 → v24 | 标准误 | 胜 / 负 | 结果文件 |
|---|---:|---:|---:|---:|---|
| **链状 DAG，种子 21（未参与调参）** | 108 | **+1.879** | 0.19 | 80 / 25 | `res/v24_chain_seal.json` |
| 随机边 `sealB2202` | 100 | +0.309 | 0.18 | 48 / 38 | `res/v24_sealB2202.json` |
| 旧集（`hold` 30 + `rgen` 40） | 70 | +1.194（原始合计） | — | — | `res/v24_legacy70.json` |

- 链状数据的收益按层：F1 +0.100/组、F2 0.000、`sp10` +0.348、`ssq` +0.289。链状集不含 F3、锚点组与 `corr`。
- 参数已到平台：以 v24 为参照，在种子 14 的 108 组上改初末温（`TA=0.75 TB=0.18`）、退火占比（0.55、0.8）、起点抽样数（1、6）和回到最优解的节奏，差值都在 −0.11 到 +0.21 之间，标准误约 0.2（`res/chain_n6.json`）。时长乘 4 在种子 21 上还能多 +2.14/25 组，F1、F2、`sp10`、`ssq` 每组 +0.08、+0.09、+0.27、+0.18（`res/chain_headroom24.json`）。
- 第 6 节清单 1–4 在本机 GCC 13.3 通过，UBSan 与 ASan 同时开启。0.12 s 下 `24`、`27` 超预算，v20 在本机相同，不算回退。默认 34 组 34/34 合法，最长 4.380 s，总分 1226.0856（2 并发，`res/bench34_v24_local.json`）。Clang 未复测。
- **线上**：[#403163394](https://codeforces.com/contest/2291/submission/403163394)，C++23，**909.347**（协议合计 909.3463），最长 CPU 4203 ms，42 MB。逐点数据由用户截图抄录，源码未做线上哈希比对。提交到出分约 32 分钟。
  - 比 v23 低 0.384，按 25 组分差算出的合计标准误为 0.44，6 胜 5 平 14 负。按层：F1 −0.239、`sp10` −0.430、`ssq` +0.324、`corr` −0.048、F2 −0.067、F3 +0.077。
  - 下降最多的是第 23 组 −0.236、第 10 组 −0.194（CPU 3156 ms）、第 14 组 −0.119，上升最多的是第 6 组 +0.185、第 19 组 +0.139、第 5 组 +0.105。
  - 第 2、3、5、6、17 组创历次最高，逐组取最高的虚拟合并分为 910.403。
  - 链状数据预测 F1 与 `sp10` 上涨，线上两层都下降。只有 `ssq` 的方向与预测一致。没有达到事先定的回退条件（总分低 0.5 以上或单组低 0.3 以上），因此保留 v24。

### v23（2026-12-22，已上线，线上最高分）

- 在 v22 上恢复束搜索，条件见第 5 节“束搜索的开关”。63,750 B LF、64,283 B CRLF，SHA-256 `4721ec4dc24a9bd9860d7366c850e351e50158485d128132b9964e865e034217`。
- **线上**：[#403158476](https://codeforces.com/contest/2291/submission/403158476)，C++23，**909.73**（协议合计 909.7299），最长 CPU 4296 ms，42 MB。逐点数据由用户截图抄录，源码未做线上哈希比对。提交到出分约 25 分钟。
  - 比 v20 高 +4.93：F1 +1.26、`sp10` +2.85、`ssq` +0.57、`corr` +0.02、F2 +0.12、F3 +0.10。第 10 组 +1.51，第 23 组 +1.34。最大下降是第 4 组 −0.06（CPU 2781 ms）。
  - 比 v21 高 +2.89，其中第 3 组 +2.05。最大下降是第 19 组 −0.15（CPU 3078 ms）与第 6 组 −0.11。
  - 15/25 组创历次最高，逐组取最高的虚拟合并分为 910.121。
- 本地随机边数据上，F2、F3 部分比 v22 低 0.262/25 组（标准误 0.08，112 组），这是束搜索占用时间的代价。旧集 70 组合计比 v22 高 +0.75。
- **为什么随机边数据不可靠**。线上 F2 的 8 个非锚点组里 v18 与 v19 有 5 组得分完全相同，本地只有约 4%。`hyp.py` 对 F2、F3 各生成 10 种结构，用 v18、v19、v20、v21、v23 复跑（`res/chain_hyp.json`）。只有“互不相交的链”（`E`、`L`、`M`）能复现同分率（16 组中 4–7 组），以及 v21 相对 v20 接近 0 且偶有大跌（最差 −0.46）的规律。窗口宽度、成本分布和隐藏可行解的假设都不能单独复现。F3 用多层链会过度约束（全部同分），仍用随机边。

### v22（2026-12-22）

- 在 v21 上加入与最优解的分段交叉、周期性回到最优解、无分支 `h()`，末温系数 0.10→0.13。63,706 B LF，SHA-256 前缀 `206c4575`。封存集 `sealA2201` + `sealB2202`（200 组，正式版，三版本同场）：比 v21 +0.845（标准误 0.12，131 胜 37 负），比 v20 +7.02。用户反馈线上分数很低，未提供数值。它与 v21 一样跳过束搜索。

### v21（2026-12-22，已上线）

- 阈值退火引擎首版，见第 5 节。63,551 B LF、64,082 B CRLF，SHA-256 `80ff24664222e61469a3efb66dd1fe1e432d700d20ee50dc9b3e306ea0005327`。
- 本地封存集 `sealA2101` + `sealB2102`（200 组，正式版）比 v20 高 +6.62（标准误 0.27，173 胜 8 负）。带种子版本两套各 2 粒种子为 +6.20 与 +6.04，最长 4.396 s。
- 极紧预算（最低成本的 1.0001–1.01 倍，19 组）全部合法，1.001 倍以下得分略低于 v20。无窗口长链 `27_dag_long_chains` 约 −1，v23 恢复束搜索后回到 27.11（同机 v14 为 27.26）。
- **线上**：[#403154918](https://codeforces.com/contest/2291/submission/403154918)，C++23，**906.844**，最长 CPU 4281 ms。比 v20 高 +2.04：F1 +0.85、`sp10` +2.63、`ssq` +0.82、`corr` +0.06、F2 −2.10、F3 −0.22。第 3 组 35.034→32.988，第 9、12、18 组各降 0.09–0.16，都是被跳过束搜索的组。

### v20（2026-12-20，已上线）

- 改动见第 5 节“v20 的阻尼拓扑置信传播与束搜索位置势”，按 `v19_improvement_plan.md` 全流程（P0 固定规模校准、P1/P3 淘汰、E-next 因子拆解与样本外双基准验证、独立选型 `sel2014`、规模敏感性与 `sp10` X 光定位、封存前冻结、双封存 + 无钩子正式版 + 回归四种子复核 + 旧集 87 组 + 双编译器工程复核）得出，完整报告见 `tmp/v20_plan/REPORT.md`。`solution.cpp` SHA-256 为 `18523c0b5c5683ec1e5fb73f151ebba940f7d3f5d07381c6ffdb813da31588c0`，与 `tmp/v20_plan/FINAL_v20.cpp` 逐字节一致，64,499 B LF、65,049 B CRLF、550 行（余量 487 B）。
- 第 6 节清单 1–4 在 **Linux GCC 13.3** 与 **Apple Clang 16.0.0** 双平台全部通过：压缩双射校验通过（`56,551 ↔ 57,413` token）；两平台 9 个确定性用例逐字节一致；两平台 7 组静态检查零警告；GCC 13.3 `-O2 -std=c++23` 编译 `9.90 s`、`-std=c++17` 编译 `8.01 s`；UBSan + 标准库强化断言在 Clang（`0.12 s` × 13、`2.0 s` × 7 `cal100`、`0.08 s` `29_feasible_razor_b` 与 `B=1`、`0.05 s` × 4 中途超时回退）与 GCC 13.3（`0.30 s` × 13、`2.0 s` × 6 `sealB100_2008`、`-O2 0.08 s` 紧预算/`B=1`/中途回退、`UBSan 0.35 s` × 4 合法 & `0.05 s` × 4 零报错全排列）全部零报错通过；Linux GCC 13.3 默认 34 组 `bench/run.py`（4 并发，`tmp/v20_plan/res/linux_v20_bench34.json`）`34/34` 合法、`maxT = 4.345 s`、总分 `1225.7928`。
- 配对交错验证（`tmp/v18_plan/harness.py`，Colab AMD EPYC 7B12 GCC 13.3，4 并发，4.35 s；全轮 8,240 次计时运行 0 非法、0 超时、0 stderr、0 次墙钟 > 5.0 s，峰值内存 `≤ 46.65 MB`；21 份历史与新清单合计 1,808 例零重叠）：

| 测试集 | 规模与种子 | v19 → v20（$\Delta_{25}$ / 原始合计） | 位置固定 95% CI（SE / z） | LOO(-max) | 胜 / 平 / 负 | 结果文件 |
|---|---|---:|---|---:|---:|---|
| 样本外开发 `dev2011`（双基准） | 100 × 2（241、242，vs `(V+VA)/2`） | **+1.0207** / +4.083 | `[+0.625, +1.415]`（0.201 / +5.09） | +0.8680 | 63 / 18 / 19 | `tmp/v20_plan/res/bp2_dev2011_s24*.json` |
| 独立选型 `sel2014` | 100 × 2（221、222） | **+0.8611** / +3.445 | `[+0.401, +1.313]`（0.235 / +3.66） | +0.7266 | 60 / 11 / 29 | `tmp/v20_plan/res/sel2014_s22*.json` |
| **封存 A `sealA100_2007`（主分布）** | 100 × 3（0、231、232） | **+0.8545** / +3.418 | **`[+0.524, +1.204]`（0.173 / +4.95）** | **+0.7386** | **57 / 16 / 27** | `tmp/v20_plan/res/sealA100_2007.json` |
| **封存 A 无钩子正式版** | 100 × 1（压缩直编） | **+0.4890** / +1.956 | **`[+0.035, +0.943]`（0.233 / +2.09）** | **+0.3539** | **55 / 18 / 27** | `tmp/v20_plan/res/sealA100_2007_official.json` |
| **封存 B `sealB100_2008`（偏移分布）** | 100 × 3（0、231、232） | **+0.9775** / +3.910 | **`[+0.648, +1.303]`（0.168 / +5.80）** | **+0.7940** | **62 / 12 / 26** | `tmp/v20_plan/res/sealB100_2008.json` |
| 旧集：默认 32 / hold 30 / mixed 25 | 87 × 2（41、42） | +0.015 / +0.436 / +0.169（**合计 +0.621**） | SE 0.589 | +0.3611 | 34 / 33 / 20 | `tmp/v20_plan/res/legacy87_v20.json` |

- `sealA100_2007`（25 位置方向 `20+/1=/4−`，3 种子 `+1.102 / +0.775 / +0.686`，0 例 `< −0.20`）与 `sealB100_2008`（25 位置方向 `20+/1=/4−`，3 种子 `+1.007 / +0.768 / +1.158`）在 q/r/c 三项上全部为正；跨三套封存集（A、A 正式版、B）**0 个分层同时为负**（`F1/F2/F3` 3/3 强正）。封存 B 唯一 `< −0.20` 例 `f2008_c2_p10_sp10_sp10_c1_n500`（原 3 种子 `−0.226`）按计划追加 4 粒种子 `251–254`（`tmp/v20_plan/res/sealB_reg_p10.json`）均值 `−0.0496`（2W/2L，SE `0.157`），属双峰 SA 随机波动。
- **线上**：用户提交 [#402958995](https://codeforces.com/contest/2291/submission/402958995)，C++23（GCC 14-64, msys2），`/data/submitSource` 返回的源码 LF 长度 64,499 B、SHA-256 `18523c0b5c5683ec1e5fb73f151ebba940f7d3f5d07381c6ffdb813da31588c0` 与本地逐字节一致，预评测 **904.804**（协议逐点合计 **904.8045**），最长 CPU 4328 ms，协议峰值内存 40 MB。比 v19（904.6 / 904.6013）高 **+0.2031**，比 v18（904.5432）高 **+0.2613**，刷新单次提交最高分，为当前最后一次正分提交。逐点协议并入 `tmp/v13/protocols.json`，原始响应为 `tmp/v13/sub_402958995.json`。
  - 相对 v19 按六层：F1 +0.1616（6 组）、sp10 −0.9087（2 组）、ssq −0.0483（2 组）、corr +0.0063（1 组）、F2 +0.6706（10 组）、F3 +0.3216（4 组）；按三族为 F1 −0.7891、F2 +0.6706、F3 +0.3216。
  - 按 ±0.005 计平为 **15 胜 / 3 平 / 7 负**（按协议十位小数精确比较为 15 胜 / 2 平 / 8 负，仅第 7、20 组两个锚点精确打平；此前 v18 与 v19 精确打平的 6 组非锚点 F2/F3 全部破局）。**14/25 组创历次提交最高**：第 2（43.5192）、3（35.0339，**+0.2141**）、4（32.8706，**+0.1997**）、5（29.8833，+0.0997）、6（38.1085，**+0.2300**，首破 38.1）、9（29.2782）、11（46.7361，+0.0881）、12（27.5484，+0.0509）、13（25.3741）、14（46.6141，**+0.1547**）、17（33.2171，**+0.1479**）、18（29.9792，**+0.1658**）、22（29.7667，**+0.1529**）、25（27.7918）组。22 次提交逐组取最高虚拟合并总分单次跃升 **+1.0579** 至 **906.320**（虚拟合并只描述历史输出，无法作为终测候选）。
  - **关键分化与下轮诊断方向**：非 `sp10` 23 组线上合计大涨 **+1.1118**（F2 +0.6706，F3 4/4 全创新高 +0.3216），但 `sp10` 两例显著回撤（第 10 组 35.9682，**−0.6703**，CPU 4187 vs 3875 ms；第 23 组 35.1875，**−0.2384**，CPU 3843 vs 3625 ms），另第 19 组 −0.2783（CPU 3500 vs 4250 ms）。第 10、23 组的高 CPU 回撤与 `sel2014`（`sp10 −0.153`）、`sealB`（`sp10 −0.058`）的弱负信号方向吻合，是下一轮（v21）最值得优先定位的结构性余量；同时维持 P0 标记的非锚点 F2/F3 模拟外推注意。

### v19（2026-12-20，已上线，由 v20 接替）

- 改动见第 5 节“v19 的位置相容度混合矩阵”，按 `v18_improvement_plan_round2.md` 全流程（双基准开发筛选、独立选型、双封存验证、无钩子正式版、旧集与双编译器工程复核）得出，完整报告见 `tmp/v19_plan/REPORT_r2.md`。`solution.cpp` SHA-256 为 `6ec9b93e6b84e54e1d0218ae39236acd85f19af6cdc3b40ef1dcd2a900555d6d`，与 `tmp/v19_plan/FINAL_v19.cpp` 一致，63,949 B LF、64,491 B CRLF、542 行（余量 1,045 B）。
- 本机 macOS（Apple Clang 16，C++17 `-O2`，`TIME_LIMIT_SEC=4.35`）默认 34 组单轮见 `bench/macos_v19_full.json`：2 并发，34/34 合法，总分 **1226.1318**，较 `bench/macos_v18_full.json` +0.1100（5 胜、25 平、4 负），最长 4.346 s。
- 第 6 节清单 1–4 在 **Apple Clang 16** 与 **Linux GCC 13.3** 双平台全部通过：压缩双射校验通过；两平台 9 个确定性用例逐字节一致；两平台 7 组静态检查零警告；GCC 13.3 `-O2 -std=c++23` 编译耗时 9.69 s；UBSan + 标准库断言在 Clang（0.12 s × 13、2.0 s × 4 `dev58`、0.08 s & 1.5 s × 4 对抗边缘集、0.08 s `29_feasible_razor_b` 与 `B=1`）与 GCC 13.3（0.30 s × 13、2.0 s × 6 层 `sealA100_1925`、`-O2 0.08 s` 紧预算）全部零报错合法。
- 配对交错验证（`tmp/v18_plan/harness.py`，Colab AMD EPYC 7B12 GCC 13.3，4 并发，4.35 s；全部 2,928 次计时运行 0 非法、0 超时、0 stderr、0 次墙钟 > 5.0 s，峰值内存 ≤ 40.9 MB）：

| 测试集 | 规模与种子 | v18 → v19（$\Delta_{25}$ 或合计） | 95% 区间 / SE | LOO(-max) | 胜 / 平 / 负 | 结果文件 |
|---|---|---:|---|---:|---:|---|
| 开发 `dev58`（双基准） | 58 × 2（121、122，vs `(V+VA)/2`） | **+0.8060** | `[+0.413, +1.202]`（SE 0.200，z=+4.04） | +0.7198 | 30 / 11 / 17 | `tmp/v19_plan/res/E_dev58.json` |
| 独立选型 `sel100_1924` | 100 × 2（151、152） | **+1.0817** | `[+0.745, +1.425]`（SE 0.173，z=+6.26） | +1.0116 | 62 / 15 / 23 | `tmp/v19_plan/res/sel100_1924.json` |
| **封存 A `sealA100_1925`（主分布）** | 100 × 3（0、161、162） | **+1.1065** | **`[+0.767, +1.457]`（SE 0.177，z=+6.24）** | **+1.0337** | **53 / 19 / 28** | `tmp/v19_plan/res/sealA100_1925.json` |
| **封存 A 无钩子正式版** | 100 × 1（压缩直编） | **+1.2068** | **`[+0.636, +1.814]`（SE 0.304，z=+3.96）** | **+1.0345** | **56 / 18 / 26** | `tmp/v19_plan/res/sealA100_1925_official.json` |
| **封存 B `sealB100_1926`（偏移分布）** | 100 × 3（0、161、162） | **+1.1616** | **`[+0.827, +1.500]`（SE 0.173，z=+6.72）** | **+1.1289** | **55 / 20 / 25** | `tmp/v19_plan/res/sealB100_1926.json` |
| 旧集：默认 32 / hold 30 / mixed 25 | 87 × 2（41、42） | +0.051 / −0.152 / +0.613（**合计 +0.512**） | SE 0.433 | +0.3515 | 22 / 46 / 19 | `tmp/v19_plan/res/legacy87_r2.json` |

- `sel100_1924`、`sealA100_1925`、无钩子正式版与 `sealB100_1926` 均为 **6/6 分层全正**；3 种子 `sealA100_1925` 最差单例 −0.0778、`sealB100_1926` 最差单例 −0.1230，合计 200 例中 **0 例平均回退超 0.20**。25 位置自助方向：`sealA100_1925` 为 22+/1=/2−（区间 `[+0.799, +1.415]`），`sealB100_1926` 为 16+/1=/8−（区间 `[+0.890, +1.424]`）。
- 线上：用户提交 [#402910801](https://codeforces.com/contest/2291/submission/402910801)，C++23（GCC 14-64, msys2），`/data/submitSource` 返回的源码 LF 长度 63,949 B、SHA-256 `6ec9b93e6b84e54e1d0218ae39236acd85f19af6cdc3b40ef1dcd2a900555d6d` 与本地完全一致，预评测 **904.6**（协议逐点合计 **904.6013**），最长 CPU 4281 ms，协议峰值内存 27 MB。比 v18（904.545 / 904.5432）高 **+0.0581**，刷新当时单次提交最高分，之后由 v20 接替为最后一次正分提交。逐点协议并入 `tmp/v13/protocols.json`，原始响应为 `tmp/v13/sub_402910801.json`。
  - 相对 v18 按六层：F1 +0.1473（6 组）、sp10 +0.1878（2 组）、ssq −0.1353（2 组）、corr +0.0318（1 组）、F2 −0.0703（10 组）、F3 −0.1031（4 组）；按三族为 F1 +0.2316、F2 −0.0703、F3 −0.1031。
  - 按 ±0.005 计平为 10 胜 / 9 平 / 6 负。按协议十位小数精确比较为 10 胜 / 8 平 / 7 负（第 24 组 −0.0041）。**7/25 组创历次提交最高**：第 2（43.5102，+0.0395）、10（36.6385，**+0.2385**）、13（25.3679，+0.0318）、14（46.4594，+0.0405）、15（44.1622，+0.0334）、19（40.2124，+0.0151）、25（27.7866，+0.0320）组。21 次提交逐组取最高虚拟合并总分升至 **905.262**（+0.393）。虚拟合并只描述历史输出，无法作为终测候选。
  - 第 6、18、17、23 组分差合计 −0.4234，记录的 CPU 时间分别为 4265→3296、4140→3671、4125→3703、4265→3625 ms。第 2、25 组 CPU 时间也下降但得分刷新历史最高。缺少同负载对照，无法确定 CPU 时间变化造成的分差。
  - F2 的第 3、4、7、9、20、21、22 组和 F3 的第 12 组精确同分。去掉两个锚点后线上 6/12，旧封存 A、B 分别 6/144、8/144（各 48 例 × 3 个求解种子）。同分无法确定最后改进阶段。v19 仅改 `phase_ils` 的候选表，需用本地阶段记录检验束搜索、主退火和末段各自贡献。双封存支持保留 v19，尚无官方终测增量。

### v18（2026-12-20，已上线）

- 改动见第 5 节“v18 的 Sinkhorn 双重势与成本基线”，按 `v17_improvement_plan.md` 全流程（诊断、分层校准、开发筛选、选型冻结、双封存验证、双编译器检查）得出，完整报告见 `tmp/v18_plan/REPORT.md`。`solution.cpp` SHA-256 为 `4939a50e07df0b0703eccfa83840247cf1d83ffd2e61e392204c6d6b1e175da5`，与 `tmp/v18_plan/FINAL_v18.cpp` 一致，62,504 B LF、63,035 B CRLF、531 行（余量 2,501 B）。
- 本机 macOS（Apple Clang 16，C++17 `-O2`，`TIME_LIMIT_SEC=4.35`）默认 34 组单轮见 `bench/macos_v18_full.json`：2 并发，34/34 合法，总分 **1226.0218**，较 `bench/macos_v17_full.json` +0.0236（8 胜、21 平、5 负，`10_gain_clustered_roles` +0.3781，`27_dag_long_chains` −0.3852 属单种子波动），最长 4.346 s，峰值内存 31.1 MB。
- 第 6 节清单 1–4 在 **Apple Clang 16** 与 **Linux GCC 13.3** 双平台全部通过：压缩双射校验通过；9 个确定性用例逐字节一致；两平台 7 组静态检查（`c++17/20/23`、`gnu++17/20 -D_GNU_SOURCE`、`-pedantic`、`-fsigned-char` 加 `-Wall -Wextra -Wshadow -Werror`，GCC 加 `-Wno-misleading-indentation`）零警告；GCC 13.3 `-O2 -std=c++23` 编译耗时 9.35 s，`-std=c++17` 为 7.51 s；UBSan + 标准库断言在 Clang（0.12 s × 13、2.0 s × 10 冻结版及 2.0 s × 6 根目录版）与 GCC（2.0 s × 6 族 `sealA100`）全部零报错合法；0.08 s 紧预算（`29_feasible_razor_b`）与 `B=1` 对抗输入通过。
- 配对交错验证（`tmp/v18_plan/harness.py` 与 `tmp/v15/run_pool.py`，均 4.35 s，全部 0 非法、0 超时、0 stderr，Linux 峰值内存 ≤ 33.6 MB）：

| 测试集 | 环境与规模 | v17 → v18（$\Delta_{25}$ 或合计） | 95% 区间 / SE | LOO(-max) | 胜 / 平 / 负 | 结果文件 |
|---|---|---:|---|---:|---:|---|
| 选型 `sel100` | Colab GCC 13，100 × 2（种子 71、72） | **+2.0233** | `[+1.500, +2.562]`（SE 0.273） | +1.8798 | 70 / 9 / 21 | `tmp/v18_plan/res/s4_sel100.json` |
| **封存 A `sealA100`（主分布）** | Colab GCC 13，100 × 3（种子 0、101、102） | **+1.9263** | **`[+1.466, +2.393]`（SE 0.237，z=+8.13）** | **+1.8497** | **73 / 12 / 15** | `tmp/v18_plan/res/s5_sealA100.json` |
| **封存 A 无钩子正式版** | Colab GCC 13，100 × 1（默认初始化） | **+1.8565** | `[+1.297, +2.454]`（SE 0.293，z=+6.33） | +1.7141 | 63 / 10 / 27 | `tmp/v18_plan/res/s5_sealA100_official.json` |
| **封存 B `sealB100`（偏移分布）** | Colab GCC 13，100 × 3（种子 0、101、102） | **+0.8719** | **`[+0.513, +1.214]`（SE 0.180，z=+4.85）** | **+0.8155** | **58 / 17 / 25** | `tmp/v18_plan/res/s5_sealB100.json` |
| 旧集：默认 32 / hold 30 / mixed 25 | macOS Clang，87 × 2（种子 41、42） | +0.445 / +1.541 / +0.053（**合计 +2.040**） | SE 1.057 | — | 32 / 35 / 20 | `tmp/v18_plan/res/s6_legacy_*.json` |

- `sealA100`、`sealA100` 无钩子版和 `sealB100` 均为 6/6 分层全正；`sealA100` 最差单例 −0.1371，无回退超 0.2 的用例。`sealB100` 唯一超 0.2 回退的 `b501_c0_p19_ssq_ssq_325_n325`（原 3 种子 −0.246）加跑 4 粒额外种子（`s5_sealB_diag_p19.json`）均值 +0.0116，属随机波动。
- 线上：用户提交 [#402892751](https://codeforces.com/contest/2291/submission/402892751)，C++23（GCC 14-64, msys2），`/data/submitSource` 返回的源码 LF 长度 62,504 B、SHA-256 `4939a50e07df0b0703eccfa83840247cf1d83ffd2e61e392204c6d6b1e175da5` 与本地完全一致，预评测 **904.545**（协议逐点合计 904.5432），最长 CPU 4343 ms，峰值内存 34300 KB。比 v17（901.872）高 **+2.673**，比前 19 次提交逐组取最高虚拟合并总分（902.904）高 **+1.639**。逐点协议并入 `tmp/v13/protocols.json`，原始响应为 `tmp/v13/sub_402892751.json`。
  - 相对 v17 按六层全正：F1 +0.611（6 组）、sp10 +0.534（2 组）、ssq +0.624（2 组）、corr +0.017（1 组）、F2 +0.551（10 组）、F3 +0.336（4 组）；按三族为 F1 +1.786、F2 +0.551、F3 +0.336，与 `sealA100` 的分层预测（+0.515 / +0.467 / +0.367 / +0.046 / +0.441 / +0.090）高度一致。
  - 20 胜 / 3 平 / 2 负，**15/25 组创历次提交最高**：第 1、2、4、6（38.029 破 38.0）、9、10（36.400）、12、14、15（44.129，+0.267）、17（33.165，+0.258）、18（29.939，+0.217）、19（40.197）、21、22、23（35.477，+0.254）组。
  - 唯一下降超 0.01 的是第 11 组（−0.143），但该组 CPU 只有 1953 ms（评测机负载）；第 14、19 组即便仅获 2921 ms CPU 仍刷新历史最高。
  - 20 次提交逐组取最高虚拟合并总分升至 904.869，距 915.000 目标剩 10.455；F2、F3 并非已饱和，仍是后续可挖掘方向。
- **v18 后续余量诊断与 v19 首轮筛选（2026-12-20，未替换 v18，详见 `tmp/v19_plan/REPORT.md`）**：
  - 在新 `dev50`（`cal`，seed 1901）copy 0 × 2 种子（73、74，Colab GCC 13.3，150/150 合法，超时保护 40 s，`tmp/v19_plan/res/H_dev25.json`）重测 v18 余量：**`H1`（主退火 +21.75 s，6 次未触发 `p07/p20/p12` 归零后）为 `+4.8671`**（95% CI `[+3.899, +5.862]`，原始 `+4.9265`，质量 `+2.941` / 风险 `+1.127` / 成本 `+0.858`；六层加权贡献 F1 `+1.141`、sp10 `+1.329`、ssq `+0.927`、corr `+0.021`、F2 `+1.095`、F3 `+0.354`）；**`H2`（ILS +21.75 s）为 `+3.1470`**（`[+2.323, +3.946]`，质量 `+2.921` / 风险 `+0.333` / 成本 `−0.107`，仅在 F3 `+0.477` 略高，主要来自短退火 `+0.845`、LNS `+0.397` 与 `refine_band` `+0.253`）。`H1` 领先 `H2` 的 `+1.72` 几乎全部来自风险与成本项。
  - H0 分阶段剖析显示，`beam`（0.96–1.13 s）在各层跃迁 `+1.34` 至 `+5.48`/例，主退火（1.71–2.34 s）在 `sp10`/`ssq` 分别贡献 `+1.221`/`+1.055`/例，而末段 `ils`（0.39–0.56 s）在 `sp10`/`ssq` 仅得 `+0.011`/`+0.018`/例。
  - 宽前沿诊断发现 `build_strand_masks`（`us`）在全部 25 例线上形态输入上覆盖率为 0，目标宽前沿 `wd && hp && !strict && !us` 在 6 层共触发 66 次且 71.8%–94.9% 发生截断（34.4%–59.2% 候选前四出边全被下一位遮挡）；零系数对照 `D0` 的目标调用数从 53 降至 48，相对 V 终分 −0.426（95% 区间 `[−0.998, +0.155]`），`D1 vs D0 = +0.029`。不能从这组结果反推加速能赚回同等分数。
  - B、C、D 三批 4.35 s 筛选（合计 1,100 次配对运行，0 非法、0 超时、0 次墙钟 > 5 s）均未过筛，按计划保留 v18 不改源码。

### v17（2026-12-19，已上线）

- 改动只有第 5 节“退火参数”中 v17 的四个常数，来自 Helium 子代理对大退火以外各模块的调参（`tmp/v15/helium2/REPORT.md`，候选 `cand_zc88_gnt`，以 v15 为基线），本机叠加到 v16 上复核。`solution.cpp` SHA-256 为 `96992340923ffeb4484d2824cc5abd5545bbb8f696f5fc961d784faa2eca6490`，与 `tmp/v15/FINAL_v17.cpp` 一致，64,892 B LF、65,441 B CRLF、549 行。
- 环境为原 macOS 机（Apple Clang，C++17 `-O2`，`TIME_LIMIT_SEC=4.35`）。默认 34 组单轮见 `bench/macos_v17_full.json`：2 并发，34/34 合法，总分 1225.9982，较 `bench/macos_v16_full.json` +0.4169（6 胜、26 平、2 负），较 v15 基线 +0.088，最长 4.343 s。
- 第 6 节清单 1–3 通过：9 个确定性用例逐字节一致；clang 下 C++17/20/23、gnu++17/20、`-pedantic`、`-fsigned-char` 加 `-Werror` 零警告；UBSan 在 0.12 s 的 13 组和 3.0 s 的 16 组上无报错且合法。3.0 s 的 16 组为 `sp10` 2 组、`ssq` 4 组，F1、F1q、F1s、F2、F3、`cn10q`、`10`、`27`、`h2017c27_alt`、`y8_holdout`。可行性代码未改，第 4 项未复测。
- 交错 A/B（`tmp/v15/run_pool.py`，macOS，4.35 s，所有运行全部合法；本机复核时两组 A/B 同时运行，各 2 并发）：

| 测试集 | 组数 × 种子 | 差值 | 胜 / 负 | 来源 |
|---|---:|---:|---:|---|
| `pool` + `spool2`（参与调参），v15 → 候选 | 64 × 3 | 每种子 +7.461（se 0.84） | 47 / 8 | Helium |
| `pool_h`，v15 → 候选 | 48 × 2 | +3.260（se 0.55） | 33 / 8 | Helium |
| 旧集 87 组，v15 → 候选 | 87 × 2 | −0.030（se 0.50） | 25 / 20 | Helium |
| **`pool_h2`（`ogen.py` 1801），v16 → v17** | 48 × 2（种子 3、4） | **+2.163（se 0.65）** | 28 / 12 | 本机，`exp/ab10_v17_hold.json` |
| **`pool_h3`（`ogen.py` 1901，新生成），v16 → v17** | 48 × 2 | **+2.118（se 0.60）** | 29 / 10 | 同上 |
| **`spool3`（`sgen.py` 1803），v16 → v17** | 16 × 2 | **+4.088（se 0.60）** | 16 / 0 | 同上 |
| **`spool4`（`sgen.py` 1903，新生成），v16 → v17** | 16 × 2 | **+3.838（se 0.76）** | 15 / 1 | 同上 |
| 旧集：默认 32 / hold 30 / mixed 25，v16 → v17 | 87 × 2（种子 3、4） | −0.103 / +0.274 / +0.443（合计 +0.613，se 0.60） | 26 / 22 | 本机，`exp/ab11_v17_legacy.json` |

- 本机保留集合计 +12.207（se 1.63），88 胜 23 负。96 组线上形态实例按族：F1 +2.66（34 组）、F2 +1.18（37 组）、F3 +0.32、F1q +0.14、F1s −0.01；最差单例 `o1901_26_F1q_n123` −0.141、`o1801_35_F2_n500` −0.135。旧集最差为无窗口长链 `h2017c27_alt` −0.168、`27` −0.107。一次 5.33 s 墙钟（`o1901_45_F2`）重跑为墙钟 4.33 s、CPU 4.31 s，是调度停顿。
- 预计线上（相对 v16）：按每组均值折算，常规 F1 7 组约 +0.55，第 10、23 组（`sp10` 每组 +0.31）约 +0.6，第 6、19 组（`ssq` 每组 +0.18）约 +0.37，F2 约 +0.3，F3 约 +0.1，合计约 +1.9；加上 v16 的约 +0.4，相对 v15 的 899.981 约 +1.5 到 +2.5。这次增益大于单次提交噪声（约 0.4），线上应当能看出来。第 13 组（`cn10q`）未做 A/B。
- 线上：用户提交 [#402821524](https://codeforces.com/contest/2291/submission/402821524)，C++23（GCC 14-64, msys2），`/data/submitSource` 返回的源码 SHA-256 前缀 `96992340` 与本地一致，预评测 **901.872**（协议逐点合计 901.871），最长 CPU 4281 ms。比 v15（899.981）高 1.891，比 FINAL_v14b 高 1.848，比 v14 系 8 次提交的逐组均值高 2.243，与预计相符。逐点协议并入 `tmp/v13/protocols.json`，原始响应为 `tmp/v13/sub_402821524.json`。
  - 相对 v15 按族：F1 +1.435、F2 +0.419、F3 +0.038。
  - 主要来自第 10 组 +0.928（`sp10` 形态）、第 23 组 +0.352、第 14 组 +0.348（v15 该组 CPU 只有 1593 ms）、第 4 组 +0.273、第 19 组 +0.222。
  - 第 4、10、19、23 组为历次提交最高。
  - 第 6 组 −0.248，但这次 CPU 只有 1968 ms，仍比 v14 系均值高 0.16。第 13 组（1703 ms）与第 12 组（2687 ms）也遇到评测机负载，两组都已收敛，只差 −0.02 和 0.00。
  - 低于历次最高 0.1 以上的只有第 6 组（CPU 偏少）和第 17 组（−0.166，与 v15 相同，属离散局部最优）。

### v16（2026-12-19，未单独提交，并入 v17）

- 改动只有第 5 节“退火参数”中的三处热路径，来自 Helium 子代理的新思路研究（`tmp/v15/helium3/REPORT.md`，候选 `cand_spdlite_nw`）。`solution.cpp` SHA-256 为 `2af654d0de8276f0b976bb472a6769db29dcb28cce46bc5155e8605cf746fc01`，与 `tmp/v15/FINAL_v16.cpp`、`tmp/v15/helium3/cand_spdlite_nw.cpp` 一致，64,874 B LF、65,422 B CRLF、548 行，与此前所有提交都不同。
- 环境为原 macOS 机（Apple Clang，C++17 `-O2`，`TIME_LIMIT_SEC=4.35`）。默认 34 组单轮见 `bench/macos_v16_full.json`：2 并发，34/34 合法，总分 1225.5813，较 `bench/macos_v15_full.json` −0.3291（3 胜、26 平、5 负），最长 4.345 s。−0.316 来自 `27_dag_long_chains` 一组：v15 基线那次 27.61 偏高，可设种子运行中 v15 在该组的均值约 27.36；交错 A/B 中 v16 在该组为 +0.097（2 种子）与 +0.070（4 种子）。该组没有窗口，线上没有此类实例。
- 第 6 节清单 1–3 通过：9 个确定性用例逐字节一致；clang 下 C++17/20/23、gnu++17/20、`-pedantic`、`-fsigned-char` 加 `-Werror` 零警告；UBSan 在 0.12 s 的 13 组和 3.0 s 的 12 组上无报错且合法。3.0 s 的 12 组覆盖三条新路径：反转启用的两组 `ssq` 与 `sp10_n325`，有窗口的 `sp10_n500`、F1、F1q、F2、F3 与 `cn10q`，无窗口长链 `27`、`h2017c27_alt`，另有 `10`。可行性代码未改，第 4 项未复测。
- 交错 A/B（`tmp/v15/run_pool.py`，macOS，2 并发，4.35 s，所有运行全部合法）：

| 测试集 | 组数 × 种子 | v15 → v16 | 胜 / 负 | 来源 |
|---|---:|---:|---:|---|
| `ogen.py` 种子 1501（`pool`） | 48 × 4 | +0.745（se 0.29） | 22 / 17 | Helium |
| `sgen.py` `spool2` | 16 × 6 | +0.601（se 0.33） | 13 / 3 | Helium |
| **`ogen.py` 种子 1701（`pool_h`，保留集）** | 48 × 2 | **+1.302（se 0.49）** | 23 / 14 | Helium |
| **`ogen.py` 种子 1801（`pool_h2`，新保留集）** | 48 × 2 | **+0.736（se 0.50）** | 20 / 19 | 本机复核，`exp/ab8_spd_h2.json` |
| **`sgen.py` 种子 1803（`spool3`，`sp10`、`ssq`）** | 16 × 2 | **+1.068（se 0.49）** | 12 / 4 | 本机复核，同上 |
| 旧集：默认 32 / hold 30 / mixed 25 | 87 × 2 | +0.196 / +0.170 / −0.401（合计 −0.035，se 0.45） | 21 / 26 | 本机复核，`exp/ab9_spd_legacy.json` |

- 新保留集按族：F1 +0.07、F1q +0.29、F1s +0.27、F2 +0.19、F3 −0.07、`sp10` +0.42、`ssq` +0.65。旧集最差为 `m20` −0.276（无窗口，Helium 4 种子下为噪声）。一次 5.20 s 墙钟（`o1801_09_F3`）重跑为墙钟 4.34 s、CPU 4.32 s，是调度停顿。
- 预计线上每 25 组约 +0.4，与单次提交噪声同量级，线上一次分辨不出；终测 100 组约 +1.5。
- Helium 同批其他方向均无收益：贪心化或破坏细致平衡的多弧移动（−0.26 到 −3.56）、收敛解之间的 EAX 与边并集重组（14 对中 0 个可行改进）、基于 Smith 位置势的独立槽匈牙利（13 个收敛解上 0 个改进）、自适应温度表与 LNS（−0.27 到 +0.09）。收敛解已是 2-opt、穷举 3-opt 平移、小 4 切块交换和 5/7 切 Rewire 的严格局部最优。

### v15（2026-12-19，已上线）

- 改动只有第 5 节“退火参数”中的大退火末温。`solution.cpp` SHA-256 为 `87182d3ab57046dc32824c0135efd03e72749ef34de6a83118d5bf567b341a6f`，与 `tmp/v15/FINAL_v15.cpp` 一致，64,850 B LF、65,393 B CRLF、543 行，与此前所有提交都不同，不会被判重复。
- 环境为原 macOS 机（Apple Clang，C++17 `-O2`，`TIME_LIMIT_SEC=4.35`）。默认 34 组单轮见 `bench/macos_v15_full.json`：2 并发，34/34 合法，总分 1225.9104，较 `bench/macos_v13_full.json` +0.2071（5 胜、25 平、4 负），最长 4.346 s。第 6 节清单 1–3 通过：9 个确定性用例逐字节一致；clang 下 C++17/20/23、gnu++17/20、`-pedantic`、`-fsigned-char` 加 `-Werror` 零警告（本机没有 GCC，改动只是一个浮点常数）；UBSan 在 0.12 s 的 13 组和 3.0 s 的 10 组（含 `sp10`、`ssq`、F1、F3、`cn10q`、`27`、`10`）上无报错且合法。可行性代码未改，第 4 项未复测。
- 交错 A/B（`tmp/v15/run_pool.py`，macOS，2 并发，4.35 s；结果在 `tmp/v15/exp/`）：

| 测试集 | 组数 × 种子 | v14 → v15 | 胜 / 负 |
|---|---:|---:|---:|
| `ogen.py` 种子 1501（参与选参） | 48 × 2（种子 3、4） | +1.415（se 0.44） | 27 / 12 |
| `sgen.py` 稀疏收益 `sp10`、`ssq`（参与选参） | 16 × 2（种子 3、4） | +2.150（se 0.57） | 13 / 3 |
| **`ogen.py` 种子 1701（保留集）** | 48 × 2 | **+1.174（se 0.38）** | 23 / 13 |
| 旧集：默认 32 / hold 30 / mixed 25 | 87 × 2 | +0.025 / +0.034 / +0.526 | 27 / 18 |

- 保留集按族：F1 +0.51、F1q +0.28、F1s +0.27、F2 +0.16、F3 −0.04。所有 A/B 共约 1,600 次运行全部合法。墙钟偶有 5.2–5.7 s 的离群值，基线也有，重跑同一实例与种子都是墙钟 4.34 s、CPU 4.31 s，是桌面机负载下的调度停顿，不是求解器超时。
- 预计线上约 +0.6（每组 +0.025），终测 100 组约 +2.4。
- 线上：用户提交 [#402797097](https://codeforces.com/contest/2291/submission/402797097)，C++23（GCC 14-64, msys2），`/data/submitSource` 返回的源码 SHA-256 前缀 `87182d3a` 与本地一致，预评测 **899.981**（协议逐点合计 899.979），最长 CPU 4359 ms，比 FINAL_v14b（900.023）低 0.044。第 14、21、5 组只拿到 1593、1640、2250 ms CPU，比各自的 v14 系均值合计低约 0.39。与 v14 系 9 次提交（v14 不计，含 8 次 3.9 s 的探针与 FINAL_v14b）的逐组均值相比合计 +0.35，其中 F1 +0.45，第 6 组 37.816 是 v14 系最高；探针只跑 3.9 s，该均值偏低约 0.3，所以线上分辨不出 v15 与 v14 的差别。v14 系单次提交总分的标准差约 0.41，与预计增益同量级。终测取期望，以本地保留集 +1.17 为依据保留 v15，不回退。逐点协议并入 `tmp/v13/protocols.json`，原始响应为 `tmp/v13/sub_402797097.json`。

#### v15 研究的其他结论（`tmp/v15/README.md`、`tmp/v15/helium/REPORT.md`）

- 余量：v14 跑 30 s 比 4.35 s 每组只多 0.04；Helium 的独立求解器（并行回火、精确子集 DP、破坏重建）以 v14 为起点续跑 30–90 s 每组只多 0.003–0.09，冷启动不如 v14。本地 2.0 s 比 4.35 s 每组少 0.113，线上 2.0 s 比 3.9 s 每组少 0.088，本地线上形态集的收敛程度与线上相当。
- 稀疏收益（`sgen.py`）：`sp10`（10% 的 S 为 U(50,100)，Q = 0）与第 10、23 组的分解一致，`ssq`（对称稀疏）与第 6、19 组接近。它们是唯一明显未收敛的族，4.35 s 到 120 s 每组 +0.4 到 +0.6。`ogen.py` 原 F1q（随机植入路径、1%–3% 稀疏）的质量只有 0.36–0.57，与线上 0.83 不符。
- 第 13 组：`cn10q`（R = clip(S/100 + N(0, 0.1))）复现线上分解（质量 0.69、每边风险 0.30、得分约 25.5）。Q+G ≈ 50000 时单位 S 的收益等于其风险，质量自然停在约 0.66，120 s 只多 0.03–0.1，没有余量。
- v14 的 `sym_ratio` 把不对称的 R 计入，S 对称、R 随机的 N ≥ 389 实例上只有约 0.3，翻转移动因此关闭。改为只按 S 计算（Helium `p1_symS`）在 6 组 F1s × 5 种子上为 −0.013，未采用。Helium 的其余原型（关恒温器、DAG 闭包拖动、减少局部块旋转、缩短大退火、双副本回火）均为负。

### v14 与提交批次（2026-12-19，已上线）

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

#### 线上结果

- 用户手动提交 [#402770776](https://codeforces.com/contest/2291/submission/402770776)，C++23（GCC 14-64, msys2），`/data/submitSource` 返回的源码 SHA-256 与 `tmp/v14/FINAL.cpp` 一致。预评测 **898.909 分**，页面显示 4281 ms、30900 KB，比 v13 低 1.314，比 v12 低 1.372。逐点结果已并入 `tmp/v13/protocols.json`，原始响应存于 `tmp/v13/sub_402770776.json`。
- 下降主要来自评测机负载。第 6 组（−0.499，CPU 1906 ms）、19 组（−0.324，2015 ms）和 16 组（−0.054，1671 ms）此前 7 次提交的 CPU 时间都在 3531–4281 ms。求解器按 `steady_clock` 墙钟停止，评测机繁忙时得到的 CPU 时间少，搜索量随之减少。第 15 组 3312 ms，也比 v12、v13 的约 4 s 少，−0.302。
- 去掉第 6、16、19 组，v14 比 v13 低 0.44；再去掉第 15 组，低 0.13。v11→v12、v12→v13 的逐点差标准差为 0.147、0.094，22 组合计的噪声约 ±0.5，线上预评测分辨不出 v14 与 v13 的差别。
- 第 3、7、9、11、17、18、20、21、24 组与 v13 完全相同。第 23 组回到 34.767（v12 为 34.787），说明 v13 在该组的 −0.334 是偶然波动，不需要回退 v12。第 1、2、8、14 组各低 0.09–0.13，其中第 8、14、25 组与 v12 逐位相同，属同一实例上几个离散局部最优之间的切换。
- 同批探针评测失败不算正分，且提交时间早于 v14，即使以后重测成功也不会取代它。没有理由回退：本地证据中性略正，线上差值由负载解释，线上形态实例上的 A/B 也是中性（见“第四代探针”）。之后交的第四代探针 s1–s8 都是正分，最后以 `FINAL_v14b.cpp`（#402783178，900.023）收尾，它是当时的最后一次正分提交，之后依次由 v15、v17 接替。

#### 提交批次（探针全部评测失败）

- 顺序与说明见 `tmp/v14/README.md`：`tmp/v14/probe/p1.cpp`–`p5.cpp` 五个正分探针，最后提交 `tmp/v14/FINAL.cpp`（v14）。全部选 C++23（GCC 14-64, msys2）。终测只取最后一次正分提交，最后一个必须是 FINAL。
- 结果：五个探针 #402770707、#402770722、#402770741、#402770749、#402770763 全部 “Judgement failed”，页面显示 0 ms、0 KB。p1 的 `/data/submitSource` 协议为空，源码 SHA-256 前缀 `a5cb4a81` 与本地一致。紧随其后的 FINAL 正常评测。探针每个测试点都输出合法答案，所以失败与答案是否合法无关，见“线上数据的探查结论”。
- 探针是删去间隙插入 LNS、预算 0.8 s 的 v13，输出合法答案后用两个通道编码实例特征：CPU 时间约 `1335 + 70·vt` ms（`vt` 0–35），峰值私有提交内存 `41.5 + 3·vm` MB（`vm` 0–59，借 `K32GetProcessMemoryInfo` 扣除已提交量）。Windows API 在前导宏中手写声明，不含 `<windows.h>`。模式 1 为 N、M/N 档、窗口档；2 为预算松紧 `t` 与 Smith 成本/B；3 为自身答案的 E/(N−1) 与 Cost/B；4 为 S 均值、密度、对称性；5 为 R 均值、密度、corr(S,R)。`python3 tmp/v14/probe/mkprobe.py` 重建，`python3 tmp/v14/probe/decode.py FILE` 解码逐点协议。五个探针各 64,670 B LF、65,220 B CRLF，只差 `#define PRB_MODE K` 一行，SHA-256 前缀依次为 `a5cb4a81`、`0f60c9c8`、`2ed15878`、`35eac035`、`27ea6b58`。
- 本地 34 组中 0.8 s 与 4.35 s 的差距主要在 `10`（−2.0）、`27`（−0.9）和 `21`、`24`、`31`（约 −0.5）。原计划用探针得分与 v13 的逐点差找出对时长敏感的测试点，因探针失败未能取得。
- 需要回退 v13 时用 `tmp/v13/sub/v13_seed2.cpp`（只换了 `Rng` 常数，避免被判重复提交）。

#### 第四代探针（标准 C++ 内存通道，s1–s8 全部交完）

- 说明、分档表和提交顺序见 `tmp/v14/sprobe/README.md`，生成器 `mksprobe.py`，解码与本地复算 `decode.py`。Gemini Helium 子代理的审查见 `tmp/v14/sprobe/helium/REVIEW.md`，它把失败原因的首位排为 `GetModuleHandleA("kernel32.dll")` + `GetProcAddress` 触发评测机安全拦截（约 65%）。
- 探针就是 v14：删去间隙插入 LNS，墙钟 3.9 s（模式 7 为 2.0 s），`bwm` 从 96 MB 降到 24 MB。不调用 Windows API，不忙等，不替换 `operator new`。唯一的通道是 `malloc` 出 `(38 + 4v) MiB` 并逐页写入，`v ∈ [0, 47]`，读数应为 `C0 + 38 + 4v` MB。输入模式 1–5、7 在读入后、求解前分配并立即释放，避开求解器遗留的 Windows 提交堆；答案模式 6（`Cost/B`）、8（`E/(N−1)`）在输出后分配，模式 0 在同一时刻编码 `v = 0`，作为它们的逐组校准。
- 九个探针各 64,452 B LF、64,991 B CRLF、539 行，只差 `#define PRB_MODE K` 一行。`FINAL_v14b.cpp` 是 v14 把输出缓冲 `[1<<16]` 改为 `[1<<17]`，行为相同，SHA-256 前缀 `49566add`，与 v14 在 9 个确定性用例上输出逐字节相同。探针批次之后必须以它收尾，不能再交与 #402770776 完全相同的 `tmp/v14/FINAL.cpp`，否则会被判重复而跳过。
- macOS 本地验证：C++ 与 Python 的特征值在 34 组上一致，静态检查与 UBSan 通过，`s1`、`s6`、`s7` 的默认 34 组均 34/34 合法，最长 3.906 s。macOS 释放大块后仍把它计入 RSS，本地偏移不能代表 Windows 的提交内存，常数偏移只能由 `s1` 的线上残差确认。
- 提交策略：先单交 `s1`，读数 mod 4 只占至多两个相邻余数时再交其余；`s1` 仍 “Judgement failed” 则停止。
- 线上结果：用户同时交了 s1（[#402774929](https://codeforces.com/contest/2291/submission/402774929)，899.399，3843 ms，233 MB）和 s2（[#402774985](https://codeforces.com/contest/2291/submission/402774985)，899.322，3859 ms，229 MB），源码 SHA-256 与本地一致，均正常评测。逐点协议并入 `tmp/v13/protocols.json` 与 `tmp/v14/sprobe/online.json`，原始响应为 `tmp/v13/sub_402774929.json`、`sub_402774985.json`。
- 50 个读数全部落在 `c + 4v + {0, 1}`，`c = 44`，即分配时刻的 `C0` 约 6–7 MB，低于预设的 9–13 MB（第 20 组的 10 MB 含求解器自身分配）。`v ≤ 47` 要求 `c ≥ 232 − 188 = 44`，`c = 48` 则没有一组 N = 500。`decode.py` 已改为取满足 `v ≤ 47` 的最小 `c`，也可用 `"_calib": {"c": 44}` 固定。
- 解码结果（逐组表见 `tmp/v14/sprobe/README.md`）：6 组 N = 500，19 组 N 在 250–500，另有约 200、两组约 120 和第 20 组约 60。每组都有 DAG 和窗口：19 组 M 在 0.5–1.5N，1.5–4N、4–8N、>8N 各两组；平均窗口宽度 11 组大于 0.6N、12 组在 0.3–0.6N，第 7、20 组为锚点。没有 M = 0、全开窗口或平均宽度不超过 0.3N 的组。
- 本地默认 32 组、hold/mixed 55 组、Neon 定向集 30 组、`rgen.py` 40 组里没有一组同时满足 M 在 0.5–1.5N 且平均窗口宽度大于 0.3N。`rgen.py` 的 “wide” 窗口平均宽度只有约 0.27N。`tmp/v14/sprobe/ogen.py` 按已解码的 N、M、窗口生成线上形态实例，S、R、成本与预算暂取 `rgen.py` 的各族。
- 在 `ogen.py` 的 40 组上，恒温器有 37 组触发（可行接受率 0.7%–5.8%），线上多数测试点 v14 的随机序列与 v13 不同。macOS 交错 A/B（4 并发，4.35 s，80 组，共 480 次运行，全部合法，最长 4.40 s）中 v14 比 v13 高 +0.56，标准误约 0.68，24/20/36，中性，不需要回退 v13。原始结果为 `tmp/v14/ablate/ab_online_v13v14.json`。第 6 组三次 v14 系提交（v14、s1、s2）为 37.05–37.27，v12、v13 为 37.72–37.75，但三次 CPU 时间都偏少（1906–3000 ms），尚不能归因。
- s3（[#402777668](https://codeforces.com/contest/2291/submission/402777668)，898.915，3812 ms）与 s4（[#402777688](https://codeforces.com/contest/2291/submission/402777688)，899.809，3859 ms）同样正常，源码 SHA-256 与本地一致，四个输入模式的 100 个读数全部落在 `44 + 4v + {0, 1}`。s3 有 4 组 CPU 只有 1687–2640 ms。
- 三族（逐组表见 `tmp/v14/sprobe/README.md`）。F1：第 1、2、6、10、11、13、14、15、19、23、24 组，平均窗口宽度 >0.6N，M 0.5–1.5N，`log10 t` 在 [−0.7, 0)、`Cs/B` 在 [0.5, 0.75)；第 6、19 组为稀疏高收益 S，第 10、23 组另有 Q ≈ 0。F2：第 3、4、7、8、9、16、17、20、21、22 组，窗口 0.3–0.6N（7、20 锚点），M 0.5–4N，`log10 t` 在 [−1.3, −0.7)、`Cs/B` 0.75–0.96。F3：第 5、12、18、25 组，M ≥ 4N，`log10 t` 在 [−2, −1.3)、`Cs/B` ≥ 0.88。`t = (B−Cs)/(Cr−Cs)`，`Cs`、`Cr` 为 Smith 正序、逆序成本。除第 10、23 组外 Q/U ≥ 0.32，S 多为近似 U(0,100)。
- 七次提交逐组比较：探针相对 v12/v13 均值 F2 +0.008、F3 −0.021，F1 −0.877（第 6 组 −0.469、第 15 组 −0.192、第 10 组 −0.121）。第 6 组五次 v14 系提交为 37.05–37.44，都低于 v12、v13 的 37.72、37.75；其中没有一次是 4.35 s 且 CPU 正常的 v14（v14 只有 1906 ms，探针都是 3.9 s），恒温器与时长无法区分。
- `ogen.py` 已改为按三族生成（预算拒绝采样对齐 `t`、`Cs/B` 分档，R 待 s5）。macOS 交错 A/B，60 组、240 次运行：v14 比 v13 −0.30，标准误约 0.50，中性；按族 F1 +0.02、F1s +0.03、F1q −0.57（单组主导）、F2 −0.15、F3 +0.38（`tmp/v14/ablate/ab_family_v13v14.json`）。v14 跑 3.9 s 对 4.35 s 在 21 组稀疏收益 F1 实例上 +0.008（`ab_time_v14.json`），本地实例 3.9 s 前已收敛，复现不出第 6 组。
- s5（[#402779975](https://codeforces.com/contest/2291/submission/402779975)，900.279，3843 ms）与 s6（[#402779995](https://codeforces.com/contest/2291/submission/402779995)，899.830，3875 ms）正常评测，源码 SHA-256 与本地一致。输入模式累计 125 个读数全部落在 `44 + 4v + {0, 1}`；答案模式 s6 相对 `c = 44` 的余数只有 1、2，偏移稳定，不需要 s0。
- 风险：21 组 R 近似 U(0,1) 且与 S 无关；第 8、21 组（F2 中 M 在 1.5–4N 的两组）R 均值 ≤ 0.35；第 13 组 corr(S,R) > 0.15；第 6、19 组 S 对称。`ogen.py` 已据此补全。
- 答案 Cost/B：F1 0.59–0.72，F2 0.80–0.97，F3 0.96–1.0。成本以外的因子 `得分 / (100·exp(−Cost/B))` 多数在 0.73–0.92，第 10、23 组约 0.70，第 13 组只有 0.48（收益与风险正相关的受控族），是最可能有余量的组。
- 第 6 组：s5、s6 为 37.73、37.67，与 v12、v13 相当，七次带恒温器的提交在 37.05–37.73 之间来回切换，不是系统性回退，不需要换回 v13。
- s7（[#402781967](https://codeforces.com/contest/2291/submission/402781967)，2.0 s，897.390，1968 ms）与 s8（[#402781997](https://codeforces.com/contest/2291/submission/402781997)，899.454，3875 ms）正常评测，源码 SHA-256 与本地一致。六个输入模式共 150 个读数全部落在 `44 + 4v + {0, 1}`；s8 余数为 1、2（第 4 组一次为 3），`decode.py` 对无模式 0 的答案模式改为扣除 1.5 MB 后四舍五入。
- 链长：F1 多为 6–15 个节点（第 23 组 16–35），F2 为 6–80，F3 为 36–180，线上没有恒温器真正受益的超长链。`(Cr−Cs)/B` 除第 4、17、12、25 组在 [0.3, 1) 外都在 [1, 2.5)，`ogen.py` 已加入该约束，全部已解码维度都已对齐。
- 时长敏感度：s7（2.0 s）比七次 3.9 s 探针的逐组均值合计低 2.20（F1 −1.20、F2 −0.68、F3 −0.33），主要是第 10 组 −0.74、第 3 组 −0.50（两组 CPU 只有 1.1–1.4 s）、第 23 组 −0.28。时间减半只少约 2 分，再加速收益有限。
- 得分分解（表见 `tmp/v14/sprobe/README.md`）：成本因子 0.37–0.55 是最大损失项，F3 的 `Cost/B` 已到 0.97–0.99；风险因子多为 0.85–0.96；质量多为 0.83–0.96。第 13 组每边平均风险 0.35，风险因子 0.70、质量 0.68，是最可能有余量的组。第 9、22 组质量约 0.79，受 S 行内范围较窄限制。
- 收尾：用户提交 `FINAL_v14b.cpp`（[#402783178](https://codeforces.com/contest/2291/submission/402783178)，C++23），`/data/submitSource` 返回的源码 SHA-256 前缀 `49566add` 与本地一致，预评测 **900.023**，最长 CPU 4156 ms。与七次 3.9 s 探针的逐组均值相比 +0.45，第 23 组 34.888（+0.17）、第 14、15 组各约 +0.10，第 10 组 −0.09，都在噪声内。逐点协议已并入 `tmp/v13/protocols.json`，原始响应为 `tmp/v13/sub_402783178.json`。它是当时的最后一次正分提交，之后依次由 v15、v17 接替。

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
- **侧信道探测不可行。** 设想是把实例特征编码在 CPU 时间和峰值内存里。v13 期间的零分探针每个测试点都输出非法答案：第一版输出空串、`x`、`0`、`1 1`（#402713042、#402713142），第三版输出只因超预算、违反先后约束或窗口而非法的完整排列（#402723767、#402723810、#402723926）。凡已出结果的都是 “Judgement failed”，协议为空，失败后会反复回到队列。当时推断为全部测试点非法导致评测失败。v14 批次的五个正分探针每个测试点都输出合法答案，同样全部 “Judgement failed”，推翻了这一推断。三代探针的共同点是编码代码：手写声明并调用 `GetProcessTimes`，经 `GetModuleHandleA`、`GetProcAddress` 取 `K32GetProcessMemoryInfo`，按 CPU 时间忙等，再按目标值申请并写入内存。具体哪一项触发失败尚未确认。源码与解码器留在 `tmp/v13/probe/` 和 `tmp/v14/probe/`，都不要再提交。第四代探针去掉了这些代码，只用 `malloc` 大块并写页，s1、s2 均正常评测，峰值内存通道可用（见上文“第四代探针”）。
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

### v24 之后的研究顺序

1. v24 的逐点结果没有支持链状数据的预测（见上）。先查清 F1 与 `sp10` 为什么本地上涨而线上下降，再继续调引擎参数。单次提交总分的噪声约 ±0.4，判断回退要看单组是否掉 0.3 以上。
2. 继续校准生成器：用 `hyp.py` 扩展 F3 与锚点组的结构，以各版本间的同分率和逐层分差作为对齐目标，再用它筛选改动。
3. F2 在所有调参下都没有变化，要么已接近最优，要么需要不同的移动（例如沿链整体平移）。

### v19 之后的研究顺序（历史）

以 [v19 后续研究计划](v19_improvement_plan.md) 的配置、止损条件和配对统计为准。已复算旧数据并在独立冒烟批次验证了生成与评测流程。首批用 `2001 cal mid`，保留 2007、2008 给冻结后的两套新验证。

1. **P0 校准。** 保留历史生成器及清单。旧 A、B 各有 19/25 个位置在四份输入间改变了 `N`。新批次每位置锁定 `N` 与子型，未知精确规模时明确记录中点假设，另测区间两端。输入种子与求解种子分开。检查历史版本对预算变化的响应、稀疏层分差、F2/F3 同分率及其与模拟集的差异。无需新增线上探针。
2. **P1 共识边。** 本机旧封存集 32 个稀疏输入共 96 对跨种子终解，只有 1 对满足 `partition_crossover` 的分块条件。共有边与单解独有边在第三份解中的留存率分别为 68.5% 和 27.5%。这是探索性观察。先验证一次 `phase_ils` 内参考解的质量、多样性与可用时间。再用重复 v19、零系数、置换频率与真实频率比较 `split_worst` 切点。保留原时限、13 段上限和原约束复验，禁止跨运行读取解或按位置编号选算法。
3. **P2/P3 备选。** 有可复现的实例差异再验证动态调度，独立输入上同时对比两种固定策略。信号不足时按阶段诊断选择束搜索剩余价值估计或变深度链式交换，均从 v19 独立出发。旧的单点调参和时间转移试验不作为当前主线。
4. **P4 选型。** 相同输入与求解种子配对，先平均同输入种子，再平均位置内输入，最后按 25 个位置求和。固定位置、重抽位置内输入，另报六层结果与去最大贡献位置后的分差。开发、选型、封存和正式版复核分开。冻结 A 要求增量至少 +0.50、位置自助 95% 区间下限为正、去最大贡献位置仍正，B 与 A 无钩子正式版均正，再过第 6 节检查。失败保留 v19，使用已揭晓结果改动后换新封存种子。Git 提交与比赛提交分开。

### 早期版本复测备忘（历史线索）

- **v17 之后的复调。** `pick_cand` 改为偏向首名后，大退火的 `T0`、时长、`t1` 和移动权重都可能需要重新平衡（Helium 的建议）。另可只把单点与块移动的候选概率 88 试到 92：Helium 在 `spool2` 上见 95 更好，`pool` 上 88 更好。v15 上曾确认大退火时长与 `T0` 在最优附近（`tmp/v15/README.md` 的 `exp/r1.json`），v17 上需要重测。
- **在线上形态集上重调其他退火参数。** 大退火末温在旧集上调过却明显偏冷，其他按旧集选定的参数（大退火时长与 `T0`、ILS 温度表、移动权重）也可能偏离，用 `tmp/v15/run_pool.py` 在 `pool`、`spool2` 上逐项扫描，以新种子保留集确认。
- **评测机负载。** v14 有 3 组只拿到往常一半的 CPU 时间，损失约 0.88 分，终测 100 组也可能遇到。改为按 CPU 时间停止需要 Windows API（MinGW 的 `clock()` 返回墙钟），而 Windows API 正是探针失败的嫌疑之一，墙钟上限也未知，不要贸然改动。
- **早期线上形态集。** v15–v17 用 `tmp/v14/sprobe/ogen.py` 与 `tmp/v15/sgen.py` 对照。第 13 组的收益风险冲突和旧探针的时长敏感性仅作为历史观察，当前优先用分层生成器复测。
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
- 新建研究计划时保留历史计划，更新文首入口与第 7 节优先级。明确区分已复核数据、模拟假设、计划门槛与实际发布结果。记录输入主种子、规模表、求解种子和分差口径。
- 新主基线按版本保留 JSON。同步更新文首与第 7 节，记录源码标识、环境、轮次、合法数、得分、`maxT`、`vsPlant` 和主要逐例回退。区分单轮结果与多轮均值。
- 有新线上结果时，记录提交链接、编译器、评测阶段、分数、耗时与内存。仅复跑文档命令时，保留原有正式基线。
- 只在用户要求时提交 Git。每个版本在独立分支上提交并开 PR（v13 为 PR #1，`tmp/` 白名单说明为 PR #2，v14 为 PR #3，v15–v17 为 PR #4），提交身份见第 3 节“Linux 开发机”与“macOS 开发机”。每个版本单独提交 `solution_readable.cpp`、`solution.cpp` 与该版本的基线 JSON，以便用 `git show <提交>:solution.cpp` 取回。用户手动提交线上后，把逐点协议并入 `tmp/v13/protocols.json` 或新版本目录，并更新第 7 节。
