# Headroom Study: `v13` (4.35 s) vs 30 s Strong Reference (Codeforces 2291A)

## 1. Method & Environment

- **Machine**: Linux x86_64, Intel i3-4170 (2 physical cores / 4 threads, shared host), GCC 13.3.0, Python venv `/home/feifeishomeserver/ICPC/tmp/.venv/bin/python` (NumPy 2.5.5, SciPy 1.18.1).
- **Concurrency cap**: Strictly **≤ 2** concurrent solver processes across every sweep and A/B run. All solver outputs verified with `/home/feifeishomeserver/ICPC/local_scorer`.
- **Binaries**:
  - `v13_435` / `v13_30s`: unmodified copy of `solution_readable.cpp` with only the `Rng` line patched to incorporate `getenv("SEED")` (matching `tmp/v12_tools/README.md`), compiled with `g++ -O2 -std=c++17` (and `-DTIME_LIMIT_SEC=30.0` for `v13_30s`).
  - `neon2`: unmodified copy of `tmp/neon2/solver.cpp` (`g++ -O2 -std=c++17`), invoked as `neon2 30 42` for the 30 s reference (and `neon2 4.35 {1,2}` in diagnostics).
- **Instance pool (`pool/`, 48 instances, 47 with `N >= 200`, 0 modifications to `bench/cases/`)**:
  - `bench` (27): `bench/cases/06_med_n100_balanced.in` through `32_all3_balanced_n500_b.in` (skipping trivial 01–05).
  - `rgen` (14): generated via `tmp/v13/rgen.py` (seeds `20261` and `20262`), picking `N >= 200` and balancing 2 per `S`-kind (`low`, `lowrank`, `plant`, `plantc`, `roles`, `sparse`, `unif`) without inspecting solver scores.
  - `mkfresh` (7): `tmp/v12_tools/mkfresh.py` seed `9091`, picking `c10, c15, c20, c21, c24, c27, c31` (all `N = 500`).
- **Rigorous upper bound (`compute_bounds.py`, saved in `bounds.json`)**:
  - Using unconstrained exact Smith-rule cost `cs` and transitive-closure + transitive-reduction + window-pruned legal adjacent arcs `(u, v)` (forbidding `v ->* u` and any `u ->* w ->* v`), we apply the concave tangent `ln(q) <= ln(x0) - 1 + q / x0` and optimize `x0` over a grid plus 6 golden-section steps:
    `UB_joint = 100 * exp(min_{x0} [ln(x0) - 1 + Q/(U*x0) + AP_feas(S/(U*x0) - 0.002*R)] - cs/B)`.
  - Verified **0 UB violations** across all 48 instances (`UB_joint >= ref_pts` everywhere).
- **Sweep (`run_sweep.py`, `sweep_results.json`)**:
  - Shuffled queue of `48 × (2 v13@4.35s + 2 v13@30s + 1 neon2@30s) = 240` runs at 2 workers, total wall time `34m59s`, **240/240 `valid: yes`**.
  - Strong reference `ref = max(v13_30s_s1, v13_30s_s2, neon2_30s_s42)`; gap = `ref - mean(v13_435_s1, v13_435_s2)`.
- **No tracked files modified**; all work confined to `tmp/v14/gemini_headroom/`. (Pre-existing dirty tracked files `.gitignore` and `AGENTS.md` were left untouched.)

## 2. Summary by Source

| Source | n | v13 4.35 s | v13 30 s best | neon2 30 s | Ref | Σ Gap | Mean Gap | neon2 wins | Gap ≥ 0.1 |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| `bench` | 27 | 1028.861 | 1029.631 | 1020.930 | 1029.631 | +0.770 | +0.0285 | 0 | 4 |
| `rgen` | 14 | 515.356 | 516.503 | 512.003 | 517.191 | +1.835 | +0.1311 | 1 | 3 |
| `mkfresh` | 7 | 280.810 | 281.497 | 276.231 | 281.497 | +0.687 | +0.0981 | 0 | 2 |
| **ALL** | **48** | **1825.027** | **1827.631** | **1809.165** | **1828.319** | **+3.292** | **+0.0686** | **1** | **9** |

## 3. Full Ranked Gap Table (48 Instances)

