#!/usr/bin/env python3
"""Disciplined paired evaluation harness for CF 2291A (v17 improvement plan).

Features:
  - Uses manifest.json for stratification (never guesses from filename).
  - Warmup run per binary before timed runs.
  - Randomized interleaved execution across (case, seed, cfg), max workers=2 default.
  - Records exact exit code, timeout flag, stderr bytes/snippet, wall time, child CPU time (via os.wait4).
  - Scores via ./local_scorer; invalid outputs scored 0.0 (never silently dropped).
  - Computes Delta_25, 10,000-resample stratified bootstrap 95% CI, per-stratum means,
    W/T/L (+/-0.005), worst single case, leave-one-out max-contributor Delta_25,
    exact log-mean score decomposition (quality / risk / cost), and timing tails.
"""
import argparse
import collections
import concurrent.futures as cf
import json
import math
import os
import random
import subprocess
import sys
import threading
import time
from pathlib import Path
import numpy as np

ROOT = Path(__file__).resolve().parents[2]
SCORER = ROOT / "local_scorer"
WARMUP_IN = ROOT / "bench" / "cases" / "01_edge_n1_q0.in"


def parse_header(path):
    with open(path) as f:
        N = int(f.readline().split()[0])
        Q = 0.0
        for _ in range(N):
            Q += float(f.readline().split()[0])
    return N, Q


def run_child_with_rusage(cmd, stdin_path, stdout_path, env, timeout_s):
    """Run subprocess and collect exact child wall + CPU time via os.wait4."""
    t0 = time.perf_counter()
    timed_out = False
    with open(stdin_path, "rb") as fi, open(stdout_path, "wb") as fo:
        proc = subprocess.Popen(
            cmd,
            stdin=fi,
            stdout=fo,
            stderr=subprocess.PIPE,
            env=env,
        )
        # Drain stderr in a helper thread to avoid pipe deadlock
        stderr_chunks = []
        def _read_err():
            try:
                stderr_chunks.append(proc.stderr.read())
            except Exception:
                pass
        t_err = threading.Thread(target=_read_err, daemon=True)
        t_err.start()

        def _kill():
            nonlocal timed_out
            timed_out = True
            try:
                proc.kill()
            except Exception:
                pass

        timer = threading.Timer(timeout_s, _kill)
        timer.start()
        try:
            _, status, ru = os.wait4(proc.pid, 0)
        finally:
            timer.cancel()
        t_err.join(timeout=2.0)
        if proc.stderr:
            try:
                proc.stderr.close()
            except Exception:
                pass
        # Prevent Popen.__del__ from waiting on already-reaped pid
        if os.WIFEXITED(status):
            rc = os.WEXITSTATUS(status)
        elif os.WIFSIGNALED(status):
            rc = -os.WTERMSIG(status)
        else:
            rc = -999
        proc.returncode = rc
    wall = time.perf_counter() - t0
    cpu = ru.ru_utime + ru.ru_stime
    maxrss_kb = (ru.ru_maxrss / 1024.0) if sys.platform == "darwin" else float(ru.ru_maxrss)
    err_bytes = b"".join(stderr_chunks)
    return rc, timed_out, wall, cpu, maxrss_kb, err_bytes


def log_mean_decomp(r0, r1, N):
    """Exact log-mean decomposition from v17_improvement_plan.md Sec 1.1."""
    p0 = r0["pts"] if r0["valid"] else 0.0
    p1 = r1["pts"] if r1["valid"] else 0.0
    dp = p1 - p0
    if p0 <= 0.0 or p1 <= 0.0 or not r0["valid"] or not r1["valid"]:
        return dict(dq=0.0, dr=0.0, dc=0.0, dz=dp, dp=dp)
    if abs(p1 - p0) < 1e-12:
        L = p0
    else:
        L = (p1 - p0) / math.log(p1 / p0)
    q0, q1 = r0["q"], r1["q"]
    E0, E1 = (N - 1) * r0["r"], (N - 1) * r1["r"]
    c0, c1 = r0["cb"], r1["cb"]
    dq = L * math.log(q1 / q0) if (q0 > 0 and q1 > 0) else 0.0
    dr = L * (-0.002 * (E1 - E0))
    dc = L * (-(c1 - c0))
    return dict(dq=dq, dr=dr, dc=dc, dz=0.0, dp=dp)


