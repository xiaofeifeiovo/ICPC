# Helium Headroom & Structural Diagnosis Report (`tmp/v15/pool`, 48 instances)

## 1. Executive Summary

- **No hidden +0.6/test structural optimum was found in `tmp/v15/pool/`.** Across 48 online-matched instances (`ogen.py`), our rigorous cost-aware assignment upper bound (`UB_ca`), independent optimizer (`hopt`/`hopt2` with Soft-DAG SA, DAG-closure drag moves, exact scattered-subset Slot DP, Parallel Tempering, Ruin-and-Recreate LNS, and Pareto frontier sweeps), and full `v14` (4.35 s) vs `v14_30` (30 s) comparison show:
  - **`v14_30 − v14` over all 48 cases (seed 1): `+1.955` total (`+0.0407 / case`)**, led by **F3 (`+0.1039 / case`)**, **F1q (`+0.0569`)**, **F1s (`+0.0568`)**, F2 (`+0.0253`), and F1 (`+0.0200`).
  - **Warm-started `hopt2` (30–90 s) beats even `v14_30` modestly** (`+0.003` to `+0.092` on 4/6 cases at 90 s and 4/6 top-gap cases at 30 s, staying in the same basin with `shared = 90–99%`), via **Parallel Tempering (`pt`)** and **Ruin-and-Recreate (`lns_rr`)**.
  - **Where the largest `v14 → v14_30/hopt2` gains actually come from (`+0.16` to `+0.33`):** Almost **unchanged Smith inversion rate** (`inv%`) and `C/B`, low edge overlap (`shared = 23–36%`), and **`40–100%+` of the score gain coming from lower risk `E` (`Δ(−0.002E)`)** rather than `Cost/B` or `quality`.
  - **Why the gap to the online leaderboard (~0.6/test, ~15 pts) does not show up in `ogen.py`:** (1) `ogen.py` **understates** online Test 13's conflict (`o1501_34` has `q=0.900, R/e=0.452, edgeGap=+0.036`, whereas online Test 13 has `q=0.68, R/e=0.353`!); (2) `ogen.py` couples DAG/budget more tightly than online (`C/B` mean `0.755` on F1, `0.864` on F1q, `0.775` on F1s, `0.942` on F2, `1.000` on F3 vs online `s6` `0.59–0.72`, `0.80–0.97`, `0.96–1.0`); (3) **we did not find a single case in `tmp/v15/pool` where any cold or frontier-swept optimizer beat `v14_30` by `> 0.10`.**
- **Seven prototypes on a copy of `v14` were A/B tested with `run_pool.py` (≤ 2 workers, 4.35 s):** every single-seed illusion vanished or flipped under multi-seed testing (exact noise floor `rms = 0.0759/case`, `SE_sum_48 = 0.526`). None beat `v14` reliably at 4.35 s.

---

## 2. Family Summary, Rigorous Upper Bounds, and Cost Slack (`summary_48.json`, `bounds.json`)

Rigorous upper bound (`compute_bounds.py`): using exact transitive closure, transitive reduction, propagated windows, forced-order cost lower bound `C_lb = Cs + Σ_{forced} max(0, O_u P_v − O_v P_u)`, and disjoint non-forced adjacent inversion cost `adj_inv(u, v)` inside the assignment relaxation:
`UB_ca = 100 · exp(min_{x0} [ln(x0) − 1 + Q/(U·x0) + AP_feas(S/(U·x0) − 0.002R − adj_inv/B)] − C_lb/B)`.
(Verified 0 violations across all 48 cases.) `Cmin/B` is a heuristic feasible minimum cost from pure-cost local descent starting at `v14`/`v14_30`.

| Fam | n | `v14` sum | `v14_30` sum | `Δ` sum | `Δ`/case | `Cs/B` | `C_lb/B` | `Cmin/B` | `v30 C/B` | `UB_ca`/case | `UB_ca−v30` | `edgeGap` (34-case) |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| F1 | 15 | 600.015 | 600.316 | +0.301 | +0.0200 | 0.664 | 0.681 | 0.726 | 0.755 | 46.05 | 6.03 | 0.0669 |
| F1q | 5 | 101.405 | 101.689 | +0.284 | +0.0569 | 0.691 | 0.721 | 0.780 | 0.864 | 27.98 | 7.64 | 0.2404 |
| F1s | 6 | 206.615 | 206.955 | +0.341 | +0.0568 | 0.657 | 0.678 | 0.725 | 0.775 | 42.02 | 7.53 | 0.1225 |
| F2 | 16 | 523.788 | 524.194 | +0.405 | +0.0253 | 0.875 | 0.897 | 0.921 | 0.942 | 36.34 | 3.58 | 0.0679 |
| F3 | 6 | 174.180 | 174.804 | +0.623 | **+0.1039** | 0.980 | 0.992 | 0.995 | 1.000 | 32.08 | 2.95 | 0.0916 |
| **ALL** | **48** | **1606.003** | **1607.958** | **+1.955** | **+0.0407** | **0.776** | **0.796** | **0.830** | **0.862** | **38.68** | **5.18** | — |

