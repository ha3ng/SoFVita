import glob,struct,os
files={}
for p in sorted(glob.glob(os.path.join(os.environ.get('SOF_BASE','../../game/base'),'*.pak'))):
 f=open(p,'rb');_,o,n=struct.unpack('<4sii',f.read(12));f.seek(o)
 for key,a,b in struct.iter_unpack('<56sii',f.read(n)):files[key.split(b'\0')[0].decode('latin1').lower()]=(f,a,b)
if __name__=='__main__':
 for k,(_,a,b) in files.items():print(k,b)
