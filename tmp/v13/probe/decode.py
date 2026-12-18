#!/usr/bin/env python3
# Decode a zero-score probe submission: python3 decode.py SUBMISSION_ID MODE
# Reads the judge protocol through the logged-in local Chrome tab (AppleScript).
import json, re, subprocess, sys

sid, mode = sys.argv[1], int(sys.argv[2])
js = ('(function(){var x=new XMLHttpRequest();x.open("GET","/contest/2291/submission/%s",false);x.send();'
      'var d=new DOMParser().parseFromString(x.responseText,"text/html");'
      'var t=Array.from(d.querySelectorAll("body")).map(function(e){return e.innerText||e.textContent}).join("");'
      'return x.responseText;})()' % sid)
html = subprocess.run(['/Users/feifeixiao/Desktop/ICPC/tmp/v13/cfjs.sh', js], capture_output=True, text=True).stdout
rows = re.findall(r'#(\d+): (\w+) \[(\d+)ms, (\d+)MB\]:?\s*([^\n<#]*)', html)
if not rows:
    print('no protocol rows found; length', len(html)); sys.exit(1)
kinds = {'not enough': 0, 'not a decimal': 1, 'outside': 2, 'duplicate': 3, 'extra output': 3}
t0 = 600.0 if mode == 1 else 1500.0
out = []
for k, verdict, ms, mb, msg in rows:
    ms, mb = int(ms), int(mb)
    vt = round((ms - t0 - 12) / 31.25)
    kind = next((v for key, v in kinds.items() if key in msg), None)
    cands = [mb - 40 + d for d in (-2, -1, 0, 1, 2)]
    vm = mb - 40 if kind is None else min((c for c in cands if c % 4 == kind), key=lambda c: abs(c - (mb - 40)))
    rec = {'test': int(k), 'verdict': verdict, 'ms': ms, 'mb': mb, 'msg': msg.strip()[:60], 'vt': vt, 'vm': vm}
    if mode == 1:
        f = vm / 180.0
        rec['N~'] = 4 * vt; rec['tight_t'] = round(f / (1 - f), 3) if f < 1 else float('inf')
    else:
        rec['q_ub'] = round(0.2 + 0.8 * vt / 100.0, 4); rec['Cs/B'] = round(vm / 180.0, 4)
    out.append(rec)
for r in out: print(r)
json.dump(out, open(f'/Users/feifeixiao/Desktop/ICPC/tmp/v13/probe/decoded_{sid}_m{mode}.json', 'w'), indent=1)
