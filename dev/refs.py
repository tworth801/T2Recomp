import numpy as np,sys
r=np.fromfile('@DEV@/roms/la4_terminator_2_game_rom_u105.u105',np.uint8).astype(int)|np.fromfile('@DEV@/roms/la4_terminator_2_game_rom_u89.u89',np.uint8).astype(int)<<8
for a in sys.argv[1:]:
    a=int(a,16); i=np.where((r[:-1]==(a&0xffff))&(r[1:]==a>>16))[0]; print(hex(a),[(hex(0xff800000+int(k)*16),hex(r[k-1])) for k in i])
