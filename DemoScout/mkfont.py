from fontTools.ttLib import TTFont
from PIL import Image,ImageDraw,ImageFont
import math
F='./node_modules/@fontsource/'
def ttf(p,o):
    f=TTFont(F+p);f.flavor=None;f.save(o);return o
r=ttf('exo-2/files/exo-2-latin-400-normal.woff','r.ttf');b=ttf('exo-2/files/exo-2-latin-500-normal.woff','b.ttf');rx=ttf('exo-2/files/exo-2-latin-ext-400-normal.woff','rx.ttf');bx=ttf('exo-2/files/exo-2-latin-ext-500-normal.woff','bx.ttf');o=ttf('orbitron/files/orbitron-latin-600-normal.woff','o.ttf')
out=['/* generado por mkfont.py: Exo 2 y Orbitron (SIL Open Font License) */']
def font(name,path,px,last=255):
    PL='ĄĆĘŁŃŚŹŻąćęłńśźż';f0=ImageFont.truetype(path,px);f1=ImageFont.truetype({r:rx,b:bx}.get(path,path),px);f=f0;asc,desc=f.getmetrics();g=[];data=bytearray()
    for c in range(32,last+1):
        ch=chr(c)
        if 127<=c<160: ch=' '
        f=f0
        if 128<=c<144 and last>127: ch=PL[c-128];f=f1
        dy=f0.getmetrics()[0]-f.getmetrics()[0]
        x0,y0,x1,y1=f.getbbox(ch);w=max(0,x1-x0);h=max(0,y1-y0);adv=round(f.getlength(ch));off=len(data)
        if w and h:
            im=Image.new('L',(w,h),0);ImageDraw.Draw(im).text((-x0,-y0),ch,font=f,fill=255);px_=im.tobytes()
            v=[(p*15+127)//255 for p in px_]
            for y in range(h):
                row=v[y*w:(y+1)*w]+([0] if w&1 else [])
                for i in range(0,len(row),2):data.append(row[i]<<4|row[i+1])
        g.append((off,x0,y0+dy,w,h,adv))
    out.append('static const u8 %s_d[]={%s};'%(name,','.join(map(str,data))))
    out.append('static const struct Glyph %s_g[]={%s};'%(name,','.join('{%d,%d,%d,%d,%d,%d}'%t for t in g)))
    out.append('static const struct Font %s={%s_g,%s_d,%d,%d};'%(name,name,name,asc+desc,last));print(name,len(data),asc+desc)
font('F12',r,13);font('F14',b,14);font('F22',b,21);font('FL',o,20,127);font('FS',r,16)
out.append('static const signed char sintab[256]={%s};'%','.join(str(round(127*math.sin(i*math.pi/128))) for i in range(256)))
open('font.h','w').write('\n'.join(out)+'\n'+open('lcdfont.inc').read())