Key takeaway: about **half** of `v30 C/B − C_lb/B` is unreachable DAG-coupled cost (`Cmin/B − C_lb/B`), not wasted budget. On `o1501_01` (`F1 n500`), `Cs/B=0.697, C_lb/B=0.720, Cmin/B=0.800, v14 C/B=0.844`. On `o1501_34` (`F1 corr=0.93`), `Cs/B=0.615, C_lb/B=0.642, Cmin/B=0.714, v14 C/B=0.730`, and `edgeGap = +0.0362` (already very close to the feasible AP relaxation). The largest `edgeGap` values are in **F1q** (`0.240`, `q/qAP=0.772`) and **F1s** (`0.123`, `q/qAP=0.866`).

---

## 3. Independent Optimizers (`hopt.cpp`, `hopt2.cpp`) & Pareto Frontier

- **`hopt.cpp` (v1):** Soft-DAG + soft-window + soft-budget SA with penalty oscillation, feasible DAG-closure drag moves (`anc`/`desc_`), full-objective Ruin-and-Recreate LNS (`k = 8..64`), exhaustive Or-opt (len 1..6), segment swap, 2-opt, and elite path relinking. Verified exact against `./local_scorer`. Cold 30 s runs trailed `v14` (`o1501_39`: `30.980` vs `31.131`; `o1501_01`: `36.465` vs `37.462`) because soft-DAG penalty oscillation wastes time rebuilding feasibility and `std::log` slows inner loops.
- **`hopt2.cpp` (v2):** Fast table-log Metropolis + Taylor `log(Q+G)` + auto-calibrated `T`, **Exact Scattered-Subset Slot DP** (`O(k² · 2^k)` for arbitrary non-contiguous `k ≤ 12` slots, exact wrt cost/gain/risk/DAG/windows), **6-replica Parallel Tempering** (cold→hot + 1 soft-DAG replica), DAG-closure drag moves, and Ruin-and-Recreate LNS.
- **Pareto frontier sweeps (`frontier_4.json` + independent cold `w_cost/w_risk` sweep):**
  - On `o1501_01` (`F1 n500`) and `o1501_34` (`F1 corr=0.93`), sweeping `w_cost ∈ {0, 0.35, 0.7, 1.0, 1.35, 2.0, 4.0, 8.0, 16.0}` and `w_risk ∈ {0, 0.25, 1.0, 2.0, 4.0}` **found no hidden higher-scoring trade-off region**:
    - `o1501_34` (`corr=0.93`): best cold frontier was `wc=4.0, wr=1.0` (`27.398`, `cb=0.7223, q=0.8771, r=0.4422`), still below `v14` (`27.647`) and `v14_30` (`27.677`). Setting `wr=0` drops to `23.966` (`q=0.963, r=0.643`); `wr=2` drops to `22.541` (`q=0.589, r=0.214`).
    - `o1501_01` (`F1 n500`): best cold frontier was `wc=2.0, wr=1.0` (`36.242`, `cb=0.8608`), below `v14` (`37.577`) and `hopt2` 90 s warm (`37.585`).
    - `o1501_24` (`F1q n123`): best cold frontier `wc=2.0, wr=1.0` (`12.955`, `cb=0.9757`) vs `v14_30` (`13.018`, `cb=0.9722`).

### `v14` 6-seed spread (`v14_6seed.json`, 4.35 s, seeds 1..6)

