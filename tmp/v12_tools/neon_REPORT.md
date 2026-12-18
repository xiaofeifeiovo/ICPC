# Independent Memetic Oracle Research Report (Codeforces 2291A)

## 1. Objective & Oracle Design

To investigate whether substantially better solutions exist beyond the stagnation basin of our current 4.35 s single-trajectory solver (`/Users/feifeixiao/Desktop/ICPC/solution`), we built an independent single-threaded C++17 **Memetic Algorithm (population-based evolutionary search + fast VND)** in [`oracle.cpp`](/Users/feifeixiao/Desktop/ICPC/tmp/neon/oracle.cpp), with zero shared code from `solution_readable.cpp` and no Simulated Annealing or beam search.

### Key Architectural Components
1. **Diverse Pareto-Frontier Population (`POP_SIZE = 24..32`)**
   - Initialized via DAG + Earliest-Deadline-First (EDF) topological constructions spanning pure Sidney/Smith cost minimization, balanced `(Gain, Risk, Cost)` trade-offs, and pure ATSP gain-risk maximization.
   - Diversity preserved by **directed edge distance** `d(A, B) = (N - 1) - |E_A ∩ E_B|` with crowding replacement (`min_dist = max(3, N/35)`).
2. **Three Structural Crossover Operators + Diversification**
   - **`PR` (Directed Path Relinking)**: Walks feasibly from elite parent `A` toward elite parent `B` using O(1)-checked Or-opt block moves (moving maximal `B`-aligned subpaths) and swaps that strictly introduce missing `B`-edges; selects the best intermediate solution at distance `[20%, 80%]` from both parents and polishes it with VND.
   - **`EAX` (Sentinel-Node Directed Path Edge Assembly Crossover)**: Adds a dummy sentinel node `N` (`tail -> N -> head`) so both parent paths become directed Hamiltonian cycles on `N+1` vertices, guaranteeing an exact 100% degree-preserving decomposition of `E_A △ E_B` into pure alternating AB-cycles. Applies Single / Greedy / Position-Block cycle subsets, then merges subtours via cost-aware 2-edge splicing (unconstrained) or EAX-edge-guided EDF reconstruction (constrained), followed by VND.
   - **`EUX` (Edge-Union Constructive Crossover)**: EDF topological reconstruction strongly biasing `E_A ∩ E_B` and `E_A ∪ E_B` with blended parent positions.
   - **`perturb`**: Double-bridge 4-opt kicks (unconstrained), worst-edge ruin-and-optimal-reinsert (DAG/unconstrained), and random feasible Or-opt kicks (windowed).
3. **High-Throughput Local Search (`VND`, ~100–200M moves/sec on N=500)**
   - **O(1) exact cost deltas** via prefix sums of `O` and `Pin` (`Oy*Px - Ox*Py` for Or-opt; exact 3-block formula for swaps and block swaps).
   - **O(1) DAG & window early-termination** using 512-bit transitive-closure bitsets (`desc_bits`, `anc_bits`) and running slack bounds.
   - **2-cycle linearized inner-loop screening** (`dG/(Q+G) - 0.002*dE - dC/B`), invoking `std::log` only on near-improving candidates (~5–8x speedup).
   - Neighborhoods: `vnd_oropt` (len 1..8), `vnd_swap` (all feasible pairs), `vnd_cand_3opt` (arbitrary-length non-reversing 3-opt guided by cost-aware `top_in`/`top_out` candidate lists), `vnd_block_swap` (`k1,k2 ∈ {1,2,3}`), `vnd_window_dp` (exact W=9 sliding-window bitmask DP), and `vnd_indep_assign` (exact K=24 non-adjacent DAG-independent-set Hungarian assignment).

---

## 2. Experimental Results (17 Instances, 60 s Cold & 60 s Warm)

Every output below was verified with `/Users/feifeixiao/Desktop/ICPC/local_scorer`: **17/17 `valid: yes`** for Baseline, **17/17 `valid: yes`** for Oracle Cold (60 s), and **17/17 `valid: yes`** for Oracle Warm (60 s, initialized from Baseline output). Runs used `g++ -O2 -std=c++17` on macOS arm64 with at most 4 parallel workers.

