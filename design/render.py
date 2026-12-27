"""python design/render.py LOGO.png -> assets/logo.png and assets/cover.jpg (1280x720): the logo over design/night.jpg, darker behind it, with a little of its own pink light."""
import sys,pathlib
from PIL import Image,ImageFilter,ImageChops
R=pathlib.Path(__file__).resolve().parent.parent; W,H=1280,720; HIGH,TOP=296,18
if len(sys.argv)>1:                                                       # a new logo: cut to size, no hidden colour in what cannot be seen
    a=Image.open(sys.argv[1]).convert('RGBA'); a=a.crop(a.getchannel('A').point(lambda v:255 if v>24 else 0).getbbox()); c=Image.new('RGBA',a.size,(0,0,0,0)); c.paste(a,(0,0),a.getchannel('A').point(lambda v:255 if v>6 else 0)); c.save(R/'assets/logo.png',optimize=True); print('logo',c.size)
logo=Image.open(R/'assets/logo.png').convert('RGBA'); m=logo.resize((logo.width*HIGH//logo.height,HIGH),Image.LANCZOS); at=((W-m.width)//2,TOP)
s=Image.open(R/'design/night.jpg').convert('RGB').resize((W,H),Image.LANCZOS); mask=Image.new('L',(W,H),0); mask.paste(m.getchannel('A'),at)
s=Image.composite(Image.new('RGB',(W,H),(4,7,18)),s,mask.filter(ImageFilter.GaussianBlur(30)).point(lambda v:int(v*.75)))
glow=mask.filter(ImageFilter.GaussianBlur(20)).point(lambda v:int(v*.30)); s=ImageChops.screen(s,Image.composite(Image.new('RGB',(W,H),(255,40,160)),Image.new('RGB',(W,H)),glow))
s.paste(m,at,m); s.save(R/'assets/cover.jpg',quality=93); print('cover',s.size,'logo at',at,m.size)
