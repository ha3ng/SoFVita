import os,concurrent.futures,subprocess,sys
from pathlib import Path
root=Path('../src/merc')
eng=root/'engine/src'
out=Path('runtime-host');out.mkdir(exist_ok=True)
files=[eng/'client/fx/fx_eft.c']+list((root/'game/src').glob('*.cpp'))+list((root/'game/src').glob('*/*.cpp'))+list((root/'player/src').glob('*.cpp'))+list((eng/'ghoul').glob('*.cpp'))+[eng/'common'/(f+'.c') for f in ('om_play','om_corpse','om_tess','collision','crc','md4','shared/shared','sof_pmove')]+[eng/'server'/(f+'.c') for f in ('sv_world','sv_pmove')]+[Path(f) for f in ['main.c','model.cpp','weapons.cpp','campaign.c','bridge.cpp','live.cpp','probe14.cpp'] if Path(f).exists()]
def compile(f):
 o=out/(f.name+'.o')
 if o.exists() and o.stat().st_mtime>f.stat().st_mtime and not f.parent==Path('.'):return o
 cpp=f.suffix=='.cpp'
 args=['c++','-std=c++17','-Wno-invalid-offsetof'] if cpp else ['cc','-std=gnu11']
 if f.name=='q_shared.cpp':args+=['-Dvec3_origin=om_game_origin']
 if 'game' in f.parts or f.name in ('bridge.cpp','probe14.cpp'):args+=['-DGAME_INCLUDE','-DOpenMerc_Module=OpenMerc_game_Module']
 if 'player' in f.parts:args+=['-DOM_PLAYER_USE_ENGINE_GHOUL','-DOpenMerc_Module=OpenMerc_player_Module']
 r=subprocess.run(args+['-DGLTEST','-DCAMPAIGN','-DYQ2OSTYPE="Vita"','-DYQ2ARCH="arm"','-fsigned-char','-fno-strict-aliasing','-ffp-contract=off','-O1' if 'game' not in f.parts else '-O0','-gline-tables-only','-I'+str(eng/'ghoul'),'-I'+str(eng/'common'),'-I'+str(root/'game/src/script'),'-c',str(f),'-o',str(o)],capture_output=True,text=True)
 if r.returncode:
  print(f,r.stderr[:1600],flush=True);return None
 return o
with concurrent.futures.ThreadPoolExecutor(6) as pool:objs=list(pool.map(compile,files))
if not all(objs):sys.exit(1)
subprocess.run(['c++',*objs,'-framework','OpenGL','-Wl,-dead_strip','-o','campaign-host'],check=True)
subprocess.run([sys.executable,'symbols08.py','campaign-host'],check=True)
