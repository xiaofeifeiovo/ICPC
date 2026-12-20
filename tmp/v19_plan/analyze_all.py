#!/usr/bin/env python3
"""Comprehensive analysis helpers for v19 plan experiments (B, H, C, D, selection, sealed)."""
import argparse
import collections
import json
import math
from pathlib import Path
import numpy as np


def log_mean_decomp(r0, r1, N):
    p0 = r0["pts"] if r0["valid"] else 0.0
    p1 = r1["pts"] if r1["valid"] else 0.0
    dp = p1 - p0
    if p0 <= 0.0 or p1 <= 0.0 or not r0["valid"] or not r1["valid"]:
        return dict(dq=0.0, dr=0.0, dc=0.0, dz=dp, dp=dp)
    L = p0 if abs(p1 - p0) < 1e-12 else (p1 - p0) / math.log(p1 / p0)
    q0, q1 = r0["q"], r1["q"]
    E0, E1 = (N - 1) * r0["r"], (N - 1) * r1["r"]
    c0, c1 = r0["cb"], r1["cb"]
    dq = L * math.log(q1 / q0) if (q0 > 0 and q1 > 0) else 0.0
    dr = L * (-0.002 * (E1 - E0))
    dc = L * (-(c1 - c0))
    return dict(dq=dq, dr=dr, dc=dc, dz=0.0, dp=dp)