def analyze_results(data, base_name=None, boot_n=10000, boot_seed=20261220, tie_eps=0.005):
    cfgs = [c[0] for c in data["cfgs"]]
    if base_name is None:
        base_name = cfgs[0]
    weights = data["weights"]
    case_meta = {c["case"]: c for c in data["cases"]}
    res = data["res"]

    # Index by (case, cfg, seed)
    by_cc = collections.defaultdict(lambda: collections.defaultdict(dict))
    for r in res:
        by_cc[r["case"]][r["cfg"]][r["seed"]] = r

    # Basic health check per config
    print(f"\n=== Evaluation Summary (manifest={data.get('manifest', '?')}, base={base_name}) ===")
    for cn in cfgs:
        rs = [r for r in res if r["cfg"] == cn]
        inv = sum(not r["valid"] for r in rs)
        to = sum(r.get("timed_out", False) for r in rs)
        nz_rc = sum(r.get("rc", 0) != 0 for r in rs)
        nz_err = sum(r.get("stderr_len", 0) > 0 for r in rs)
        walls = sorted(r["wall"] for r in rs)
        cpus = sorted(r["cpu"] for r in rs)
        over445 = sum(w > 4.45 for w in walls)
        over500 = sum(w > 5.00 for w in walls)
        vrs = [r for r in rs if r["valid"]]
        m_cb = np.mean([r["cb"] for r in vrs]) if vrs else 0.0
        m_q = np.mean([r["q"] for r in vrs]) if vrs else 0.0
        m_r = np.mean([r["r"] for r in vrs]) if vrs else 0.0
        p95w = walls[int(0.95 * (len(walls) - 1))] if walls else 0.0
        maxw = walls[-1] if walls else 0.0
        maxc = cpus[-1] if cpus else 0.0
        maxrss = max((r.get("maxrss_mb", 0.0) for r in rs), default=0.0)
        print(f"  [{cn:<14s}] runs={len(rs)} inv={inv} to={to} rc!=0:{nz_rc} err>0:{nz_err} | "
              f"wall p95={p95w:.3f} max={maxw:.3f} (>4.45:{over445}, >5.0:{over500}) cpuMax={maxc:.3f} rssMax={maxrss:.1f}MB | "
              f"cb={m_cb:.4f} q={m_q:.4f} r={m_r:.4f}")

    # Weighted baseline absolute score (25-case equivalent)
    strata = [s for s in weights if any(case_meta[c]["stratum"] == s for c in by_cc)]
    base_tot25 = 0.0
    print("\n  Baseline stratum means:")
    for st in strata:
        scases = [c for c in sorted(by_cc) if case_meta[c]["stratum"] == st and base_name in by_cc[c]]
        vals = [np.mean([r["pts"] for r in by_cc[c][base_name].values()]) for c in scases]
        cbs = [np.mean([r["cb"] for r in by_cc[c][base_name].values() if r["valid"]]) for c in scases]
        qs = [np.mean([r["q"] for r in by_cc[c][base_name].values() if r["valid"]]) for c in scases]
        rs_e = [np.mean([r["r"] for r in by_cc[c][base_name].values() if r["valid"]]) for c in scases]
        base_tot25 += weights[st] * float(np.mean(vals))
        print(f"    {st:<5s} (w={weights[st]:2d}, n={len(scases):2d}): pts={np.mean(vals):6.3f}  cb={np.mean(cbs):.4f}  q={np.mean(qs):.4f}  r={np.mean(rs_e):.4f}")
    print(f"    Weighted 25-case baseline total = {base_tot25:.3f}")

    summary_out = {}
    rng = np.random.default_rng(boot_seed)
    for cn in cfgs:
        if cn == base_name:
            continue
        # Per-case paired average diff d_i
        case_diffs = {}
        case_decomp = {}
        for c in sorted(by_cc):
            if base_name not in by_cc[c] or cn not in by_cc[c]:
                continue
            s0 = by_cc[c][base_name]
            s1 = by_cc[c][cn]
            common_seeds = sorted(set(s0.keys()) & set(s1.keys()))
            if not common_seeds:
                continue
            N = case_meta[c]["features"]["N"]
            ds = []
            decs = []
            for sd in common_seeds:
                ds.append(s1[sd]["pts"] - s0[sd]["pts"])
                decs.append(log_mean_decomp(s0[sd], s1[sd], N))
            case_diffs[c] = float(np.mean(ds))
            case_decomp[c] = {k: float(np.mean([x[k] for x in decs])) for k in ("dq", "dr", "dc", "dz", "dp")}

        # Compute Delta_25 and stratified bootstrap
        strata_vecs = {}
        delta25 = 0.0
        w_dq = w_dr = w_dc = w_dz = 0.0
        for st in strata:
            scases = [c for c in sorted(case_diffs) if case_meta[c]["stratum"] == st]
            vec = np.array([case_diffs[c] for c in scases], dtype=np.float64)
            strata_vecs[st] = (scases, vec)
            delta25 += weights[st] * float(vec.mean())
            w_dq += weights[st] * float(np.mean([case_decomp[c]["dq"] for c in scases]))
            w_dr += weights[st] * float(np.mean([case_decomp[c]["dr"] for c in scases]))
            w_dc += weights[st] * float(np.mean([case_decomp[c]["dc"] for c in scases]))
            w_dz += weights[st] * float(np.mean([case_decomp[c]["dz"] for c in scases]))

        # Stratified bootstrap (10,000 resamples keeping all paired seeds of each case)
        boot_vals = np.zeros(boot_n, dtype=np.float64)
        for st in strata:
            _, vec = strata_vecs[st]
            n_st = len(vec)
            idx = rng.integers(0, n_st, size=(boot_n, n_st))
            boot_vals += weights[st] * vec[idx].mean(axis=1)
        ci_lo, ci_hi = float(np.percentile(boot_vals, 2.5)), float(np.percentile(boot_vals, 97.5))
        boot_se = float(boot_vals.std(ddof=1))

        # Leave-one-out removing max positive contributor (weighted contribution w_f / n_f * d_i)
        max_contrib_case = max(
            case_diffs.keys(),
            key=lambda c: weights[case_meta[c]["stratum"]] / len(strata_vecs[case_meta[c]["stratum"]][0]) * case_diffs[c]
        )
        loo_delta25 = 0.0
        for st in strata:
            scases, vec = strata_vecs[st]
            rem = [case_diffs[c] for c in scases if c != max_contrib_case]
            if rem:
                loo_delta25 += weights[st] * float(np.mean(rem))

        # Raw sum, W/T/L, worst case
        all_d = list(case_diffs.values())
        wins = sum(d > tie_eps for d in all_d)
        ties = sum(abs(d) <= tie_eps for d in all_d)
        losses = sum(d < -tie_eps for d in all_d)
        worst_c = min(case_diffs.items(), key=lambda kv: kv[1])
        best_c = max(case_diffs.items(), key=lambda kv: kv[1])
        regress_gt02 = sorted([(c, d) for c, d in case_diffs.items() if d < -0.2], key=lambda x: x[1])

        print(f"\n  >>> {cn} vs {base_name} (n={len(case_diffs)} cases):")
        print(f"      Delta_25 = {delta25:+.4f}  95% CI [{ci_lo:+.4f}, {ci_hi:+.4f}]  (SE={boot_se:.4f})  "
              f"LOO(-max)={loo_delta25:+.4f} (dropped {max_contrib_case}: {case_diffs[max_contrib_case]:+.4f})")
        print(f"      Decomp_25: qual={w_dq:+.4f}  risk={w_dr:+.4f}  cost={w_dc:+.4f}  zero={w_dz:+.4f}")
        print(f"      RawSum = {sum(all_d):+.4f} | W/T/L(+-{tie_eps}) = {wins}/{ties}/{losses} | "
              f"Worst = {worst_c[0]} ({worst_c[1]:+.4f}) | Best = {best_c[0]} ({best_c[1]:+.4f})")
        st_str = "  ".join(f"{st}:{strata_vecs[st][1].mean():+.4f}" for st in strata)
        print(f"      Per-stratum mean: {st_str}")
        if regress_gt02:
            print(f"      Cases with avg diff < -0.2 ({len(regress_gt02)}): " +
                  ", ".join(f"{c}({d:+.3f})" for c, d in regress_gt02[:8]))

        summary_out[cn] = dict(
            delta25=delta25, ci95=[ci_lo, ci_hi], se=boot_se, loo_delta25=loo_delta25,
            dropped_case=max_contrib_case, decomp25=dict(q=w_dq, r=w_dr, c=w_dc, z=w_dz),
            raw_sum=float(sum(all_d)), wtl=[wins, ties, losses],
            worst=list(worst_c), best=list(best_c),
            per_stratum={st: float(strata_vecs[st][1].mean()) for st in strata},
            regress_gt02=regress_gt02,
        )
    return summary_out