| Instance | N | M | Win | Base (4.35 s) | Oracle Cold (60 s) | Δ Cold | Oracle Warm (60 s) | Δ Warm | Primary Warm Gain Source |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---|
| `06_med_n100_balanced` | 100 | 200 | 100 | 35.016413 | 35.016413 | +0.0000 | 35.016413 | +0.0000 | (exact tie; likely optimal) |
| `07_med_n200_balanced` | 200 | 600 | 200 | 34.437485 | 34.246594 | -0.1909 | 34.440068 | **+0.0026** | `pr` (+0.0026) |
| `10_gain_clustered_roles` | 500 | 0 | 0 | 77.997229 | 78.068294 | **+0.0711** | 78.193155 | **+0.1959** | `pr` (+0.1104), `eax` (+0.0679), `perturb` (+0.0091) |
| `20_cost_vs_gain_conflict` | 500 | 0 | 0 | 36.693198 | 36.619460 | -0.0737 | 36.751833 | **+0.0586** | `pr` (+0.0455), `eax` (+0.0093), `oropt` (+0.0031) |
| `21_cost_vs_all_unif` | 500 | 0 | 0 | 34.249892 | 33.827376 | -0.4225 | 34.278736 | **+0.0288** | `pr` (+0.0288) |
| `26_dag_layered_pipeline` | 500 | 5000 | 0 | 34.333860 | 34.324103 | -0.0098 | 34.343533 | **+0.0097** | `pr` (+0.0074), `eax` (+0.0023) |
| `27_dag_long_chains` | 500 | 475 | 0 | 27.352985 | 26.599913 | -0.7531 | 27.424191 | **+0.0712** | `pr` (+0.0594), `eax` (+0.0118) |
| `28_dag_max_m5000_sparse_s` | 500 | 5000 | 500 | 12.116468 | 12.010483 | -0.1060 | 12.130506 | **+0.0140** | `eax` (+0.0118), `pr` (+0.0017), `perturb` (+0.0005) |
| `31_all3_balanced_n500_a` | 500 | 1000 | 500 | 33.632024 | 33.217709 | -0.4143 | 33.634689 | **+0.0027** | `pr` (+0.0022), `eax` (+0.0004) |
| `32_all3_balanced_n500_b` | 500 | 5000 | 307 | 26.052407 | 25.957925 | -0.0945 | 26.052407 | +0.0000 | (no improvement found) |
| `m08` | 450 | 112 | 0 | 48.249473 | **48.472351** | **+0.2229** | 48.390468 | **+0.1410** | `pr` (+0.1124), `eax` (+0.0131), `perturb` (+0.0075) |
| `m12` | 400 | 800 | 0 | 32.546066 | 32.463174 | -0.0829 | 32.794100 | **+0.2480** | `pr` (+0.1813), `perturb` (+0.0362), `eax` (+0.0291) |
| `m17` | 400 | 133 | 0 | 30.215471 | 30.495338 | **+0.2799** | 30.595603 | **+0.3801** | `pr` (+0.2480), `eax` (+0.1104), `perturb` (+0.0217) |
| `m18` | 450 | 0 | 0 | 51.432554 | 51.468988 | **+0.0364** | 51.563295 | **+0.1307** | `pr` (+0.0800), `eax` (+0.0508) |
| `m22` | 400 | 200 | 0 | 42.295074 | **43.140976** | **+0.8459** | 42.927327 | **+0.6323** | `pr` (+0.4107), `oropt` (+0.0792), `perturb` (+0.0573) |
| `y4_holdout` | 320 | 430 | 320 | 33.762383 | 33.415169 | -0.3472 | 33.810954 | **+0.0486** | `pr` (+0.0334), `perturb` (+0.0152) |
| `y8_holdout` | 320 | 200 | 0 | 88.075936 | 88.392407 | **+0.3165** | 88.586219 | **+0.5103** | `perturb` (+0.2691), `pr` (+0.2183), `eax` (+0.0229) |
| **TOTAL (17 instances)** | | | | **678.4589** | **677.7367** | **-0.7222** | **680.9335** | **+2.4746** | **Best-of-all: 681.2290 (+2.7701)** |

### Warm-Start Improvement Timeline
Even within the first few seconds on top of the 4.35 s baseline (including ~1 s to seed the population), the memetic search steadily escapes the baseline's basin without stagnating:
- **@ 2 s**: `+0.2794` pts (e.g. `m22` +0.1315, `m12` +0.0732, `y8_holdout` +0.0452, `27_dag_long_chains` +0.0214)
- **@ 5 s**: `+0.5751` pts
- **@ 15 s**: `+0.9794` pts
- **@ 60 s**: `+2.4746` pts (still actively improving between 15 s and 60 s!)

---

## 3. Operator Attribution & Algorithmic Insights

### Aggregate Warm Gain Above Baseline (`+2.4746 pts` total)
| Operator | Total Warm Gain (pts) | Share of Gain | Instances Improved | Notes |
|---|---:|---:|---:|---|
| **`pr` (Directed Path Relinking + VND)** | **+1.5421** | **62.3%** | **15 / 15** | By far the #1 basin-escaping mechanism across *every* instance family (unconstrained, DAG, and windowed). |
| **`perturb` (Ruin-Reinsert / Double-Bridge + VND)** | **+0.4169** | **16.8%** | **9 / 15** | Largest single gain on `y8_holdout` (+0.2691); worst-edge ruin-and-optimal-reinsert is strong on loose/moderate-cost DAGs. |
| **`eax` (Sentinel-Node Directed EAX + VND)** | **+0.3625** | **14.6%** | **12 / 15** | Strongest on ATSP-heavy / moderate-DAG instances (`m17` +0.1104, `10_gain` +0.0679, `m18` +0.0508, `28_dag` +0.0118). |
| **`oropt` + `3opt` (direct VND on warm init)** | **+0.1365** | **5.5%** | **2 / 15** | Almost entirely `m22` (+0.1315), showing baseline had not even reached a 3-opt optimum there. |
| **`dp` / `eux` / `bswap` / `assign`** | **+0.0166** | **0.7%** | **3 / 15** | Negligible warm gain. In particular, `vnd_indep_assign` (K=24 Hungarian) gave **0.0000** warm and 0.0195 cold, independently confirming it is low-yield. |

