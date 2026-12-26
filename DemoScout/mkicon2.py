# Icono de dos poses: sentada (normal) y de pie (al hacer clic)
import cv2,numpy as np,struct
from PIL import Image
import make_coloricon as M
src=open('mkart.py').read(); exec(src[:src.index("a=np.array(Image.open('art_icono")])
def cut(a,dark,seal,glow):
    global DARK,SEAL
    DARK,SEAL=dark,seal
    al=np.where(outside(a,glow),0,255).astype(np.uint8)
    n,l,st,_=cv2.connectedComponentsWithStats((al>0).astype(np.uint8)); al[l!=1+st[1:,4].argmax()]=0
    return al
b=np.array(Image.open('art_rotulo.png').convert('RGB'))[:,887:]
al=cut(b,12,7,250)
# abajo, donde el brillo del suelo confunde: el pico del cubo y las botas, a mano (coordenadas de la ampliacion x3)
L=[(225,85),(380,85),(412,125),(405,210),(375,215),(325,400),(345,460),(347,600),(88,600),(88,520),(110,510),(115,470),(185,330),(205,200),(190,200),(200,125)]
R=[(1190,85),(1215,150),(1210,190),(1310,420),(1400,445),(1422,505),(1425,580),(1190,585),(1180,568),(1028,565),(1028,460),(1045,445),(1050,370),(1070,330),(1040,215),(1015,200),(1012,140),(1100,120),(1115,95)]
bo=np.zeros(al.shape,np.uint8)
for p in(L,R): cv2.fillPoly(bo,[np.array([(x/3+240,y/3+660) for x,y in p]).round().astype(np.int32)],255)
Y,X=np.mgrid[:al.shape[0],:al.shape[1]]; x=(X-240)*3; y=(Y-660)*3
al[y>np.where(x<686,362+(x-686)*.411,362-(x-686)*.529)+7]=0; al|=bo
Image.fromarray(np.dstack([b,al])).save('icono_pie.png')
H=88
def fit(f):
    i=Image.open(f).convert('RGBA'); i=i.crop(i.getchannel('A').point(lambda v:255 if v>8 else 0).getbbox()); return i.resize((round(i.width*H/i.height),H),Image.LANCZOS)
A,B=fit('icono.png'),fit('icono_pie.png'); W=max(A.width,B.width)
def cen(i): o=Image.new('RGBA',(W,H));o.paste(i,((W-i.width)//2,0));return o
A,B=cen(A),cen(B)
def idx(im):
    al=im.getchannel('A').tobytes(); rgb=Image.new('RGB',im.size); rgb.paste(im.convert('RGB'),mask=im.getchannel('A'))
    q=rgb.quantize(255,method=Image.MEDIANCUT,dither=0); p=q.getpalette()[:765]; p+=[0]*(765-len(p)); d=q.tobytes()
    return bytes(0 if al[i]<128 else d[i]+1 for i in range(len(d))),[(0,0,0)]+[tuple(p[k*3:k*3+3]) for k in range(255)]
pa,qa=M.fallback(A); pb,qb=M.fallback(B)
o=struct.pack('>HH',0xE310,1)+struct.pack('>LhhhhHHHLLLLLHL',0,0,0,W,H+1,6,3,1,1,1,0,0,0,0,1)+struct.pack('>BB',3,0)+struct.pack('>LL',0,0)+struct.pack('>ll',-0x80000000,-0x80000000)+struct.pack('>LLL',0,0,8192)
for p in(pa,pb): o+=struct.pack('>hhhhhLBBL',0,0,W,H,2,1,3,0,0)+p
face=struct.pack('>BBBBH',W-1,H-1,0,0x11,767)
body=b'ICON'+b'FACE'+struct.pack('>L',len(face))+face+M.imag(*idx(A),256)+M.imag(*idx(B),256)
o+=b'FORM'+struct.pack('>L',len(body))+body
open('DemoScout.info','wb').write(o)
v=Image.new('RGB',(W*4+24,H),(170,170,170))
for k,i in enumerate((A,B)): v.paste(i,(k*(W+8),0),i)
for k,i in enumerate((qa,qb)): v.paste(i.convert('RGB'),((k+2)*(W+8),0))
v.resize((v.width*4,H*4),0).save('/tmp/two.png'); print(W,H,len(o))