| Rank | Instance | Source | Family | N | M | Pin | wmean | cs/B | t | v13 4.35s mean | v13 30s best | neon2 30s | Ref | RefSrc | Gap | UB_joint |
|---:|---|---|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---|---:|---:|
| 1 | `r20261_05_n500_plant_anti_chains_none_s5_m0` | rgen | `rgen_plant_anti_chains_none_s5_m0` | 500 | 475 | 0 | 1.00 | 0.167 | 33.582 | 34.7097 | 35.2628 | 35.9512 | 35.9512 | `neon2_30s_s42` | +1.2415 | 67.34 |
| 2 | `f9091c10` | mkfresh | `fresh_clustered_roles` | 500 | 0 | 0 | 1.00 | 0.102 | 4.521 | 77.7571 | 78.1660 | 76.8212 | 78.1660 | `v13_30s_s2` | +0.4088 | 81.48 |
| 3 | `r20261_04_n300_plant_anti_none_anchors_s0.02_m1` | rgen | `rgen_plant_anti_none_anchors_s0.02_m1` | 300 | 0 | 30 | 0.90 | 0.961 | 1.028 | 26.8456 | 27.1564 | 26.8472 | 27.1564 | `v13_30s_s2` | +0.3107 | 31.94 |
| 4 | `10_gain_clustered_roles` | bench | `gain_clustered_roles` | 500 | 0 | 0 | 1.00 | 0.106 | 4.747 | 77.8426 | 78.1122 | 76.9131 | 78.1122 | `v13_30s_s1` | +0.2696 | 81.26 |
| 5 | `20_cost_vs_gain_conflict` | bench | `cost_vs_gain_conflict` | 500 | 0 | 0 | 1.00 | 0.870 | 0.006 | 36.5897 | 36.7556 | 36.5386 | 36.7556 | `v13_30s_s1` | +0.1659 | 39.56 |
| 6 | `r20261_02_n500_sparse_zero_chains_anchors_s1_m0.05` | rgen | `rgen_sparse_zero_chains_anchors_s1_m0.05` | 500 | 400 | 50 | 0.90 | 0.476 | 1.280 | 38.6759 | 38.8269 | 37.6865 | 38.8269 | `v13_30s_s2` | +0.1510 | 58.73 |
| 7 | `31_all3_balanced_n500_a` | bench | `all3_balanced_n500_a` | 500 | 1000 | 0 | 0.16 | 0.926 | 0.003 | 33.5135 | 33.6443 | 32.7120 | 33.6443 | `v13_30s_s1` | +0.1308 | 36.85 |
| 8 | `f9091c20` | mkfresh | `fresh_cost_vs_gain_conflict` | 500 | 0 | 0 | 1.00 | 0.870 | 0.006 | 36.5098 | 36.6326 | 36.5415 | 36.6326 | `v13_30s_s1` | +0.1228 | 39.49 |
| 9 | `27_dag_long_chains` | bench | `dag_long_chains` | 500 | 475 | 0 | 1.00 | 0.603 | 0.350 | 27.2866 | 27.3956 | 26.7545 | 27.3956 | `v13_30s_s1` | +0.1090 | 51.26 |
| 10 | `f9091c27` | mkfresh | `fresh_dag_long_chains` | 500 | 475 | 0 | 1.00 | 0.627 | 0.336 | 27.3081 | 27.3919 | 26.8973 | 27.3919 | `v13_30s_s2` | +0.0838 | 50.07 |
| 11 | `21_cost_vs_all_unif` | bench | `cost_vs_all_unif` | 500 | 0 | 0 | 1.00 | 0.926 | 0.042 | 34.1217 | 34.2017 | 33.4116 | 34.2017 | `v13_30s_s2` | +0.0799 | 37.35 |
| 12 | `f9091c21` | mkfresh | `fresh_cost_vs_all_unif` | 500 | 0 | 0 | 1.00 | 0.926 | 0.039 | 34.2043 | 34.2571 | 33.3595 | 34.2571 | `v13_30s_s2` | +0.0529 | 37.33 |
| 13 | `f9091c31` | mkfresh | `fresh_all3_balanced_n500_a` | 500 | 1000 | 0 | 0.16 | 0.926 | 0.003 | 33.7242 | 33.7756 | 33.0999 | 33.7756 | `v13_30s_s2` | +0.0514 | 37.12 |
| 14 | `r20262_03_n200_lowrank_unif_none_none_s0.02_m0.3` | rgen | `rgen_lowrank_unif_none_none_s0.02_m0.3` | 200 | 0 | 0 | 1.00 | 0.788 | 0.183 | 35.7219 | 35.7696 | 35.6532 | 35.7696 | `v13_30s_s2` | +0.0477 | 38.24 |
| 15 | `r20262_10_n500_unif_unif_none_anchors_s0.2_m0.05` | rgen | `rgen_unif_unif_none_anchors_s0.2_m0.05` | 500 | 0 | 50 | 0.90 | 0.830 | 2.976 | 38.7163 | 38.7597 | 35.9749 | 38.7597 | `v13_30s_s2` | +0.0434 | 41.05 |
| 16 | `28_dag_max_m5000_sparse_s` | bench | `dag_max_m5000_sparse_s` | 500 | 5000 | 0 | 0.19 | 0.971 | 0.017 | 12.1056 | 12.1459 | 11.9245 | 12.1459 | `v13_30s_s2` | +0.0403 | 15.60 |
| 17 | `r20261_08_n500_lowrank_corr_none_anchors_s0_m1` | rgen | `rgen_lowrank_corr_none_anchors_s0_m1` | 500 | 0 | 50 | 0.90 | 0.957 | 0.510 | 20.8225 | 20.8586 | 20.3919 | 20.8586 | `v13_30s_s1` | +0.0361 | 21.58 |
| 18 | `26_dag_layered_pipeline` | bench | `dag_layered_pipeline` | 500 | 5000 | 0 | 1.00 | 0.926 | 0.046 | 34.3071 | 34.3369 | 34.1245 | 34.3369 | `v13_30s_s2` | +0.0298 | 34.72 |
| 19 | `07_med_n200_balanced` | bench | `med_n200_balanced` | 200 | 600 | 0 | 0.20 | 0.870 | 0.098 | 34.3939 | 34.4126 | 34.2521 | 34.4126 | `v13_30s_s2` | +0.0187 | 37.19 |
| 20 | `17_cost_bimodal_extreme` | bench | `cost_bimodal_extreme` | 500 | 0 | 0 | 1.00 | 0.980 | 0.003 | 33.9217 | 33.9352 | 33.4583 | 33.9352 | `v13_30s_s2` | +0.0134 | 35.19 |
| 21 | `11_gain_sym_metric` | bench | `gain_sym_metric` | 500 | 0 | 0 | 1.00 | 0.000 | inf | 97.5174 | 97.5236 | 97.5087 | 97.5236 | `v13_30s_s1` | +0.0061 | 98.01 |
| 22 | `r20262_00_n500_roles_zero_sparse_none_s5_m1` | rgen | `rgen_roles_zero_sparse_none_s5_m1` | 500 | 250 | 0 | 1.00 | 0.163 | inf | 72.7458 | 72.7500 | 72.5858 | 72.7500 | `v13_30s_s1` | +0.0043 | 73.75 |
| 23 | `14_risk_planted_safe` | bench | `risk_planted_safe` | 500 | 500 | 0 | 0.23 | 0.000 | inf | 66.0444 | 66.0458 | 65.9098 | 66.0458 | `v13_30s_s2` | +0.0014 | 67.12 |
| 24 | `r20261_18_n200_roles_sparse_none_none_s1_m0.05` | rgen | `rgen_roles_sparse_none_none_s1_m0.05` | 200 | 0 | 0 | 1.00 | 0.499 | 50.081 | 54.8433 | 54.8440 | 54.8162 | 54.8440 | `v13_30s_s2` | +0.0006 | 55.10 |
| 25 | `f9091c15` | mkfresh | `fresh_gain_vs_risk_anti` | 500 | 0 | 0 | 1.00 | 0.000 | inf | 39.5799 | 39.5802 | 39.5216 | 39.5802 | `v13_30s_s2` | +0.0003 | 39.59 |
| 26 | `15_gain_vs_risk_anti` | bench | `gain_vs_risk_anti` | 500 | 0 | 0 | 1.00 | 0.000 | inf | 39.5866 | 39.5867 | 39.5325 | 39.5867 | `v13_30s_s2` | +0.0001 | 39.59 |
| 27 | `06_med_n100_balanced` | bench | `med_n100_balanced` | 100 | 200 | 0 | 0.24 | 0.870 | 0.081 | 35.0164 | 35.0164 | 35.0164 | 35.0164 | `v13_30s_s2` | +0.0000 | 37.81 |
| 28 | `08_gain_dense_unif` | bench | `gain_dense_unif` | 500 | 0 | 0 | 1.00 | 0.000 | inf | 99.6887 | 99.6887 | 99.4524 | 99.6887 | `v13_30s_s2` | +0.0000 | 99.69 |
| 29 | `09_gain_sparse_planted` | bench | `gain_sparse_planted` | 500 | 0 | 0 | 1.00 | 0.000 | inf | 88.3146 | 88.3146 | 88.3146 | 88.3146 | `v13_30s_s2` | +0.0000 | 88.31 |
| 30 | `12_gain_q0_tiny_s` | bench | `gain_q0_tiny_s` | 500 | 0 | 0 | 1.00 | 0.000 | inf | 4.2811 | 4.2811 | 4.1235 | 4.2811 | `v13_30s_s2` | +0.0000 | 4.28 |
| 31 | `13_risk_pure_unif` | bench | `risk_pure_unif` | 500 | 0 | 0 | 1.00 | 0.000 | inf | 49.8853 | 49.8853 | 49.7541 | 49.8853 | `v13_30s_s2` | +0.0000 | 49.89 |
| 32 | `16_cost_pure_unif` | bench | `cost_pure_unif` | 500 | 0 | 0 | 1.00 | 0.952 | 0.026 | 19.3104 | 19.3104 | 19.3104 | 19.3104 | `v13_30s_s2` | +0.0000 | 19.31 |
| 33 | `18_cost_sidney_trap_dag` | bench | `cost_sidney_trap_dag` | 500 | 490 | 0 | 1.00 | 0.098 | 0.051 | 18.5042 | 18.5042 | 18.5042 | 18.5042 | `v13_30s_s2` | +0.0000 | 45.37 |
| 34 | `19_cost_dense_dag_tight` | bench | `cost_dense_dag_tight` | 500 | 5000 | 0 | 1.00 | 0.990 | 0.005 | 23.6078 | 23.6078 | 23.3553 | 23.6078 | `v13_30s_s2` | +0.0000 | 25.85 |
| 35 | `22_win_tight_w6` | bench | `win_tight_w6` | 500 | 0 | 0 | 0.01 | 0.952 | 0.028 | 20.9541 | 20.9541 | 20.9059 | 20.9541 | `v13_30s_s2` | +0.0000 | 23.51 |
| 36 | `23_win_tight_w20_dag` | bench | `win_tight_w20_dag` | 500 | 2000 | 0 | 0.04 | 0.952 | 0.028 | 25.8532 | 25.8532 | 25.4195 | 25.8532 | `v13_30s_s2` | +0.0000 | 29.32 |
| 37 | `25_win_hall_partition` | bench | `win_hall_partition` | 500 | 1000 | 0 | 0.05 | 0.952 | 0.027 | 26.7271 | 26.7271 | 26.5735 | 26.7271 | `v13_30s_s2` | +0.0000 | 29.52 |
| 38 | `29_feasible_razor_b` | bench | `feasible_razor_b` | 500 | 1500 | 0 | 0.06 | 1.000 | 0.000 | 15.3890 | 15.3890 | 15.3103 | 15.3890 | `v13_30s_s2` | +0.0000 | 29.67 |
| 39 | `30_feasible_exact_smith_chain` | bench | `feasible_exact_smith_chain` | 500 | 5000 | 0 | 0.03 | 1.000 | 0.000 | 16.0419 | 16.0419 | 16.0143 | 16.0419 | `v13_30s_s2` | +0.0000 | 16.66 |
| 40 | `32_all3_balanced_n500_b` | bench | `all3_balanced_n500_b` | 500 | 5000 | 0 | 0.45 | 0.952 | 0.093 | 26.0524 | 26.0524 | 25.8380 | 26.0524 | `v13_30s_s2` | +0.0000 | 29.26 |
| 41 | `r20261_00_n200_low_sparse_dense_wide_s0.02_m0` | rgen | `rgen_low_sparse_dense_wide_s0.02_m0` | 200 | 1600 | 0 | 0.30 | 0.980 | 0.659 | 18.1749 | 18.1749 | 18.1749 | 18.1749 | `v13_30s_s2` | +0.0000 | 18.72 |
| 42 | `r20261_07_n500_low_sparse_dense_narrow_s5_m0.3` | rgen | `rgen_low_sparse_dense_narrow_s5_m0.3` | 500 | 4000 | 0 | 0.05 | 0.130 | 5.971 | 40.0917 | 40.0917 | 39.9389 | 40.0917 | `v13_30s_s2` | +0.0000 | 43.45 |
| 43 | `r20261_09_n200_sparse_sparse_sparse_narrow_s0_m0.3` | rgen | `rgen_sparse_sparse_sparse_narrow_s0_m0.3` | 200 | 100 | 0 | 0.05 | 0.987 | 0.254 | 18.5188 | 18.5188 | 18.4929 | 18.5188 | `v13_30s_s2` | +0.0000 | 19.57 |
| 44 | `r20261_10_n200_plantc_anti_dense_wide_s0.2_m0.05` | rgen | `rgen_plantc_anti_dense_wide_s0.2_m0.05` | 200 | 1600 | 0 | 0.27 | 0.827 | 2.279 | 37.8796 | 37.8796 | 37.8796 | 37.8796 | `v13_30s_s2` | +0.0000 | 38.10 |
| 45 | `r20261_12_n200_plantc_anti_none_none_s1_m0` | rgen | `rgen_plantc_anti_none_none_s1_m0` | 200 | 0 | 0 | 1.00 | 0.500 | 10.857 | 52.5024 | 52.5024 | 52.5024 | 52.5024 | `v13_30s_s2` | +0.0000 | 52.50 |
| 46 | `r20262_11_n300_unif_zero_chains_narrow_s0.2_m0` | rgen | `rgen_unif_zero_chains_narrow_s0.2_m0` | 300 | 285 | 3 | 0.05 | 0.833 | 2.260 | 25.1076 | 25.1076 | 25.1076 | 25.1076 | `v13_30s_s2` | +0.0000 | 37.28 |
| 47 | `f9091c24` | mkfresh | `fresh_win_fixed_anchors` | 500 | 500 | 50 | 0.50 | 0.909 | 0.052 | 31.7262 | 31.6931 | 29.9903 | 31.6931 | `v13_30s_s2` | -0.0331 | 37.10 |
| 48 | `24_win_fixed_anchors` | bench | `win_fixed_anchors` | 500 | 500 | 50 | 0.48 | 0.909 | 0.056 | 32.0038 | 31.9087 | 29.9975 | 31.9087 | `v13_30s_s1` | -0.0951 | 37.19 |

