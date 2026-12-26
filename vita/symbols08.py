# SPDX-License-Identifier: GPL-2.0-or-later
import hashlib,struct,subprocess,sys
from pathlib import Path
binary=Path(sys.argv[1])
vita=binary.suffix=='.elf'
base=0x81000000 if vita else 0x100000000
lines=subprocess.check_output(['arm-vita-eabi-nm' if vita else 'nm','-n',binary]).splitlines()
table={};names=set()
for line in lines:
 parts=line.split(None,2)
 if len(parts)!=3 or parts[1].upper() not in [b'T',b'R',b'D',b'B',b'S',b'W',b'V']:continue
 addr=int(parts[0],16)-base
 if addr<0 or addr>=0x10000000 or addr in table:continue
 name=parts[2]
 if not vita:name=name.removeprefix(b'_')
 key=hashlib.sha256(name).hexdigest()[:20].encode()
 if key in names:key+=b'_'+hex(addr).encode()
 table[addr]=key;names.add(key)
strings=bytearray();rows=bytearray()
for addr,name in sorted(table.items()):
 rows.extend(struct.pack('<II',addr,len(strings)));strings.extend(name+b'\0')
blob=b'OMSYMTB1'+struct.pack('<II',len(table),len(strings))+rows+strings
data=bytearray(binary.read_bytes());p=data.index(b'OMSYMTAB:PLACEHOLDER:7f3a91c2')
assert 1000<len(table) and len(blob)<1048576 and not any(data[p+32:p+len(blob)])
data[p:p+len(blob)]=blob
with binary.open('r+b') as f:f.write(data)
print('G10 symbols',len(table),len(blob))
if not vita:subprocess.run(['codesign','-s','-','--force',binary],check=True)
