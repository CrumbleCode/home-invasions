"""The homes as VI Interiors furnished them in 0.7.1-win.17 (homes 1.3.0): NAME/17 beside NAME/15 in src/places.h, src/rooms.h and src/dogs.h, and src/recipes.h: how large the file of each home was before, by which the mod knows what a player has.
python tools/add_new_layouts.py OLD.zip... : the packs of homes with the older layouts (1.2.0 and win.16). Reads VI Interiors' repo at its tag win.16 and as it is now; changes nothing there."""
import io,json,math,os,re,subprocess,sys,tarfile,tempfile,zipfile
REPO='../vi-interiors-win/repo'; T=tempfile.mkdtemp()
def tree(ref):
    d=os.path.join(T,ref.replace('/','_')); tarfile.open(fileobj=io.BytesIO(subprocess.run(['git','-C',REPO,'archive',ref,'windows/interiors','windows/people','windows/catalogue'],capture_output=True,check=True).stdout)).extractall(d); return d+'/windows/'
OLD,NEW=tree('v0.7.1-win.16'),tree('HEAD'); J=lambda p: json.load(open(p,encoding='utf-8'))
# ---- places and doors
r=subprocess.run([sys.executable,'tools/make_places.py',NEW+'interiors',T+'/places.h'],capture_output=True,text=True,encoding='utf-8',errors='replace'); assert r.returncode==0,r.stderr
row=re.compile(r'^    \{-?[\d.]+f, -?[\d.]+f, -?[\d.]+f, \d\},\n',re.M); new=open(T+'/places.h',encoding='utf-8').read(); P=row.findall(new); N={n:P[int(a):int(a)+int(c)] for n,a,c in re.findall(r'\{"(\w+)", (\d+), (\d+)\}',new)}
t=open('src/places.h',encoding='utf-8').read(); a,b=t.split('};\ninline const Places kPlacesOf[] = {\n'); b,c=b.split('};\n',1); c=c.rstrip()
f=re.search(r'\{"\w+/17", (\d+),',b)
if f: k=int(f[1]); a=a[:a.index(row.search(a)[0])]+''.join(row.findall(a)[:k])
gone=re.compile(r'^    \{"\w+/17",.*\n',re.M); b,c=gone.sub('',b),gone.sub('',c); A=row.findall(a); n=len(A)
W={m:A[int(x):int(x)+int(y)] for m,x,y in re.findall(r'\{"(\w+)/15", (\d+), (\d+)\}',b)}; D15={}
for m,x,y,z in re.findall(r'\{"(\w+)/15", (-?[\d.]+)f, (-?[\d.]+)f, (-?[\d.]+)f\}',c): D15.setdefault(m,[]).append((float(x),float(y),float(z)))
homes=[]; few=[]
for e in J(NEW+'catalogue/interiors.json'):
    h=e['name']
    if h not in N or h not in W: continue
    X=J(f'{NEW}people/{h}.json').get('exits') or []
    D=[d['position'] for d in e['doors'] if any(math.dist(d['position'][:2],x[1][:2])<2.5 and abs(d['position'][2]-x[1][2])<2 for x in X)]
    if not D: print('no door at a way out, all of them then:',h); D=[d['position'] for d in e['doors']]
    homes.append(h); p=N[h]; few+=[(h,len(p))]*(len(p)<5); a+=''.join(p); b+=f'    {{"{h}/17", {n}, {len(p)}}},\n'; n+=len(p); c=c[:-2]+''.join('    {"%s/17", %.2ff, %.2ff, %.2ff},\n'%(h,*d) for d in D)+'};'
open('src/places.h','w',encoding='utf-8',newline='\n').write(a+'};\ninline const Places kPlacesOf[] = {\n'+b+'};\n'+c+'\n')
print(len(homes),'homes,',sum(len(N[h]) for h in homes),'places; other places than before:',sum(N[h]!=W[h] for h in homes),'few:',few); print('not in it:',sorted(set(W)-set(homes)))
# ---- rooms
def signs(V): g={}; s=re.sub(r"open\('src/rooms.h'.*","",open('tools/make_rooms.py',encoding='utf-8').read()).replace("V='../vi-interiors-win/'","V="+repr(V)).replace('{V}repo/windows/','{V}'); exec(s,g); return g['out'][5:],g['T']
o,q=signs(OLD); o2,q2=signs(NEW); q2=[re.sub(r'"(\w+)", (\d+)',lambda m:'"%s/17", %d'%(m[1],int(m[2])+len(o)),x) for x in q2]; q=[x.replace('", ','/15", ',1) for x in q]
open('src/rooms.h','w',encoding='utf-8',newline='\n').write('// Computed, not written by hand. What tells a room: 1 a bed, wardrobe or desk, 0 a bathroom or kitchen.\n#pragma once\nstruct Sign { float x, y, z; int good; };\nstruct Signs { const char* name; int first, count; };\ninline const Sign kSigns[] = {\n'+'\n'.join(o+o2+['};','inline const Signs kSignsOf[] = {']+q+q2+['};','']))
# ---- dogs
s=gone.sub('',open('src/dogs.h',encoding='utf-8').read()).rstrip(); assert s.endswith('};'); s=s[:-2]; lost=[]; same=0
for h,x,y,z in re.findall(r'\{"(\w+)", (-?[\d.]+)f, (-?[\d.]+)f, (-?[\d.]+)f\}',s):
    j=J(f'{NEW}interiors/{h[4:]}.json'); O,g=j['origin'],math.radians(j['heading']); I=[i for w in('dog_bed','dog_bowl','dog_toy') for i in j['items'] if w in i['model']]
    if not I: lost.append(h); continue
    u,v,w=I[0]['position']; u-=O[0]; v-=O[1]; at=(O[0]+u*math.cos(g)-v*math.sin(g),O[1]+u*math.sin(g)+v*math.cos(g),w)
    if math.dist(at,(float(x),float(y),float(z)))<.1: same+=1; continue
    s+='    {"%s/17", %.2ff, %.2ff, %.2ff},\n'%(h,*at)
open('src/dogs.h','w',encoding='utf-8',newline='\n').write(s+'};\n'); print('dogs: same',same,'moved',s.count('/17"'),'bed gone',lost)
# ---- what the player has
Z={}
for p in sys.argv[1:]:
    for i in zipfile.ZipFile(p).infolist():
        m=re.search(r'(int_home_\w+)\.recipe$',i.filename)
        if m: Z.setdefault(m[1],set()).add(i.file_size)
open('src/recipes.h','w',encoding='utf-8',newline='\n').write('// Computed by tools/add_new_layouts.py. How large the file of a home was in VI Interiors 0.7.1-win.15 and win.16 (homes 1.2.0): with one of these it is still furnished as it was then.\n#pragma once\nstruct Recipe { const char* name; long long size; };\ninline const Recipe kRecipes15[] = {\n'+''.join(f'    {{"{h}", {v}}},\n' for h in sorted(Z) for v in sorted(Z[h]))+'};\n'); print('recipes',len(Z),'missing',sorted(set(homes)-set(Z)))
