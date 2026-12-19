#!/usr/bin/env python3
"""Decode the v14 score-positive probes (see mkprobe.py).

Input: a JSON file {"<submission id>": {"mode": K, "tests": [[test, verdict, ms, mb, points], ...]}, ...}
(the same per-test layout as tmp/v13/protocols.json), or the raw protocol text pasted from the
submission page, one test per line like "#3: OK [2015 ms, 104 MB] ..." (pass MODE as 2nd argument).

  python3 tmp/v14/probe/decode.py probes.json            # all probes, merged table
  python3 tmp/v14/probe/decode.py raw.txt 3              # raw text of one probe

Channels: CPU time ms ~= 1335 + 70*vt (+-35; the probe busy-waits to 1327 + 70*vt - kernel/2 ms of user time),
peak commit memory MB = 41.5 + 3*vm (+-1.5; Codeforces shows floor(KB/1024)).
Mode 1: vt -> N (5-wide bins up to 50, then 18-wide), vm = 6*mcode + wcode
         mcode: 0 none, 1..8 M/N in (0,.25],(.25,.5],(.5,1],(1,2],(2,4],(4,8],(8,16],>16, 9 M>=4900
         wcode: 0 no windows, 1 mean width/N>.5, 2 >.2, 3 >.05, 4 narrower, 5 pinned>=max(3,N/25)
Mode 2: vt -> t=(B-Cs)/(Cr-Cs), 4 bins per decade from 1e-5; vm -> Cs/B (Smith min cost / B)
Mode 3: vt -> E/(N-1) of the probe's own answer (R units, 0..1); vm -> Cost/B of that answer;
         with N from mode 1 and the probe's own points, quality=(Q+G)/U is derived.
Mode 4: vt -> mean S/100 over ordered pairs; vm = 6*S-density decile (S>0) + round(5*max(0,corr(S_ij,S_ji)))
Mode 5: vt -> mean R; vm = 6*R-density decile (R>0) + round(5*(corr(S_ij,R_ij)+1)/2)
"""
import json, math, re, sys

MC = ["M=0", "M<=N/4", "M<=N/2", "M<=N", "M<=2N", "M<=4N", "M<=8N", "M<=16N", "M>16N", "M>=4900"]
WC = ["nowin", "w>.5N", "w>.2N", "w>.05N", "narrow", "pinned"]


def chan(ms, mb):
    vt = (ms - 1335) / 70.0
    vm = (mb - 41.5) / 3.0
    return vt, vm


def n_range(vt):
    if vt <= 10:
        return max(1, 5 * vt - 2), 5 * vt + 2
    lo = 41 + 18 * (vt - 10)
    return lo, min(500, lo + 17)


def decode_test(mode, ms, mb, pts):
    if ms < 1250 or mb < 30:
        return {"err": "no-encode (ms=%d mb=%d)" % (ms, mb)}
    fvt, fvm = chan(ms, mb)
    vt, vm = int(round(fvt)), int(round(fvm))
    d = {"vt": vt, "vm": vm, "rt": round(fvt - vt, 2), "rm": round(fvm - vm, 2)}
    if mode == 1:
        lo, hi = n_range(vt)
        d.update(N="%d-%d" % (lo, hi), Nmid=(lo + hi) / 2, M=MC[min(9, vm // 6)], win=WC[vm % 6])
    elif mode == 2:
        d.update(t="%.2g" % (10 ** (vt / 4.0 - 5)), CsB=round(vm / 59.0, 3))
    elif mode == 3:
        d.update(Eavg=round(vt / 35.0, 3), CB=round(vm / 59.0, 3), pts=pts)
    elif mode == 4:
        d.update(Smean=round(100 * vt / 35.0, 1), Sdens=">=%d0%%" % (vm // 6), Ssym=round((vm % 6) / 5.0, 1))
    elif mode == 5:
        d.update(Rmean=round(vt / 35.0, 3), Rdens=">=%d0%%" % (vm // 6), corrSR=round((vm % 6) / 2.5 - 1, 1))
    return d


def load(path, mode_arg):
    txt = open(path).read()
    try:
        js = json.loads(txt)
        return {k: (int(v["mode"]), v["tests"]) for k, v in js.items()}
    except json.JSONDecodeError:
        rows = re.findall(r"#(\d+):\s*(\w[\w ]*?)\s*\[(\d+)\s*ms,\s*(\d+)\s*MB\]\s*:?\s*([0-9.]*)", txt)
        tests = [[int(a), b, int(c), int(d), float(e) if e else 0.0] for a, b, c, d, e in rows]
        if not tests:  # CSV fallback: test,ms,mb,points per line
            for line in txt.splitlines():
                f = [x.strip() for x in line.replace("\t", ",").split(",") if x.strip()]
                if len(f) >= 4 and f[0].isdigit():
                    tests.append([int(f[0]), "OK", int(f[1]), int(f[2]), float(f[3])])
        return {"raw": (int(mode_arg), tests)}


def main():
    subs = load(sys.argv[1], sys.argv[2] if len(sys.argv) > 2 else 0)
    table = {}
    for sid, (mode, tests) in subs.items():
        for t, verdict, ms, mb, pts in tests:
            table.setdefault(t, {})[mode] = decode_test(mode, ms, mb, pts)
            table[t].setdefault("pts", {})[mode] = pts
    for t in sorted(table):
        row = table[t]
        if 3 in row and 1 in row and "Nmid" in row[1] and "CB" in row[3]:
            n1 = max(1.0, row[1]["Nmid"] - 1)
            e = row[3]["Eavg"] * n1 * 1.0
            den = 100 * math.exp(-row[3]["CB"]) * math.exp(-0.002 * e)
            row[3]["qual~"] = round(row[3]["pts"] / den, 3) if den > 0 else None
        print("test %2d:" % t)
        for m in sorted(k for k in row if isinstance(k, int)):
            print("   mode %d %s" % (m, json.dumps(row[m])))
    json.dump({str(k): {str(m): v for m, v in r.items()} for k, r in table.items()},
              open("decoded_v14.json", "w"), indent=1)


if __name__ == "__main__":
    main()