*(Note: ranks 47–48 are negative only because `dense_pins = 1` skips `big_sa`, so `v13_30s` and `v13_435` differ via beam-width wall-clock quantization and ILS variance.)*

## 4. Decomposition of Top 12 Gaps (Worst 5+ Highlighted)

`v4` is the representative `v13@4.35s` run closest to the 2-seed mean. `Shared (v4,ref)` is the fraction of directed adjacent edges in common; `Shared (s1,s2)` compares the two `v13@4.35s` seeds.

| Instance | Gap | RefSrc | Qual v4 → ref (ΔlogQ) | C/B v4 → ref (Δ(-C/B)) | Risk E v4 → ref (Δ(-0.002E)) | Shared (v4,ref) | Shared (s1,s2) | Smith dev v4 → ref |
|---|---:|---|---|---|---:|---:|---:|---|
| `r20261_05_n500_plant_anti_chains_none_s5_m0` | +1.2415 | `neon2_30s_s42` | 0.60455 → 0.61855 (+0.02289) | 0.17457 → 0.17984 (-0.00527) | 191.18 → 181.39 (+0.01957) | 11.0% | 30.5% | 0.254 → 0.353 |
| `f9091c10` | +0.4088 | `v13_30s_s2` | 0.90825 → 0.91059 (+0.00258) | 0.11364 → 0.11361 (+0.00003) | 19.93 → 19.54 (+0.00080) | 72.7% | 34.1% | 0.105 → 0.107 |
| `r20261_04_n300_plant_anti_none_anchors_s0.02_m1` | +0.3107 | `v13_30s_s2` | 0.79953 → 0.80775 (+0.01022) | 0.97755 → 0.97868 (-0.00114) | 56.86 → 55.68 (+0.00235) | 78.3% | 88.0% | 0.305 → 0.322 |
| `10_gain_clustered_roles` | +0.2696 | `v13_30s_s1` | 0.91775 → 0.91693 (-0.00090) | 0.12677 → 0.12290 (+0.00388) | 19.94 → 18.70 (+0.00247) | 46.3% | 42.1% | 0.148 → 0.135 |
| `20_cost_vs_gain_conflict` | +0.1659 | `v13_30s_s1` | 0.91498 → 0.92321 (+0.00895) | 0.88749 → 0.88809 (-0.00059) | 14.79 → 16.45 (-0.00332) | 38.3% | 38.7% | 0.070 → 0.069 |
| `r20261_02_n500_sparse_zero_chains_anchors_s1_m0.05` | +0.1510 | `v13_30s_s2` | 0.68962 → 0.69199 (+0.00342) | 0.57743 → 0.57787 (-0.00044) | 0.00 → 0.00 (+0.00000) | 88.6% | 95.0% | 0.202 → 0.202 |
| `31_all3_balanced_n500_a` | +0.1308 | `v13_30s_s1` | 0.95368 → 0.95442 (+0.00078) | 0.93688 → 0.93650 (+0.00038) | 53.92 → 53.09 (+0.00167) | 88.2% | 72.5% | 0.031 → 0.030 |
| `f9091c20` | +0.1228 | `v13_30s_s1` | 0.91676 → 0.92013 (+0.00367) | 0.88809 → 0.88782 (+0.00028) | 15.79 → 16.59 (-0.00160) | 41.3% | 37.5% | 0.076 → 0.072 |
| `27_dag_long_chains` | +0.1090 | `v13_30s_s1` | 0.86706 → 0.86822 (+0.00133) | 0.99962 → 0.99968 (-0.00006) | 77.95 → 76.90 (+0.00211) | 87.8% | 85.8% | 0.284 → 0.284 |
| `f9091c27` | +0.0838 | `v13_30s_s2` | 0.86793 → 0.87435 (+0.00737) | 0.99963 → 0.99999 (-0.00036) | 77.85 → 80.33 (-0.00496) | 27.9% | 33.1% | 0.263 → 0.263 |
| `21_cost_vs_all_unif` | +0.0799 | `v13_30s_s2` | 0.94507 → 0.94462 (-0.00048) | 0.95896 → 0.95509 (+0.00387) | 29.89 → 30.41 (-0.00105) | 33.7% | 100.0% | 0.062 → 0.058 |
| `f9091c21` | +0.0529 | `v13_30s_s2` | 0.94365 → 0.94410 (+0.00049) | 0.95572 → 0.95402 (+0.00170) | 29.31 → 29.87 (-0.00112) | 35.7% | 34.3% | 0.058 → 0.056 |

