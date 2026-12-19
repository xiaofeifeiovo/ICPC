# Helium2 Tuning Report (Non-Big-SA Components of `v15`)

All work performed inside `/Users/feifeixiao/Desktop/ICPC/tmp/v15/helium2/` on macOS (Apple clang, `TIME_LIMIT_SEC=4.35`, `--workers 2`, seeds `11–22`). No root files, pools, or `tmp/v15/bin/` were modified. All 4,220 timed A/B runs across Batches 1–11 (plus 64 diagnostic runs) finished with **0 invalid outputs**.

## 1. Executive Summary

We found **three complementary, size-neutral (total −1 B readable, −25 B LF / −18 B CRLF compressed) constant changes** outside the big anneal's duration, start temperature, and move weights:

1. **`Rng::pick_cand` Zipf rank tiers** (`3/12/30/all @ 25/35/25/15%` → **`1/4/12/all @ 30/35/25/10%`**): raises rank-0 probability from 12.3% to 41.0% while preserving an 8.1% full-list tail.
   - Tuning (`pool` 48 + `spool2` 16, 4 seeds `15,16,19,20`): **`+5.236 / seed`** (se `0.724`, z **`+7.23`**, W/L **`44/11`**, **7/7 families positive**; `pool +1.796`, `spool2 +3.440`).
2. **Candidate-selection probability in `run_sa` single-node and block shifts** (lines 2119 & 2150: `72` → **`88`**): cuts wasted random proposals on large-window instances while leaving swap (`72`) and reversal (`70`) untouched.
   - Incremental over `zipf` (3 seeds `16,19,20`): **`+1.285 / seed`** (se `0.580`, z **`+2.22`**, W/L **`35/21`**, **7/7 families positive**; `pool +0.419`, `spool2 +0.867`).
3. **ILS loop restart temperature and perturbation** (line 2717: `tt[] = {0.30, 0.70, 1.35}; tp[] = {0, 3, 7};` → **`tt[] = {0.25, 0.25, 0.25}; tp[] = {0, 0, 0};`**): removes the destructive `tp={3,7}` + hot `{0.70,1.35}` rounds (which scored `0/200` and `2/178` improvements in diagnostics) while retaining the existing `sg >= 3` stagnation escalation.
   - Incremental across 4 tuning seeds (`12` vs `base`, `17,19,20` vs `z_cp88`): **`+0.999 / seed`** (se `0.511`, z `+1.96`, W/L **`37/16`**, **7/7 families positive**; `pool +0.606`, `spool2 +0.393`). On `17,19,20` vs `z_cp88` alone: `+0.650 / seed` (se `0.567`, z `+1.15`, W/L `32/21`).
   - Confirmed out-of-sample on holdout `pool_h` vs `z_cp88` (seeds `21,22`): **`+1.266`** (se `0.541`, z **`+2.34`**, W/L **`27/13`**, **5/5 families positive**).

