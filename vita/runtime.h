// SPDX-License-Identifier: GPL-2.0-or-later
static void aim21(int w,int ms,float cineFov){
 static float phase;
 static unsigned epoch;
 static int lastWeapon;
 if(epoch!=poseEpoch||lastWeapon!=w||scene.remote||!fight.hp){
  phase=0;epoch=poseEpoch;lastWeapon=w;
 }
 int scope=w==SIG;
 int want=aiming&&fight.hp&&!scene.remote&&w!=BLADE&&!fight.reload&&!scene.reload18&&!scene.throwMs18;
 phase=fminf(1,fmaxf(0,phase+ms*(want?1.f/(scope?245:190):-1.f/155)));
 aimAmount21=phase*phase*(3-2*phase);
 zoom=scene.remote?(136.f/245.f)/(.75f*tanf(cineFov*.008726646f)):1+(scope?2.5f:.5f)*aimAmount21;
}
#include "opening41.h"
static void syncScene(int ms,int reload){
 if(strcmp(MAP,scene.path)){
 if(gpu){
 glFinish();discard045();free(strip32);strip32=NULL;
 for(int i=0;i<batchCount;i++){free(batches[i].moving31);free(batches[i].info31);glDeleteTextures(1,&batches[i].texture);}
 glDeleteBuffers(1,&worldBuffer);glDeleteTextures(1,&lightTex);
 for(int i=0;i<skinCount;i++)glDeleteTextures(1,&liveSkins[i].id);
 skinCount=0;skinBytes15=0;memset(skinHead35,0,sizeof skinHead35);free(visibleLeaves);free(faces);free(batches);free(indices);
 batchCount=leafCount=0;lastCluster=-999;}
 for(int i=0;i<COUNT(5,texinfo_t);i++)if(images[i].owner012==i)free(images[i].data);
 free(images);free(map);free(seen);
 snprintf(MAP,sizeof MAP,"%s",scene.path);loading13(66);loadWorld();loading13(84);if(gpu)buildMesh();loading13(86);
 }
 static unsigned warmed;
 if(gpu&&generation15!=warmed){warmed=generation15;loadDamage36();warmScene15();warm041();preload16();initSky31();initLand045();warm32(MAP);
  if(!strcasecmp(MAP,"maps/tsr1.bsp"))opening41();
  const float*v;float radius;
  if(strcasecmp(MAP,"maps/tut1.bsp")){
   static const char*combat42[]={"sound/impact/gore/limbfall.wav",
    "sound/weapons/fx/crack/crack1.wav","sound/weapons/fx/crack/crack2.wav","sound/weapons/fx/crack/crack3.wav",
    "sound/weapons/fx/flyby/flyby1.wav","sound/weapons/fx/flyby/flyby2.wav","sound/weapons/fx/flyby/flyby3.wav","sound/weapons/fx/flyby/flyby4.wav"};
   for(unsigned j=0;j<sizeof combat42/sizeof *combat42;j++)preloadSound32(combat42[j]);
   mesh18("objects/generic/chunks_rock/rock_sm",&v,&radius);
   mesh18("objects/generic/chunks_rock/rock_tiny",&v,&radius);
   skin18("objects/generic/chunks_rock/flesh");
   if(!strcasecmp(MAP,"maps/tsr1.bsp")){
    mesh18("objects/generic/chunks_metal/metal_sm",&v,&radius);
    mesh18("objects/generic/chunks_wall/wall_sm",&v,&radius);
    skin18("objects/generic/chunks_rock/grey_dk");
   }
  }
  for(int j=0;j<COUNT(5,texinfo_t);j++)if(((unsigned)((texinfo_t*)PTR(5))[j].flags>>24)==39){
   if(mesh18("objects/generic/soda_can/can",&v,&radius))skin18("objects/generic/soda_can/can");
   break;
  }
  // Common breakable glass (mirrors, TV screens and windows).
  if(mesh18("objects/generic/chunks_glass/glass_sm",&v,&radius))
   skin18("objects/generic/chunks_glass/glass");
  if(mesh18("items/projectiles/shell_high",&v,&radius))skin18("items/projectiles/shell");
  if(mesh18("items/projectiles/shell_shotgun_high",&v,&radius))skin18("items/projectiles/shell_shotgun");
  for(int i=1;i<=3&&totalSamples<7000000;i++){
   char path[64];snprintf(path,sizeof path,"sound/Weapons/FX/Rics/ric%d.wav",i);preloadSound32(path);
  }
  static const char*props37[]={"ambient/gen/electric/buzz","impact/surfs/metal1","impact/surfs/metal2","impact/surfs/metal3","impact/surfs/stone","impact/surfs/wood","ambient/gen/electric/spark1","ambient/gen/electric/spark2","impact/exting/extingleak","impact/glassbreak/gbsmall","impact/glassbreak/gbmed","impact/glassbreak/gbbig","impact/glassbreak/monitor","impact/break/metal","impact/break/stone","impact/break/wood","impact/explosion/small","impact/explosion/med","impact/explosion/big","ambient/models/phone/hit","ambient/models/trashcan/lidspin"};
  for(unsigned i=0;i<sizeof props37/sizeof *props37&&totalSamples<7000000;i++){
   char path[80];snprintf(path,sizeof path,"sound/%s.wav",props37[i]);preloadSound32(path);
  }
  loading13(97);Com_Printf("WARM15 %s skins=%d bytes=%u\n",MAP,skinCount,skinBytes15);}
 VectorCopy(scene.eye,eye);yaw=scene.yaw;pitch=scene.pitch;
 for(int i=0;i<3;i++)pm.s.velocity[i]=scene.velocity[i];
 pm.groundentity=scene.ground?&pm:NULL;
 fight.tick=(fight.tick+ms)%60000;fight.n=0;
 int w=0;for(int i=0;i<GUNS+3;i++)if((int[]){3,1,2,8,4,5,6,9,7,10,11,12}[i]==scene.gun)w=i;
 const Gun*g=guns+w;
 fight.delay=dec(fight.delay,ms);fight.reload=dec(fight.reload,ms);visualKick=dec(visualKick,ms);
 if((equipped15!=w&&!fired11)||scene.remote)fx11[0].life=0;
 if(equipped15!=w||scene.remote||scene.hp<=0){fight.delay=fight.reload=visualKick=0;}
 else if(ms&&(fired11||(w==BLADE&&scene.ammo<fight.ammo&&scene.ammo>=0))){if(!(w==BLADE&&scene.reload18>=4))playSound(g->sfx,1);visualKick=bound(g->period,125);fight.delay=g->period;fight.reload=0;}
 else if(w==SPAS){
  fight.reload=0;
  if(scene.reload18&&scene.ammo==fight.ammo+1&&scene.stock==fight.stock-1)playSound(18,.85f);
 }
 else if(reload&&scene.stock&&scene.ammo<capacity(w)){fight.reload=g->reloadTime;playSound(w==SPAS?18:5,.7f);}
 fight.hurt=scene.hp<fight.hp?200:dec(fight.hurt,ms);
 fight.hp=bound(scene.hp,100);fight.ammo=bound(scene.ammo,99);fight.stock=bound(scene.stock,999);
 equipped15=w;inv.weapon=w<GUNS?w:GLOCK;fight.knife=w==BLADE;inv.armor=bound(scene.armor,100);
 // glFrustum near=2. Preserve the vertical framing of the authored 4:3 FOV.
 float cineFov=scene.fov>=1&&scene.fov<=179?scene.fov:90;
 aim21(w,ms,cineFov);
}
