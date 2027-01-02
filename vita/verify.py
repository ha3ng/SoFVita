from pathlib import Path
import zipfile,hashlib,subprocess,os,struct
sdk=Path(os.getenv('VITASDK','../vitasdk'))/'bin'
vpk=Path('SoF-Vita.vpk')
import xml.etree.ElementTree as ET
with zipfile.ZipFile(vpk) as z:
 assert not z.testzip()
 root='sce_sys/livearea/contents/'
 dims={'sce_sys/icon0.png':(128,128),root+'background13.png':(840,500),root+'gate13.png':(280,158)}
 assert sorted(z.namelist())==sorted(['eboot.bin','sce_sys/param.sfo',root+'template.xml',*dims])
 for name in z.namelist():
  data=z.read(name)
  print(name,len(data))
  local=Path(name.split('/')[-1]) if name in ('eboot.bin','sce_sys/param.sfo') else Path('art12')/name
  assert local.read_bytes()==data
  if name in dims:
   assert data.startswith(b'\x89PNG\r\n\x1a\n') and struct.unpack_from('>IIBB',data,16)==(*dims[name],8,3)
 assert z.read('eboot.bin').startswith(b'SCE\0')
 xml=ET.fromstring(z.read(root+'template.xml'))
 assert xml.findtext('livearea-background/image')=='background13.png' and xml.findtext('gate/startup-image')=='gate13.png'
 s=z.read('sce_sys/param.sfo')
 magic,ver,k,d,n=struct.unpack_from('<4s4I',s)
 assert magic==b'\0PSF'
 fields={}
 for i in range(n):
  a,fmt,size,cap,b=struct.unpack_from('<HHIII',s,20+16*i)
  fields[s[k+a:].split(b'\0')[0]]=s[d+b:d+b+size].rstrip(b'\0')
 for key,value in dict(TITLE='Soldier of Fortune',STITLE='Soldier of Fortune',APP_VER='01.90',TITLE_ID='OMRC10013').items():
  assert fields[key.encode()]==value.encode()
  print(key,value)
elf=Path('sof.elf').read_bytes()
assert elf[:6]==b'\x7fELF\x01\x01' and struct.unpack_from('<H',elf,18)[0]==40
assert b'openMERC Vita 0.2.2' in elf and b'v0.2.2' in elf
print('Game version 0.2.2')
syms=subprocess.check_output([sdk/'arm-vita-eabi-nm','sof.elf'],text=True)
assert 'scePowerSetArmClockFrequency' not in syms
assert 'splashscreen' not in syms.lower()
print('ARM vitaGL splashscreen symbols absent')
for name in 'stats013 Hinge45 tickFraction45 VitaInventory39 preview39 blast28 lasers28 laserCount28 liveShot21 markHit21 drawMarks21 shotSound21 mesh18 skin18 weaponPose18 SV_Image36 SV_Variant36 SV_Restore36 clip34 variants35 flashAxes33 musicMode26 VitaNote27 shellBolt27 spatial012 runtimeSound captionText011 openFront16 renderFront16 deploy16 toggle16 warmModel15 warmScene15 continue15 VitaEffect FX_ParseEft skipCinema loading13 muzzleBolt13 scePowerGetArmClockFrequency glCreateShader glFramebufferTexture2D GetGameAPI GetPlayerServerAPI liveModel advance gunKick vglInitWithCustomSizes poseModel handPoint vglSwapBuffers sceGxmDraw glDrawElements glBufferData Swap_Init LittleLong LittleShort LittleFloat CM_LoadMap SoFPM_Move loadModel sceCtrlPeekBufferPositive sceMotionGetState sceTouchPeek sceTouchGetPanelInfo sceAudioOutOutput sceDisplaySetFrameBuf'.split():
 assert (' '+name+'\n') in syms,name
 print('ARM',name)
print('VPK SHA256',hashlib.sha256(vpk.read_bytes()).hexdigest())