def analyze_harness(path, base_name=None, boot_n=10000, boot_seed=20261220, tie_eps=0.005):
    data = json.loads(Path(path).read_text())
    cfgs = [c[0] for c in data["cfgs"]]
    if base_name is None:
        base_name = cfgs[0]
    weights = data["weights"]
    cases = data["cases"]
    seeds = data["seeds"]
    case_meta = {c["case"]: c for c in cases}
    res = data["res"]

    # Completeness & timing tail check
    expected = len(cases) * len(seeds) * len(cfgs)
    keys = [(r["case"], r["seed"], r["cfg"]) for r in res]
    uniq = set(keys)
    print(f"\n=== Harness Audit: {path} (base={base_name}) ===")
    print(f"  Records: {len(res)} / expected {expected} (unique={len(uniq)}, complete={len(res)==expected==len(uniq)})")

    over5 = [r for r in res if r["wall"] > 5.0]
    if over5:
        print(f"  WARNING wall > 5.0s ({len(over5)} runs):")
        for r in over5[:10]:
            print(f"    {r['case']} cfg={r['cfg']} s={r['seed']} wall={r['wall']} cpu={r['cpu']} rss={r.get('maxrss_mb')}MB err={r.get('stderr_len')}")
    else:
        print("  wall > 5.0s: 0 runs")

    by_cc = collections.defaultdict(lambda: collections.defaultdict(dict))
    for r in res:
        by_cc[r["case"]][r["cfg"]][r["seed"]] = r

    for cn in cfgs:
        rs = [r for r in res if r["cfg"] == cn]
        inv = sum(not r["valid"] for r in rs)
        to = sum(r.get("timed_out", False) for r in rs)
        nz = sum(r.get("rc", 0) != 0 for r in rs)
        er = sum(r.get("stderr_len", 0) > 0 for r in rs)
        ws = sorted(r["wall"] for r in rs)
        cs = sorted(r["cpu"] for r in rs)
        rss = max((r.get("maxrss_mb", 0.0) for r in rs), default=0.0)
        print(f"  [{cn:<12s}] n={len(rs)} inv={inv} to={to} rc!=0:{nz} err:{er} wallMax={ws[-1]:.3f} cpuMax={cs[-1]:.3f} rssMax={rss:.1f}MB")

    strata = [s for s in weights if any(case_meta[c]["stratum"] == s for c in by_cc)]
    pos_groups = collections.defaultdict(list)
    for c in cases:
        pos_groups[c["pos"]].append(c["case"])
    has_pos4 = len(pos_groups) == 25 and all(len(v) == 4 for v in pos_groups.values())

    rng = np.random.default_rng(boot_seed)
    for cn in cfgs:
        if cn == base_name:
            continue
        case_diffs = {}
        case_decomp = {}
        seed_sums = collections.defaultdict(lambda: collections.defaultdict(list))
        for c in sorted(by_cc):
            s0, s1 = by_cc[c][base_name], by_cc[c][cn]
            cseeds = sorted(set(s0) & set(s1))
            N = case_meta[c]["features"]["N"]
            ds, decs = [], []
            for sd in cseeds:
                d = s1[sd]["pts"] - s0[sd]["pts"]
                ds.append(d)
                decs.append(log_mean_decomp(s0[sd], s1[sd], N))
                seed_sums[sd][case_meta[c]["stratum"]].append(d)
            case_diffs[c] = float(np.mean(ds))
            case_decomp[c] = {k: float(np.mean([x[k] for x in decs])) for k in ("dq", "dr", "dc", "dz")}

        per_seed_d25 = {}
        for sd in seeds:
            per_seed_d25[sd] = sum(weights[st] * float(np.mean(seed_sums[sd][st])) for st in strata)

        strata_vecs = {}
        delta25 = 0.0
        w_dq = w_dr = w_dc = 0.0
        for st in strata:
            scases = [c for c in sorted(case_diffs) if case_meta[c]["stratum"] == st]
            vec = np.array([case_diffs[c] for c in scases], dtype=np.float64)
            strata_vecs[st] = (scases, vec)
            delta25 += weights[st] * float(vec.mean())
            w_dq += weights[st] * float(np.mean([case_decomp[c]["dq"] for c in scases]))
            w_dr += weights[st] * float(np.mean([case_decomp[c]["dr"] for c in scases]))
            w_dc += weights[st] * float(np.mean([case_decomp[c]["dc"] for c in scases]))

        boot_vals = np.zeros(boot_n, dtype=np.float64)
        for st in strata:
            _, vec = strata_vecs[st]
            idx = rng.integers(0, len(vec), size=(boot_n, len(vec)))
            boot_vals += weights[st] * vec[idx].mean(axis=1)
        ci_lo, ci_hi = float(np.percentile(boot_vals, 2.5)), float(np.percentile(boot_vals, 97.5))
        se = float(boot_vals.std(ddof=1))

        pos_ci_str = ""
        if has_pos4:
            pboot = np.zeros(boot_n, dtype=np.float64)
            for p, pcs in sorted(pos_groups.items()):
                pv = np.array([case_diffs[c] for c in pcs], dtype=np.float64)
                idx = rng.integers(0, 4, size=(boot_n, 4))
                pboot += pv[idx].mean(axis=1)
            pos_ci_str = f" | pos25-boot 95% CI [{np.percentile(pboot, 2.5):+.4f}, {np.percentile(pboot, 97.5):+.4f}]"

        max_c = max(case_diffs, key=lambda c: weights[case_meta[c]["stratum"]] / len(strata_vecs[case_meta[c]["stratum"]][0]) * case_diffs[c])
        loo = 0.0
        for st in strata:
            scases, _ = strata_vecs[st]
            rem = [case_diffs[c] for c in scases if c != max_c]
            if rem:
                loo += weights[st] * float(np.mean(rem))

        all_d = list(case_diffs.values())
        w = sum(d > tie_eps for d in all_d)
        t = sum(abs(d) <= tie_eps for d in all_d)
        l = sum(d < -tie_eps for d in all_d)
        wc = min(case_diffs.items(), key=lambda kv: kv[1])
        bc = max(case_diffs.items(), key=lambda kv: kv[1])
        reg = sorted([(c, d) for c, d in case_diffs.items() if d < -0.2], key=lambda x: x[1])

        print(f"\n  >>> {cn} vs {base_name} (n={len(case_diffs)}):")
        print(f"      Delta_25 = {delta25:+.4f}  95% CI [{ci_lo:+.4f}, {ci_hi:+.4f}] (SE={se:.4f}, z={delta25/se if se>0 else 0:+.2f}){pos_ci_str}")
        print(f"      Per-seed Delta_25: " + "  ".join(f"s{sd}:{per_seed_d25[sd]:+.4f}" for sd in seeds))
        print(f"      LOO(-max) = {loo:+.4f} (dropped {max_c}: {case_diffs[max_c]:+.4f})")
        print(f"      Decomp_25: qual={w_dq:+.4f}  risk={w_dr:+.4f}  cost={w_dc:+.4f}")
        print(f"      W/T/L = {w}/{t}/{l} | Worst = {wc[0]} ({wc[1]:+.4f}) | Best = {bc[0]} ({bc[1]:+.4f})")
        print("      Weighted stratum contrib: " + "  ".join(f"{st}:{weights[st]*strata_vecs[st][1].mean():+.4f}({strata_vecs[st][1].mean():+.4f}/c)" for st in strata))
        if reg:
            print(f"      Regressions < -0.2 ({len(reg)}): " + ", ".join(f"{c}({d:+.3f})" for c, d in reg[:8]))


