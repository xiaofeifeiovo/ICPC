import sys,subprocess,json,re,os,itertools,shutil,hashlib,collections
from pathlib import Path
t=Path(os.environ['TMPDIR'])
p=Path(sys.argv[1]) if len(sys.argv)>1 else t/'plan.md'
s=p.read_text()
assert not any(x.rstrip()!=x for x in s.splitlines())
assert not any(ord(x)<32 and x not in '\n' for x in s)
text=re.sub(r'```bash\n.*?```','',s,flags=re.S)
for l in text.splitlines():
 assert l.count('$')%2==0,l
 assert l.count('{')==l.count('}'),l
assert text.count('$$')%2==0
links=re.findall(r'\]\(([^)]+)\)',s)
for a in links:
 f,_,anchor=a.partition('#');q=Path(f);assert q.is_file(),a
 if anchor.startswith('L'): assert int(anchor[1:]) <= len(q.read_text().splitlines())
 if anchor and not anchor.startswith('L'):
  assert anchor in [re.sub(r'[^\w -]','',x.lower()).strip().replace(' ','-') for x in re.findall('^#+ (.*)$',q.read_text(),re.M)],a
blocks=re.findall('```bash\n(.*?)```',s,flags=re.S)
for b in blocks:
 for sh in ['bash','zsh']:subprocess.run([sh,'-n'],input=b,text=True,check=True)
print(len(blocks),'shell blocks parsed by bash and zsh,',len(links),'local file and section links ok')
w=t/'quickcheck'; w.mkdir(exist_ok=True)
for x in ('dev50','extra50'):
 (w/x).mkdir(exist_ok=True);shutil.copyfile(t/x/'manifest.json',w/x/'manifest.json')
env=dict(os.environ,TMPDIR=str(w))
subprocess.run(['bash'],input=blocks[0][blocks[0].index("python3 - <<'PY'"):],text=True,env=env,check=True)
d=json.loads((w/'dev58.json').read_text());assert d==json.loads((t/'dev58.json').read_text())
d['seeds']=[121,122];d['res']=[]
for c,i,x in itertools.product(d['cases'],d['seeds'],['V','VA','E0','E1','E2']):
 pts=20+{'V':.002,'VA':-.002,'E0':0,'E1':.01,'E2':.1 if c['stratum'] in ('ssq','sp10') else 0}[x]
 d['res'].append(dict(case=c['case'],seed=i,cfg=x,valid=True,scorer_valid=True,rc=0,stderr_len=0,timed_out=False,pts=pts))
file=w/'E.json'
file.write_text(json.dumps(d))
z=subprocess.run(['bash'],input=blocks[-1],text=True,capture_output=True,env=env,check=True)
print(z.stdout)
for l,x in zip(z.stdout.splitlines(),[.1,0.,.25,.4],strict=True):
 assert abs(float(l.split()[2])-x)<1e-8,l
d['res'][-1]=d['res'][-2]
file.write_text(json.dumps(d))
assert subprocess.run(['bash'],input=blocks[-1],text=True,capture_output=True,env=env).returncode!=0
file.unlink()
print('duplicate and absent data rejected. checking plan complete')