### Key Scientific Findings
1. **Substantially better solutions DO exist (+2.77 pts across 17 instances, up to +0.85 pts on a single instance).**
   - The biggest headroom (`+0.13` to `+0.85` pts/instance) is on **unwindowed, moderate-cost / ATSP-heavy / sparse-to-medium DAG** instances (`m22`, `y8_holdout`, `m17`, `m12`, `m08`, `10_gain_clustered_roles`, `m18`).
   - On `m08` (+0.223 cold vs +0.141 warm) and `m22` (+0.846 cold vs +0.632 warm), **Cold 60 s beat Warm 60 s**. Comparing costs reveals *why*:
     - `m08`: Baseline `cost = 8.460T` vs Cold `cost = 8.132T` (-327B cost, +0.223 pts).
     - `m22`: Baseline `cost = 6.780T` vs Cold `cost = 6.587T` (-193B cost, +0.846 pts).
     - `m17`: Baseline `cost = 5.462T` vs Cold `cost = 5.346T` (-116B cost, +0.280 pts).
     - The single-trajectory baseline locked into a **high-cost / high-gain basin** and could not re-trade Cost vs Gain globally. A population spanning the Cost–Gain Pareto frontier recombined low-cost and high-gain individuals via `PR` and `EAX` to jump into a strictly superior trade-off basin.
2. **Where the baseline is already strong (and why Cold trailed there):**
   - On tight-budget long chains (`27_dag_long_chains`, cold -0.753) and tightly windowed instances (`07_med`, `31_all3`, `y4_holdout`), the baseline's Sidney decomposition and beam search give a much stronger starting basin than simple greedy EDF construction. Yet **Warm PR + EAX still improved `27_dag_long_chains` by +0.0712 and `y4_holdout` by +0.0486**!
   - On `06_med_n100_balanced`, both baseline and cold oracle converged to the exact same `35.0164130226` (within 1.5 s cold), suggesting it is optimal or near-optimal.

---

## 4. What Is Worth Porting Into a 4.35 s Solver?

Yes — **two compact, high-ROI ideas** look very worth porting into the 4.35 s solver (keeping the ~480 B CRLF size budget in mind, or replacing lower-ROI code):

1. **Mini-Elite Archive (4–6 diverse solutions) + Directed Path Relinking (`PR`)** *(Highest ROI — 62% of all warm gains)*
   - Instead of throwing away non-best local optima from multi-start / AP / SA / LNS restarts, keep a tiny elite pool of 4–6 **edge-diverse** feasible local optima (spanning slightly different Cost/Gain regimes).
   - Periodically (e.g., on SA/ILS stagnation, or in the final 1.0–1.5 s), run **Directed Path Relinking** between `best_pi` and a diverse elite `B`: greedily apply O(1)-checked Or-opt block moves (moving maximal `B`-aligned blocks) and swaps to introduce missing `B`-edges, pick the best intermediate point, and polish with existing VND/3-opt.
   - **Why it fits 4.35 s**: PR reuses the solver's existing O(1) Or-opt/Swap delta and DAG/window checks, costs only ~5–20 ms per call, works identically on unconstrained, DAG, and windowed instances, and is the single strongest basin-escaping operator we observed.
2. **Cost-Aware Candidate Lists + Worst-Edge Ruin-and-Optimal-Reinsert** *(Medium-High ROI)*
   - Ranking candidate neighbors by a union of pure `S - rw*R` and Smith-rank-compatible `S - rw*R - c*|rank(u)-rank(v)|` prevented wasted 3-opt checks on cost-infeasible edges.
   - For unwindowed instances (`!has_win`), removing `K = 10..20` worst-incident-edge nodes and reinserting each at its exact best feasible position (`O(K*N)` = ~0.1 ms) gave `+0.269` on `y8_holdout` and consistent gains on `m12/m17/m22`.
3. **What NOT to port**:
   - **K-Slot Independent-Set Hungarian (`vnd_indep_assign`)**: `0.0000` warm gain.
   - **Edge-Union Constructive Crossover (`EUX`)**: `<0.01` total gain; rebuilding from scratch destroys too much structure compared to `PR` and `EAX`.
   - **Full Sentinel-Node EAX**: Useful (+0.3625 warm), especially on ATSP-heavy instances, but noticeably more code-heavy than `PR` for ~1/4 the warm gain — only worth considering if byte budget permits after `PR`.
