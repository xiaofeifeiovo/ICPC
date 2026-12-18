# 融合神经网络求解 Codeforces 2291A 的落地方向调研与路线图

> 适用项目：Codeforces 2291A — *Multi-Agent Collaboration Routing*  
> 基线版本：v12（[solution_readable.cpp](file:///Users/feifeixiao/Desktop/ICPC/solution_readable.cpp) / [solution.cpp](file:///Users/feifeixiao/Desktop/ICPC/solution.cpp)，线上预评测 **900.283**）

---

## 1. 核心结论与硬约束基线

### 一句话结论
**“训练小神经网络 → 固化权重转 C++”在工程上可行，但不应做成端到端求解器，而应定位为“轻量策略控制 / 边与状态引导模块”，并与“测试时在线学习（Test-Time Learning）”协同。**

### 四大现实硬约束对神经网络设计的制约
1. **硬约束零容错**：解必须同时满足排列、DAG 偏序（$M \le 5000$）、位置区间 $[l_i, r_i]$ 与精确全局二次预算 $\text{Cost} \le B$，违背任意一条得 `0` 分。神经网络不能直接承担可行性保证，必须由现有传播/修复框架兜底。
2. **线上黑盒分布漂移**：终测 100 组生成器未知，本地 `bench/gen.py` 仅是合成代理分布。参数量越大、对原始图分布拟合越深，在陌生族上的泛化翻车风险越高。
3. **精度基线极高**：v12 在多数实例上已处于对偶上界附近（千分位/万分位竞争），端到端模型 $0.5\% \sim 2\%$ 的典型近似误差远不够用。
4. **体积与算力极限**：
   - 时限 `5.0 s`（默认预算 `4.35 s`），单核 CPU，稠密图边数高达 $N^2 = 2.5 \times 10^5$；
   - 代码上限严格小于 `65,536 B`（CRLF），当前 v12 提交版已达 **`65,283 B`（仅剩 252 B 空间）**，且规范禁止嵌入混淆解压块或二进制数据块。

### 候选融合路线总览

| 路线 | 范式 | 参数量 | C++ 体积增量 | 额外耗时 | 分布泛化风险 | 预期性价比 | 优先级 |
|---|---|---:|---:|---:|---|---|---|
| **方向 A：超轻量元控制器** | 离线小 MLP 调调度/早停 | 50–200 | 0.4–1.2 KB | $< 0.1\text{ ms}$ | 低（依赖无量纲特征） | 高 | **P0（首选）** |
| **方向 D：测试时在线学习** | 在线 GLS 势能 / Bandit / 轻量回归 | 0（无静态权重） | 0.8–2.0 KB（纯逻辑） | $1\text{–}30\text{ ms}$ | **极低（实例专属）** | 高 | **P0（首选）** |
| **方向 B：微型边特征打分器** | 离线小 MLP 增强候选集与边权 | 60–150 | 0.6–1.2 KB | $5\text{–}15\text{ ms}$ | 中（需严格 LOFO 验证） | 中高 | **P1** |
| **方向 E：Test-Time 可微松弛** | 测试时稀疏梯度 + Sinkhorn 热图 | 0（无静态权重） | 1.5–2.5 KB | $30\text{–}100\text{ ms}$ | **极低（纯数学目标）** | 中（偏结构图） | **P1** |
| **方向 C：束搜索神经估价头** | 离线线性/小 MLP 修正剪枝分数 | 20–80 | 0.4–0.8 KB | 中（慎防拖慢束宽） | 中高 | 中低 | **P2** |
| ~~端到端神经排列生成~~ | Pointer Net / GNN / Transformer | $10^4\text{–}10^6$ | 远超 64 KB | 数百 ms–秒级 | 极高 | 极低 | **否决** |

---

## 2. 明确排除的反模式（Anti-Patterns）

1. **端到端自回归生成排列（Pointer Network / Transformer / GNN）**
   - 无法保证紧预算 + 复杂 DAG + 窗口交织下的全局可行性；
   - 单核 CPU 推理过慢，权重体积与 64 KB 上限根本不兼容；
   - 在未见分布上的退化幅度远大于潜在收益。
2. **大参数离线 GNN 边热图**
   - 本题目标函数完全显式已知（$S, R, O, p^{\text{in}}$），通过 AP 对偶（`ap_ru/ap_cv`）或拉格朗日次梯度可直接获得**当前实例精确的全局对偶势能**；离线大网络花几十 KB 权重去近似一个可以在线精确计算的数学对偶得不偿失。

---

## 3. 五大可落地融合方向详解

---

### 方向 A：超轻量离线元控制器（Tiny Meta-Controller）

#### 核心思想
v12 目前在 `phase_ils` 和 `run_sa` 中存在多处手工阈值（例如大退火是否触发、分配 `0.75 / 0.81` 余时、移动算子固定权重 `350 / 550 / 60`、温度倍率等）。这些静态规则难以同时兼顾不同结构——例如 `AGENTS.md` 中指出的典型矛盾：
- **聚类角色族（第 10 族）**：大退火几乎从不改进，时间全靠退火后的 ILS 循环赚分；
- **强结构收益族（如 `m15`）**：大退火直到进度 ~44% 才出现首次显著改进，早停过早会丢分。

用一个**几十到两百参数的极小 MLP / 门控网络**，根据**实例无量纲统计特征 + 运行时探针特征**，动态输出连续调度决策。

#### 源码挂载点
- [solution_readable.cpp:2690-2703](file:///Users/feifeixiao/Desktop/ICPC/solution_readable.cpp#L2690-L2703)（`phase_ils` 大退火时长、早停与 ILS 衔接）
- [solution_readable.cpp:2045](file:///Users/feifeixiao/Desktop/ICPC/solution_readable.cpp#L2045)、[2082-2083](file:///Users/feifeixiao/Desktop/ICPC/solution_readable.cpp#L2082-L2083)、[2094-2105](file:///Users/feifeixiao/Desktop/ICPC/solution_readable.cpp#L2094-L2105)（`run_sa` 温度缩放、move 权重配比、周期早停检查点）

#### 输入特征设计（严格无量纲 / 尺度不变）
1. **静态拓扑与约束特征（8–10 维）**：
   - $\log(N) / \log(500)$、`avg_win / N`、`max_active / N`、`pinned_cnt / N`
   - DAG 密度 $M / (N(N-1)/2)$ 或 $M / N$、最长链深度 `max(dag_lvl) / N`
   - 成本敏感度 `(rev_smith_cost - smith_cost) * invB`、预算紧度 `best_cost * invB`
   - 边权结构特征：`sym_ratio`、尖峰度 `top_edge_gain / max(w_spread, 1e-9)`、边权分位数比（聚类/长尾指标，复用 `build_strand_masks` 中的 $(q_{100}-q_{80})/(q_{80}-q_{50})$）
2. **动态运行时探针特征（4–6 维，在大退火跑至 15%–25% 时触发第二次决策）**：
   - SA 初始至今是否产生最优解改进、最近一段时间的接受率（按 move 类型拆分）
   - 退火前多起点 VND/LNS 的净增幅占比（反映该实例是否更吃 LNS/VND）
   - 当前解距离 AP 上界或初始解的相对变化率

#### 网络结构与输出
- 结构：`MLP(14 -> 8 -> 4)` + `tanh` / `ReLU` + 输出 `sigmoid` 映射到安全物理区间（共约 156 参数）。
- 输出：
  1. 大退火总时长比例 $r_{\text{SA}} \in [0.15, 0.85]$（以及早停门控概率 $p_{\text{stop}}$）；
  2. 块移动 / 单点 / 3-cut 的权重修正乘子；
  3. 初末温度微调系数 $(t_0, t_1)$。

#### 离线训练方式
- **不要直接端到端对离散搜索求导**，改用**黑盒策略优化 / 监督蒸馏**：
  1. 在多样化训练实例上，对每个实例离线网格/贝叶斯搜索出最优配置向量 $y^*$（或记录不同配置下的最终得分曲线 $s(x, y)$）；
  2. 用软回归 / 预期得分最大化（Expected Score Loss，将不同配置下实测分数差作为样本权重）训练小 MLP；
  3. 也可用 **CMA-ES / NES（自然演化策略）** 直接以交错评测总分作为适应度优化这 100 多个权重。

---

### 方向 B：离线微型边特征打分器（Tiny Edge-Feature Scorer）

#### 核心思想
在 $N \le 500$ 的稠密图上，SA、3-opt、cyc3 与宽前沿束搜索都强依赖 `cand_out / cand_in` 候选集和 `rw_gl` 边权排序。当前 [rebuild_candidates](file:///Users/feifeixiao/Desktop/ICPC/solution_readable.cpp#L515-L543) 仅用固定线性组合 `e_val(a, b, alpha) - cp * meet_cost[a][b]` 选前 40+24 条边，未综合利用 AP 对偶 reduced cost、窗口交叠紧度、DAG 相对层级与节点稀疏度。

如果关键最优边没有进入前 $K$ 个候选（或排名靠后导致 `pick_cand` 抽中概率低），后续数百万次 SA 迭代都无法触达它。

#### 源码挂载点
- [solution_readable.cpp:515-543](file:///Users/feifeixiao/Desktop/ICPC/solution_readable.cpp#L515-L543)（`rebuild_candidates` 候选集排序）
- [solution_readable.cpp:668-692](file:///Users/feifeixiao/Desktop/ICPC/solution_readable.cpp#L668-L692)（`build_reduced_w` 辅助引导权）

#### 单边特征（8–10 维，全部 $O(1)$ 可取）
对每条可行有向边 $(u, v)$：
1. 标准化原始边权：$(e(u,v) - \mu_u^{\text{out}}) / \sigma_u^{\text{out}}$ 与 $(e(u,v) - \mu_v^{\text{in}}) / \sigma_v^{\text{in}}$（同时刻画行/列局部竞争力）
2. AP 对偶残差：`rw_gl[u][v]` 的归一化值（已反映全局匹配稀缺性）
3. 成本耦合项：`meet_cost[u][v] * invB` 及 `(smith_rk[v] - smith_rk[u]) / N`
4. 窗口兼容度：允许 $v$ 紧接 $u$ 的位置区间长度 `max(0, min(R[u], R[v]-1) - max(L[u], L[v]-1) + 1) / N`
5. 位置/偏序关系：`(dag_lvl[v] - dag_lvl[u]) / max(1, max_lvl)`、是否存在直接 DAG 边 $(u, v)$
6. 稀疏尖峰标志：`spen_out[u]` / `spen_in[v]` 归一化信号

#### 网络结构与开销
- 结构：极小 `MLP(9 -> 6 -> 1)` 或带二阶交互的线性模型（约 65–75 个参数）。
- 耗时：$N=500$ 时最多 $2.5\times 10^5$ 条边；仅在 `rebuild_candidates` 时执行一次（每次约 5–12 ms，全程仅调用 2–4 次，几乎无压力）。
- 监督标签构造：使用离线长时高精度 Oracle（例如 30–60 秒增强版 SA + EAX / `tmp/v12_tools/neon_oracle.cpp`）在数百个多族实例上生成近最优路径，将其上的 $N-1$ 条真边作为正样本，其余边作为负样本，用 **ListNet / InfoNCE（按每个点 $u$ 的出边做 softmax 交叉熵）** 训练，优化指标直接对齐 **Recall@16 / Recall@40**。

---

### 方向 C：束搜索神经启发式估价头（Tiny Beam Value Head）

#### 核心思想
在 [frontier_beam](file:///Users/feifeixiao/Desktop/ICPC/solution_readable.cpp#L787-L1118) 中，当活跃节点超过精确 DP 上限时，每层需要按启发式分数截断保留前 `BW` 个状态。目前估价由“已累加真实值 + AP reduced cost + stranded 惩罚 + PAV 成本势能”手工相加组成，在不同约束比例下各项系数（如 `mcw`、`spen` 系数、`mu` 倍率）并非最优。

#### 落地约束与设计
- **严禁放进最内层转移循环**：只在每层状态去重合并之后、按 `topk` 截断之前，对当前层的候选态集合（量级 $O(\text{BW} \cdot \text{deg})$）做轻量残差打分 $\hat{V}(s) = V_{\text{exact\_prefix}}(s) + f_\theta(\phi(s))$。
- **特征 $\phi(s)$（6–8 维）**：层进度 $k/N$、当前成本占预算比 $c/B$、下界余量 $(B - c - \text{rem\_lb})/B$、AP 对偶势能项、stranded 惩罚项、PAV 偏差项、末端节点 $u$ 的剩余可选出边数。
- **模型规模**：优先用 **10–40 参数的非线性特征组合或 `8 -> 4 -> 1` 微型 MLP**；并且绝不影响 `proved_exact` 精确求解分支。
- **训练方式**：用离线 Oracle 最优轨迹在每一层的真实前缀作为正状态，同层其他存活束状态作为负状态，做排序损失（RankNet / Margin Ranking Loss），让真最优前缀尽量排进前 `BW`。

---

### 方向 D：测试时在线学习（Test-Time Learning / Per-Instance Adaptation）

> 如果说“小神经网络”的核心诉求是**自适应与智能决策**，那么在黑盒线上测试环境下，**测试时在线学习**往往比离线固化权重更强、更稳，且**不消耗权重字节**。

#### 子方向 D.1：在线边热图 + 引导局部搜索（Guided Local Search, GLS）
- **机制**：维护一个 $N \times N$ 的轻量边惩罚表 `pen[u][v]`（可用 `uint8_t`，仅 250 KB 内存）。每当局部搜索/短退火陷入停滞（当前局部最优 $\pi^*$ 无法被 VND/3-opt/LNS 改进），挑选 $\pi^*$ 中“高风险 / 高成本 / 边际收益差但被反复锁死”的若干条边，按效用函数给 `pen[u][v] += 1`。
- **作用**：在下一轮短 SA 或候选边重排中，使用增强势能 `e_eff(u,v) = e_val(u,v) - lambda_gls * pen[u][v]` 推动搜索跳出当前强盆地；**真实最优解更新依然严格用原始目标 `eval_orig`**。
- **特点**：非常适合 `y8_holdout`、`m15`、`m19` 这类深盆地多模态图，代码量极小（< 50 行）。

#### 子方向 D.2：在线上下文赌博机 / 自适应算子选择（ALNS / UCB）
- **机制**：将 `run_sa` 中的 5 类移动算子（单点、块移、交换、反转、3-cut）以及 `phase_ils` 中的多个模块（`refine_band`、`Rewire`、`lns_supernode`、`lns_merge_dp`、`lns_band_ap`、`lns_gap_insert`、`perturb+SA`）视作多臂赌博机的臂。
- **在线更新**：按**单位毫秒带来的分数净增量**（加滑动指数衰减 $\gamma$）在线更新每个算子的预期回报 $\hat{r}_a$ 与探索项（UCB / Softmax Boltzmann 采样），自动把 4.35 秒向当前实例真正有效的算子倾斜。
- **优势**：无需任何离线训练，直接消除“第 10 族 SA 白跑”、“某些实例某类 LNS 永远 0 贡献”的浪费。

#### 子方向 D.3：在线轻量代理模型（Online Ridge / SGD 边频次与破坏位点预测）
- **机制**：利用搜索过程中产生的精英解池 `el`（以及历史接受的高质量局部最优），在线统计：
  - **共识边频次（Edge Consensus Heatmap）**：哪些边几乎在所有高质量解中共同出现 → 冻结/保护（缩小 LNS 破坏范围，把 `supernode_lns` 的 13 段名额集中在高争议切点上）；
  - **高不确定性切点**：不同精英解分歧最大的位置 → 直接输入给 `get_worst_cuts`、`lns_supernode` 或作为受约束交叉（如 EAX / 增强版 `partition_crossover`）的重点重组区域。

---

### 方向 E：测试时连续松弛与可微优化（Test-Time Differentiable Optimization）

#### 核心思想
将“梯度下降 + 连续表示”直接用于**单个测试实例本身**，无需离线数据集，直接优化当前实例的连续松弛目标。

#### 数学建模（面向 $N=500$ 的稀疏化近似）
1. **软位置松弛（$O(N)$ 变量，极快）**：
   - 给每个节点 $i$ 分配连续位置 $x_i \in [L_i, R_i]$；
   - 二次成本 $\sum_{i,j} O_i p_j^{\text{in}} \mathbf{1}[x_i < x_j]$ 可用光滑 Sigmoid $\sigma\big((x_j - x_i)/\tau\big)$ 近似；
   - 相邻高收益边 $(i, j)$ 对应吸引势能（拉近 $x_j - x_i \approx 1$），DAG 边对应铰链惩罚 $\max(0, x_u - x_v + 1)^2$。
   - 只需在稀疏候选图（$O(NK)$ 边）上跑 30–80 步 Adam / 动量投影梯度下降（退火温度 $\tau$），总耗时可控制在 **20–50 ms** 内，产出新的连续排序先验，用于生成高质量 `phase_ap_bands` 分带或 `frontier_beam` 的引导排序 `guide`。
2. **稀疏 Sinkhorn 双随机热图（$O(NK)$ 边势能）**：
   - 在候选边图上维护对数边概率 $Z_{u,v}$，交替做行/列 Log-Sum-Exp 归一化（Sinkhorn-Knopp 迭代，本质是熵正则化最优传输 / 软 AP），并在每轮叠加预算/成本梯度项，产出平滑的边后验概率矩阵 $P_{u,v}$，比单次硬 AP 解提供更丰富的次优边信息，尤其适合引导束搜索和候选集排序。

---

## 4. 工程落地规范：防过拟合、体积预算与 C++ 固化

### 4.1 严防过拟合的验证协议（所有离线学习方向必过）
由于无法访问 Codeforces 线上 100 组隐藏分布，任何含离线训练参数的模型必须通过三道关：
1. **留一族交叉验证（Leave-One-Family-Out CV）**：
   - 每次将本地生成器中的一整类族（例如所有聚类族、所有紧预算族、所有长链族）完全移出训练集，仅作为测试集评估，确认网络未记住特定生成器指纹。
2. **域随机化训练数据（Domain Randomization）**：
   - 在 `bench/gen.py` 之外，额外构造混合合成生成器（随机叠加不同分布的 $S/R$、不同非对称率、随机图密度、随机窗口宽窄混合、随机预算比例），扩大训练覆盖面。
3. **同机交错 A/B 验收**：
   - 复用 [tmp/v12_tools/ab.py](file:///Users/feifeixiao/Desktop/ICPC/tmp/v12_tools/ab.py) 在 `bench` + `holdout` + `mixed` + **未参与调参的新种子集（`mkfresh.py`）** 上跑多种子交错 A/B。

### 4.2 64 KB 体积预算与合规 C++ 固化方案
- **前提：先做代码瘦身腾出空间**
  - 当前 `solution.cpp` 为 `65,283 B`（CRLF），距上限 `65,536 B` 仅余 `252 B`。
  - 落地任何新方向前，需对 v12 内部现有子模块（例如 `phase_ap_bands` 中部分重复分支、低命中率的 `inits` 构造策略、冗余 LNS 变体）做单模块消融，安全释放 **2–4 KB** 体积。
- **合规权重固化格式**（严格遵循 `AGENTS.md`：纯 ASCII、透明可读、不嵌入混淆/压缩解码块）：
  - 控制离线模型总参数在 **30–200 个**以内；
  - 使用定点量化（`int8_t` + 统一缩放因子）或 3 位有效数字 `float` 常量数组：
    ```cpp
    // 例：16x8 权重层仅 ~500 字节，多行换行遵守单行 <= 280 字符规范
    static const int8_t W1[128] = {
      12, -5, 31, /* ...每行 16-24 个元素... */
    };
    ```
  - 推理函数加 `NOINL` 标记，保持 C++17 标准头文件，每次修改后必须通过：
    1. `python3 bench/compress.py` 双射校验（`Bijection VERIFIED`）且 CRLF 严格 `< 65536 B`；
    2. `AGENTS.md` 第 6 节的 1–3 项检查（可读版与提交版逐字节一致、多标准零警告、UBSan 13 组全通过）。

### 4.3 安全护栏（Hard Guardrails）
- 神经网络输出**只允许输出连续软系数**（如时间占比、边权微调量、算子权重），并全部经 `clamp` 限制在安全边界内；
- **不得**改变 `eval_orig` 复验、`propagate`、Phase 0 可行性修复与 `TIME_LIMIT_SEC=4.35` 硬截止逻辑，确保极端陌生输入下最差也能退化为稳定合法的传统求解器。

---

## 5. 分阶段推进路线图（MVP → 交付）

### Phase 0：基础设施与空间清理（1–2 天）
- [ ] 对 v12 做子模块消融，清理零收益或负收益分支，使 `solution.cpp` CRLF 体积降至 **$\le 62,500\text{ B}$**（腾出约 3 KB 空间）。
- [ ] 搭建离线数据集采集脚本（放在 `tmp/` 下）：自动提取所有用例的无量纲特征向量、SA 过程探针日志，以及长时高精度 Oracle（如 30s 求解器）的近最优解边集。

### Phase 1：低风险快赢——“调度自适应 + 在线逃逸”（优先验证）
- [ ] **实验 1A（方向 D.1 + D.2）**：实现纯在线的 **SA 停滞检测早停 + 自适应算子权重 + 轻量 GLS 边惩罚**，用 `ab.py` 在 `bench / holdout / mixed / fresh` 上与 v12 交错对照。
- [ ] **实验 1B（方向 A）**：基于 Phase 0 特征与探针日志，训练一个 ~100 参数的微型元控制器 MLP，固化进可读版做 **LOFO-CV** 与交错 A/B，对比其与纯在线规则（1A）的收益和泛化稳定性。
- **决策点**：若 1A 与 1B 互补（如离线元控制器做全局时间预算预判 + 在线机制做中后期自适应），则合并；否则只保留新种子集与 LOFO-CV 均更稳的一方。

### Phase 2：突破结构化天花板——“候选集/热图升级”（攻坚 `y8_holdout` 等硬骨头）
- [ ] **实验 2A（方向 B）**：用 Oracle 真边训练 70 参数微型边打分器，先离线评测 **Recall@16 / Recall@40** 相对现行 `rebuild_candidates` 的提升；若 Recall 显著提升，再接入求解器跑交错 A/B。
- [ ] **实验 2B（方向 E）**：在 `tmp/` 中独立验证 Test-Time 稀疏 Sinkhorn / 软位置梯度热图在 `y8_holdout`、`m08`、`m15`、`m20`、`m22` 上的效果；确认 50 ms 内能产出更高分起点或更优束搜索引导后再考虑合入主求解器。

### 最终合入验收标准（Go / No-Go）
满足以下**全部**条件才纳入正式版本（v13）：
1. **泛化过关**：在未参与训练/调参的 `fresh` 新种子集以及 LOFO-CV 留出族上均分为正，且无大面积单族回退；
2. **多集综合提升**：`bench` + `holdout` + `mixed` 多种子交错 A/B 总分净增显著且方差可控；
3. **工程合规**：34/34 + holdout + mixed 全部合法，`maxT <= 4.40 s`，`solution.cpp` CRLF `< 65,536 B`，压缩双射校验与 UBSan 全绿。