def cmd_run(args):
    manifest = json.loads(Path(args.manifest).read_text())
    cases = manifest["cases"]
    if args.copy is not None:
        copies = set(int(x) for x in args.copy.split(","))
        cases = [c for c in cases if c["copy"] in copies]
    if args.strata:
        st_set = set(args.strata.split(","))
        cases = [c for c in cases if c["stratum"] in st_set]
    if args.filter:
        fs = args.filter.split(",")
        cases = [c for c in cases if any(f in c["case"] for f in fs)]

    cfgs = []
    for c in args.cfg:
        name, rest = c.split("=", 1)
        b, env = (rest.split(":", 1) + [""])[:2]
        env_d = dict(kv.split("=", 1) for kv in env.split(",") if kv)
        cfgs.append((name, str(Path(b).resolve()), env_d))

    seeds = [int(x) for x in args.seeds.split(",")]
    # Warmup every binary once before timed runs
    for name, b, env in cfgs:
        e = dict(os.environ)
        e.update(env)
        e["SEED"] = "0"
        subprocess.run([b], stdin=open(WARMUP_IN), stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL, env=e, timeout=30)

    hdr = {c["case"]: parse_header(c["path"]) for c in cases}
    jobs = [(c, ci, sd) for c in cases for sd in seeds for ci in range(len(cfgs))]
    random.Random(args.shuffle_seed).shuffle(jobs)

    keep = Path(args.keep) if args.keep else None
    if keep:
        keep.mkdir(parents=True, exist_ok=True)
    tmpd = Path(args.out).parent / "_tmp_out"
    tmpd.mkdir(parents=True, exist_ok=True)

    print(f"Running {len(jobs)} jobs ({len(cases)} cases x {len(seeds)} seeds x {len(cfgs)} cfgs) with workers={args.workers} ...", flush=True)
    t_start = time.perf_counter()

    def run_one(j):
        cmeta, ci, sd = j
        name, b, env = cfgs[ci]
        cname = cmeta["case"]
        ipath = cmeta["path"]
        if keep:
            opath = keep / f"{cname}.{name}.s{sd}.out"
        else:
            opath = tmpd / f"{cname}.{ci}.{sd}.{os.getpid()}.{random.randint(0, 10**9)}.out"
        e = dict(os.environ)
        e.update(env)
        e["SEED"] = str(sd)

        rc, timed_out, wall, cpu, maxrss_kb, err_bytes = run_child_with_rusage([b], ipath, opath, e, args.timeout)
        sr = subprocess.run([str(SCORER), ipath, str(opath)], capture_output=True, text=True)
        d = {}
        for line in sr.stdout.splitlines():
            k, _, v = line.partition(":")
            d[k.strip()] = v.strip()
        if not keep:
            opath.unlink(missing_ok=True)
        N, Q = hdr[cname]
        ok = (d.get("valid") == "yes") and (rc == 0) and (not timed_out)
        rec = dict(
            case=cname,
            stratum=cmeta["stratum"],
            pos=cmeta["pos"],
            cfg=name,
            seed=sd,
            valid=ok,
            scorer_valid=(d.get("valid") == "yes"),
            rc=rc,
            timed_out=timed_out,
            stderr_len=len(err_bytes),
            stderr_head=err_bytes[:200].decode("utf-8", errors="replace") if err_bytes else "",
            wall=round(wall, 4),
            cpu=round(cpu, 4),
            maxrss_mb=round(maxrss_kb / 1024.0, 2),
            pts=float(d.get("points", 0.0)) if ok else 0.0,
        )
        if ok:
            cv, Bv = (float(x) for x in d["cost"].split("/"))
            U = Q + 100.0 * (N - 1)
            rec.update(
                cb=cv / Bv,
                q=(Q + float(d["gain"])) / U if U > 0 else 1.0,
                r=float(d["risk"]) / max(1, N - 1),
                gain=float(d["gain"]),
                risk=float(d["risk"]),
                cost=cv,
                B=Bv,
            )
        return rec

    res = []
    done = 0
    with cf.ThreadPoolExecutor(max_workers=args.workers) as ex:
        for rec in ex.map(run_one, jobs):
            res.append(rec)
            done += 1
            if done % max(1, len(jobs) // 10) == 0 or done == len(jobs):
                print(f"  progress: {done}/{len(jobs)} ({time.perf_counter() - t_start:.1f}s)", flush=True)

    payload = dict(
        manifest=str(Path(args.manifest).resolve()),
        weights=manifest["weights"],
        cases=cases,
        cfgs=cfgs,
        seeds=seeds,
        res=res,
    )
    out_p = Path(args.out)
    out_p.parent.mkdir(parents=True, exist_ok=True)
    out_p.write_text(json.dumps(payload))
    analyze_results(payload, base_name=args.base)


def cmd_analyze(args):
    data = json.loads(Path(args.json).read_text())
    analyze_results(data, base_name=args.base, boot_n=args.boot)


def main():
    ap = argparse.ArgumentParser()
    sub = ap.add_subparsers(dest="cmd", required=True)
    r = sub.add_parser("run")
    r.add_argument("--manifest", required=True)
    r.add_argument("--cfg", action="append", required=True)
    r.add_argument("--seeds", default="41,42")
    r.add_argument("--workers", type=int, default=2)
    r.add_argument("--out", required=True)
    r.add_argument("--keep", default=None)
    r.add_argument("--copy", default=None)
    r.add_argument("--strata", default=None)
    r.add_argument("--filter", default=None)
    r.add_argument("--timeout", type=float, default=120.0)
    r.add_argument("--shuffle-seed", type=int, default=7)
    r.add_argument("--base", default=None)
    r.set_defaults(func=cmd_run)

    a = sub.add_parser("analyze")
    a.add_argument("json")
    a.add_argument("--base", default=None)
    a.add_argument("--boot", type=int, default=10000)
    a.set_defaults(func=cmd_analyze)

    args = ap.parse_args()
    args.func(args)


if __name__ == "__main__":
    main()
