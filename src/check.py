"""Inspect a built Chili Dual Analog PRX using Python 3. No PSP or game required."""
from pathlib import Path
from struct import unpack_from
from hashlib import sha1,sha256

data = Path(__file__).with_name("ccc_remastered.prx").read_bytes()
assert data[:6] == b"\x7fELF\x01\x01"
assert unpack_from("<HH",data,16)==(0xffa0,8)
ph = unpack_from("<I",data,28)[0]
kind,offset,virtual,physical = unpack_from("<4I",data,ph)
assert kind==1 and virtual==0
mod = physical & 0x7fffffff
assert physical >> 31 and unpack_from("<H",data,mod)[0]==0x1000
assert data[mod+2:mod+4]==bytes([5,1])
assert data[mod+4:mod+32].split(b"\0")[0]==b"ChiliDualAnalog"
start,end,imports,limit = unpack_from("<4I",data,mod+36)

def name(addr):
    return data[offset+addr:].split(b"\0")[0].decode("ascii")

def nid(label):
    return int.from_bytes(sha1(label.encode()).digest()[:4],"little")

exports = {}
for entry in range(start,end,16):
    addr,version,flags,length,variables,count,table = unpack_from("<IHHBBHI",data,offset+entry)
    ids = unpack_from(f"<{count}I",data,offset+table)
    exports[name(addr) if addr else "syslib"] = (flags,set(ids))
assert exports["ChiliDualAnalogLib"] == (0x4001,{nid("chiliPressure")})
assert exports["syslib"] == (0x8000,{nid("module_start"),nid("module_stop")})
symbols = {}
for entry in range(imports,limit,20):
    addr,version,flags,length,variables,count,table,stubs = unpack_from("<IHHBBHII",data,offset+entry)
    assert length==5
    symbols[name(addr)] = set(unpack_from(f"<{count}I",data,offset+table))
assert symbols["SystemCtrlForKernel"]=={0x1c90becb}
assert symbols["sceCtrl_driver"]=={0x3a622550,0x1f4011e6,0xda6b76a1}
assert symbols["InterruptManagerForKernel"]=={0x8b61808b}
assert symbols["LoadCoreForKernel"]=={0xd8779ac6}
assert symbols["UtilsForKernel"]=={0xb435dec5,nid("sceKernelDcacheWritebackAll"),nid("sceKernelIcacheInvalidateRange")}
assert symbols["ModuleMgrForKernel"]=={nid("sceKernelGetModuleIdList"),nid("sceKernelQueryModuleInfo")}
assert nid("sceIoDevctl") in symbols["IoFileMgrForKernel"]
assert all(k.endswith("ForKernel") or k=="sceCtrl_driver" for k in symbols)
print("Kernel module, entry, single syscall export and kernel imports verified.")
print(sha256(data).hexdigest())
