"""Regenerate the portable stub array from our original Allegrex assembly."""
import struct, subprocess as sp, tempfile
from pathlib import Path
with tempfile.TemporaryDirectory() as d:
    obj = d+'/modern.o'
    raw = d+'/modern.bin'
    sp.run(['psp-as','-o',obj,'modern.S'],check=True)
    sp.run(['psp-objcopy','-O','binary','-j','.text',obj,raw],check=True)
    b=Path(raw).read_bytes()
    lines=['// Generated from modern.S by build_modern.py.']
    for row in sp.check_output(['psp-nm','-g',obj],text=True).splitlines():
        addr,kind,name=row.split()
        assert kind=='T'
        lines.append('#define MOD_'+name+' '+str(int(addr,16)))
    lines.append('static const unsigned modern_code[] = {')
    for i in range(0,len(b),16):
        lines.append('    '+''.join('0x%08x,'%v for v, in struct.iter_unpack('<I',b[i:i+16])))
    Path('modern_code.h').write_text('\n'.join(lines+['};','']))
