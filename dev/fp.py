# Free Play: controleert de DIP-combinatie uit MAME (term2): prijs via DIP (0x40 aan) en muntstand 000 (0x38 uit).
# Zonder credits moet Start dan een spel beginnen: energie van speler 1 boven 0. Verwacht: basis 0, free play 100.
from tcore import *
L.t2_dsw.argtypes=[C.c_void_p,C.c_int]
P=0x10a2300; BASE=0xffff&~0x2000&~4; FREE=(BASE|0x40)&~0x38
def t(d):
    g=G(); c=arr(L.t2_cmos(g.m),0x4000); c[0x11c2]=0; c[0x11c9]=0xff
    L.t2_dsw(g.m,d); g.step(420); g.pulse(b=0xfffb); g.step(250); return g.r(P+0x100)
if __name__=="__main__": print('basis',t(BASE)); print('free play',t(FREE))