- On `r20261_05` (`25` disjoint chains of length `20`, `499` planted `S >= 80` edges mostly crossing chains, `anti` risk, loose budget `cs/B = 0.167`), `neon2_30s` beats even `v13_30s` by **`+0.6884`** (`35.9512` vs `35.2628`), finding **140** planted edges (`S >= 80`) vs `121–125` for `v13`, raising `G` by `+770.2`, cutting `E` by `-9.79`, deliberately spending `+0.53%` more budget (`C/B: 0.1746 → 0.1798`), and sharing only **11.0%** of adjacent edges with `v13` (`smith_dev: 0.254 → 0.353`).
- Notice on `UB_joint - ref`: the largest remaining gaps to `UB_joint` are `r20261_05` (`31.4`), `18_cost_sidney_trap_dag` (`26.9`), `27_dag_long_chains` (`23.9`), `f9091c27` (`22.7`), `r20261_02` (`19.9`), and `29_feasible_razor_b` (`14.3`) — all cases with long chains or Sidney-trap DAGs where the unconstrained Smith lower bound `cs` is far below the DAG-feasible minimum cost.

## 5. Diagnosed Mechanisms (with `solution_readable.cpp` References)

1. **Primary mechanism (confirmed & fixed): `run_sa` initial temperature freeze on DAG-chain instances (`solution_readable.cpp:2031–2045`, `2698`)**.
   - `run_sa` estimates `bt = median(-df) * 0.55` from single-node candidate shifts *without checking DAG feasibility*, then applies `T0 = bt * t0 * 0.68` with `t0 = 0.55` in `phase_ils:2698` — stacking to **`0.206 × median(-df)`** (whereas `neon2` uses `2.5 × med_d`, ~12× hotter).
   - Measuring `init_acc` (first 65,536 steps), overall `acc`, and `dag_pass` (`can_shift_r` pass rate among Metropolis-accepted moves) across 21 pool instances revealed a sharp collapse exclusively on long-chain DAGs:
     - `r20261_05`: `T0 = 0.00057–0.00062` (`0.18 × top_eg`), `init_acc = 2.4–2.8%`, `acc = 0.22–0.27%`, **`dag_pass = 5.7–6.0%`** (candidate 3-opt accepted only `154 / 5.12M = 0.003%`!). Even at 15 s (`v13_diag15`), `big_sa` stayed frozen at `34.94` and ILS only reached `35.17`.
     - `27_dag_long_chains`: `T0 = 0.00050`, `init_acc = 1.47%`, `acc = 0.18%`, `dag_pass = 5.6%`.
     - `f9091c27`: `T0 = 0.00057`, `init_acc = 2.33%`, `acc = 0.26%`, `dag_pass = 10.3%`.
     - All other 16 non-dense instances had `init_acc = 6.1–17.7%`, `acc = 0.51–2.01%`, and `dag_pass = 21–100%`.
   - Controlled `T0` sweep (`T0M = 1, 2, 4, 6`, seed 1, 4.35 s) on `r20261_05`: **`34.5435 → 35.2975 → 35.8462 → 35.8572`** (`+1.314` pts!), while `neon2` at 4.35 s scored only `33.52–33.82`. (Disabling local block rotations `NOLOCROT` hurt `r20261_05`: `34.7270 → 34.4825`, and `35.78 → 35.20` at `T0M=6`, so local block rotations are essential on chains.)
