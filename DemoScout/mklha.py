# LHA comprimido con lh5.py (lh5, cabecera nivel 0): python3 mklha.py salida.lha ruta=fichero ...
import sys,struct,time,lh5
t=time.localtime();DT=((t.tm_year-1980)<<25)|(t.tm_mon<<21)|(t.tm_mday<<16)|(t.tm_hour<<11)|(t.tm_min<<5)|t.tm_sec//2
def crc(d):
    c=0
    for b in d:
        c^=b
        for _ in range(8): c=(c>>1)^0xA001 if c&1 else c>>1
    return c
o=b''
for a in sys.argv[2:]:
    n,f=a.split('=');d=open(f,'rb').read();n=n.replace('/','\\').encode('latin-1')
    z=lh5.comp(d) if d else d;m=b'-lh5-'
    if len(z)>=len(d):z,m=d,b'-lh0-'
    h=m+struct.pack('<IIIBB',len(z),len(d),DT,0x20,0)+bytes([len(n)])+n+struct.pack('<H',crc(d))
    o+=bytes([len(h),sum(h)&255])+h+z
open(sys.argv[1],'wb').write(o+b'\0')
