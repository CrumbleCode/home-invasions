"""python design/render.py [PICTURE] -> assets/logo.png and assets/cover.jpg (1280x720): the logo over a picture from the game, darker at the top."""
import subprocess,sys,pathlib
from PIL import Image,ImageDraw,ImageEnhance,ImageFilter,ImageChops
R=pathlib.Path(__file__).resolve().parent.parent; E=next(p for p in (r'C:\Program Files (x86)\Microsoft\Edge\Application\msedge.exe',r'C:\Program Files\Google\Chrome\Application\chrome.exe') if pathlib.Path(p).exists())
L=R/'assets/logo.png'; subprocess.run([E,'--headless=new','--disable-gpu','--hide-scrollbars','--default-background-color=00000000','--window-size=1600,760',f'--screenshot={L}',(R/'design/logo.html').as_uri()],capture_output=True,timeout=60)
logo=Image.open(L).convert('RGBA'); logo=logo.crop(logo.getchannel('A').point(lambda v:255 if v>8 else 0).getbbox()); logo.save(L); print('logo',logo.size)
if len(sys.argv)>1:
    W,H=1280,720; s=Image.open(sys.argv[1]).convert('RGB'); s=ImageEnhance.Color(s.resize((W,H),Image.LANCZOS)).enhance(1.1); s=ImageEnhance.Brightness(s).enhance(float(sys.argv[2]) if len(sys.argv)>2 else 1.0)
    side=sys.argv[3] if len(sys.argv)>3 else 'mid'; lh=int(sys.argv[4]) if len(sys.argv)>4 else 300; m=logo.resize((logo.width*lh//logo.height,lh),Image.LANCZOS); at=((W-m.width)//2 if side=='mid' else 40 if side=='left' else W-m.width-40,22)
    sh=Image.new('L',(W,H),0); sh.paste(m.getchannel('A'),at); sh=sh.filter(ImageFilter.GaussianBlur(26)).point(lambda v:min(255,int(v*1.1))); s=Image.composite(Image.new('RGB',(W,H),(4,7,18)),s,sh.point(lambda v:int(v*.72)))
    s.paste(m,at,m); s.save(R/'assets/cover.jpg',quality=92); print('cover',s.size)
