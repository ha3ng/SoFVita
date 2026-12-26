#ifdef GLTEST
static void check27(void){
 extern void events27(void);
 short buf[1024];
 startMission("kos1",2);syncScene(0,0);gpuWorld();actors();
 events27();captionDraw16();
 vec3_t testV={10,0,0},testA={0,0,-20},result;
 segment011(0,testV,testA,.2f,5,result);
 assert(fabsf(result[0]-5)<.001f&&fabsf(result[2]+4.5f)<.001f);
 segment011(3,testV,testA,.2f,5,result);
 assert(result[0]==5&&result[2]==0);
 int weapons=0,parts=0,brass=0;
 glEnable(GL_BLEND);glDisable(GL_DEPTH_TEST);
 glMatrixMode(GL_PROJECTION);glLoadIdentity();glOrtho(-32,32,-32,32,-1,1);glMatrixMode(GL_MODELVIEW);glLoadIdentity();
 for(int npc=0;npc<2;npc++)for(int id=3;id<20;id++){
  if(id==8||(npc&&id==18))continue;
  Muzzle13*m=&muzzle13[npc][id];assert(m->count>0);
  vec3_t x={1,0,0},y={0,1,0},p={0};
  Effect11 e={.kind=npc?VFX_MUZZLE:VFX_PLAYER,.life=850,.duration=850,.value=id,.seed27=1};
  VectorSet(e.dir,1,0,0);
  for(int j=0;j<3;j++){muzzleDraw13(&e,p,x,y,npc);e.life-=75;}
  glFinish();assert(!glGetError()&&e.shown);
  if(m->hasShell){
   e.dir[0]=1;eject27(&e);brass++;
  }
  parts+=m->count;weapons++;
  Com_Printf("WEAPON27 npc=%d id=%d layers=%d size=%.2f spread=%.2f\n",npc,id,m->count,m->layer[0].size,m->layer[0].spread);
 }
 budget18=36;parts18=0;shells27();glFinish();
 assert(brass==7&&parts18==7&&skin18("items/projectiles/shell")&&!glGetError());
 Com_Printf("BRASS27 ejected=%d meshes=%d\n",brass,parts18);
 assert(muzzle13[0][11].layer[0].size==7.5f&&muzzle13[0][11].layer[0].spread==2.5f);
 cutAudio13=1;mixBlock(buf);
 voice27("weapons/mpg/fire.wav",1,90,0,.05f,2);mixBlock(buf);
 assert(voices[0].channel==90&&voices[0].delay==1888);
 voice27("weapons/mpg/fire.wav",1,90,0,0,2);mixBlock(buf);
 assert(voices[0].n==voices[0].length-512&&!voices[1].n);
 pause18=1;mixBlock(buf);assert(voices[0].n==voices[0].length-512);pause18=0;
 cutAudio13=1;mixBlock(buf);
 float originalYaw=scene.yaw;scene.yaw=0;
 for(int side=-1;side<=1;side++){
  vec3_t pos;VectorCopy(scene.eye,pos);pos[1]-=side*100;
  spatial012(pos,"weapons/mpg/fire.wav",1,90,0,0,2);gate26=1;mixBlock(buf);
  int l=0,r=0;for(int k=0;k<512;k++){l+=abs(buf[2*k]);r+=abs(buf[2*k+1]);}
  assert(l+r>0&&(side==0?l==r:side*(r-l)>0));
  Com_Printf("PAN012 side=%d left=%d right=%d\n",side,l,r);
  cutAudio13=1;mixBlock(buf);
 }
 scene.yaw=originalYaw;gate26=0;
 for(int k=0;k<16;k++)voice27("weapons/mpg/fire.wav",k==1?.1f:.5f,101+k,0,0,k==1);
 mixBlock(buf);voice27("weapons/mpg/fire.wav",1,300,0,0,2);mixBlock(buf);
 int low=0,high=0;
 for(int k=0;k<16;k++){low+=voices[k].channel==102;high+=voices[k].channel==300;}
 assert(low&&high);Com_Printf("PRIORITY012 PASS\n");cutAudio13=1;mixBlock(buf);
 extern void loop27(void);loop27();mixBlock(buf);
 assert(voices[16].n&&voices[16].loop);
 for(int j=0;j<32;j++)mixBlock(buf);
 assert(!voices[16].n);
 cutAudio13=1;mixBlock(buf);
 for(int j=0;j<entries;j++)assert(!pins15[j]);
 Com_Printf("CHECK27 OK weapons=%d layers=%d delay=1 replace=1 pause=1 loops=1 pins=0\n",weapons,parts);
}
#endif
