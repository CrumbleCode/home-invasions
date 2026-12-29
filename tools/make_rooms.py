"""What tells a room: beds, wardrobes and desks (a safe belongs there), and toilets, showers and cookers (there it does not). -> src/rooms.h"""
import json,math,os,re
V='../vi-interiors-win/'; names=re.findall(r'"(int_home_\w+)"',open('src/homes.h').read())
GOOD=re.compile(r'^prop_am_(wardrobe_|desk_(wood|cheap)|bed_(twin|double|queen|king)|furnset\d+_bed_)'); BAD=re.compile(r'^(mint_(toilet_0|shower_0|bath_0|wall_shower)|prop_am_(cooker_0|fridge_0|washing_machine))')
out=['// Computed, not written by hand. What tells a room: 1 a bed, wardrobe or desk, 0 a bathroom or kitchen.','#pragma once','struct Sign { float x, y, z; int good; };','struct Signs { const char* name; int first, count; };','inline const Sign kSigns[] = {']; T=[]; n=0; none=[]
for h in names:
    p=f'{V}repo/windows/interiors/{h[4:]}.json'; g=[]
    if os.path.exists(p):
        j=json.load(open(p,encoding='utf-8')); O,t=j['origin'],math.radians(j['heading']); c,s=math.cos(t),math.sin(t)
        for i in j['items']:
            k=1 if GOOD.search(i['model']) else 0 if BAD.search(i['model']) else None
            if k is None or i.get('outside'): continue
            x,y,z=i['position'][0]-O[0],i['position'][1]-O[1],i['position'][2]; w=(O[0]+x*c-y*s,O[1]+x*s+y*c,z,k)
            if all(math.dist(w[:3],o[:3])>.5 or o[3]!=k for o in g): g.append(w)
    if not any(o[3] for o in g): none.append(h)
    T.append(f'    {{"{h}", {n}, {len(g)}}},'); n+=len(g); out+=[f'    {{{x:.2f}f, {y:.2f}f, {z:.2f}f, {k}}},' for x,y,z,k in g]
open('src/rooms.h','w',newline='\n').write('\n'.join(out+['};','inline const Signs kSignsOf[] = {']+T+['};',''])); print(len(names),'homes',n,'signs; without a good room:',none)
