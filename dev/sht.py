# sht.py prefix out cols start step count [W]
import sys,numpy as np,cv2
p,o,c,s,st,n=sys.argv[1],sys.argv[2],*map(int,sys.argv[3:7]); W=int(sys.argv[7]) if len(sys.argv)>7 else 540
idx=[tuple(map(int,l.split())) for l in open(p+'.idx')]; a=np.memmap(p+'.raw',np.uint8,'r').reshape(-1,255,W,3)
ims=[]
for k in range(n):
    i=s+k*st
    if i>=len(a): break
    im=a[i].copy(); cv2.putText(im,f'#{i} t{idx[i][0]} s{idx[i][1]}',(4,250),0,.4,(0,255,255),1); ims.append(cv2.copyMakeBorder(im,1,1,1,1,cv2.BORDER_CONSTANT,value=(90,90,90)))
while len(ims)%c: ims.append(np.zeros_like(ims[0]))
cv2.imwrite(o,np.vstack([np.hstack(ims[i:i+c]) for i in range(0,len(ims),c)]))