| Case | Fam | Mean | Std | Min .. Max (spread) | `v14_30` (s1) | `hopt2` best |
|---|---|---:|---:|---|---:|---:|
| `o1501_00` | F1 n261 | 41.9840 | 0.0511 | 41.944 .. 42.051 (0.107) | 41.9857 | 42.0078 (30s) |
| `o1501_01` | F1 n500 | 37.4412 | 0.0659 | 37.372 .. 37.535 (0.162) | 37.5282 | **37.5845** (90s) |
| `o1501_24` | F1q n123 | 12.8891 | 0.0599 | 12.857 .. 13.010 (0.153) | **13.0175** | 13.0175 (90s) |
| `o1501_25` | F1q n484 | 20.4064 | 0.0527 | 20.313 .. 20.461 (0.148) | **20.5067** | 20.5067 (30s) |
| `o1501_34` | F1 corr n500 | 27.6371 | 0.0177 | 27.616 .. 27.664 (0.048) | **27.6772** | 27.6772 (90s) |
| `o1501_39` | F1s n389 | 31.2066 | **0.1004** | 31.087 .. 31.335 (0.248) | 31.1145 | 31.1821 (30s w/v30) |
| `o1501_43` | F3 n500 | 30.2890 | **0.0950** | 30.122 .. 30.369 (0.248) | 30.4155 | **30.4402** (90s) / **30.5065** (30s)* |
| `o1501_45` | F1 n500 | 41.7349 | 0.0647 | 41.606 .. 41.785 (0.179) | 41.5181 | 41.6873 (90s w/v14) |

\*In the earlier `hopt2_warm30.log` snapshot, `o1501_43` warm-started from an earlier `v14_30` run (`30.5031`) and climbed to `30.5065`; the final `out_headroom` `v14_30` output was `30.4155` and `hopt2` 90 s climbed to `30.4402` (`+0.0247`).

---

## 4. Per-Instance Score & Structural Decomposition (Gaps > 0.05 vs `v14`)

From `res_hopt2_top6.json` (top `v14_30 − v14` cases + 30 s warm `hopt2`) and `res_hopt2_warm90.json` (90 s warm `hopt2`). `sh` = fraction of shared directed adjacent edges vs `v14`; `dQ = Δln(qual)`, `dC = Δ(−Cost/B)`, `dR = Δ(−0.002E)`; `inv` = Smith-order inversion rate.

| Case | Fam | `v14` | `v14_30` | `hopt2` | `Δ` vs `v14` | `Δ` vs warm | `sh` | `dQ` | `dC` | `dR` | `inv%` | Winner |
|---|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---|---|
| `o1501_46` | F1q n400 | 33.3842 | 33.7100 | **33.7132** | **+0.3290** | +0.0032 | 77.7% | +0.0041 | +0.0017 | **+0.0040** | 13.4→13.3 | `pt` |
| `o1501_31` | F3 n500 | 30.4706 | 30.7350 | **30.7506** | **+0.2800** | +0.0156 | 36.1% | +0.0054 | −0.0001 | **+0.0038** | 6.1→6.1 | `pt` |
| `o1501_09` | F1s n400 | 44.7618 | 44.9943 | 44.9943 | **+0.2326** | +0.0000 | 30.3% | −0.0003 | −0.0016 | **+0.0071** | 14.1→14.1 | `warm` |
| `o1501_36` | F1 n484 | 40.5411 | 40.7282 | 40.7282 | **+0.1871** | +0.0000 | 23.0% | +0.0001 | +0.0004 | **+0.0041** | 13.4→13.4 | `warm` |
| `o1501_44` | F3 n452 | 28.8480 | 29.0003 | **29.0135** | **+0.1655** | +0.0132 | 36.1% | −0.0046 | +0.0000 | **+0.0103** | 5.7→5.7 | `lns_rr` |
| `o1501_24` | F1q n123 | 12.8687 | 13.0175 | 13.0175 | **+0.1488** | +0.0000 | 46.7% | **+0.0229** | −0.0145 | +0.0031 | 29.8→30.6 | `warm` |
| `o1501_45` | F1 n500 | 41.5951 | 41.5181 | **41.6873** | **+0.0922** | **+0.0922** | 92.2% | +0.0012 | +0.0013 | −0.0004 | 22.9→22.8 | `pt` (90s) |
| `o1501_43` | F3 n500 | 30.3670 | 30.4155 | **30.4402** | **+0.0732** | +0.0247 | 32.5% | +0.0030 | −0.0000 | −0.0006 | 6.3→6.2 | `pt` (90s) |
| `o1501_34` | F1 corr | 27.6468 | 27.6772 | 27.6772 | +0.0304 | +0.0000 | 34.5% | +0.0010 | +0.0010 | −0.0009 | 18.3→18.2 | `warm` (90s) |
| `o1501_39` | F1s n389 | 31.1185 | 31.1145 | **31.1328** | +0.0143 | +0.0143 | 91.2% | −0.0017 | −0.0000 | +0.0022 | 16.8→16.9 | `pt` (90s) |
| `o1501_01` | F1 n500 | 37.5771 | 37.5282 | **37.5845** | +0.0074 | +0.0074 | 97.6% | +0.0003 | +0.0007 | −0.0007 | 18.9→18.8 | `pt` (90s) |