2. **Clustered-roles family (`f9091c10` `+0.4088`, `10_gain_clustered_roles` `+0.2696`)**:
   - In 15 s trajectory logs, `big_sa` (2.38 s, `28.3M` iters) made **`0.0000` improvement** on both (`77.8407 → 77.8407` and `77.9170 → 77.9170`); all later gains came from the ILS loop (`+0.1909` and `+0.1232`). Raising `T0M` (`1..6`) did not unlock `big_sa` (`77.8614–77.8665` and `77.9365–78.0168`).
   - Early-aborting stalled `big_sa` at `pr >= 0.52` (`ab52`) was tested in `ab_chains` and **regressed** (`-0.2173`, `W/L = 3/4`), so it was not adopted.
3. **Dense-anchor family (`r20261_04` `+0.3107`, `r20261_02` `+0.1510`, `24_win_fixed_anchors` `-0.0951`, `f9091c24` `-0.0331`)**:
   - `dense_pins = (pinned_cnt >= max(8, N/20))` (`solution_readable.cpp:242`) **skips `big_sa` entirely** (`line 2693`) and spends `~2.1–2.25 s` in `phase_beam_p0`.
   - Forcing `big_sa` when `dense_pins = 1` (`DENSESA`, seed 1, 4.35 s) **hurt** `r20261_04` (`26.8406 → 26.7784`, `-0.062`) and `r20261_02` (`38.7176 → 38.6062`, `-0.111`), and only helped `24` (`32.0197 → 32.0935`, `+0.074`, vanishing at `T0M=4`: `32.0183`). Not adopted.

