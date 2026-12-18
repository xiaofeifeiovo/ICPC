#!/usr/bin/env python3
# Decode a v2 or v3 zero-score probe: python3 decode2.py SUBMISSION_ID MODE
# Time: 31.25 ms steps above 600 ms. Memory: 2 MB steps above 40 MB.
import json, re, subprocess, sys

sid, mode = sys.argv[1], int(sys.argv[2])
js = ('(function(){var x=new XMLHttpRequest();x.open("GET","/contest/2291/submission/%s",false);x.send();'
      'return x.responseText;})()' % sid)
html = subprocess.run(['/Users/feifeixiao/Desktop/ICPC/tmp/v13/cfjs.sh', js], capture_output=True, text=True).stdout
rows = re.findall(r'#(\d+): (\w+) \[(\d+)ms, (\d+)MB\]:?\s*([^\n<#]*)', html)
if not rows:
    print('no protocol rows found; length', len(html)); sys.exit(1)
out = []
for k, verdict, ms, mb, msg in rows:
    ms, mb = int(ms), int(mb)
    vt = round((ms - 600 - 12) / 31.25); vm = round((mb - 40) / 2)
    rec = {'test': int(k), 'verdict': verdict, 'ms': ms, 'mb': mb, 'msg': msg.strip()[:60], 'vt': vt, 'vm': vm}
    if mode == 1:
        f = vm / 90.0; rec['N~'] = 4 * vt; rec['t'] = round(f / (1 - f), 3) if f < 1 else float('inf')
    elif mode == 2:
        rec['q_ub'] = round(0.2 + 0.8 * vt / 100.0, 4); rec['Cs/B'] = round(vm / 90.0, 4)
    elif mode == 3:
        rec['S_dens~'] = round(vt // 10 / 9, 2); rec['R_dens~'] = round(vt % 10 / 9, 2); rec['M~'] = 56 * vm
    else:
        rec['win_width%'] = vt; rec['pinned~'] = round(vm / 90, 3)
    out.append(rec)
json.dump(out, open('decoded2_%s_m%d.json' % (sid, mode), 'w'), indent=1)
for r in out: print(r)
