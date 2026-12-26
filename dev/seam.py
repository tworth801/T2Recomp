import numpy as np,cv2,sys
out=[]
for s in sys.argv[2:]:
    a=np.memmap(f'@DEV@/sc/{s}.raw',np.uint8,'r').reshape(-1,255,540,3); idx=[tuple(map(int,l.split())) for l in open(f'@DEV@/sc/{s}.idx')]
    c=[]
    for i in range(len(a)):
        if idx[i][0]<130: continue
        im=a[i,24:238].astype(np.int16).max(2)
        best=(0,0)
        for lo,hi in((13,74),(466,527)):
            for x in range(lo,hi):
                L,R=im[:,x-1],im[:,x]
                d=np.abs(L-R)
                # one side dark over a wide band, other side with picture
                o=(im[:,max(0,x-10):x].max(1),im[:,x:x+10].max(1))
                n=max(((o[0]<10)&(R>24)).sum(),((o[1]<10)&(L>24)).sum())
                if n>best[0]: best=(n,x)
        c.append((best[0],best[1],i))
    c.sort(reverse=True); used=[]
    for n,x,i in c:
        if n<18: break
        if any(abs(i-j)<25 and abs(x-y)<62 for j,y in used): continue
        used.append((i,x)); im=a[i].copy(); cv2.line(im,(x,0),(x,20),(0,255,0),1); cv2.putText(im,f'{s} t{idx[i][0]} x{x} n{n}',(150,40),0,.45,(0,255,255),1); out.append(im)
        if len(used)>=8: break
    print(s,[(idx[i][0],x) for i,x in used])
while len(out)%4: out.append(np.zeros((255,540,3),np.uint8))
cv2.imwrite(sys.argv[1],np.vstack([np.hstack(out[i:i+4]) for i in range(0,len(out),4)]))
