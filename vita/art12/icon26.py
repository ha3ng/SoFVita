# Extract the unmodified icon resource of the user's installed Windows version.
import os,struct
from pathlib import Path
data=(Path(os.environ.get('SOF_BASE','../../game/base')).parent/'SoF.exe').read_bytes()
def at(s,i):return struct.unpack_from('<'+s,data,i)
pe=at('I',60)[0]
assert data[pe:pe+4]==b'PE\0\0'
opt=pe+24
start=opt+at('H',pe+20)[0]
def pos(rva):
 for i in range(at('H',pe+6)[0]):
  n,v,size,p=at('4I',start+i*40+8)
  if v<=rva<v+size:return p+rva-v
 raise ValueError(rva)
base=pos(at('I',opt+112)[0])
def nodes(offset):
 a=base+offset
 for i in range(sum(at('HH',a+12))):
  k,adr=at('II',a+16+8*i)
  yield k,adr&0x7fffffff
def blob(offset):
 _,node=next(nodes(offset))
 addr,n=at('II',base+node)
 p=pos(addr);return data[p:p+n]
root=dict(nodes(0))
icons={idx:blob(off) for idx,off in nodes(root[3])}
groups=list(nodes(root[14]))
group=blob(groups[0][1])
items=[]
for j in range(struct.unpack_from('<H',group,4)[0]):
 w,h,n,res,planes,bits,size,id=struct.unpack_from('<BBBBHHIH',group,6+14*j)
 print('PC ICON',groups[0][0],id,w,h,bits,size)
 items.append((w or 256,bits,id,j))
_,_,id,j=max(items)
raw=icons[id]
Path('original26.ico').write_bytes(struct.pack('<HHH',0,1,1)+group[6+j*14:18+j*14]+struct.pack('<I',22)+raw)
