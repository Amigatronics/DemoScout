# compresor -lh5- propio (ventana de 8 KB, arboles de Huffman por bloques)
import heapq
def lens(fr,lim=16):
    s=[(f,i) for i,f in enumerate(fr) if f]
    if len(s)<2:return None
    while 1:
        h=[(f,k,(i,)) for k,(f,i) in enumerate(s)];heapq.heapify(h);L=dict.fromkeys((i for _,i in s),0);k=len(h)
        while len(h)>1:
            a=heapq.heappop(h);b=heapq.heappop(h);t=a[2]+b[2]
            for i in t:L[i]+=1
            heapq.heappush(h,(a[0]+b[0],k,t));k+=1
        if max(L.values())<=lim:break
        s=[(f//2+1,i) for f,i in s]
    r=[0]*len(fr)
    for i,v in L.items():r[i]=v
    return r
def codes(L):
    c=0;o=[0]*len(L)
    for b in range(1,17):
        for i,v in enumerate(L):
            if v==b:o[i]=c;c+=1
        c<<=1
    return o
class W:
    def __init__(s):s.o=[]
    def p(s,n,v):
        if n:s.o.append(format(v&((1<<n)-1),'0%db'%n))
    def b(s):
        t=''.join(s.o);t+='0'*(-len(t)%8);return int(t,2).to_bytes(len(t)//8,'big') if t else b''
def ptlen(w,L,nb,sp):
    n=len(L)
    while n and not L[n-1]:n-=1
    w.p(nb,n);i=0
    while i<n:
        k=L[i];i+=1
        if k<=6:w.p(3,k)
        else:w.p(k-3,(1<<(k-3))-2)
        if i==sp:
            j=i
            while j<6 and (j>=len(L) or not L[j]):j+=1
            w.p(2,j-3);i=j
def one(fr):return next((i for i,f in enumerate(fr) if f),0)
def block(w,T):
    cf=[0]*510;pf=[0]*14
    for c,p in T:
        cf[c]+=1
        if c>255:pf[p.bit_length()]+=1
    w.p(16,len(T));CL=lens(cf)
    if CL:
        n=510
        while not CL[n-1]:n-=1
        ops=[];i=0
        while i<n:
            k=CL[i];i+=1
            if k:ops.append((k+2,0,0));continue
            r=1
            while i<n and not CL[i]:i+=1;r+=1
            if r<=2:ops+=[(0,0,0)]*r
            elif r<=18:ops.append((1,4,r-3))
            elif r==19:ops+=[(0,0,0),(1,4,15)]
            else:ops.append((2,9,r-20))
        tf=[0]*19
        for o in ops:tf[o[0]]+=1
        TL=lens(tf)
        if TL:ptlen(w,TL,5,3);tc=codes(TL)
        else:w.p(5,0);w.p(5,one(tf));TL=tc=[0]*19
        w.p(9,n)
        for a,b,c in ops:w.p(TL[a],tc[a]);w.p(b,c)
        cc=codes(CL)
    else:w.p(5,0);w.p(5,0);w.p(9,0);w.p(9,one(cf));CL=cc=[0]*510
    PL=lens(pf)
    if PL:ptlen(w,PL,4,-1);pc=codes(PL)
    else:w.p(4,0);w.p(4,one(pf));PL=pc=[0]*14
    for c,p in T:
        w.p(CL[c],cc[c])
        if c>255:
            k=p.bit_length();w.p(PL[k],pc[k])
            if k>1:w.p(k-1,p)
def comp(d,depth=48):
    n=len(d);head={};prev=[-1]*n;W_=8190
    def ins(i):
        if i+3<=n:
            k=d[i:i+3];prev[i]=head.get(k,-1);head[k]=i
    def find(i):
        if i+3>n:return 0,0
        j=head.get(d[i:i+3],-1);best=0;bp=0;m=min(256,n-i);q=depth
        while j>=0 and i-j<=W_ and q:
            if not best or d[j+best:j+best+1]==d[i+best:i+best+1]:
                l=3
                while l+16<=m and d[j+l:j+l+16]==d[i+l:i+l+16]:l+=16
                while l<m and d[j+l]==d[i+l]:l+=1
                if l>best:
                    best=l;bp=i-j-1
                    if l==m:break
            j=prev[j];q-=1
        return best,bp
    w=W();T=[];i=0;l,p=find(0)
    while i<n:
        ins(i)
        nl,np=find(i+1) if i+1<n else (0,0)
        if l<3 or nl>l:T.append((d[i],0));i+=1;l,p=nl,np
        else:
            T.append((l+253,p))
            for j in range(i+1,i+l):ins(j)
            i+=l;l,p=find(i) if i<n else (0,0)
        if len(T)>=16000:block(w,T);T=[]
    if T:block(w,T)
    return w.b()
