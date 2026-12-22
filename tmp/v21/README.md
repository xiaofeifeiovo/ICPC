# v21–v24：阈值退火引擎（2026-12-22）

本目录保存 v20 之后的实验。`solution_readable.cpp` 由 `port.py` 把 `engine_final.inc` 移植进 v20 的可读版得到。

## 文件

| 文件 | 内容 |
|---|---|
| `engine_final.inc` | 当前引擎（`struct Eng`、`temp_scale`、`run_eng`） |
| `engine_v21.inc` | v21 冻结时的引擎 |
| `engine_prm.inc` | v24 引擎的调参版，`PRM(名字, 默认值)` 在带种子的构建里替换为读环境变量。设 `TK=6 XR=3 TA=0.3 TB=0.13 RLS=0.05` 即 v23 |
| `port.py IN OUT` | 移植脚本，环境变量 `ENG` 可指定引擎文件。`IN` 必须是 v20 的可读版：`git show 3d8a327:solution_readable.cpp > tmp/v21/src/v20_readable.cpp` |
| `comp.py SRC DST` | 对任意文件运行 `bench/compress.py` 的压缩与双射校验 |
| `check.sh 可读版 提交版` | `AGENTS.md` 第 6 节第 1–4 项，另加 ASan。0.12 s 下 `24`、`27` 超预算在慢机器上与 v20 相同，不算回退 |
| `exp.py` | 多台 Colab 主机上的配对实验（`-s 数据集 -S 种子 -f 过滤 -o 输出`，第一个配置为参照）。需要环境变量 `SCR` 指向含 `on.sh 主机 < 脚本` 的目录 |
| `hyp.py` | 按不同结构假设生成 F2/F3 形态实例，用来排查本地与线上的差别 |
| `eng.inc`、`mk_eng.py` | 移植前的独立调参原型 |
| `FINAL_v21.cpp`–`FINAL_v24.cpp` | 各版提交文件。`FINAL_v23b.cpp` 只改输出缓冲常数，用于重新提交 v23 |
| `res/*.json`、`data/*/manifest.json` | 实验结果与输入清单 |

输入集用 `python3 tmp/v20_plan/family.py OUT SEED PROFILE mid` 重建：`dev2002` 2002 cal，`dev2011` 2011 cal，`sealA2101` 2101 cal，`sealB2102` 2102 shiftB，`sealA2201` 2201 cal，`sealB2202` 2202 shiftB。

链状 DAG 数据用 `python3 tmp/v21/hyp.py OUT SEED 6 1,2,3,4,6,8,9,10,11,14,15,16,17,19,21,22,23,24 N` 生成：种子 11、12、13 用于调参（`res/chain_n1.json`、`n3` 用 11，`n2`、`n5` 用 12，`n4` 用 13，`n6` 用 14），种子 21 用于复核 v24（`res/v24_chain_seal.json`）。
十种结构假设的对照用 `hyp.py OUT 1 2 3,4,8,9,16,17,21,22,5,12,18,25 A B C D E G J K L M`，结果为 `res/chain_hyp.json`。

各版本的结论、线上结果和淘汰的方向见根目录 `AGENTS.md` 第 5、7 节。
