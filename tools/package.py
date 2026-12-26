"""python tools/package.py -> dist/HomeInvasions-<version>.zip. Run build.bat first."""
import pathlib,re,zipfile,hashlib
R=pathlib.Path(__file__).resolve().parent.parent; V=re.search(r'kVersion = "([^"]+)"',(R/'src/homeinvasions.cpp').read_text(encoding='utf-8')).group(1)
F={'mods/HomeInvasions.asi':'build/HomeInvasions.asi','mods/HomeInvasions.ini':'assets/HomeInvasions.ini','mods/HomeInvasions/beep.wav':'assets/HomeInvasions/beep.wav','mods/HomeInvasions/siren.wav':'assets/HomeInvasions/siren.wav','README.md':'README.md','LICENSE':'LICENSE','NOTICE.md':'NOTICE.md','CHANGELOG.md':'CHANGELOG.md'}
(R/'dist').mkdir(exist_ok=True); out=R/'dist'/f'HomeInvasions-{V}.zip'
with zipfile.ZipFile(out,'w',zipfile.ZIP_DEFLATED) as z:
    for n,p in F.items(): z.write(R/p,n)
print(out,out.stat().st_size,hashlib.sha256(out.read_bytes()).hexdigest())