## 6. Candidate Fix (`variant.patch`), Compression Check, & Interleaved A/B Results

### Patch Design (`variant.patch`)
A minimal **big-SA-only feasible-acceptance thermostat** in `run_sa` (`!pc && dur > 1.0`): during the first `8%` of progress (`pr < 0.08`), after every `16,384` iterations, if feasible accepted moves `ta < tn * 0.06` and `T0 < 0.04`, boost `T0 = min(0.04, T0 * 1.65)` and update `lr = log(T1 / T0)`; otherwise lock (`td = true`).
- **Trigger audit (`SEED=1`)**:
  - `r20261_05`: `BOOST` twice (`0.00057 → 0.00093 → 0.00154`), `LOCK` at `pr=0.003, af=0.147`.
  - Unseen `r20263_26` (`N=500, clust, anti, chains, s1`): `BOOST` twice (`0.00039 → 0.00064 → 0.00106`), `LOCK` at `pr=0.004, af=0.111`.
  - `r101_31` (`N=200, plant, zero, chains, s5`): `BOOST` once (`0.00165 → 0.00272`), `LOCK` at `pr=0.001, af=0.131`.
  - `27_dag_long_chains` / `f9091c27` / `28_dag` / `r20263_29`: boosted `1–2×` then locked by `pr=0.003`.
  - `r20262_00`: `LOCK` immediately at `pr=0.001, af=0.064` (untouched).
  - `f9091c24`, `r101_37`: `big_sa` skipped (`dense_pins = 1`, untouched).