**What structurally differs:** On `o1501_09` (`R/e: 0.1333→0.1245, ΔE=−3.54`), `o1501_36` (`0.0790→0.0747, ΔE=−2.07`), `o1501_44` (`0.1457→0.1342, ΔE=−5.16`), `o1501_31` (`0.0978→0.0939, ΔE=−1.90`), and `o1501_46` (`0.1978→0.1928, ΔE=−2.00`), the better solution sits at **almost the exact same Smith inversion rate and `C/B`**, replacing ~65% of adjacent edges to achieve **lower risk `E`** (and on `o1501_44`, deliberately trading quality `-0.0046` down to gain `+0.0103` in risk!). Only `o1501_24` (F1q sparse, `Q=0`) genuinely moves further from Smith order (`inv: 29.8%→30.6%`, spending `+0.0145` budget to gain `+0.0229` in `ln(q)`).

---

## 5. Diagnosed `v14` Findings & Prototype A/B Results (`run_pool.py`, 4.35 s, ≤ 2 workers)

### Diagnostics from tracing `v14` (`v14_trace10` / `v14_trace30` + `symcheck`)
1. **`sym_ratio` dilution by `R` noise on large-`N` `F1s`:** `v14` computes `sym_ratio` on `e_val = α·S − 2e−6·R`. Because `α ∝ 1/N` while `2e−6·R` is `O(1)`, 100%-symmetric `F1s` (`corr(S_ij, S_ji) = +1.000`) collapses from `sym_ratio = 0.809` at `N=123` to **`0.296` (`o1501_39`, `N=389`) and `0.281` (`o1501_20`, `N=500`)** — disabling reversals in `run_sa` (`<0.35`), `run_cand_3opt`, and `run_vnd` (`<0.45`)!
2. **`big_sa` stalls on some `F1` cases while starving `refine_band`/`ILS`:** On `o1501_01` and `o1501_45`, `big_sa` ran 2.38 s (`1.46→3.84 s`) with **`+0.0000`** gain after the thermostat fired (`acc = 0.014–0.015 → T0 *= 1.65`), leaving only `~0.51 s` for ILS. Meanwhile in 30 s traces, `REFINE_BAND rd=6` (`pass=1, rev=true`) gave **`+0.0402`** on `o1501_43` (F3), `ILS_SA(k=0, ps=0)` + `ILS_LNS` gave `+0.167` on `o1501_45`, and `ILS_SA(k=0, ps=4..9)` gave `+0.155` on `o1501_24`.

### Interleaved A/B Results on `tmp/v15/pool` (all on copies inside `tmp/v15/helium/proto/`)

1. **48-case screen, seed 1 (`ab_screen_48.json`, 288 runs, 0 invalid, maxT 4.68 s):**
   Noise floor measured between identical code paths (`base` vs `p1_symS` on the 42 non-`F1s` cases): `rms = 0.0759/case`, `SE_sum_48 = 0.526`.

   | Config | Change vs `v14_base` | F1 (15) | F1q (5) | F1s (6) | F2 (16) | F3 (6) | **ALL (48)** |
   |---|---|---:|---:|---:|---:|---:|---:|
   | `p1_symS` | `sym_ratio` from `S_mat`; keep `u=2.38` on `!no_constraints` | −0.109 | +0.045 | **+0.401** | −0.067 | −0.019 | **+0.250** |
   | `p2_rb_ils` | `big_sa` 1.65 s / 60% rem; `refine_band` at `rd=1,3,5,7` | **−0.961** | −0.067 | +0.130 | +0.110 | **+0.213** | −0.575 |
   | `p3_nothermo` | Disable v14 thermostat (`td = true`) | −0.409 | −0.113 | +0.333 | −0.159 | +0.124 | −0.225 |
   | `p4_drag` | Add DAG-closure drag move in `run_sa` (wt 140) | −0.378 | −0.052 | +0.267 | −0.152 | −0.017 | −0.332 |
   | `p5_locrot` | Local block rotation share `52% → 24%` (`r >= 76`) | −0.457 | +0.237 | +0.270 | −0.396 | −0.035 | −0.380 |

