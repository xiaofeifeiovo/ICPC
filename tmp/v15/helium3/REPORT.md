# helium3 Research Report — Structurally New Ideas for CF 2291A (v15 Baseline)

**Machine**: macOS arm64 (Apple M5, 10 CPUs, 64 KB L1D, 6 MB L2), Apple Clang, Python 3 + NumPy/SciPy.
**Baseline**: copy of `tmp/v15/bin/v15.cpp` (verified byte-identical to `solution_readable.cpp` when the `SEED` hook is reverted; `solution.cpp` = 64,850 B LF / 65,393 B CRLF / 543 lines, SHA-256 `87182d3ab57046dc32824c0135efd03e72749ef34de6a83118d5bf567b341a6f`).
**Time budget**: default `TIME_LIMIT_SEC=4.35`, interleaved A/B via `tmp/v15/run_pool.py --workers 2`, summarized with `tmp/v15/exp/abstat.py` (with case-level paired SEs also checked where combined across runs).

---

## Executive Summary

We investigated 5 structurally distinct directions against v15, starting with structural diagnostics and generous-time ceiling tests before running 4.35 s interleaved A/B experiments:

1. **Hot-path SA speedup (`spdlite` / `cand_spdlite_nw.cpp`) — WINNER, PASSED HOLDOUT (`+2.65 se`)**: Three exact, zero-memory, zero-bias changes in `run_sa`/`State` raise big-SA throughput by **+20% to +35%** across every online family (F1, F1s, F1q, F3):
   - **Recommended primary submission**: [`cand_spdlite_nw.cpp`](file:///Users/feifeixiao/Desktop/ICPC/tmp/v15/helium3/cand_spdlite_nw.cpp) (source: [`cand_spdlite_nw_readable.cpp`](file:///Users/feifeixiao/Desktop/ICPC/tmp/v15/helium3/cand_spdlite_nw_readable.cpp)) — **64,874 B LF / 65,422 B CRLF / 548 lines** (`+29 B` vs v15, `113 B` room under 65,536 B), SHA-256 `2af654d0de8276f0b976bb472a6769db29dcb28cce46bc5155e8605cf746fc01`, bijection verified. It guards `LAZY_DRG` with `&& no_win`, making it **behavior-identical to `cand_spdlite` on all windowed instances** (all 25 online tests, `pool`, `pool_h`, `spool2`, `cpool`) while eliminating the `no_win` chain-DAG regression seen on `27_dag_long_chains` and `h2017c27_alt`.
   - **Alternative (literal holdout build)**: [`cand_spdlite.cpp`](file:///Users/feifeixiao/Desktop/ICPC/tmp/v15/helium3/cand_spdlite.cpp) (source: [`cand_spdlite_readable.cpp`](file:///Users/feifeixiao/Desktop/ICPC/tmp/v15/helium3/cand_spdlite_readable.cpp)) — **64,809 B LF / 65,351 B CRLF / 542 lines** (`-42 B` vs v15), SHA-256 `db5fd38ec4cede0baa210373f16878bd6dd0fa883071ddf326741568960f42ef`, bijection verified.
   - **Key results** (all `abstat.py` SE unless noted; 0 invalid across all runs):
     - `pool` (48 cases × 4 seeds 21–24): **+0.745** (se 0.294, **+2.53 se**, W/L 22/17; case-level se 0.334).
     - `spool2` (16 sparse cases × 6 seeds 21–26): **+0.601** (se 0.327, W/L 13/3; `sp10` +0.493, `ssq` +0.108).
     - `cpool` `cn10q` (2 cases × 4 seeds 21–24): **+0.034** (se 0.017, W/L 2/0, `+0.0168/case`).
     - **Untouched holdout `pool_h`** (48 cases × 2 fresh seeds 31–32): **+1.302** (se 0.491, **+2.65 se**, W/L 23/14; case-level se 0.505, **+2.58 se**).
   - **Expected online gain over v15**: **~+0.38 to +0.43** per 25 preliminary tests (**~+1.5 to +1.7** per 100 final tests), concentrated in **F1q (tests 10, 23: ~+0.12 to +0.16 combined)** and **F1 (tests 1, 2, 11, 14, 15, 24: ~+0.12 combined)**. That matches the ~±0.4 single-submission online noise floor, so decisions should rely on the local holdout rather than a single online run; faster SA also provides insurance against CPU-stalled tests.
2. **Multi-arc / cost-guided moves** (Ideas 2 & 5): Every move/bias variant that made proposals greedier or disturbed detailed balance hurt sparse-gain instances (`dblgap -3.557`, `c3close -2.852`, `smeet -0.555`, `blk4 -0.419`, `spair -0.345`, `phicut -0.264`). Dropping `c3cut` also hurt (`noc3 -0.366`).
3. **Population / EAX / Edge-union recombination** (Idea 3): Common prefix/interval cuts between distinct converged tours are almost always trivial (`pcut=1`, `icut=1`). Single feasible improving AB-cycles = `+0.000` on 14/14 pairs; 2–3-parent edge-union SA gained `+0.0132` on 1/8 cases and `+0.0000` on 7/8.
4. **Cost-structure separability & IS-Hungarian** (Idea 4): Linear-ordering excess `(C - Cs)/B` is ~99% separable into a unary node-position potential `phi(u, k) = f_smith(u, k) - f_smith(u, srk[u])` (swap `corr = 0.9960–1.0000`), and adjacent inversions are only ~1.2–2.8% of `(C - Cs)/B`. However, exhaustive Independent-Slot Hungarian with `phi` found **0 feasible improvements** across all 13 converged outputs.
5. **Adaptive annealing schedules / RTR / LNS** (Idea 5): `lam_1` (-0.272), `lam_50` (kept T ~4× too hot), `tsa125` (slow `pow`, worse on smoke test), `rtr` (+0.086), and `lnsrr` (-0.020) all failed to beat v15.

**Why the ~15-point online gap remains unclosed by local neighborhood edits**: Post-hoc ceiling tests (`ceil_moves.cpp`, `ceil_ishung.py`, `ceil_eax.py`, `ceil_eax_cpp.cpp`) prove that converged v14/v15 tours are already strict local optima of 2-opt, exhaustive 3-opt shift, candidate+small 4-cut block swap, 4M-node 5/7-cut Rewire, and 174–250-slot IS-Hungarian.

---

## Structural Diagnostics (Before Designing Ideas)

Scripts: `diag_outputs.py`, `diag_struct.py`, `diag_sp10.py`, `diag_phi.py`, `diag_sym_cands.py`.

- **Smith displacement & candidate recall** (`v14` vs `v14_120`): On `s1601_0_sp10_n500` (`d = +0.971`), `disp_smith` has mean `58.4`, p90 `127`, max `350`; edge Smith-rank jump has median `67`, p90 `177`. On `s1601_0_ssq_n500` (`d = +0.686`), `disp_smith` is mean `49.3`, p90 `108`, max `411`. Thus narrow Smith-band DP cannot reach the optimal tours. Meanwhile, `98–99%` of `v14_120` edges lie in pure `e_val` top-40 (`98–100%` in top-64): e.g. `sp10_n500` `<=40: 0.99, <=64: 1.00`; `ssq_n500` `<=40: 0.98, <=64: 0.99`; `sp10_n325` `<=40: 0.98, <=64: 0.99`.
- **Edge-cost separability (`diag_phi.py`)**: Defining `phi(u, k) = f_smith(u, k) - f_smith(u, srk[u])` with `f_smith(u, k) = P[u] * prefO_smith[k] + O[u] * (totP - prefP_smith[k])`, we measured `0.5 * sum_k phi(pi_k, k) / (C - Cs) = 0.501–0.521` (i.e., `sum_k phi / (C - Cs) = 1.002–1.042`), while random-swap `exact_dc` correlates with `0.5 * delta_phi_smith` at Pearson **`0.9960–0.9999`** (`sp10_n500` `0.9997`, `ssq_n500` `0.9996`, `sp10_n325` `0.9960` / `0.9992`, `ssq_n500` `0.9999`). Adjacent-pair inversion cost `adj_inv/B` is only `0.00082–0.00262` (`~1.1–2.1%` of `(C - Cs)/B`). Pure `e_val` top-40 recall (`0.975–0.994`) beats `e_val - 0.85 * mc_smith` (`0.951–0.988`).
- **Symmetry threshold (`diag_sym_cands.py`)**: On `spool2`, `v15`'s `sym_ratio` (threshold `0.35` to enable reversals) is `0.315–0.323` on `sp10_n500`, `0.376–0.385` on `sp10_n325`, `0.439–0.444+` on `ssq_n500`, and `0.559` on `ssq_n325`. Thus **all `ssq` and `sp10_n325` instances trigger reversals**, causing `State::rebuild_range` in v15 to call full `rebuild_from(lo)` on every accepted move!

---

## Idea 1: Big-SA Hot-Path Profiling & Speedups (**WINNER**)

### Profiling v15 (`mk_prof.py`, `v15_prof.cpp`, `SEED=21`, 1 process)

| Case | `dur` (s) | `iters` (M/s) | `drg_deg` | `reb_elems` (`avg`/acc) | `can_fail` / `acc_pass` | `c3cut` `emp_skip` / prop | `log_calls` | Early / Late acc% | `imp_best` |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| `s1603_1_sp10_n500` | 2.290 | 41.03M (17.92) | 237.3M | 23.1M (42.1) | 36.4% | 6.02M / 10.50M (57.3%) | 0 | 7.62% / 0.01% | 55 |
| `s1603_1_ssq_n500` | 2.275 | 36.90M (16.22) | 181.7M | **143.3M (266.6)** | 34.9% | 5.14M / 8.89M (57.8%) | 0 | 11.06% / 0.01% | 14 |
| `s1603_0_sp10_n325` | 2.380 | 42.92M (18.03) | 182.1M | **102.9M (177.0)** | 30.0% | 5.94M / 10.34M (57.5%) | 1.49M | 7.95% / 0.01% | 0 |
| `s1602_0_cn10q_n500` | 2.203 | 41.62M (18.89) | 232.3M | 40.0M (28.3) | 25.9% | 6.04M / 10.65M (56.7%) | 0 | 15.91% / 0.03% | 123 |
| `o1501_01_F1_n500` | 2.294 | 39.92M (17.41) | 256.1M | 37.4M (35.7) | 36.5% | 5.74M / 10.21M (56.2%) | 0 | 11.92% / 0.03% | 33 |
| `o1501_43_F3_n500` | 2.328 | 48.63M (20.89) | 192.4M | 10.5M (12.9) | 24.5% | 7.06M / 12.44M (56.7%) | 0 | 7.06% / 0.02% | 211 |

Three glaring bottlenecks stood out:
1. **`drg(u)` scans `tin[u]`/`tout[u]` on every `shift1`/`swap1` proposal** (`182M–256M` edge checks, ~4–6× `iters`), even though `can_shift_r`/`can_swap` already enforce DAG feasibility on the ~1.5–3.4% Metropolis-accepted moves.
2. **`State::rebuild_range` forced full `rebuild_from(lo)` whenever `sym_ratio > 0.35`**, scanning `266.6` elements/accept on `ssq_n500` and `177.0` on `sp10_n325`, even though reversals are only `5.8%` of proposals and `rev_int` already has a `rev_dirty` fallback (`ensure_rev()`).
3. **`State::can_shift_r` always scanned `tout[a..b]`** (`O(|X|)`), even when moving a huge block past a tiny target gap (`|Y| << |X|`).

### Throughput Benchmarks (`SHOW_ITERS=1`, `SEED=21`, 1 process, Apple M5)

Exact diff of **`spdlite` (= `sl_only`)**: (1) `LAZY_DRG` (skip `tin`/`tout` in `drg`), (2) `LAZY_REV` (drop `if (sym_ratio > 0.35) { rebuild_from(lo); return; }`), (3) bidirectional `can_shift_r` (scan `tout[a..b]` if `lx <= ly`, else `tin[b+1..c]`).

**Individual and combined speedups (`mk_speed.py`, `mk_turbo.py`, `mk_ultra.py`, `mk_sl.py`)**:

| Build | Change vs v15 | `sp10_n500` | `ssq_n500` | `F1_n500` | `F3_n500` |
|---|---|---:|---:|---:|---:|
| `spd_base` (run 1) | baseline | 43.11M / 2.275s | 39.84M / 2.294s | 44.25M / 2.296s | 51.33M / 2.328s |
| `spd_pack` | `uint32_t SR_mat` (1 MB) | 43.87M / 2.284s | 39.45M / 2.290s | 43.87M / 2.301s | 49.70M / 2.334s |
| `spd_ew16` | 0.5 MB prefilter | 38.16M / 2.314s | 37.13M / 2.296s | 41.74M / 2.287s | — |
| `spd_canreb` | bi-`can` + `memmove` | 43.95M / 2.271s | 40.73M / 2.312s | 47.76M / 2.297s | — |
| `spd_lazydrg` | `LAZY_DRG` only | 51.29M / 2.284s | 48.37M / 2.302s | 56.82M / 2.326s | — |
| `spd_base` (run 2) | baseline | 41.84M / 2.287s | 39.37M / 2.283s | 45.08M / 2.300s | 52.57M / 2.333s |
| `spd_fast` | `LAZY_DRG` + `FAST_CAN` + `FAST_REBUILD` + `LAZY_REV` | 54.96M / 2.285s (+31.4%) | 50.55M / 2.236s (+31.1% rate) | 59.29M / 2.301s (+31.5%) | 65.15M / 2.335s (+23.9%) |
| `spd_base` (turbo run) | baseline | 40.30M / 2.272s | 38.19M / 2.294s | 41.41M / 2.300s | 50.33M / 2.322s |
| `tb_core` | `spd_fast` + delta-acc + `neg12T` + 4-term Taylor + split RNG | 55.64M / 2.296s (+36.6% rate) | 47.67M / 2.222s (+28.9% rate) | 59.63M / 2.295s (+44.3% rate) | 65.29M / 2.325s (+29.6% rate) |
| `tb_wflt` | `tb_core`-alt prefilter | 37.48M / 2.269s | 36.77M / 2.282s | 42.60M / 2.283s | 49.47M / 2.326s |
| `ul_tb_inl` | `tb_core` + drop `NOINL` on `can`/`app_shift_r` | 55.10–58.82M | 52.53–53.47M | 61.94–62.72M | 67.56–67.93M |
| `ul3_ew16` | `ul_tb_inl` + throttled `ew16` (`pr>=0.30`, `pf_reb=73–181`) | 53.12M / 2.283s | 51.86M / 2.250s | 61.89M / 2.302s | 68.45M / 2.333s |
| `spd_base` (`sl` run) | baseline | 34.94M / 2.159s* | 39.73M / 2.318s | 45.23M / 2.309s | 51.25M / 2.324s |
| **`sl_only` (`spdlite`)** | **`LAZY_DRG` + `LAZY_REV` + bi-`can` only** | **47.55M / 2.245s (+30.9% rate)** | **51.88M / 2.241s (+35.1% rate)** | **59.67M / 2.314s (+31.9% rate)** | **64.34M / 2.327s (+25.6% rate)** |
| `sl_c3inr` | `sl_only` + retry invalid `c3cut` | 44.36M / 2.255s | 48.14M / 2.243s | 53.72M / 2.313s | 57.46M / 2.333s |

\*Re-run in `task-215` after a transient scheduler stall in `task-211` (`36.55M` vs `42.70M`). On `o1501_14_F1s_n123` (`sym_ratio=0.809`), `sl_only` reached `46.49M / 1.570s` vs `spd_base` `38.69M / 1.570s` (**+20.2%**).

**Why `ew16`/`w_flt`/`xorshift64*`/`SR_mat` were dropped**: On Apple M5 (6 MB L2), `SR_mat` (1 MB) was neutral, `xorshift64*` was mixed (`53.46M` `sp10`, `53.22M` `F1` vs `ul_tb 52.01M` / `60.80M`), and unthrottled `ew16`/`w_flt` thrashed (`pf_reb=4,640` / `8,164`, dropping to `17.1–23.7M`). Throttling `ew16` (`pr >= 0.30`) cut `pf_reb` to `73–181` (75–85% skip) but still barely matched `ul_tb_inl`.

**3-Way Ablation of `spdlite` (`mk_abl3.py`, `v15_abl3.cpp`)**:

| Case | `spd_base` | `abl_bclr` (`LAZY_REV`+bi-`can`) | `abl_ld` (`LAZY_DRG`) | `sl_only` (both) |
|---|---:|---:|---:|---:|
| `s1603_1_sp10_n500` | 43.03M / 2.270s | 43.72M / 2.286s (+0.9% rate) | 49.77M / 2.271s (+15.6%) | 50.21M / 2.275s (+16.4%) |
| `s1603_1_ssq_n500` | 39.37M / 2.304s | 42.90M / 2.244s (+11.9% rate) | 47.52M / 2.290s (+21.4% rate) | 50.81M / 2.249s (+32.2% rate) |
| `o1501_01_F1_n500` | 44.81M / 2.274s | 48.25M / 2.316s (+5.7% rate) | 55.64M / 2.315s (+22.0% rate) | 57.94M / 2.307s (+27.5% rate) |
| `o1501_43_F3_n500` | 52.58M / 2.331s | 52.84M / 2.328s (+0.6%) | 64.31M / 2.326s (+22.6%) | 64.00M / 2.324s (+22.1%) |
| `m14` (`win_avg=91`, `M=1500`) | 44.52M / 2.380s | 48.32M / 2.380s (+8.5%) | 60.35M / 2.380s (+35.6%) | 62.06M / 2.380s (+39.4%) |
| `m20` (`no_win`, `M=500`) | 47.33M / 2.380s | 52.04M / 2.380s (+9.9%) | 54.62M / 2.380s (+15.4%) | 51.99M / 2.380s (+9.8%) |
| **`27_dag_long_chains` (`no_win`, chain 20)** | **56.44M / 2.371s** | **56.47M / 2.380s (0.0%)** | **44.53M / 2.375s (-21.1%)** | **47.83M / 2.379s (-15.3%)** |

This directly explains the `27_dag_long_chains` legacy regression and motivates the `if (has_dag && no_win)` guard in `cand_spdlite_nw.cpp`: on `no_win` long chains, `drg` prevents sampling impossible destinations across the whole `[1, N]` window, avoiding wasted `can_shift_r` checks. On every windowed instance (`!no_win`), `LAZY_DRG` is a pure +16% to +23% win.

*(Note: `cand_tbcore.cpp` was also compressed as an experiment: `65,774 B LF / 66,322 B CRLF`, over budget without deletions and weaker than `spdlite` in A/B: `spdlite - tb_core = +0.420`, se 0.418 case-level / 0.427 abstat on `ab_pool_spd.json`. It was NOT promoted.)*

---

## Ceiling Tests for Ideas 2, 3, and 4

| Idea | Test Script | Cases Tested | Ceiling Result |
|---|---|---|---|
| **Idea 2** (2-opt, exhaustive 3-opt shift, candidate+small 4-cut block swap, 4M-node 5/7-cut Rewire) | `ceil_moves.cpp` | 13 outputs (`sp10_n500` ×2, `ssq_n500` ×3, `sp10_n325` ×2, `cn10q` ×2, `F1_n500`, `F1s_n400`, `F1_n484`, `F3_n500`) | **0 improving moves on 13/13** (`+0.0000`, `imps=0` on every single run) |
| **Idea 3a** (AB-cycle recombination & 2-parent union-AP) | `ceil_eax.py` | 14 tour pairs across `sp10`, `ssq`, `cn10q`, `F1`, `F1s`, `F3` | `ncyc=4–9`, `single=0–3`; **feasible improving single AB-cycle = `+0.000` on 14/14**. Ignoring cost/DAG/windows, 2-parent `unionAP_edge_gain = +0.0003` to `+0.0043` (`sub=1–11`) |
| **Idea 3b** (K=2–3 parent edge-union SA, 1.5 s) | `ceil_eax_cpp.cpp` | 8 cases (`sp10` ×3, `ssq` ×2, `cn10q`, `F1`, `F1s`) | `strict`: `+0.0006` on `s1601_0_ssq_n500`, **`+0.0000` on 7/8**. `bias`: **`+0.0132` (`inP=0.99`)** on `s1601_0_ssq_n500`, **`+0.0000` on 7/8**. `free`: **`+0.0000` on 8/8** |
| **Idea 4** (Independent-Slot Checkerboard & Random-IS Hungarian with `phi`) | `ceil_ishung.py` | 13 outputs, `even`/`odd` + 12 random antichains, `mult ∈ {0, 0.5, 1, 1.5, 2, 2.5, 5, 12}` | **0 feasible improvements on 13/13** (sanity check on perturbed `swapped` K=250 gave `moved=2, gain=0.00777`). Unconstrained equal-block `bsz=1..4` with `mu=0` gave `0` moves; `mu=1.0` gave `mv=3..10` only by violating windows/DAG |

---

## 4.35-Second Interleaved A/B Results

All runs: `TIME_LIMIT_SEC=4.35`, `--workers 2`, **0 invalid** across every JSON. Primary table uses `tmp/v15/exp/abstat.py` output (`sum`, `se`, `W/L`).

### Tuning Pool: `spool2` (16 sparse cases: 8 `sp10`, 8 `ssq`)

| JSON | Seeds (runs, maxT) | Base sum | Config | Delta | `se` (`abstat`) | W/L | `sp10` | `ssq` | Idea / Description |
|---|---|---:|---|---:|---:|---:|---:|---:|---|
| `ab_spool2_A.json` | 21, 22 (160, 5.49s) | 563.459 | `spd_fast` | **+0.711** | 0.458 | 10/6 | +0.630 | +0.081 | Idea 1: `LAZY_DRG`+`FAST_CAN`+`FAST_REBUILD`+`LAZY_REV` |
| `ab_spool2_A.json` | 21, 22 | 563.459 | `blk4` | -0.419 | 0.620 | 6/10 | -0.372 | -0.046 | Idea 2: 4-cut block-swap move |
| `ab_spool2_A.json` | 21, 22 | 563.459 | `c3close` | **-2.852** | 0.719 | 4/11 | -1.827 | -1.025 | Idea 2: biased close-arc 3-cut |
| `ab_spool2_A.json` | 21, 22 | 563.459 | `dblgap` | **-3.557** | 0.734 | 0/14 | -2.254 | -1.303 | Idea 2: Or-opt into gap from both `cand_in`+`cand_out` |
| `ab_spool2_B.json` | 21, 22 (160, 4.62s) | 563.722 | `lam_1` | -0.272 | 0.482 | 6/8 | +0.121 | -0.393 | Idea 5: adaptive Lam schedule |
| `ab_spool2_B.json` | 21, 22 | 563.722 | `lnsrr` | -0.020 | 0.454 | 7/7 | +0.031 | -0.051 | Idea 5: ruin-and-recreate LNS |
| `ab_spool2_B.json` | 21, 22 | 563.722 | `rtr` | +0.086 | 0.532 | 8/8 | +0.302 | -0.216 | Idea 5: record-to-record travel |
| `ab_spool2_B.json` | 21, 22 | 563.722 | `smeet` | -0.555 | 0.523 | 5/8 | -0.200 | -0.355 | Idea 2: Smith-order-preserving move bias |
| `ab_spool2_C.json` | 21, 22 (160, 5.29s) | 563.090 | **`spdlite`** | **+0.718** | 0.530 | 9/6 | +0.315 | +0.402 | Idea 1: `LAZY_DRG`+`LAZY_REV`+bi-`can` |
| `ab_spool2_C.json` | 21, 22 | 563.090 | `c3retry` | +0.254 | 0.613 | 7/9 | +0.241 | +0.013 | Idea 2: retry invalid `c3cut` (−10–22% slower) |
| `ab_spool2_C.json` | 21, 22 | 563.090 | `noc3` | -0.366 | 0.552 | 7/8 | -0.041 | -0.325 | Idea 2: remove `c3cut` |
| `ab_spool2_C.json` | 21, 22 | 563.090 | `phicut` | -0.264 | 0.579 | 7/9 | -0.049 | -0.215 | Idea 4: `phi`-guided cut selection |
| `ab_spool2_D.json` | 21, 22 (128, 5.31s) | 563.083 | `tb_core` | +0.430 | 0.624 | 8/7 | +0.189 | +0.242 | Idea 1: `spd_fast` + Taylor/split-RNG |
| `ab_spool2_D.json` | 21, 22 | 563.083 | `rewire4` | -0.119 | 0.492 | 7/8 | -0.306 | +0.187 | Idea 2: 4-cut Rewire variant |
| `ab_spool2_D.json` | 21, 22 | 563.083 | `spair` | -0.345 | 0.522 | 6/8 | -0.235 | -0.110 | Idea 2: paired-edge move |
| `ab_spool2_E.json` | 23–26 (256, 4.66s) | 563.097 | **`spdlite`** | **+0.543** | 0.413 | **12/4** | **+0.581** | -0.038 | Idea 1: clean 4-seed confirm |
| `ab_spool2_E.json` | 23–26 | 563.097 | `ul_c3in` | +0.585 | 0.433 | 9/5 | +0.221 | +0.363 | Idea 1+2: `ul_tb_inl` + `cand_in` `c3cut` |
| `ab_spool2_E.json` | 23–26 | 563.097 | `ul_inl` | +0.365 | 0.411 | 10/6 | +0.418 | -0.053 | Idea 1: `tb_core` + drop `NOINL` |

*(Pre-B smoke checks on `s1603_1_sp10_n500`, `SEED=21`: `lam_50` scored `38.452` — `tgt=0.0050` held `T=0.000647` at `pr=1.00`, ~4× too hot; `tsa125` scored `38.273` due to slow `pow`; dropped before full batch.)*

**Combined `spool2` (C+E, 16 cases × 6 seeds 21–26, 96 pairs)**:
- `spdlite - base`: **+0.601** (`abstat` se 0.327, W/L 13/3; case-level se 0.262):
  - `sp10` (n=8): **+0.493** (`abstat` se 0.281, `+0.0616 ± 0.0351 / case`, W/L 7/1; case-level se 0.196).
  - `ssq` (n=8): **+0.108** (`abstat` se 0.163, `+0.0136 ± 0.0204 / case`, W/L 6/2; case-level se 0.156).

### Tuning Pool: `pool` (48 online-like cases: F1 15, F1q 5, F1s 6, F2 16, F3 6)

| JSON | Seeds (runs, maxT) | Base sum | Config | Delta | `se` (`abstat`) | W/L | F1 | F1q | F1s | F2 | F3 |
|---|---|---:|---|---:|---:|---:|---:|---:|---:|---:|---:|
| `ab_pool_spd.json` | 21, 22 (288, 4.40s) | 1606.599 | **`spdlite`** | **+1.164** | 0.429 | **25/11** | +0.179 | +0.371 | +0.233 | +0.171 | +0.210 |
| `ab_pool_spd.json` | 21, 22 | 1606.599 | `tb_core` | +0.744 | 0.402 | 23/19 | +0.148 | +0.120 | +0.246 | +0.136 | +0.095 |
| `ab_pool_F.json` | 23, 24 (288, 4.40s) | 1607.077 | **`spdlite`** | +0.327 | 0.399 | 16/16 | +0.112 | +0.329 | -0.073 | -0.149 | +0.108 |
| `ab_pool_F.json` | 23, 24 | 1607.077 | `sl_c3in` | +0.290 | 0.457 | 22/18 | -0.138 | +0.299 | -0.030 | +0.031 | +0.128 |

- On `ab_pool_spd.json`, paired `spdlite - tb_core = +0.420` (case-level se 0.418, W/L 18/25/5; `abstat` se 0.427). `tb_core` also exceeded the CRLF budget without deletions (+909 B vs `spdlite`), so `spdlite` was chosen.
- On `ab_pool_F.json`, `sl_c3in` added no gain over `spdlite` (`+0.290` vs `+0.327`), so `cand_in` `c3cut` was dropped.

**Combined `pool` (spd+F, 48 cases × 4 seeds 21–24, 192 pairs)**:
- `spdlite - base`: **+0.745** (`abstat` se 0.294, **+2.53 se**, W/L 22/17; case-level se 0.334, W/L/T 25/18/5):
  - F1 (n=15): `+0.145` (se 0.174, `+0.0097 ± 0.0116 / case`, W/L 6/7)
  - F1q (n=5): **`+0.350`** (se 0.116, **`+0.0700 ± 0.0232 / case`**, W/L 3/2)
  - F1s (n=6): `+0.080` (se 0.126, `+0.0133 ± 0.0209 / case`, W/L 3/2)
  - F2 (n=16): `+0.011` (se 0.107, `+0.0007 ± 0.0067 / case`, W/L 6/5)
  - F3 (n=6): `+0.159` (se 0.104, `+0.0265 ± 0.0173 / case`, W/L 4/1)

### Test-13 Family: `cpool` (`cn10q`, 2 cases × 4 seeds 21–24)

- `ab_cpool_spdlite.json` (16 runs, maxT 4.39s, 0 invalid, base sum 51.086):
  - **`spdlite - base = +0.034`** (`abstat` se 0.017, case-level se 0.006, W/L **2/0**, **`+0.0168 / case`**).
  - Means: `Cost/B 0.6892 → 0.6889`, `quality 0.6921 → 0.6902`, `risk/edge 0.3083 → 0.3052`.

---

## Holdout Confirmation & Legacy Regression Checks

### Untouched Holdout: `pool_h` (48 cases: F1 15, F1q 4, F1s 4, F2 17, F3 8; fresh seeds 31, 32)

`ab_holdout_spdlite.json` (192 runs, maxT 4.40s, 0 invalid, base sum 1587.522):

- **Total**: **`spdlite - base = +1.302`** (`abstat` se **0.491**, **`+2.65 se`**, W/L **23/14**; case-level se **0.505**, **`+2.58 se`**, W/L/T 26/15/7).
- **Per-family**:
  - F1 (n=15): **+0.574** (se 0.312, `+0.0382 ± 0.0208 / case`, W/L 8/7)
  - F1q (n=4): **+0.418** (se 0.225, `+0.1044 ± 0.0563 / case`, W/L 3/1)
  - F1s (n=4): **+0.174** (se 0.145, `+0.0434 ± 0.0363 / case`, W/L 2/1)
  - F2 (n=17): **+0.238** (se 0.153, `+0.0140 ± 0.0090 / case`, W/L 7/2)
  - F3 (n=8): -0.101 (se 0.167, `-0.0126 ± 0.0209 / case`, W/L 3/3)
- Means: `Cost/B 0.8779 → 0.8778`, `quality 0.8748 → 0.8754`, `risk/edge 0.1533 → 0.1533`.
- Worst 5 cases: `o1701_45_F3_n500 -0.1063`, `o1701_18_F1_n389 -0.0682`, `o1701_12_F1_n261 -0.0617`, `o1701_06_F1_n500 -0.0573`, `o1701_47_F1_n261 -0.0536`.
- Best 5 cases: `o1701_26_F1s_n500 +0.1735`, `o1701_32_F1_n484 +0.1743`, `o1701_15_F1_n500 +0.1914`, `o1701_10_F1_n500 +0.1935`, `o1701_30_F1q_n500 +0.2113`.

### Legacy Sets (`ab_legacy_spdlite.json`, 87 cases × seeds 31, 32, 348 runs, maxT 4.43s, 0 invalid)

| Set | Cases | Base sum (total 3395.356) | `spdlite` delta | Case-level `se` | W/L/T (0-tol) | Worst cases | Best cases |
|---|---:|---:|---:|---:|---:|---|---|
| `bench` | 32 | — | -0.238 | 0.259 | 5/6/21 | `27_dag_long_chains` (-0.241), `24_win_fixed_anchors` (-0.056) | `20_cost_vs_gain_conflict` (+0.054), `21_cost_vs_all_unif` (+0.035) |
| `hold` | 30 | — | -0.194 | 0.327 | 11/14/5 | `h2017c27_alt` (-0.179), `y8_holdout` (-0.135) | `h2017c31_alt` (+0.114), `y6_holdout` (+0.083) |
| `mixed` | 25 | — | -0.947 | 0.643 | 10/14/1 | `m20` (-0.481), `m14` (-0.298) | `m24` (+0.191), `m13` (+0.071) |
| **ALL** | **87** | 3395.356 | **-1.378** | 0.767 | 26/34/27 | — | — |

### 4-Seed Follow-Up on Worst Legacy Cases (seeds 21, 22, 31, 32)

| Case | Type | `base` mean | `spdlite` mean | `abl_bclr` (`cand_spdlite_nw` equiv.) mean | Diagnosis |
|---|---|---:|---:|---:|---|
| `m20` | `no_win`, `M=500` | 32.9917 | **32.9927** | 32.9217 | 2-seed `-0.481` was noise |
| `m14` | `win_avg=91`, `M=1500` | 26.1145 | 26.1090 | 26.1535 | 2-seed `-0.298` was noise |
| **`27_dag_long_chains`** | `no_win`, chain len 20 | 27.3592 | 27.2900 (−0.069) | **27.4292 (+0.070)** | Real `LAZY_DRG` slowdown (`-21.1%` iters); fixed by `no_win` guard |
| **`h2017c27_alt`** | `no_win`, chain len 20 | 27.4795 | 27.3769 (−0.103) | **27.4901 (+0.011)** | Same `no_win` long-chain cause; fixed by `no_win` guard |

*(Note: on `m20`, `abl_ld` mean was `32.9119`. Raw `m20` per-seed values: `s=21/22/31/32` `base` `[32.875, 33.029, 33.143, 32.920]`, `spdlite` `[32.927, 33.102, 32.954, 32.987]`, `abl_bclr` `[33.028, 33.009, 33.015, 32.635]`.)*

Because every online test (and every instance in `pool`, `pool_h`, `spool2`, and `cpool`) has active position windows (`!no_win`), adding `&& no_win` to `drg()` makes **`cand_spdlite_nw.cpp` 100% behavior-identical to `cand_spdlite.cpp` on all online-like pools and holdout**, while preserving and slightly improving performance on `no_win` long-chain DAGs.

---

## Deliverable Verification & Exact Diff vs v15

### Exact Readable Diff (`solution_readable.cpp` → `cand_spdlite_nw_readable.cpp`)

Only 3 tiny edits across the entire 2,867-line file:
1. `State::rebuild_range` (line ~566): delete `if (sym_ratio > 0.35) { rebuild_from(lo); return; }`
2. `State::can_shift_r` (line ~595): replace unidirectional `tout` scan with `if (lx <= ly) { /* scan tout[a..b] */ } else { /* scan tin[b+1..c] */ }`
3. `drg` lambda in `run_sa` (line ~2090): change `if (has_dag)` to `if (has_dag && no_win)`

(`cand_spdlite_readable.cpp` omits `drg` entirely.)

### Deliverables Table (No `SEED` hook, no macros)

| File | LF Bytes | CRLF Bytes | Lines | Room < 65,536 | SHA-256 | Bijection |
|---|---:|---:|---:|---:|---|---|
| **`cand_spdlite_nw.cpp`** *(primary)* | 64,874 | **65,422** | 548 | 113 B | `2af654d0de8276f0b976bb472a6769db29dcb28cce46bc5155e8605cf746fc01` | VERIFIED (`56,923 ↔ 57,777` tokens, 852 ids, depth 3) |
| `cand_spdlite_nw_readable.cpp` | 145,897 | 148,764 | 2,867 | — | `0fed20a57f7e95b4f0c3f0ec268344a987d18a8b0999ff8669162dc42ba914b4` | — |
| `cand_spdlite.cpp` *(holdout literal)* | 64,809 | **65,351** | 542 | 184 B | `db5fd38ec4cede0baa210373f16878bd6dd0fa883071ddf326741568960f42ef` | VERIFIED (`56,834 ↔ 57,688` tokens, 851 ids, depth 3) |
| `cand_spdlite_readable.cpp` | 145,692 | 148,555 | 2,863 | — | `57ddfaf37b634cb4b2da19d71a534024a841627fb7b35e8df23654817fdbcca0` | — |

### Section-6 Verification Checklist (Both Deliverables)

- Static portability (`-std=c++17/20/23`, `gnu++17/20`, `-pedantic`, `-fsigned-char`, `-Wall -Wextra -Wshadow -Werror`): **PASS** (note: only Apple Clang was tested locally; GCC 13/14 was not available on this macOS machine, so the parent/user should sanity-compile with GCC if desired, though the 3-line diff is pure standard C++17).
- Deterministic `readable == compressed` byte-for-byte `cmp` (2 samples + 7 cases): **PASS**.
- UBSan `TIME_LIMIT_SEC=0.12` (13 cases): **PASS**.
- UBSan `TIME_LIMIT_SEC=3.0` (9 cases incl. `sp10`, `ssq`, `sp10_n325`, `cn10q`, `F1`, `F1s`, `F3`, `27`, `10`): **PASS**.
- Default 34-case suite (`bench/run.py --compare bench/macos_v15_full.json`):
  - `cand_spdlite_nw` (`full34_spdlite_nw.json`): **34/34 valid**, sum `1225.7760`, `vsPlant=+377.6729`, `vsPrev=-0.1344` (4W/24T/6L), `maxT=4.344s`, `meanT=2.943s`. Notable single-run movers: `10_gain_clustered_roles +0.1055`, `24_win_fixed_anchors +0.1063`, `27_dag_long_chains -0.2547` (vs single-run v15 baseline `27.6105`; 4-seed mean above is `+0.070`).
  - `cand_spdlite` (`full34_spdlite.json`): **34/34 valid**, sum `1225.5805`, `vsPlant=+377.4774`, `vsPrev=-0.3299` (3W/25T/6L), `maxT=4.344s`, `meanT=2.944s`. Notable mover: `27_dag_long_chains -0.3058`.

---

## Expected Online Effects (Per Family & Test)

Using exact per-pair means across `pool` (4 seeds) + `pool_h` (2 seeds) — **without** summing unequal-seed totals — alongside `spool2` (6 seeds) for F1q/F1s and `cpool` (4 seeds) for test 13:

| Family | Online Tests (count) | Per-case estimate (pairs) | Expected family delta |
|---|---|---:|---:|
| **F1** (excl. t13) | 1, 2, 11, 14, 15, 24 (6) | `+0.0192 ± 0.0105` (90 pairs) | **+0.115** (range `+0.06` to `+0.23`) |
| **F1 test 13** (`cn10q`) | 13 (1) | `+0.0168` (8 pairs, `abstat` se 0.017) | **+0.017** |
| **F1s** (sym. sparse) | 6, 19 (2) | `+0.0136` (`spool2`, 48 pairs) to `+0.0208` (`pool`+`pool_h`, 32 pairs) | **+0.027 to +0.042** |
| **F1q** (Q≈0 sparse) | **10, 23** (2) | **`+0.0616`** (`spool2`, 48 pairs) to **`+0.0798`** (`pool`+`pool_h`, 28 pairs) | **+0.123 to +0.160** |
| **F2** | 3, 4, 7, 8, 9, 16, 17, 20, 21, 22 (10) | `+0.0053 ± 0.0054` (98 pairs) | **+0.053** |
| **F3** | 5, 12, 18, 25 (4) | `+0.0109 ± 0.0137` (40 pairs) | **+0.044** |
| **Total (25 prelim)** | **1–25** | — | **~+0.38 to +0.43** |
| **Projected (100 final)** | — | — | **~+1.5 to +1.7** |

- **Biggest expected online movers**: tests **10 and 23 (F1q, ~+0.06 to +0.08 each)**, followed by **F1 `n=500`/wide tests (notably test 15)** and any test experiencing a Judge CPU slowdown (where +20–35% SA speed partially compensates for a shorter effective budget).
- **Noise caveat**: A single online submission has ~±0.4 total noise, which is the same magnitude as the expected +0.38 to +0.43 gain. Online validation of a single submission cannot reliably distinguish this gain from noise; selection rests on the untouched holdout (+1.302, +2.65 se), tuning pool (+0.745, +2.53 se), and exact zero-risk speed gain.

---

## Summary of Negative Results & Takeaways

- **Do not make SA moves greedier on sparse instances**: `dblgap` (−3.557, 0/14), `c3close` (−2.852, 4/11), `smeet` (−0.555), `spair` (−0.345), `phicut` (−0.264), and `blk4` (−0.419) all degraded performance sharply by restricting exploration or breaking detailed balance.
- **Keep `c3cut` unchanged**: removing it (`noc3 -0.366`) hurt; retrying invalid cuts (`c3retry +0.254` on `spool2`) lost 10–22% throughput; biasing to `cand_in` (`sl_c3in +0.290` vs `spdlite +0.327` on `pool`) added nothing over `spdlite`.
- **Higher-order local neighborhoods, EAX, and IS-Hungarian are saturated** on converged v14/v15 tours (0/13, 0/14, and 0/13 feasible improvements respectively).
- **Next levers beyond helium3**: Since `cand_spdlite_nw` keeps almost the entire `65,536 B` budget intact (`+29 B`) and yields a clean +20–35% throughput win with zero risk, it composes cleanly with any orthogonal parameter changes found by the parallel parameter-sweep agents (or with `cand_tbcore`-style micro-optimizations *only* if tested on GCC 14-64 after freeing space by deleting `hungarian_gap_insert`/`lns_gap_insert`).
