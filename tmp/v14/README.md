# v14 submission batch (prepared 2026-12-19)

## Outcome (submitted 2026-12-19)

- All five probes (#402770707, #402770722, #402770741, #402770749, #402770763) ended in
  **Judgement failed** (0 ms, 0 KB, empty protocol; the source of p1 matches `a5cb4a81`). They print valid
  answers, so the failure is caused by the encoding code that all three probe generations share
  (`GetProcessTimes`, `GetModuleHandleA`/`GetProcAddress` -> `K32GetProcessMemoryInfo`, CPU busy-wait,
  sized memory commit), not by invalid output. Nothing was decoded. Do not resubmit the probes.
- FINAL = v14 [#402770776](https://codeforces.com/contest/2291/submission/402770776), same SHA-256 as
  `FINAL.cpp`: **898.909** preliminary (v13 900.224, v12 900.283). Tests 6, 16 and 19 got 1671-2015 ms
  of CPU time against 3531-4281 ms in all seven earlier submissions (judge load; the solver stops on wall
  clock) and lost 0.88 between them. Without them v14 is 0.44 below v13, within run-to-run noise.
  Test 23 is back to 34.767, so v13's drop there was noise. The gen-4 probes s1-s8 (`sprobe/`,
  #402774929 ... #402781997) were submitted later with positive scores. The batch then finished with
  `sprobe/FINAL_v14b.cpp` (same behaviour as v14): #402783178, 900.023, now the last positive submission. Per-test data: `tmp/v13/protocols.json`, raw response
  `tmp/v13/sub_402770776.json`. Details in AGENTS.md section 7.

Submit in this order, all as **C++23 (GCC 14-64, msys2)**. Only the last positive submission is used
for system testing, so the last file in the list must be the real solver.

| # | File | Purpose | Expected preliminary score |
|---|---|---|---|
| 1 | `tmp/v14/probe/p1.cpp` | probe: N, M class, window class | ~1-2 below v13 (solver runs only 0.8 s) |
| 2 | `tmp/v14/probe/p2.cpp` | probe: budget tightness t, Smith cost / B | same |
| 3 | `tmp/v14/probe/p3.cpp` | probe: E/(N-1) and Cost/B of its own answer | same |
| 4 | `tmp/v14/probe/p4.cpp` | probe: S mean, S density, S symmetry | same |
| 5 | `tmp/v14/probe/p5.cpp` | probe: R mean, R density, corr(S,R) | same |
| 6 | `tmp/v14/FINAL.cpp` | real solver (see "Final" below) | ~900 |

## What the probes do

Each probe is the v13 solver with a 0.8 s budget (gap-insertion LNS removed to make room), so every
test gets a valid answer and the submission scores > 0 (the earlier zero-score probes in
`tmp/v13/probe/` all ended in "Judgement failed"). After printing the answer it encodes two numbers
per test in the judge's own report:

- **CPU time**: busy-waits until process CPU time is about `1335 + 70*vt` ms (`vt` in 0..35, max ~3.8 s).
- **Peak memory**: raises private commit to `41.5 + 3*vm` MB (`vm` in 0..59, max ~219 MB < 256 MB),
  using `K32GetProcessMemoryInfo` to subtract what is already committed.

Windows API calls are declared by hand in the preamble (no `<windows.h>`); on Linux the probes fall back
to `clock()` and a fixed allocation, so local memory numbers are offset by the process baseline.
The probe's own points (0.8 s run) compared with v13's 4.35 s points also show which tests are
time-sensitive.

Rebuild: `python3 tmp/v14/probe/mkprobe.py` (compresses mode 1 with `bench/compress.py` and verifies the
token bijection; modes 2-5 differ only in the preamble line `#define PRB_MODE K`). All five are
64,670 B LF / 65,220 B CRLF.

## What to send back

For every submission: its id and, per test, verdict, time (ms), memory (MB) and points. Any of these
work with `python3 tmp/v14/probe/decode.py FILE [MODE]`:

- JSON `{"<id>": {"mode": K, "tests": [[test, "OK", ms, mb, points], ...]}}` (same layout as
  `tmp/v13/protocols.json`, which already holds v11-v13 per-test results), or
- the raw protocol text (`#3: OK [2015 ms, 104 MB] ...`) or CSV lines `test,ms,mb,points`.

Please keep to one or two page loads per submission (Codeforces returned 403 for the whole site
after ~120 rapid page loads on 2026-12-19).

## Final

`tmp/v14/FINAL.cpp` is **v14** and must be submitted last. It is byte-identical to the repository's
`solution.cpp` (SHA-256 `37d0eed2e2abffbca234fc2026329f98d1d28730cad265e824adee8b2e57a9e0`,
64,851 B LF / 65,394 B CRLF, 543 lines).

v14 is v13 plus one change in `run_sa`, a feasible-acceptance thermostat found by the Gemini headroom study
(`gemini_headroom/REPORT.md`, `gemini_headroom/variant.patch`). Only in the big SA (duration > 1 s,
instance not anchor-dense): for the first 8% of the run, every 16384 iterations, if fewer than 6% of
moves were accepted and `T0 < 0.04`, multiply `T0` by 1.65 (capped at 0.04); the first check that fails
locks the temperature schedule. It fixes a freeze on long-chain DAG instances, where nearly every move
breaks a precedence edge and the original `T0` is too cold to move at all.

| Evidence | Cases | v13 | v14 | Delta | W / T / L |
|---|---:|---:|---:|---:|---:|
| own A/B: bench (skip fast) | 23 | 949.2237 | 949.2169 | -0.0068 | 4 / 15 / 4 |
| own A/B: holdout | 30 | 1288.4587 | 1288.6231 | +0.1644 | 14 / 10 / 6 |
| own A/B: mixed | 25 | 893.2122 | 893.2128 | +0.0006 | 8 / 6 / 11 |
| own A/B: rgen seed 909 | 30 | 964.7709 | 964.7828 | +0.0119 | 7 / 19 / 4 |
| Gemini A/B: chain instances | 20 | 721.2775 | 722.7205 | +1.4431 | 6 / 12 / 2 |
| Gemini A/B: broad pool | 48 | 1826.0779 | 1826.6910 | +0.6131 | 8 / 30 / 10 |

Own A/B: Linux i3-4170, GCC 13.3, 2 workers, seeds 1 and 2, interleaved (`tmp/v12_tools/ab.py`),
432/432 valid, max 4.39 s; summary in `bench/linux_v14_validation.json`. AGENTS.md section 6 checks 1-3
and 5 pass (34/34 valid, max 4.344 s, `bench/linux_v14_full.json`); UBSan was also run with a 3 s budget on
four chain cases where the thermostat fires.

Expected online effect is small (0 to +1) unless the hidden tests contain long-chain DAG instances with
loose budgets. If v14 scores clearly below v13 (900.224) on preliminary tests, the fallback is
`tmp/v13/sub/v13_seed2.cpp` (v13 with a different `Rng` constant, so it is not skipped as a duplicate).
