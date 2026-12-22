from pathlib import Path
import re,os,subprocess
f=Path('v18_improvement_plan.md')
s=f.read_text()
for a,b in [
 ('两粒种子','两个种子'),('三粒种子','三个种子'),('同集前 25 例','同集第 0 套 25 例'),
 (r'用 $r_{uv}=\texttt{rw_gl}[u][v]$，','使用 `rw_gl[u][v]`，'),
 (r'$[0,\texttt{top_edge_gain}]$','0 到 `top_edge_gain` 之间'),
 ('与原版实时更新','与原版在刷新差边时更新'),
 ('从低到高取 44 个位置','从低到高取至多 44 个位置'),
 ('两个独立切点之间还有大量窗口和依赖约束','跨越的窗口和依赖约束也可能更多'),
 ('按输入和种子配对，随机交错顺序种子 191','按输入和种子配对，交错顺序由随机种子 191 决定'),
 ('只有这两段之间的交叉项改变。','只需考虑这两段之间的交叉项，原来是 $O_X P_Y$，交换后是 $O_Y P_X$。'),
 ('这样可以独立测量块长策略。','另设随机起点和局部旋转两个对照。'),
 ('相对 B0，候选引导的短块是否值得','相对 B0，这种短块提议整体是否值得'),
 ('初筛要求对 V','B、C 两批的初筛均要求对 V'),
 ('约 15 分钟做四组对照','约 15 分钟比较四个配置'),
 ('结构可行率在进入增量计算后约每 1,024 次独立检查一次','结构可行率按阶段和移动类型分别抽样，对已计算增量的移动每 1,024 次调用一次'),
 ('总移动权重、局部旋转、三切点、短退火和所有温度保持原样。','保留总移动权重、原有局部旋转和三切点分支、短退火及温度设置。'),
 (r'按交换前的左右顺序重新记两段为 $X,Y$。将 $X\,Y$ 变为 $Y\,X$ 时，记 $P_X=\sum_{i\in X}P_i$、$O_X=\sum_{i\in X}O_i$，则',r'对于交换前从左到右的两段 $X,Y$，记 $P_X=\sum_{i\in X}P_i$、$O_X=\sum_{i\in X}O_i$，$Y$ 同理。交换产生的成本变化为'),
 ('10 s 是本地保护值','常规评测中的 10 s 是本地保护值'),
 ('表中每项都是本地 25 组加权差，正值表示左侧方案得分更高。','表中每项都是本地 25 组加权差，正值表示前一个方案得分更高。各批输入不同，只在同一行内比较。')]:
 s=s.replace(a,b)
f.write_text(s)
prose=re.sub(r'```bash\n.*?```','',s,flags=re.S)
for line in prose.splitlines(): assert line.count('$')%2==0 and line.rstrip()==line,line
links=re.findall(r'\]\(([^)]*)\)',s)
for l in links:
 if l.startswith('https://'):continue
 path,_,anchor=l.partition('#')
 assert Path(path).is_file(),l
 if anchor.startswith('L'): assert int(anchor[1:])<=len(Path(path).read_text().splitlines()),l
blocks=re.findall('```bash\n(.*?)```',s,re.S)
for b in blocks:
 for shell in ('bash','zsh'):subprocess.run([shell,'-n'],input=b,text=True,check=True)
print(len(links),'links;',len(blocks),'command blocks; math & whitespace ok')
