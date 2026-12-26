import ctypes as C, numpy as np, subprocess
L=C.CDLL('@DEV@/libt2core.so')
for f in ('t2_new','t2_ram','t2_cmos','t2_pix','t2_pal','t2_rom','t2_vram'): getattr(L,f).restype=C.c_void_p
L.t2_new.argtypes=[C.c_char_p]
for f in ('t2_ram','t2_cmos','t2_pix','t2_pal','t2_rom','t2_vram','t2_w','t2_h','t2_frame'): getattr(L,f).argtypes=[C.c_void_p]
L.t2_in.argtypes=[C.c_void_p]+[C.c_int]*6; L.t2_iorg.argtypes=[C.c_void_p,C.c_int]; L.t2_watch.argtypes=[C.c_uint32]; L.t2_stop.argtypes=[C.c_uint32]
def arr(p,n): return np.ctypeslib.as_array(C.cast(p,C.POINTER(C.c_uint16)),(n,))
class G:
    def __init__(s,cmos='@DEV@/nv.bin'):
        s.m=L.t2_new(b'@DEV@/roms'); s.ram=arr(L.t2_ram(s.m),65536); s.rom=arr(L.t2_rom(s.m),0x80000); s.vram=arr(L.t2_vram(s.m),0x40000)
        c=arr(L.t2_cmos(s.m),0x4000); 
        if cmos: c[:]=np.fromfile(cmos,'<u2')
        s.t=0;s.a=0xffff;s.b=0xffff;s.x=128;s.y=128;s.x2=128;s.y2=128;s.hook=None
    def step(s,n=1,**k):
        for a,v in k.items(): setattr(s,a,v)
        for _ in range(n):
            if s.hook: s.hook(s)
            L.t2_in(s.m,s.a,s.b,int(s.x),int(s.y),int(s.x2),int(s.y2)); L.t2_frame(s.m); s.t+=1
    def pulse(s,**k):
        s.step(6,**k); s.step(6,a=0xffff,b=0xffff)
    def img(s):
        w,h=L.t2_w(s.m),L.t2_h(s.m); p=arr(L.t2_pix(s.m),512*256).reshape(256,512)[:h,:w][:,::-1]; pal=arr(L.t2_pal(s.m),4096); q=pal[p&0xfff].astype(int)
        return np.stack([(q>>10&31)<<3,(q>>5&31)<<3,(q&31)<<3],-1).astype(np.uint8)
    def start(s,p2=False):
        s.step(400); s.pulse(b=0xfffe); s.pulse(b=0xfffe); s.step(40); s.pulse(b=0xfffb)
        if p2: s.pulse(b=0xffdf)
    def r(s,addr): return int(s.ram[(addr>>4)&0xffff])
    def w(s,addr,v): s.ram[(addr>>4)&0xffff]=v
def sheet(ims,fn,cols=4):
    from PIL import Image
    h,w=ims[0].shape[:2]; r=(len(ims)+cols-1)//cols; o=Image.new('RGB',(cols*(w+4),r*(h+4)),(90,90,90))
    for i,a in enumerate(ims): o.paste(Image.fromarray(a),((i%cols)*(w+4),(i//cols)*(h+4)))
    o.save(fn)
L.t2_blits.argtypes=[C.c_void_p,C.POINTER(C.c_int32),C.c_int]; L.t2_gfx.restype=C.c_void_p; L.t2_gfx.argtypes=[C.c_void_p]; 
_gfx=None
def blits(g,n=400):
    b=(C.c_int32*(n*9))(); k=L.t2_blits(g.m,b,n); return np.array(b[:k*9]).reshape(-1,9)
def wide(g,W=640,n=400):
    """compose last page from the display list on a W-wide canvas"""
    global _gfx
    if _gfx is None: _gfx=np.ctypeslib.as_array(C.cast(L.t2_gfx(g.m),C.POINTER(C.c_uint8)),(0x801000,))
    B=blits(g,n); page=(B[-1,2]>=230); 
    pg=B[:,2]>=255 ; 
    # last run of same page
    i=len(B)-1
    while i>0 and (B[i,2]>=200)==(B[-1,2]>=200): i-=1
    ox=(W-400)//2; can=np.zeros((255,W),np.uint16); base=255 if B[-1,2]>=200 else -1
    for gfx,x,y,w,h,rb,pal,col,cmd in B[i+1:]:
        if w==0 or h==0 or w>600: continue
        o=(gfx+np.arange(h)[:,None]*rb+np.arange(w)[None,:]) & 0x7fffff; p=_gfx[o]
        xs=(x+w-1-np.arange(w) if cmd&16 else x+np.arange(w))+ox; ys=y-base+np.arange(h); ok=(xs>=0)&(xs<W); oy=(ys>=0)&(ys<255)
        c=np.where(p==0,(pal|col) if cmd&4 else pal,(pal|col) if cmd&8 else pal|p); m=(p!=0)&bool(cmd&10)|(p==0)&bool(cmd&5)
        X,Y=np.meshgrid(xs[ok],ys[oy]); mm=m[oy][:,ok]; can[Y[mm],X[mm]]=c[oy][:,ok][mm]
    pal=arr(L.t2_pal(g.m),4096); q=pal[((can&0xc000)>>8)|(can&0xf3f)].astype(int)[:,::-1]
    return np.stack([(q>>10&31)<<3,(q>>5&31)<<3,(q&31)<<3],-1).astype(np.uint8)