def analyze_b_diag(path):
    rows = json.loads(Path(path).read_text())
    by_cfg = collections.defaultdict(list)
    for cname, st, cfg, d in rows:
        if d["ran"]:
            by_cfg[cfg].append((cname, st, d))
    print(f"\n=== B Move Diagnostics ({path}) ===")
    mnames = ["shift1", "blk_rot", "blk_cout", "blk_new", "blk_bad2", "blk_rand", "swap1", "rev", "c3cut"]
    for cfg in ("V", "B0", "B1", "B2"):
        items = by_cfg[cfg]
        tot_dur = sum(d["dur"] for _, _, d in items)
        tot_it = sum(d["iters"] for _, _, d in items)
        tot_acc = sum(sum(d["moves"][m]["acc"] for m in mnames) for _, _, d in items)
        tot_imp = sum(sum(d["moves"][m]["imp"] for m in mnames) for _, _, d in items)
        print(f"\n  [{cfg}] triggered={len(items)}/{len([r for r in rows if r[2]==cfg])} tot_dur={tot_dur:.1f}s "
              f"it/s={tot_it/tot_dur/1e6:.3f}M  acc/s={tot_acc/tot_dur:.1f}  imp/s={tot_imp/tot_dur:.2f} (tot_imp={tot_imp})")
        print(f"    {'move':<10s} {'att%':>6s} {'eval/att':>8s} {'acc/s':>9s} {'imp':>5s} {'acc_dist':>8s} {'acc_slen':>8s} {'rejW%':>6s} {'rejD%':>6s} {'rejB%':>6s}")
        for m in mnames:
            att = sum(d["moves"][m]["att"] for _, _, d in items)
            if att == 0:
                continue
            ev = sum(d["moves"][m]["eval"] for _, _, d in items)
            accp = sum(d["moves"][m]["accp"] for _, _, d in items)
            acc = sum(d["moves"][m]["acc"] for _, _, d in items)
            imp = sum(d["moves"][m]["imp"] for _, _, d in items)
            rw = sum(d["moves"][m]["rej_win"] for _, _, d in items)
            rd = sum(d["moves"][m]["rej_dag"] for _, _, d in items)
            rb = sum(d["moves"][m]["rej_both"] for _, _, d in items)
            adist = sum(d["moves"][m]["acc_dist"] for _, _, d in items) / max(1, acc)
            aslen = sum(d["moves"][m]["acc_slen"] for _, _, d in items) / max(1, acc)
            tot_rej = max(1, rw + rd + rb)
            print(f"    {m:<10s} {100*att/tot_it:6.2f} {100*ev/att:7.2f}% {acc/tot_dur:9.1f} {imp:5d} {adist:8.2f} {aslen:8.2f} {100*rw/tot_rej:5.1f}% {100*rd/tot_rej:5.1f}% {100*rb/tot_rej:5.1f}%")


def analyze_c_snap(snap_dir, manifest_path):
    man = json.loads(Path(manifest_path).read_text())
    cmeta = {c["case"]: c for c in man["cases"]}
    sd = Path(snap_dir)
    for tag in ("p33", "p67"):
        files = sorted(sd.glob(f"*.{tag}.json"))
        print(f"\n=== C Offline Snapshot Check ({tag}, n={len(files)}) ===")
        if not files:
            continue
        agg = {m: collections.defaultdict(float) for m in ("V", "C0", "C1", "C2")}
        by_st = {st: {m: collections.defaultdict(float) for m in ("V", "C0", "C1", "C2")} for st in man["weights"]}
        for fp in files:
            cname = fp.name.replace(f".{tag}.json", "")
            d = json.loads(fp.read_text())
            st = cmeta[cname]["stratum"]
            for m, vals in d["modes"].items():
                for k, v in vals.items():
                    agg[m][k] += v
                    by_st[st][m][k] += v
        n = len(files)
        print(f"  {'mode':<4s} {'tot':>7s} {'sok':>7s} {'fok':>7s} {'fimp':>6s} {'limp':>6s} {'sum_df_imp':>11s} {'mean_max_df':>11s} {'mean_dc_imp':>11s} {'ov_V/18':>8s}")
        for m in ("V", "C0", "C1", "C2"):
            a = agg[m]
            fimp = max(1.0, a["fimp"])
            print(f"  {m:<4s} {int(a['tot']):7d} {int(a['sok']):7d} {int(a['fok']):7d} {int(a['fimp']):6d} {int(a['limp']):6d} "
                  f"{a['sum_df_imp']:11.5f} {a['max_df']/n:11.6f} {a['sum_dc_imp']/fimp:+11.6f} {a['ov_V']/n:8.2f}")
        print("  Per-stratum fimp / sum_df_imp:")
        for st in man["weights"]:
            if by_st[st]["V"]["tot"] == 0:
                continue
            s = "  ".join(f"{m}:{int(by_st[st][m]['fimp'])}({by_st[st][m]['sum_df_imp']:.4f})" for m in ("V", "C0", "C1", "C2"))
            print(f"    {st:<5s}: {s}")