2. **Multi-seed confirmations (`ab_f1s_5s.json`, `ab_f3_4s.json`, `ab_pt2_48.json`):**
   - **`p1_symS` on F1s (6 cases × 5 seeds = 60 runs, maxT 4.43 s):** **`−0.013` total** (flat mean; every case within 1 SE), though it sharply lowered variance on 4/6 cases (`o1501_09`: `std 0.021→0.000`; `o1501_14`: `0.113→0.073`; `o1501_28`: `0.116→0.044`; `o1501_39`: `0.123→0.066`).
   - **`p6_sym_f23rb` (`p1_symS` + shorter `big_sa` 1.65 s & early `refine_band` only on tight/constrained F2/F3) on F3 (6 cases × 4 seeds = 48 runs, maxT 5.34 s):** **`−0.036` total** (flat; `refine_band` also caused a 5.34 s overrun past TL!).
   - **`p7_pt2` (2-replica Parallel Tempering inside `big_sa`, `0.38→0.14` cold & `1.05→0.38` hot, 16 slices) on ALL 48 cases × 2 seeds (192 runs, maxT 4.51 s):** **`−1.469` total** (F1 `−0.589`, F1q `−0.602`, F1s `−0.081`, F2 `+0.091`, F3 `−0.289`). Splitting 2.38 s across 2 replicas starved each chain to 1.19 s (echoing AGENTS.md §5).

---

## 6. Concrete, Testable Proposals for `solution_readable.cpp` (with Honest Expected Gain)

1. **Test `refine_band(pass=1, rev=true)` earlier without shortening `big_sa` on F1 (or speed up `run_sa` so more ILS rounds fit in 4.35 s).**
   - *Evidence:* `v14_30 − v14` is largest on **F3 (`+0.1039/case`)**, where `big_sa` ends at `t=3.83 s` so `REFINE_BAND rd=6` (`rev=true`, `+0.0402` on `o1501_43`) and `rd=14` never run at 4.35 s. Shrinking `big_sa` hurt F1 (`−0.961`) and gave `−0.036` on 4-seed F3 when `refine_band` overran.
   - *Testable change:* On `phase_ils:2720`, keep `big_sa = 2.38 s`, keep `TL`-guarded `cap_add(tcap, 0.26)`, and swap the order to try **`pass=1` (reverse DP band, `rev=true`) on `rd=2`** or run `refine_band` only when remaining time `≥ 0.35 s`. *Expected gain:* modest (`+0.00` to `+0.03`/case on F3/F2, risk-free on F1).
2. **Do NOT replace `big_sa` with 2-replica PT, do NOT disable the thermostat or local rotations, and do NOT add drag moves in `run_sa`:** all four regressed clearly (`−1.469`, `−0.225`, `−0.380`, `−0.332`). If testing `p1_symS` (`sym_ratio` from `S_mat`, `phase_ils:2702` keeping `h=false` when `!no_constraints`), expect **near-zero mean gain (`−0.013` on 5-seed F1s)** but ~35–60% lower variance on large-`N` symmetric instances (`F1s`, online tests 6 & 19).
3. **Prioritize refining the online-generator model for Test 13 (`corr(S, R)`) and Test 6/19 (`F1s`) before tuning solver weights further:**
   - Online Test 13 has `q = 0.68, R/e = 0.353, C/B = 0.635`, while `ogen.py`'s `o1501_34` has `q = 0.900, R/e = 0.452, C/B = 0.730, edgeGap = +0.036`. On `o1501_34`, `v14` is already within ~`0.03` of `v14_30` and `hopt2` 90 s.
   - *Testable change once a tighter Test-13 / F1s replica exists:* try **risk-focused Ruin-and-Recreate / `lns_rr` polish** (which improved `o1501_44` by cutting `ΔE = −5.16` and beat `v14` on `o1501_34`, `o1501_20`, `o1501_40`, `o1501_43`) in `phase_ils` during the final `0.5 s` rather than inside `big_sa`.

---

## 7. Files Produced in `tmp/v15/helium/`

- Sources: `hopt.cpp`, `hopt2.cpp`, `mincost.cpp`, `proto/*.cpp` (`v14_base`, `p1_symS`, `p2_rb_ils`, `p3_nothermo`, `p4_drag`, `p5_locrot`, `p6_sym_f23rb`, `p7_pt2`, `v14_trace`, `v14_trace2`, `symcheck`).
- Scripts: `compute_bounds.py`, `decomp.py`, `run_hopt_suite.py`.
- Data JSON: `bounds.json`, `summary_48.json`, `frontier_4.json`, `v14_6seed.json`, `res_hopt2_top6.json`, `res_hopt2_warm90.json`, `ab_screen_48.json`, `ab_f1s_5s.json`, `ab_f3_4s.json`, `ab_pt2_48.json`.
- Report: `REPORT.md`.