- **Compression & syntax check** (via `bench/compress.py` imported against `src/variant_clean.cpp`, real `solution.cpp` untouched):
  - Baseline `solution.cpp`: `65,225 B` CRLF (`310 B` headroom).
  - Variant compressed: **`64,851 B` LF / `65,394 B` CRLF** (`543` lines, `max_depth: 3`, **`+169 B` CRLF**, **`141 B` headroom left** `< 65,536 B`).
  - `Bijection VERIFIED: 237996 readable tokens <-> 238846 compressed tokens`.
  - Zero warnings under `g++ -O2 -std=c++17 -Wall -Wextra -Wshadow -Wno-misleading-indentation -Werror -fsyntax-only`.

### Interleaved A/B (`ab.py`, 2 workers, 2 seeds, default `TIME_LIMIT_SEC=4.35`, all `invalid=0`)

| Experiment | Subset (n) | v13 | Candidate | Δ | W/T/L (±0.005) | W/L (exact) | maxT |
|---|---|---:|---:|---:|---|---|---:|
| `ab_chains.json` (early prototype, all `run_sa`) | `ab_chains` (10) | 380.9423 | `th05`: 381.7191 | +0.7768 | — | 4/2 | 4.38 s |
| `ab_chains.json` | `ab_chains` (10) | 380.9423 | `th08`: 381.5727 | +0.6304 | — | 5/2 | 4.38 s |
| `ab_chains.json` (negative) | `ab_chains` (10) | 380.9423 | `ab52`: 380.7250 | -0.2173 | — | 3/4 | 4.38 s |
| `ab_chains_all20.json` (big-SA only) | ALL (20) | 721.2775 | `th04b`: 722.2607 | +0.9833 | 6/11/3 | 6/5 | 4.38 s |
| `ab_chains_all20.json` (big-SA only) | ALL (20) | 721.2775 | **`th06b`: 722.7205** | **+1.4431** | **6/12/2** | **7/4** | 4.37 s |
| ↳ breakdown (`th06b`) | `r20261_05` (1) | 34.9982 | 35.9486 | +0.9504 | 1/0/0 | — | — |
| ↳ breakdown (`th06b`) | `ab_chains` other (9) | 345.8726 | 346.0908 | +0.2182 | 4/5/0 | — | — |
| ↳ breakdown (`th06b`) | **`r20263` unseen chains (10)** | 340.4067 | 340.6812 | **+0.2745** | **1/7/2** | — | — |
| `ab_broad48.json` (clean `variant.patch`) | **ALL `pool/` (48)** | 1826.0779 | **`therm06`: 1826.6910** | **+0.6131** | **8/30/10** | **9/12** | 4.39 s |
| ↳ breakdown | `bench` 06–32 (27) | 1029.1507 | 1029.1372 | -0.0134 | 4/20/3 | — | — |
| ↳ breakdown | `mkfresh` c10–c31 (7) | 281.0426 | 280.9362 | -0.1064 | 2/2/3 | — | — |
| ↳ breakdown | `rgen` (14) | 515.8846 | 516.6176 | +0.7329 | 2/8/4 | — | — |
| ↳ path split | non-dense (42) | — | — | **+0.9145** | — | — | — |
| ↳ path split | `dense_pins` (6, identical code path) | — | — | -0.3014 | — | — | — |

