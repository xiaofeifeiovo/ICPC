#!/usr/bin/env python3
"""Distribute paired runs over Colab hosts. usage: exp.py [-s SET] [-f filter] [-S seeds] [-H h1,h2,c2] CFG...
CFG = "K=V K=V BIN=path"; the first one is the reference."""
import argparse, json, subprocess, os, sys, math, collections, threading, time
SCR = os.environ["SCR"]  # directory holding on.sh: "on.sh HOST < script" runs a script on a host
W = {"F1": 6, "sp10": 2, "ssq": 2, "corr": 1, "F2": 10, "F3": 4}
REMOTE = r'''
import sys,subprocess,os,json,re,random,time
from concurrent.futures import ThreadPoolExecutor
P=json.loads(sys.stdin.read()) if False else json.load(open(sys.argv[1]))
os.chdir("/content/w"); tag=sys.argv[1].split("/")[-1]
cf=P["cfgs"]; jobs=P["jobs"]; random.Random(5).shuffle(jobs)
seen=set()
for c in cf:
    b=[kv[4:] for kv in c.split() if kv.startswith("BIN=")]; b=b[0] if b else P["bin"]
    if b not in seen: seen.add(b); subprocess.run([b],stdin=open("bench/cases/01_edge_n1_q0.in"),stdout=subprocess.DEVNULL)
def run(j):
    c,f,s=j; e=dict(os.environ); e["SEED"]=str(s); b=P["bin"]
    for kv in cf[c].split():
        k,v=kv.split("=",1)
        if k=="BIN": b=v
        else: e[k]=v
    o=f"/tmp/{tag}.{c}.{os.path.basename(f)}.{s}"; t=time.time()
    try:
        r=subprocess.run([b],stdin=open(f),stdout=open(o,"w"),stderr=subprocess.DEVNULL,env=e,timeout=200); rc=r.returncode
    except subprocess.TimeoutExpired: rc=-99
    t=time.time()-t
    q=subprocess.run(["./local_scorer",f,o],capture_output=True,text=True).stdout; os.unlink(o)
    m=re.search(r"points: *([\d.eE+-]+)",q); g=lambda k:(re.search(k+r": *([\d.eE+/-]+)",q) or [0,"0"])[1]
    ok=bool(m) and "valid: yes" in q and rc==0
    return [c,os.path.basename(f),s,float(m.group(1)) if ok else 0.0,round(t,3),g("gain"),g("risk"),g("cost")]
with ThreadPoolExecutor(P["w"]) as ex: res=list(ex.map(run,jobs))
json.dump(res,open(sys.argv[1]+".out","w")); print("RES"+json.dumps(res))
'''
ap = argparse.ArgumentParser()
ap.add_argument("-s", default="dev50"); ap.add_argument("-f", default=""); ap.add_argument("-S", default="1")
ap.add_argument("-H", default="h1,h2,c2"); ap.add_argument("-b", default="tmp/v21/bin/eng"); ap.add_argument("-w", type=int, default=4)
ap.add_argument("-o", default=""); ap.add_argument("-R", default=""); ap.add_argument("cfg", nargs="+")
a = ap.parse_args()
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
cases = []; st = {}
for n in a.s.split(","):
    b = next(b for b in (f"tmp/v18_plan/data/{n}", f"tmp/v21/data/{n}") if os.path.exists(f"{ROOT}/{b}/manifest.json"))
    for c in json.load(open(f"{ROOT}/{b}/manifest.json"))["cases"]:
        if not a.f or any(x in c["case"] for x in a.f.split(",")): cases.append(f"{b}/{c['case']}.in"); st[c["case"] + ".in"] = c["stratum"]
hosts = a.H.split(","); units = [(c, s) for s in a.S.split(",") for c in cases]
import random; random.Random(3).shuffle(units)
out, lock = [], threading.Lock(); tag = a.R or f"x{int(time.time())}_{os.getpid()}"; print("tag", tag, flush=True)
def go(i, h):
    jobs = [[k, c, s] for n, (c, s) in enumerate(units) if n % len(hosts) == i for k in range(len(a.cfg))]
    pl = json.dumps(dict(cfgs=a.cfg, jobs=jobs, bin=a.b, w=a.w))
    sc = f"cat > /content/{tag}.py <<'PYEOF'\n{REMOTE}\nPYEOF\ncat > /content/{tag} <<'PYEOF'\n{pl}\nPYEOF\nnohup python3 /content/{tag}.py /content/{tag} > /content/{tag}.log 2>&1 &\n"
    if not a.R: subprocess.run([f"{SCR}/on.sh", h], input=sc, text=True, capture_output=True)
    tries = 0
    while True:
        r = subprocess.run([f"{SCR}/on.sh", h], input=f"for i in $(seq 40); do [ -s /content/{tag}.out ] && break; pgrep -f '{tag}.py' >/dev/null || break; sleep 1; done; grep -a '^RES' /content/{tag}.log || tail -c 300 /content/{tag}.log; pgrep -f '{tag}.py' >/dev/null && echo ALIVE; echo UP", text=True, capture_output=True)
        for l in r.stdout.splitlines():
            if l.startswith("RES"):
                with lock: out.extend(json.loads(l[3:]))
                return
        if "ALIVE" not in r.stdout and "UP" in r.stdout:
            tries += 1
            if tries > 3: print("FAIL", h, r.stdout, r.stderr[-300:]); return
            print("relaunch", h, r.stdout[-200:], flush=True); subprocess.run([f"{SCR}/on.sh", h], input=sc, text=True, capture_output=True)
        time.sleep(1)
ts = [threading.Thread(target=go, args=x) for x in enumerate(hosts)]
[t.start() for t in ts]; [t.join() for t in ts]
if a.o: json.dump(dict(cfgs=a.cfg, set=a.s, res=out), open(a.o, "w"))
D = collections.defaultdict(dict)
for c, f, s, p, t, *_ in out: D[(f, s)][c] = p
bad = [r for r in out if r[3] <= 0]; mt = max(r[4] for r in out)
print(f"n={len(D)} pairs, invalid={len(bad)} {bad[:3]}, maxT={mt:.3f}")
print(f"{'cfg':60s} {'D25':>7s} {'se':>5s} | " + " ".join(f"{k:>7s}" for k in W) + " | w/l")
for c in range(len(a.cfg)):
    d = collections.defaultdict(lambda: collections.defaultdict(list)); m = collections.defaultdict(list)
    for (f, s), r in D.items():
        if c in r and 0 in r: d[st[f]][f].append(r[c] - r[0]); m[st[f]].append(r[c])
    tot = var = 0; per = {}
    allc = []
    for k in W:
        if k not in d: continue
        x = [sum(v) / len(v) for v in d[k].values()]; y = [z for v in d[k].values() for z in v]; mu = sum(x) / len(x); per[k] = mu; tot += W[k] * mu; allc += x
        if len(y) > 1: my = sum(y) / len(y); var += W[k] ** 2 * sum((z - my) ** 2 for z in y) / (len(y) - 1) / len(y)
    if c == 0: print(f"{a.cfg[c][-60:]:60s} {sum(W[k]*sum(m[k])/len(m[k]) for k in m):7.2f}       | " + " ".join(f"{sum(m[k])/len(m[k]):7.3f}" if k in m else " " * 7 for k in W))
    else: print(f"{a.cfg[c][-60:]:60s} {tot:+7.3f} {math.sqrt(var):5.2f} | " + " ".join(f"{per[k]:+7.3f}" if k in per else " " * 7 for k in W) + f" | {sum(x>.005 for x in allc)}/{sum(x<-.005 for x in allc)}")
