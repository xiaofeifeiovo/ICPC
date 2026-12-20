#!/usr/bin/env python3
"""Run and summarize Round 1 diagnostics (v17_diag) on dev25 (copy 0 of dev50) x 2 seeds."""
import argparse
import collections
import concurrent.futures as cf
import json
import os
import subprocess
import time
from pathlib import Path
import numpy as np

ROOT = Path(__file__).resolve().parents[2]
SCORER = ROOT / "local_scorer"
WARMUP_IN = ROOT / "bench" / "cases" / "01_edge_n1_q0.in"


def run_diag(manifest_path, bin_path, out_dir, seeds=(41, 42), copy_idx=0, workers=2):
    mf = json.loads(Path(manifest_path).read_text())
    cases = [c for c in mf["cases"] if c["copy"] == copy_idx]
    out_dir = Path(out_dir)
    (out_dir / "json").mkdir(parents=True, exist_ok=True)
    (out_dir / "snaps").mkdir(parents=True, exist_ok=True)

    # Warmup
    subprocess.run([str(bin_path)], stdin=open(WARMUP_IN), stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL, timeout=30)

    jobs = [(c, sd) for c in cases for sd in seeds]
    print(f"Running v17_diag on {len(jobs)} jobs ({len(cases)} cases x {len(seeds)} seeds)...", flush=True)
    t0 = time.perf_counter()

    def one(j):
        c, sd = j
        cname = c["case"]
        dj = out_dir / "json" / f"{cname}.s{sd}.json"
        sp = out_dir / "snaps" / f"{cname}.s{sd}"
        opath = out_dir / "snaps" / f"{cname}.s{sd}.stdout.out"
        e = dict(os.environ)
        e["SEED"] = str(sd)
        e["DIAG_FILE"] = str(dj)
        e["SNAP_PREFIX"] = str(sp)
        with open(c["path"], "rb") as fi, open(opath, "wb") as fo:
            r = subprocess.run([str(bin_path)], stdin=fi, stdout=fo, stderr=subprocess.PIPE, env=e, timeout=30)
        sr = subprocess.run([str(SCORER), c["path"], str(opath)], capture_output=True, text=True)
        ok = "valid: yes" in sr.stdout and r.returncode == 0
        opath.unlink(missing_ok=True)
        return dict(case=cname, stratum=c["stratum"], pos=c["pos"], seed=sd, valid=ok, diag=str(dj))

    recs = []
    with cf.ThreadPoolExecutor(max_workers=workers) as ex:
        for rec in ex.map(one, jobs):
            recs.append(rec)
    print(f"Done {len(recs)} diag runs in {time.perf_counter()-t0:.1f}s, invalid={sum(not r['valid'] for r in recs)}", flush=True)
    summarize_diag(recs, out_dir / "diag_summary.json")


