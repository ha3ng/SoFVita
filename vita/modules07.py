from pathlib import Path
import subprocess,concurrent.futures,os
base=Path('../src/merc')
out=Path('modules-arm')
out.mkdir(exist_ok=True)
sdk=Path(os.getenv('VITASDK','../vitasdk'))/'bin'
common=base/'engine/src/common'
def compile_one(f):
 obj=out/('_'.join(f.relative_to(base).parts)+'.o')
 if obj.exists() and obj.stat().st_mtime>max(f.stat().st_mtime,Path(__file__).stat().st_mtime):return obj
 cpp=f.suffix=='.cpp'
 flags=['-std=gnu++17','-fno-exceptions','-fno-rtti','-Wno-invalid-offsetof'] if cpp else ['-std=gnu11']
 if 'game' in f.parts:flags+=['-DGAME_INCLUDE']
 if 'player' in f.parts:flags+=['-DOM_PLAYER_USE_ENGINE_GHOUL']
 r=subprocess.run([sdk/('arm-vita-eabi-g++' if cpp else 'arm-vita-eabi-gcc'),*flags,'-O2','-mtune=cortex-a9','-fno-math-errno','-fsigned-char','-ffp-contract=off','-fno-strict-aliasing','-ffunction-sections','-fdata-sections','-I'+str(common),'-I'+str(base/'game/src/script'),'-c',f,'-o',obj],capture_output=True,text=True)
 if r.returncode:
  (out/(obj.name+'.err')).write_text(r.stderr)
  print(f, next((l for l in r.stderr.splitlines() if 'error:' in l),r.stderr[:100]),flush=True)
  return None
 return obj
with concurrent.futures.ThreadPoolExecutor(4) as pool:
 for group,files in [('player',list((base/'player/src').glob('*.cpp'))),('game',list((base/'game/src').glob('*.cpp'))+list((base/'game/src').glob('*/*.cpp'))+[common/'om_play.c',common/'om_corpse.c'])]:
  objs=list(pool.map(compile_one,files))
  print(group,len(files)-objs.count(None),'/',len(files),flush=True)
  if all(objs):subprocess.run([sdk/'arm-vita-eabi-ar','rcs',out/('lib'+group+'.a'),*objs],check=True)
