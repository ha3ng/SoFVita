from index import files
import struct,subprocess
for key in ['pics/console/logo_sof','pics/menus/backdrop/end_game_art']:
 f,a,b=files[key+'.m32'];f.seek(a);d=f.read(b)
 w,h,off=[struct.unpack_from('<I',d,i*4)[0] for i in [129,145,161]]
 print(key,w,h)
 subprocess.run(['ffmpeg','-v','error','-y','-f','rawvideo','-pix_fmt','rgba','-s',f'{w}x{h}','-i','-','-frames:v','1',key.split('/')[-1]+'.png'],input=d[off:off+4*w*h],check=True)