def analyze_h(h_json, hlog_dir):
    data = json.loads(Path(h_json).read_text())
    hdir = Path(hlog_dir)
    case_meta = {c["case"]: c for c in data["cases"]}
    weights = data["weights"]
    by_cc = collections.defaultdict(lambda: collections.defaultdict(dict))
    for r in data["res"]:
        by_cc[r["case"]][r["cfg"]][r["seed"]] = r

    hlogs = {}
    for r in data["res"]:
        lp = hdir / f"{r['case']}.{r['cfg']}.s{r['seed']}.hlog.json"
        if lp.exists():
            hlogs[(r["case"], r["cfg"], r["seed"])] = json.loads(lp.read_text())

    print(f"\n=== Headroom H0/H1/H2 Audit ({h_json}) ===")
    # Check untriggered H1
    untrig = []
    for c in sorted(by_cc):
        for sd in data["seeds"]:
            lg = hlogs.get((c, "H1", sd))
            if lg and not lg["bsa_ran"]:
                untrig.append((c, sd, by_cc[c]["H1"][sd]["pts"] - by_cc[c]["H0"][sd]["pts"]))
    print(f"  H1 main-SA untriggered runs: {len(untrig)} -> " + ", ".join(f"{c}(s{sd},raw={d:+.4f})" for c, sd, d in untrig))

    strata = [s for s in weights if any(case_meta[c]["stratum"] == s for c in by_cc)]
    for cfg in ("H1", "H2"):
        for mode_label, zero_untrig in (("RAW", False), ("ATTRIBUTED(untrig=0)", True)):
            if cfg == "H2" and zero_untrig:
                continue
            cdiffs = {}
            for c in sorted(by_cc):
                ds = []
                for sd in data["seeds"]:
                    d = by_cc[c][cfg][sd]["pts"] - by_cc[c]["H0"][sd]["pts"]
                    if zero_untrig and cfg == "H1":
                        lg = hlogs.get((c, "H1", sd))
                        if lg and not lg["bsa_ran"]:
                            d = 0.0
                    ds.append(d)
                cdiffs[c] = float(np.mean(ds))
            rng = np.random.default_rng(20261220)
            bvals = np.zeros(10000)
            d25 = 0.0
            parts = []
            for st in strata:
                sc = [c for c in sorted(cdiffs) if case_meta[c]["stratum"] == st]
                v = np.array([cdiffs[c] for c in sc])
                d25 += weights[st] * float(v.mean())
                idx = rng.integers(0, len(v), size=(10000, len(v)))
                bvals += weights[st] * v[idx].mean(axis=1)
                parts.append(f"{st}:{weights[st]*v.mean():+.3f}({v.mean():+.3f}/c)")
            print(f"  {cfg} vs H0 [{mode_label}]: Delta_25={d25:+.4f}  95% CI [{np.percentile(bvals,2.5):+.4f}, {np.percentile(bvals,97.5):+.4f}]")
            print("    " + "  ".join(parts))

    # H2 ILS sub-phase attribution by stratum
    print("\n  H2 ILS sub-phase gains (sum across 25 cases x 2 seeds, plus weighted/25):")
    subs = [("sa", "ShortSA"), ("rb", "RefBand"), ("rw", "Rewire"), ("vnd", "VND"), ("lns", "LNS"), ("stag", "StagV+L")]
    for st in strata:
        sc = [c for c in sorted(by_cc) if case_meta[c]["stratum"] == st]
        vals = {}
        for k, nm in subs:
            g = np.mean([hlogs[(c, "H2", sd)]["ils"][f"{k}_gain"] for c in sc for sd in data["seeds"] if (c, "H2", sd) in hlogs])
            imps = sum(hlogs[(c, "H2", sd)]["ils"][f"{k}_imps"] for c in sc for sd in data["seeds"] if (c, "H2", sd) in hlogs)
            vals[nm] = (g * weights[st], imps)
        print(f"    {st:<5s}: " + "  ".join(f"{nm}:{vals[nm][0]:+.3f}({vals[nm][1]})" for _, nm in subs))


def main():
    ap = argparse.ArgumentParser()
    sub = ap.add_subparsers(dest="cmd", required=True)
    p1 = sub.add_parser("harness")
    p1.add_argument("json")
    p1.add_argument("--base", default=None)
    p2 = sub.add_parser("bdiag")
    p2.add_argument("json")
    p3 = sub.add_parser("csnap")
    p3.add_argument("snap_dir")
    p3.add_argument("manifest")
    p4 = sub.add_parser("h")
    p4.add_argument("h_json")
    p4.add_argument("hlog_dir")
    args = ap.parse_args()
    if args.cmd == "harness":
        analyze_harness(args.json, args.base)
    elif args.cmd == "bdiag":
        analyze_b_diag(args.json)
    elif args.cmd == "csnap":
        analyze_c_snap(args.snap_dir, args.manifest)
    elif args.cmd == "h":
        analyze_h(args.h_json, args.hlog_dir)


if __name__ == "__main__":
    main()