- Notable `ab_chains_all20` (`th06b`) per-instance deltas: `r20261_05` **+0.950**, unseen `r20263_26` **+0.342**, `r101_37` +0.102 (`dense_pins`, timing noise), `r101_21` +0.052, `r101_31` +0.042; worst loss: unseen `r20263_29` (`-0.061`).
- Notable `ab_broad48` (`therm06`) per-instance deltas: `r20261_05` **+1.0395** (seed 1 hit `36.201`, beating `neon2_30s = 35.951` and `v13_30s = 35.263`), `f9091c10` +0.039, `20_cost` +0.021, `21_cost` +0.019, `26_dag` +0.014, `27_dag` +0.012. Worst *actual non-dense* losses: `r20262_00` (`-0.112`, thermostat locked immediately without boosting — pure timing noise), `28_dag_max_m5000_sparse_s` (`-0.043`, tight budget `cs/B=0.971`), `f9091c27` (`-0.039`, tight budget `C/B=0.9996`). The top apparent regressions (`r20261_04: -0.223`, `f9091c24: -0.100`, `24: -0.026`) are all `dense_pins = 1` (identical code path, pure load/beam-width noise).

### Negative Results Summary
- Global `T0M = 2..6` without acceptance gating: flat/slightly negative on `27`, `f9091c27`, `f9091c10`, `10_gain`, `20_cost`, `31_all3`, `21_cost` (`-0.089` to `+0.035`).
- Early-aborting stalled `big_sa` at `pr >= 0.52` (`ab52`): `-0.2173` on `ab_chains`.
- Forcing `big_sa` on `dense_pins = 1` (`DENSESA`): `-0.062` on `r20261_04`, `-0.111` on `r20261_02`.
- Disabling local block rotations (`NOLOCROT`) on `r20261_05`: `-0.24` at `T0M=1`, `-0.58` at `T0M=6`.
- Applying the thermostat inside short ILS SA calls (`ab_chains.json` vs `ab_chains_all20.json`): hurt `dense_pins` cases (`r101_37: -0.168`) and `r101_31` at `th08` (`-0.273`); scoping to `dur > 1.0` eliminated this.

## 7. Honest Assessment of the ~15-Point Online Gap

- Across the 48 local instances, `v13@30s` only beat `v13@4.35s` by `+2.604` total (`+0.054`/inst), and `neon2@30s` beat `v13@30s` on **only 1/48** (`r20261_05`).
- `variant.patch` (`+169 B` CRLF, `141 B` left) cleanly fixes a **real, reproducible DAG-chain SA freeze** (`+0.95` to `+1.04` on `r20261_05`, `+0.27` on 10 unseen `r20263` chains, `+0.91` on the 42 non-dense pool cases, neutral on `bench` `-0.013`). Note a mild caution: on razor-tight DAGs (`28_dag`, `f9091c27`), it nudged scores down by `~0.04`.
- It does **not** explain a 15-point online gap unless the hidden 25 tests contain many loose/moderate-budget long-chain DAG instances with strong edge barriers.

## 8. Kept Files & Reproduction

- Scripts: `build_pool.py`, `compute_bounds.py`, `run_sweep.py`, `analyze_headroom.py`, `ab.py`.
- Data/JSONs: `pool_manifest.json`, `bounds.json`, `sweep_events.jsonl`, `sweep_results.json`, `headroom_analysis.json`, `ab_chains.json`, `ab_chains_all20.json`, `ab_broad48.json`.
- Patch: `variant.patch` (against `/home/feifeishomeserver/ICPC/solution_readable.cpp`).
- Inputs kept for reproduction: `pool/` (48 instances; 27 symlinked to `bench/cases/`), `ab_chains/` (10), `ab_fresh_chains/` (10).
- Cleaned up: compiled binaries (`bin/`), scratch logs/outs (`logs/`, `outs/`, `about/`), redundant raw generator dumps (`raw_rgen/`, `raw_rgen2/`, `raw_fresh/`, `ab_r101/`, `ab_r20263/`), and scratch source copies (`src/` except `variant_clean.cpp`).
