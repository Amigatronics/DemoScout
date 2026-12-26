# Recorta los dibujos de Isra: icono (borde duro) e imagen del About (con brillo)
import cv2,numpy as np
from PIL import Image
import make_coloricon as M
def outside(a,glow):
    r,g,b=[a[...,i].astype(int) for i in range(3)];m=a.max(2)
    c=(m<DARK)|((b>r*1.6)&(b>g*1.35)&(m<glow))
    K=cv2.getStructuringElement(cv2.MORPH_ELLIPSE,(SEAL,SEAL)); c=c.astype(np.uint8)
    p=cv2.copyMakeBorder(c,30,30,30,30,cv2.BORDER_CONSTANT,value=1); s=cv2.erode(p,K)
    n,l=cv2.connectedComponents(s,connectivity=4); s=(l==l[0,0]).astype(np.uint8)
    return ((cv2.dilate(s,K)&p)[30:-30,30:-30]).astype(bool)
SEAL=11;DARK=26
a=np.array(Image.open('art_icono.png').convert('RGB'))
o=outside(a,235); al=np.where(o,0,255).astype(np.uint8)
n,l,st,_=cv2.connectedComponentsWithStats((al>0).astype(np.uint8)); k=1+st[1:,4].argmax(); al[l!=k]=0; al=cv2.morphologyEx(np.pad(al,40),cv2.MORPH_CLOSE,cv2.getStructuringElement(cv2.MORPH_ELLIPSE,(27,27)))[40:-40,40:-40]*(np.arange(al.shape[0])[:,None]>1000)|al; al=al.astype(np.uint8)
Image.fromarray(np.dstack([a,al])).save('icono.png')
M.build('icono.png',88,'DemoScout.info','tool',[],'/tmp/ico.png')
d=np.array(Image.open('art_rotulo.png').convert('RGB'))[:,:887].astype(float)
SEAL=9;DARK=9
o=outside(d.astype(np.uint8),256); al=np.where(o,d.max(2),255.); f=np.where(o[...,None],d*255/np.maximum(d.max(2),1)[...,None],d)
al[al<10]=0
p=np.dstack([f*al[...,None]/255,al]).clip(0,255)
ys,xs=np.where(al>40); p=p[ys.min():ys.max()+1,xs.min():xs.max()+1]
H=160; W=round(p.shape[1]*H/p.shape[0]); p=cv2.resize(p,(W,H),interpolation=cv2.INTER_AREA)
al=p[...,3]; c=(p[...,:3]*255/np.maximum(al,1)[...,None]).clip(0,255).astype(np.uint8)
q=Image.fromarray(c).quantize(255,method=Image.MEDIANCUT,dither=0); pal=q.getpalette()[:765];pal+=[0]*(768-len(pal))
open('logo.h','w').write(f'/* dibujo del About, de Isra */\n#define GW {W}\n#define GH {H}\nstatic const u32 gpal[256]={{'+','.join('0x%02x%02x%02x'%tuple(pal[i*3:i*3+3]) for i in range(256))+'};\nstatic const u8 gpix[GW*GH]={'+','.join(map(str,q.tobytes()))+'};\nstatic const u8 galf[GW*GH]={'+','.join(map(str,al.astype(np.uint8).tobytes()))+'};\n')
print('logo',W,H)