def summarize_diag(recs, out_summary):
    by_st = collections.defaultdict(list)
    all_d = []
    for r in recs:
        d = json.loads(Path(r["diag"]).read_text())
        d["_meta"] = r
        by_st[r["stratum"]].append(d)
        all_d.append(d)

    strata = ["F1", "sp10", "ssq", "corr", "F2", "F3"]
    print("\n=== Stage Timing & Score Progression (means over runs) ===")
    print(f"{'St':<5s} {'n':>2s} {'bsa%':>4s} | {'t_bm':>5s} {'t_ms':>5s} {'t_bsa':>5s} {'t_ils':>5s} {'rds':>4s} {'rb':>5s} | {'bm->ms':>6s} {'ms->bsa':>7s} {'bsa->fn':>7s} | {'it(M)':>5s} {'thB':>4s}")
    for st in strata:
        ds = by_st[st]
        if not ds: continue
        m = lambda fn: float(np.mean([fn(x) for x in ds]))
        bsa_pct = 100.0 * m(lambda x: x["bsa"]["ran"])
        print(f"{st:<5s} {len(ds):2d} {bsa_pct:4.0f} | "
              f"{m(lambda x: x['times']['beam']):5.2f} {m(lambda x: x['times']['ms']):5.2f} "
              f"{m(lambda x: x['times']['bsa']):5.2f} {m(lambda x: x['times']['ils']):5.2f} "
              f"{m(lambda x: x['ils']['rds']):4.1f} {m(lambda x: x['ils']['rb_imps']):2.1f}/{m(lambda x: x['ils']['rb_calls']):.0f} | "
              f"{m(lambda x: x['stage_pts']['ms'] - x['stage_pts']['beam']):+6.3f} "
              f"{m(lambda x: x['stage_pts']['bsa'] - x['stage_pts']['ms']):+7.3f} "
              f"{m(lambda x: x['stage_pts']['final'] - x['stage_pts']['bsa']):+7.3f} | "
              f"{m(lambda x: x['bsa']['iters']/1e6):5.1f} {m(lambda x: x['bsa']['thermo_bumps']):4.1f}")

    # Move breakdown across all bsa_ran runs
    mnames = ["shift1", "blk_rot", "blk_cout", "blk_bad2", "blk_rand", "swap1", "rev", "c3cut"]
    print("\n=== Big-SA Move Statistics (summed over all bsa_ran runs) ===")
    print(f"{'move':<10s} {'att(M)':>7s} {'noop%':>6s} {'wpre%':>6s} {'eval%':>6s} {'accp/ev%':>8s} {'crej/ap%':>8s} {'acc/att%':>8s} {'imps':>6s} | {'pWok%':>6s} {'pDok%':>6s} {'pBok%':>6s}")
    ran_ds = [x for x in all_d if x["bsa"]["ran"]]
    for mn in mnames:
        s = lambda k: sum(x["moves"][mn][k] for x in ran_ds)
        att, noop, wpre, ev, ap, cr, ac, im = (s(k) for k in ("att", "noop", "wpre", "eval", "accp", "crej", "acc", "imp"))
        pt, pw, pd, pb = (s(k) for k in ("p_tot", "p_wok", "p_dok", "p_bok"))
        if att == 0: continue
        print(f"{mn:<10s} {att/1e6:7.2f} {100*noop/att:6.1f} {100*wpre/att:6.1f} {100*ev/att:6.1f} "
              f"{100*ap/max(1,ev):8.2f} {100*cr/max(1,ap):8.1f} {100*ac/att:8.3f} {im:6d} | "
              f"{100*pw/max(1,pt):6.1f} {100*pd/max(1,pt):6.1f} {100*pb/max(1,pt):6.1f}")

    # Candidate rank histogram
    print("\n=== Final Tour Edge Candidate Rank Distribution (%) ===")
    print(f"{'St':<5s} | {'OUT: rk0':>8s} {'1-3':>6s} {'4-11':>6s} {'12-39':>6s} {'40-63':>6s} {'miss':>6s} | {'IN: rk0':>7s} {'1-3':>6s} {'4-11':>6s} {'12-39':>6s} {'40-63':>6s} {'miss':>6s}")
    for st in strata:
        ds = by_st[st]
        if not ds: continue
        ho = np.sum([x["cand_out_hist"] for x in ds], axis=0)
        hi = np.sum([x["cand_in_hist"] for x in ds], axis=0)
        po = 100.0 * ho / max(1, ho.sum())
        pi = 100.0 * hi / max(1, hi.sum())
        print(f"{st:<5s} | {po[0]:8.1f} {po[1]:6.1f} {po[2]:6.1f} {po[3]:6.1f} {po[4]:6.1f} {po[5]:6.1f} | {pi[0]:7.1f} {pi[1]:6.1f} {pi[2]:6.1f} {pi[3]:6.1f} {pi[4]:6.1f} {pi[5]:6.1f}")

    # Rebuild threshold analysis (Section 4B2: cb near 0.65 or 0.85)
    near65 = near85 = tot_reb = 0
    cross65 = cross85 = 0
    for x in all_d:
        cbs = [r["cb"] for r in x["rebs"]]
        tot_reb += len(cbs)
        near65 += sum(abs(c - 0.65) <= 0.04 for c in cbs)
        near85 += sum(abs(c - 0.85) <= 0.04 for c in cbs)
        if cbs and min(cbs) <= 0.65 < max(cbs): cross65 += 1
        if cbs and min(cbs) <= 0.85 < max(cbs): cross85 += 1
    print(f"\n=== Rebuild cb Threshold Check (4B2) ===")
    print(f"  total rebuilds={tot_reb}, within +-0.04 of 0.65: {near65} ({100*near65/max(1,tot_reb):.1f}%), of 0.85: {near85} ({100*near85/max(1,tot_reb):.1f}%)")
    print(f"  runs crossing 0.65 during run: {cross65}/{len(all_d)}, crossing 0.85: {cross85}/{len(all_d)}")

    # BSA skipped cases + F2/F3 ILS rounds
    skipped = sorted({x["_meta"]["case"] for x in all_d if not x["bsa"]["ran"]})
    print(f"\n=== BSA Skipped Cases ({len(skipped)}) ===\n  {skipped}")
    print("\n=== F2/F3 ILS Rounds Detail ===")
    for st in ("F2", "F3"):
        rds = [x["ils"]["rds"] for x in by_st[st]]
        lt6 = sum(r < 6 for r in rds)
        print(f"  {st}: rds min={min(rds)} med={np.median(rds):.1f} max={max(rds)}, <6 rounds: {lt6}/{len(rds)}")

    Path(out_summary).write_text(json.dumps(dict(skipped=skipped, n_runs=len(all_d)), indent=2))


if __name__ == "__main__":
    ap = argparse.ArgumentParser()
    ap.add_argument("--manifest", required=True)
    ap.add_argument("--bin", required=True)
    ap.add_argument("--out", required=True)
    ap.add_argument("--seeds", default="41,42")
    ap.add_argument("--copy", type=int, default=0)
    ap.add_argument("--workers", type=int, default=2)
    args = ap.parse_args()
    run_diag(args.manifest, args.bin, args.out, [int(x) for x in args.seeds.split(",")], args.copy, args.workers)