**Combined candidate `zc88_gnt` vs `v15`:**
- **Tuning (`pool` 48 + `spool2` 16, seeds `17,19,20`)**: **`+7.461 / seed`** (se `0.840`, z **`+8.88`**, W/L **`47/8`**, **7/7 families positive**; `pool +2.980`, `spool2 +4.481`).
- **Untouched holdout (`pool_h`, 48 cases, seeds `21,22`, vs `tmp/v15/bin/v15`)**: **`+3.260`** (se `0.547`, z **`+5.96`**, W/L **`33/8`**, **5/5 families positive**, worst single case **`-0.047`**, quality `0.8751 → 0.8764`, risk/edge `0.1539 → 0.1527`). For reference, `v15 − v14` on `pool_h` was `+1.174` (se `0.38`).
- **Legacy regression check (`bench` 32 + `hold` 30 + `mixed` 25 = 87 cases, seeds `21,22`, vs `tmp/v15/bin/v15`)**: **`-0.030`** (se `0.499`, W/L `25/20`; `bench -0.137`, `hold -0.254`, `mixed +0.361`). Neutral on legacy sets, which explains why these mis-tuned constants survived earlier tuning.
- **Size & verification (`cand_zc88_gnt.cpp`)**: readable `-1 B` (4 lines changed); compressed via `bench/compress.py` **`64,825 B LF / 65,375 B CRLF`** (`-25 B LF / -18 B CRLF` vs `v15`'s `64,850 / 65,393`; headroom under 65,536 B CRLF grows from `142 B` to `160 B`), token bijection verified (`56,873 ↔ 57,723` tokens), compiles cleanly with `-Wall -Wextra -Wshadow`.

---

## 2. Diagnostic Profile (`v15_diag.cpp`, `diag_64.json`, seed 11)

Before tuning, we instrumented a copy of `v15` across all 64 tuning cases (`pool` 48 + `spool2` 16, seed 11, 2 workers):

| Fam | n | `t_prop` | `t_sid` | `t_edf` | `t_ap` | `t_bl` | `t_bm` | `t_ms` | `bsa_t0` | `t_bsa` | `t_ils` | `rds` | `t_rb` | `rb` imp | `ms` imp |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| F1 | 15 | 0.002 | 0.001 | 0.089 | 0.015 | 0.004 | 1.144 | 0.047 | 1.316 | 2.371 | 0.651 | 6.7 | 0.129 | 3/20 | 14/60 |
| F1q | 5 | 0.002 | 0.001 | 0.070 | 0.027 | 0.004 | 1.028 | 0.061 | 1.202 | 2.385 | 0.753 | 8.0 | 0.110 | 2/8 | 7/20 |
| F1s | 6 | 0.002 | 0.001 | 0.088 | 0.027 | 0.004 | 0.970 | 0.058 | 1.161 | 2.072 | 1.105 | 13.3 | 0.131 | 2/12 | 5/24 |
| F2 | 16 | 0.003 | 0.001 | 0.054 | 0.011 | 0.002 | 1.156 | 0.029 | 0.769 | 1.779 | 1.294 | 15.9 | 0.171 | 8/41 | 13/64 |
| F3 | 6 | 0.011 | 0.001 | 0.062 | 0.023 | 0.003 | 1.156 | 0.078 | 1.159 | 1.962 | 1.033 | 14.2 | 0.157 | 3/10 | 4/24 |
| sp10 | 8 | 0.003 | 0.001 | 0.138 | 0.049 | 0.007 | 1.210 | 0.067 | 1.493 | 2.314 | 0.531 | 3.9 | 0.145 | 0/8 | 8/32 |
| ssq | 8 | 0.003 | 0.001 | 0.140 | 0.023 | 0.006 | 1.216 | 0.079 | 1.488 | 2.331 | 0.517 | 4.0 | 0.143 | 2/8 | 8/32 |

Key diagnostic findings:
- **ILS per-`k` productivity** (`rd % 3`):
  - `k=0` (`tt=0.30, tp=0`): `221` rounds → **`7` SA improvements, `23` VND/LNS improvements**.
  - `k=1` (`tt=0.70, tp=3`): `200` rounds → **`0` SA, `0` VND/LNS improvements**.
  - `k=2` (`tt=1.35, tp=7`): `178` rounds → **`0` SA, `2` VND/LNS improvements**.
- **Candidate rank distribution of final `best_pi` edges** (`cand_out` vs pure `e_val`, % in `[0–2, 3–11, 12–29, 30–39, 40–63, miss]`):
  - F1: `cand_out` `[59.6, 31.7, 6.9, 0.8, 0.7, 0.3]` vs `e_val` `[37.6, 41.6, 16.8, 2.1, 1.5, 0.4]`
  - F1q: `[61.1, 21.4, 8.9, 1.9, 4.8, 1.9]` (cases with `cb > 0.85` pushed 8–9% of edges to `40–63` due to `cp` jumping to `2.25`)
  - F1s: `[59.8, 28.1, 8.0, 1.1, 1.4, 1.6]`
  - F2: `[58.4, 31.9, 7.3, 1.0, 1.0, 0.4]`
  - F3: `[60.1, 34.5, 4.9, 0.4, 0.1, 0.0]`
  - sp10: `[63.5, 29.4, 5.4, 0.6, 0.6, 0.6]`
  - ssq: `[61.2, 29.6, 6.9, 0.7, 0.9, 0.6]`
  - Meanwhile default `pick_cand` (`3/12/30/all @ 25/35/25/15%`) sampled `[0–2]` only `37.0%` of the time and `[12–63]` `27.2%` of the time (rank `0` alone: `12.3%`).
- **Pre-big-SA beam search**: `t_bm` takes `1.0–1.25 s` (`1.6–2.0 s` on `dense_pins` F2), `phase_ap` had `0/64` improvements over `edf` (~`25 ms`), and `linked` beam succeeded `0/64` (~`4 ms`). (Despite `phase_ap` not improving `best_pts`, Batch 3 proved `frontier_beam` itself is essential.)
- **LNS sub-phases**: almost all `run_lns` time is spent in `lns_supernode` (`0.06–0.15 s`); `lns_merge_dp`, `lns_band_ap`, and `lns_gap_insert` each took `≤ 0.01 s`.
- **`F1s` `h=1` cases**: `o1501_14` (`n=123, sym=0.809`) and `o1501_19` (`n=123, sym=0.798`) trigger `h=1` (`t1=0.15, u=1.57`, ~`31–32` ILS rounds). All 8 `ssq` cases had `sym=0.437–0.569`, so `h=0` (`t1=1.5`).
- **Equivalence check**: `v15h.cpp` (generated by `mk_v15h.py`) matches `v15_orig.cpp` at default macros under `g++ -E -P -std=c++17` (only `i64 / 2` replaced by `* (double)0.5` for `MEET_ADJ_MUL` and trivial constant guards).

---

## 3. Complete Experiment Table (`pool` 48 + `spool2` 16 = 64 cases)

All batches used `tmp/v15/run_pool.py` (interleaved, `--workers 2`, `TIME_LIMIT_SEC=4.35`). Runs with wall time `>4.45 s` (`4–5` per 384 runs in Batches 1–8; `0` in Batches 9–11) are desktop scheduler stalls (max `5.57 s`, `0` invalid). `se` is the paired sum SE across cases/seeds; `z = sum / se`.

### Batch 1 — `b1_cand_cp.json` (vs `base`, seed `11`, 384 runs, inv 0, maxT 5.57s, >4.45s: 5)
| Variant | Knob / Value | Sum Δ | SE | z | W/L | `pool` | `spool2` | Per-family |
|---|---|---:|---:|---:|---|---:|---:|---|
| `cp02` | `CAND_CP_MUL=0.2` | -1.740 | 0.907 | -1.92 | 22/28 | -0.735 | -1.005 | F1 -0.665 F1q -0.008 F1s +0.000 F2 -0.070 F3 +0.007 sp10 -0.758 ssq -0.246 |
| `cp05` | `CAND_CP_MUL=0.5` | -1.708 | 0.841 | -2.03 | 21/30 | -0.508 | -1.199 | F1 -0.127 F1q +0.149 F1s -0.229 F2 -0.208 F3 -0.093 sp10 -0.532 ssq -0.667 |
| `cp18` | `CAND_CP_MUL=1.8` | -0.929 | 0.914 | -1.02 | 22/29 | -0.492 | -0.437 | F1 +0.094 F1q -0.213 F1s -0.091 F2 -0.300 F3 +0.018 sp10 +0.185 ssq -0.622 |
| `cp_flat` | `HI_V=1.0, CAP=1.5, MU=0` | -0.146 | 0.973 | -0.15 | 21/27 | -0.793 | +0.647 | F1 -0.428 F1q +0.036 F1s -0.150 F2 -0.273 F3 +0.023 sp10 +0.514 ssq +0.133 |
| `k24_40` | `CAND_K1=24, CAND_K2=40` | -1.240 | 0.730 | -1.70 | 20/31 | -0.813 | -0.427 | F1 +0.027 F1q -0.024 F1s -0.292 F2 -0.217 F3 -0.306 sp10 -0.066 ssq -0.361 |

Note on `cp_flat`: on the 33 cases where `cb_pre > 0.85` it was `+0.092`; on the 31 identical-path `cb_pre ≤ 0.85` cases it was `-0.238` (mean `|Δ| = 0.091`), establishing the single-seed noise floor. Default `cp = 1.0×` sits at the peak of the `0.2 / 0.5 / 1.0 / 1.8` curve.

### Batch 2 — `b2_ils_tt_tp.json` (vs `base`, seed `12`, 384 runs, inv 0, maxT 5.40s, >4.45s: 5)
| Variant | Knob / Value | Sum Δ | SE | z | W/L | `pool` | `spool2` | Per-family |
|---|---|---:|---:|---:|---|---:|---:|---|
| `ils_cool` | `tt={0.18,0.35,0.60}, tp={0,1,2}` | +0.319 | 0.869 | +0.37 | 30/26 | +0.050 | +0.269 | F1 -0.154 F1q +0.171 F1s +0.290 F2 -0.415 F3 +0.158 sp10 -0.215 ssq +0.484 |
| **`ils_gnt`** | **`tt={0.25,0.25,0.25}, tp={0,0,0}`** | **+2.045** | 1.119 | +1.83 | **37/19** | **+1.198** | **+0.846** | F1 -0.268 F1q +0.322 F1s +0.543 F2 +0.453 F3 +0.148 sp10 +0.090 ssq +0.756 |
| `ils_hotnp` | `tt={0.45,0.90,1.40}, tp={0,0,0}` | +0.103 | 0.869 | +0.12 | 29/27 | -0.594 | +0.697 | F1 -0.519 F1q +0.012 F1s -0.068 F2 -0.169 F3 +0.150 sp10 +0.066 ssq +0.631 |
| `ils_nop` | `tt={0.30,0.70,1.35}, tp={0,0,0}` | +0.496 | 1.090 | +0.46 | 31/24 | +0.418 | +0.078 | F1 -0.113 F1q +0.110 F1s +0.114 F2 +0.206 F3 +0.101 sp10 -0.433 ssq +0.511 |
| `ils_s12` | `ILSSL=0.12` | -0.549 | 0.809 | -0.68 | 25/28 | -0.428 | -0.121 | F1 -0.036 F1q +0.020 F1s -0.276 F2 -0.214 F3 +0.079 sp10 -0.149 ssq +0.027 |

Note: `ils_gnt` keeps `ILS_PS_SG=3` (default), so perturbation still escalates only after `sg >= 3` stagnant rounds while normal rounds run gentle `tt=0.25, tp=0` SA. In `b2`, `bsa_skip=0` (59 cases) gained `+1.924` and `bsa_skip=1` (5 cases) gained `+0.121`; the two `h=1` `F1s` cases (`o1501_14`, `o1501_19`) gained `+0.291` and `+0.326`.

### Batch 3 — `b3_pre_time.json` (vs `base`, seed `13`, 384 runs, inv 0, maxT 5.23s, >4.45s: 5)
| Variant | Knob / Value | Sum Δ | SE | z | W/L | `pool` | `spool2` | Per-family |
|---|---|---:|---:|---:|---|---:|---:|---|
| `bm020` | `BM_F=0.15, DN=0.20, DW=0.25` | -1.760 | 1.221 | -1.44 | 25/34 | -0.853 | -0.907 | F1 +0.082 F1q -0.493 F1s +0.169 F2 -0.623 F3 +0.012 sp10 -0.498 ssq -0.410 |
| `bm045` | `BM_F=0.25, DN=0.45, DW=0.45` | -1.622 | 1.012 | -1.60 | 23/32 | -0.747 | -0.875 | F1 +0.277 F1q -0.219 F1s -0.524 F2 -0.256 F3 -0.024 sp10 -0.658 ssq -0.217 |
| `bmskip` | `BM_SKIP=1` | -5.258 | 1.893 | -2.78 | 20/39 | -4.563 | -0.696 | F1 -0.682 F1q -0.105 F1s -1.376 F2 -2.441 F3 +0.041 sp10 -0.439 ssq -0.257 |
| `msmore` | `MS_F=0.60, D=0.45, S0=0.20, S1=0.08` | +0.891 | 0.869 | +1.02 | 29/17 | +0.435 | +0.456 | F1 +0.378 F1q -0.276 F1s -0.134 F2 +0.265 F3 +0.203 sp10 +0.362 ssq +0.094 |
| `msskip` | `MS_SKIP=1` | +0.134 | 0.879 | +0.15 | 25/28 | -0.387 | +0.521 | F1 -0.075 F1q -0.155 F1s -0.289 F2 +0.020 F3 +0.112 sp10 +0.579 ssq -0.058 |

Cutting `frontier_beam` hurts sharply even on the 60 non-`dense_pins` cases (`bmskip -2.953`, `bm045 -1.551`) and catastrophically on the 4 `dense_pins` F2 cases (`bmskip -2.305`). Extending it (`zc88_bm`, Batch 7) also hurt (`-1.098`). Default beam budget is well-calibrated.

### Batch 4 — `b4_pc_k.json` (vs `base`, seed `14`, 384 runs, inv 0, maxT 5.34s, >4.45s: 5)
| Variant | Knob / Value | Sum Δ | SE | z | W/L | `pool` | `spool2` | Per-family |
|---|---|---:|---:|---:|---|---:|---:|---|
| `k56_8` | `CAND_K1=56, CAND_K2=8` | +0.157 | 1.083 | +0.14 | 25/24 | -0.202 | +0.359 | F1 -0.125 F1q +0.161 F1s +0.257 F2 -0.483 F3 -0.013 sp10 +0.293 ssq +0.066 |
| `k96` | `MAXK=96, K1=60, K2=36` | -0.182 | 0.922 | -0.20 | 24/31 | -0.080 | -0.101 | F1 -0.731 F1q +0.608 F1s +0.205 F2 -0.053 F3 -0.111 sp10 -0.433 ssq +0.331 |
| `pc_flat` | `5/16/36/all @ 15/30/30/25%` | -4.808 | 1.271 | -3.78 | 14/40 | -1.759 | -3.049 | F1 -1.440 F1q +0.038 F1s +0.345 F2 -0.580 F3 -0.122 sp10 -1.544 ssq -1.505 |
| **`pc_sharp`** | **`3/10/24/all @ 45/35/14/6%`** | **+3.810** | 1.086 | **+3.51** | **33/20** | **+1.161** | **+2.648** | F1 +0.758 F1q +0.388 F1s -0.136 F2 -0.107 F3 +0.259 sp10 +1.446 ssq +1.202 |
| `pc_top6` | `6/18/40/all @ 40/35/17/8%` | -1.292 | 1.092 | -1.18 | 24/25 | -0.703 | -0.589 | F1 -0.507 F1q -0.064 F1s +0.145 F2 -0.316 F3 +0.038 sp10 -0.468 ssq -0.121 |

(Note: `pc_flat` used `PC_P1=15, PC_P2=45, PC_P3=75`, so cumulative probabilities `15/45/75/100` → band weights `15/30/30/25%`.)

### Batch 5 — `b5_pc_sweep.json` (vs `base`, seed `15`, 384 runs, inv 0, maxT 5.29s, >4.45s: 4)
| Variant | Knob / Value (`P(rank 0)`) | Sum Δ | SE | z | W/L | `pool` | `spool2` | Per-family |
|---|---|---:|---:|---:|---|---:|---:|---|
| `pc_sharp` | `3/10/24/all @ 45/35/14/6%` (`19%`) | +2.288 | 1.225 | +1.87 | 30/26 | -0.116 | +2.405 | F1 +0.505 F1q -0.353 F1s +0.203 F2 -0.364 F3 -0.107 sp10 +1.992 ssq +0.413 |
| `pc_sh60` | `3/9/20/all @ 60/28/9/3%` (`24%`) | +4.962 | 1.447 | +3.43 | 39/20 | +0.479 | +4.483 | F1 +0.690 F1q -0.333 F1s -0.018 F2 +0.033 F3 +0.107 sp10 +2.985 ssq +1.498 |
| `pc_sh75` | `3/8/18/all @ 75/18/5/2%` (`32%`) | +2.806 | 1.220 | +2.30 | 33/25 | +0.666 | +2.140 | F1 +0.719 F1q +0.151 F1s -0.077 F2 -0.314 F3 +0.188 sp10 +1.779 ssq +0.361 |
| `pc_t2` | `2/8/20/all @ 50/32/13/5%` (`30%`) | +4.715 | 1.463 | +3.22 | 37/22 | +0.454 | +4.261 | F1 +0.697 F1q -0.270 F1s -0.043 F2 +0.071 F3 -0.001 sp10 +3.199 ssq +1.063 |
| **`pc_zipf`** | **`1/4/12/all @ 30/35/25/10%` (`41%`)** | **+5.986** | 1.640 | **+3.65** | **39/17** | **+1.795** | **+4.192** | F1 +1.353 F1q +0.384 F1s +0.032 F2 +0.005 F3 +0.020 sp10 +3.410 ssq +0.782 |

Note: `pc_zipf` gave `7/7` families positive, raising mean quality `0.8660 → 0.8674` and lowering risk/edge `0.1619 → 0.1592`.

### Batch 6 — `b6_zipf_cp.json` (vs `base`, seed `16`, 384 runs, inv 0, maxT 5.28s, >4.45s: 4)
| Variant | Knob / Value (`P(rank 0)`) | Sum Δ | SE | z | W/L | `pool` | `spool2` | Per-family |
|---|---|---:|---:|---:|---|---:|---:|---|
| `zipf` | `1/4/12/all @ 30/35/25/10%` (`41%`) | +4.732 | 1.342 | +3.53 | 38/15 | +1.819 | +2.913 | F1 +0.861 F1q +0.154 F1s +0.214 F2 +0.358 F3 +0.233 sp10 +1.485 ssq +1.429 |
| `z_p50` | `1/4/12/all @ 50/28/16/6%` (`58%`) | +3.037 | 1.027 | +2.96 | 33/19 | +1.138 | +1.899 | F1 +0.771 F1q -0.154 F1s +0.142 F2 -0.020 F3 +0.398 sp10 +1.314 ssq +0.585 |
| `z_p65` | `1/3/10/all @ 65/22/10/3%` (`73%`) | -0.227 | 1.197 | -0.19 | 28/26 | -0.029 | -0.197 | F1 +0.248 F1q -0.425 F1s +0.091 F2 +0.053 F3 +0.003 sp10 -0.379 ssq +0.181 |
| **`z_cp88`** | **`zipf` + `CAND_PROB=88` (L2119, 2150)** | **+5.499** | 1.172 | **+4.69** | **41/11** | **+1.833** | **+3.666** | F1 +0.749 F1q +0.309 F1s +0.076 F2 +0.143 F3 +0.556 sp10 +1.814 ssq +1.852 |
| `z_cp95` | `zipf` + `CAND_PROB=95` (L2119, 2150) | +6.300 | 1.385 | +4.55 | 39/15 | +1.167 | +5.134 | F1 +0.761 F1q +0.022 F1s -0.029 F2 +0.250 F3 +0.163 sp10 +3.015 ssq +2.119 |

Vs `zipf` directly on seed 16: `z_cp88` = `+0.766` (W/L `35/17`), `z_cp95` = `+1.568` (W/L `29/26`, weaker on `pool`: `+1.167` vs `+1.833`).

### Batch 7 — `b7_stack.json` (seed `17`, 384 runs, inv 0, maxT 5.32s, >4.45s: 4)
Vs `z_cp88`:
| Variant | Knob / Value | Sum Δ | SE | z | W/L | `pool` | `spool2` | Per-family |
|---|---|---:|---:|---:|---|---:|---:|---|
| `base` | `v15` | -7.118 | 1.455 | -4.89 | 11/44 | -2.900 | -4.217 | F1 -1.545 F1q -0.369 F1s -0.300 F2 -0.428 F3 -0.259 sp10 -1.924 ssq -2.293 |
| `zc88_bm` | `z_cp88` + `BM_F=0.62, DN=1.70, DW=1.20` | -1.098 | 0.920 | -1.19 | 26/28 | -0.134 | -0.965 | F1 +0.205 F1q +0.266 F1s -0.210 F2 -0.266 F3 -0.128 sp10 -0.303 ssq -0.661 |
| `zc88_ghi` | `zc88_gnt` + `sf=0.55, sr=0.75, MAX=0.85, STAG=0` | -0.150 | 0.985 | -0.15 | 33/21 | +0.466 | -0.616 | F1 -0.053 F1q +0.162 F1s +0.501 F2 -0.017 F3 -0.127 sp10 -0.397 ssq -0.218 |
| **`zc88_gnt`** | **`z_cp88` + `ils_gnt`** | **+0.707** | 0.824 | +0.86 | **34/21** | **+0.921** | -0.215 | F1 +0.214 F1q +0.160 F1s +0.401 F2 +0.014 F3 +0.133 sp10 +0.338 ssq -0.553 |
| `zc88_ms` | `z_cp88` + `msmore` | -0.855 | 0.987 | -0.87 | 25/30 | -0.431 | -0.424 | F1 -0.363 F1q +0.096 F1s +0.105 F2 -0.125 F3 -0.144 sp10 -0.450 ssq +0.026 |

Vs `base`: `zc88_gnt` = **`+7.824`** (se `1.374`, z **`+5.69`**, W/L **`44/8`**, `pool +3.822`, `spool2 +4.002`, risk/edge `0.1610 → 0.1585`).

### Batch 8 — `b8_on_gnt88.json` (vs `gnt88` = `zc88_gnt`, seed `18`, 384 runs, inv 0, maxT 5.21s, >4.45s: 5)
| Variant | Knob / Value | Sum Δ | SE | z | W/L | `pool` | `spool2` | Per-family |
|---|---|---:|---:|---:|---|---:|---:|---|
| `g_all92` | `CAND_PROB=92` on all 4 sites (`v15h2.cpp`) | -0.432 | 1.283 | -0.34 | 28/30 | +0.610 | -1.042 | F1 +0.547 F1q -0.416 F1s -0.136 F2 +0.372 F3 +0.242 sp10 -0.634 ssq -0.408 |
| `g_all96` | `CAND_PROB=96` on all 4 sites (`v15h2.cpp`) | -1.695 | 1.287 | -1.32 | 24/32 | -0.703 | -0.991 | F1 +0.520 F1q -0.508 F1s -0.562 F2 +0.014 F3 -0.167 sp10 -0.577 ssq -0.414 |
| `g_ma1` | `MEET_ADJ_MUL=1.0` | -0.621 | 1.069 | -0.58 | 24/32 | -0.494 | -0.126 | F1 +0.916 F1q -0.539 F1s -0.434 F2 -0.406 F3 -0.031 sp10 -0.145 ssq +0.019 |
| `g_rbrev` | `RB_MODE=1` (`refine_band` rev first) | -1.601 | 1.104 | -1.45 | 24/32 | +0.028 | -1.629 | F1 +0.198 F1q -0.161 F1s +0.243 F2 -0.330 F3 +0.078 sp10 -1.380 ssq -0.249 |
| `g_rbskp` | `RB_MODE=2` (skip `refine_band`) | -0.809 | 1.177 | -0.69 | 26/29 | -0.323 | -0.486 | F1 +0.590 F1q -0.466 F1s -0.276 F2 +0.121 F3 -0.292 sp10 +0.157 ssq -0.642 |

All five challengers lost to `gnt88` (`2176.241` total on seed 18).

### Batch 9 — `b9_ablate_2s.json` (nested ablation, seeds `19,20`, 512 runs, inv 0, maxT 4.40s, >4.45s: 0)
| Comparison | Sum Δ / seed | SE | z | W/L | `pool` | `spool2` | Per-family |
|---|---:|---:|---:|---|---:|---:|---|
| `zipf − base` | **+5.113** | 0.986 | +5.19 | 40/11 | +1.786 | +3.327 | F1 +0.912 F1q +0.436 F1s +0.173 F2 +0.195 F3 +0.069 sp10 +1.842 ssq +1.485 |
| `z_cp88 − zipf` | **+1.545** | 0.765 | +2.02 | 28/25 | +0.621 | +0.924 | F1 +0.198 F1q -0.007 F1s +0.207 F2 +0.136 F3 +0.087 sp10 +0.742 ssq +0.182 |
| `zc88_gnt − z_cp88` | **+0.622** | 0.744 | +0.84 | 31/20 | +0.152 | +0.470 | F1 +0.193 F1q +0.128 F1s +0.036 F2 -0.151 F3 -0.055 sp10 -0.032 ssq +0.503 |
| `zc88_gnt − base` | **+7.279** | 1.056 | **+6.89** | **45/11** | **+2.558** | **+4.720** | F1 +1.304 F1q +0.557 F1s +0.416 F2 +0.180 F3 +0.102 sp10 +2.551 ssq +2.169 |

### Pooled Multi-Seed Tuning Summary (`pool` 48 + `spool2` 16)
| Comparison | Seeds | Sum Δ / seed | SE | z | W/L | `pool` | `spool2` | Per-family |
|---|---|---:|---:|---:|---|---:|---:|---|
| `pc_sharp − base` | 14,15 | +3.049 | 0.821 | +3.71 | 36/19 | +0.523 | +2.526 | F1 +0.632 F1q +0.018 F1s +0.034 F2 -0.236 F3 +0.076 sp10 +1.719 ssq +0.808 |
| `zipf − base` | 15,16,19,20 | **+5.236** | 0.724 | **+7.23** | **44/11** | **+1.796** | **+3.440** | F1 +1.009 F1q +0.352 F1s +0.148 F2 +0.188 F3 +0.098 sp10 +2.145 ssq +1.295 |
| `z_cp88 − zipf` | 16,19,20 | **+1.285** | 0.580 | **+2.22** | **35/21** | **+0.419** | **+0.867** | F1 +0.095 F1q +0.047 F1s +0.092 F2 +0.019 F3 +0.166 sp10 +0.604 ssq +0.262 |
| `z_cp88 − base` | 16,17,19,20 | **+6.483** | 0.709 | **+9.15** | **49/7** | **+2.387** | **+4.096** | F1 +1.128 F1q +0.384 F1s +0.284 F2 +0.308 F3 +0.282 sp10 +2.226 ssq +1.870 |
| `ils_gnt` incr. | 12,17,19,20 | **+0.999** | 0.511 | +1.96 | **37/16** | **+0.606** | **+0.393** | F1 +0.083 F1q +0.185 F1s +0.254 F2 +0.041 F3 +0.043 sp10 +0.091 ssq +0.302 |
| `zc88_gnt − z_cp88` | 17,19,20 | +0.650 | 0.567 | +1.15 | 32/21 | +0.408 | +0.242 | F1 +0.200 F1q +0.139 F1s +0.158 F2 -0.096 F3 +0.008 sp10 +0.091 ssq +0.151 |
| `zc88_gnt − base` | 17,19,20 | **+7.461** | 0.840 | **+8.88** | **47/8** | **+2.980** | **+4.481** | F1 +1.455 F1q +0.547 F1s +0.511 F2 +0.267 F3 +0.198 sp10 +2.455 ssq +2.026 |

Why `pick_cand` + `CAND_PROB=88` helps so strongly with `N`:
- `N` breakdown on `pool`+`spool2` (`zc88_gnt − base`, seed 17): `N≤200` (10) `+0.224` (`+0.022/c`), `200<N≤400` (24) `+2.869` (`+0.120/c`), `N>400` (30) **`+4.731` (`+0.158/c`)**.
- At fixed `4.35 s`, large-`N` runs execute fewer proposals per vertex. Focusing `pick_cand` onto rank `0` (41%) and `[1–3]` (33%) both proposes far higher-probability edges and skips already-present rank-0 arcs cheaply in `tsh`, freeing time for broken edges. (Note: `o1501_24_F1q_n123`, which has 11 optimal edges in ranks `40–63`, lost `−0.13` to `−0.16` on seeds 14–16, though `N≤200` stayed flat on holdout.)

---

## 4. Holdout & Legacy Confirmations (Untouched Sets)

### Holdout — `b10_holdout.json` (`tmp/v15/pool_h`, 48 cases, seeds `21,22`, 288 runs, inv 0, maxT 4.40s, >4.45s: 0)
Reference binary: `/Users/feifeixiao/Desktop/ICPC/tmp/v15/bin/v15`.

| Comparison | Sum Δ / seed | SE | z | W/L | Per-family |
|---|---:|---:|---:|---|---|
| `z_cp88 − v15` | **+1.993** | 0.484 | **+4.12** | **28/12** | F1 +0.970 F1q +0.182 F1s +0.145 F2 +0.290 F3 +0.407 |
| **`zc88_gnt − v15`** | **+3.260** | 0.547 | **+5.96** | **33/8** | F1 +1.482 F1q +0.574 F1s +0.176 F2 +0.392 F3 +0.635 |
| `zc88_gnt − z_cp88` | **+1.266** | 0.541 | **+2.34** | **27/13** | F1 +0.513 F1q +0.393 F1s +0.031 F2 +0.102 F3 +0.228 |

Means on `pool_h`: `v15` (`cb 0.8776, q 0.8751, r 0.1539`), `z_cp88` (`cb 0.8784, q 0.8757, r 0.1529`), `zc88_gnt` (`cb 0.8785, q 0.8764, r 0.1527`).
Holdout `N` breakdown (`zc88_gnt − v15`): `N≤200` (7) `+0.007` (`+0.001/c`), `200<N≤400` (17) `+0.838` (`+0.049/c`), `N>400` (24) **`+2.414` (`+0.101/c`)**.
Top win: `o1701_42_F1q_n325_sparse_unif_m0.9G` (`+0.319`); worst loss: `o1701_28_F3_n452_unif_unif_m6L` (`-0.047`).

### Legacy — `b11_legacy.json` (`bench` 32 + `hold` 30 + `mixed` 25 = 87 cases, seeds `21,22`, 348 runs, inv 0, maxT 4.43s, >4.45s: 0)
| Set | Cases × seeds | Sum Δ / seed | SE | W/L | Worst case | Best case |
|---|---:|---:|---:|---|---|---|
| `bench` | 32 × 2 | -0.137 | 0.161 | 3/4 | `20_cost_vs_gain_conflict` (-0.099) | `10_gain_clustered_roles` (+0.032) |
| `hold` | 30 × 2 | -0.254 | 0.328 | 8/9 | `h2017c27_alt` (-0.215) | `h4283c27_alt` (+0.085) |
| `mixed` | 25 × 2 | +0.361 | 0.334 | 14/7 | `m14` (-0.159) | `m03` (+0.168) |
| **ALL** | **87 × 2** | **-0.030** | 0.499 | **25/20** | `h2017c27_alt` (-0.215) | `m03` (+0.168) |

Means on legacy: `v15` (`cb 0.7467, q 0.8480, r 0.1478`) vs `zc88_gnt` (`cb 0.7471, q 0.8482, r 0.1475`).

---

## 5. Recommended Diff Against `solution_readable.cpp`

```diff
--- solution_readable.cpp
+++ solution_readable.cpp (zc88_gnt)
@@ -89,5 +89,5 @@
   inline int pick_cand(int cnt) {
     u64 x = u64n(); u32 r = (u32)(((x >> 32) * 100) >> 32);
-    return (int)(((x & 0xFFFFFFFFULL) * (u32)min(r < 25 ? 3 : (r < 60 ? 12 : (r < 85 ? 30 : cnt)), cnt)) >> 32);
+    return (int)(((x & 0xFFFFFFFFULL) * (u32)min(r < 30 ? 1 : (r < 65 ? 4 : (r < 90 ? 12 : cnt)), cnt)) >> 32);
   }
 };
@@ -2117,5 +2117,5 @@
       int a = pu(), u = pi[a], lo, hi, c; drg(u, lo, hi);
       if (lo >= hi) continue;
-      if (uc && rng.ri(100) < 72 && (cand_in_cnt[u] || cand_out_cnt[u])) {
+      if (uc && rng.ri(100) < 88 && (cand_in_cnt[u] || cand_out_cnt[u])) {
         if ((!rng.ri(2) && cand_in_cnt[u]) || !cand_out_cnt[u]) { c = pci(u); if (c < a) ++c; }
         else { c = pco(u); if (c > a) --c; }
@@ -2148,5 +2148,5 @@
       int u = pi[a], v = pi[b];
       if (c < 1) {
-        if (uc && rng.ri(100) < 72 && (cand_in_cnt[u] || cand_out_cnt[v])) {
+        if (uc && rng.ri(100) < 88 && (cand_in_cnt[u] || cand_out_cnt[v])) {
           if ((!rng.ri(2) && cand_in_cnt[u]) || !cand_out_cnt[v]) { int p = pci(u); c = p > b ? p : p + 1; }
           else { int p = pco(v); c = p < a ? p : p - 1; }
@@ -2715,5 +2715,5 @@
   State cur; cur.init(has_best ? best_pi.data() : inits[0].pi.data());
   i64 lg = best_G; long double lp = best_pts; int sg = 0, rd = 0;
-  double tt[] = {0.30, 0.70, 1.35}; int tp[] = {0, 3, 7};
+  double tt[] = {0.25, 0.25, 0.25}; int tp[] = {0, 0, 0};
   while (elapsed_sec() < tcap) {
     ++rd;
```

**Byte cost & build check:**
- `solution_readable.cpp` delta: **`-1 B`** (4 lines changed).
- Compressed via `bench/compress.py` (`target_crlf=62800`):
  - `v15`: `64,850 B LF`, `65,393 B CRLF`, `543 lines`, `298` macros.
  - `cand_zc88_gnt.cpp`: **`64,825 B LF` (`-25 B`), `65,375 B CRLF` (`-18 B`)**, `550 lines`, `306` macros, `max_depth=3`.
  - Bijection verified: `56,873 readable tokens <-> 57,723 compressed tokens (852 renamed user ids, 425 safe loop-bound paren wraps)`.
- Compiled with `g++ -O2 -std=c++17 -Wall -Wextra -Wshadow`: 0 warnings; `samples/sample1.in` scored `valid: yes, cost: 113/150, gain: 35.0, risk: 0.09, points: 14.0714859355`.

---

## 6. Files in `tmp/v15/helium2/` (No Binaries Retained)

- Sources: `v15_orig.cpp`, `v15h.cpp`, `v15h2.cpp`, `v15_diag.cpp`, `cand_zc88_gnt.cpp`
- Scripts: `mk_diag.py`, `run_diag.py`, `mk_v15h.py`, `ab_cmp.py`
- Data JSON: `diag_64.json`, `b1_cand_cp.json` – `b11_legacy.json`
- Report: `REPORT.md`

### Open Questions / Follow-Ups
- `z_cp88` vs `z_cp95` (Batch 6) hinted `CAND_PROB=95` might push `spool2` even higher (`+5.134` vs `+3.666`), while `pool` preferred `88` (`+1.833` vs `+1.167`). Worth testing `92` on lines 2119 & 2150 only (keeping `72/70` on swap/rev) after merging `zc88_gnt` with the parent's big-SA changes.
- Because `pick_cand` now gives rank `0` 41% of draws, re-checking interaction with the parent's big-SA `t0`, duration, and move weights is recommended before submitting.
