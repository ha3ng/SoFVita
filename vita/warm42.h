// SPDX-License-Identifier: GPL-2.0-or-later
#include "files42.h"
static void warm42(const char*map){
 reset42();
 unsigned sounds=0,miss=0;
 static const char*const combat44[]={
  "ghoul/objects/generic/chunks_metal/metal_sm.ghb","ghoul/objects/generic/chunks_wall/wall_sm.ghb",
  "ghoul/objects/generic/chunks_rock/rock_sm.ghb","ghoul/objects/generic/chunks_rock/grey_dk.tga",
  "sound/impact/gore/fall3.wav","sound/impact/gore/headexp.wav","sound/impact/player/hit2.wav",
  "ghoul/objects/generic/chunks_glass/glass_sm.ghb","ghoul/objects/generic/chunks_glass/glass_med.ghb"};
 unsigned extra44=strcasecmp(map,"maps/tsr1.bsp")?0:sizeof combat44/sizeof *combat44;
 static const char*const arena029[]={
  "sound/dm/frag.wav","sound/dm/irespawn.wav","sound/dm/prespawn.wav",
  "sound/weapons/rocket/bigexplode.wav","sound/weapons/gren/throw.wav",
  "sound/impact/armor/hit.wav","sound/impact/gore/impact2.wav",
  "ghoul/effects/explosion/explode80.ghb","ghoul/items/pick-ups/armor/flak_jacket.tga",
  "sound/ambient/doors/norm/metal/swngnorm1/cls.wav","sound/ambient/doors/norm/metal/swngnorm1/opn.wav"};
 unsigned dm029=strncasecmp(map,"maps/dm/",8)?0:sizeof arena029/sizeof *arena029;
 if(dm029&&strcasecmp(map,"maps/dm/raven.bsp"))dm029-=2;
 for(unsigned i=0;i<sizeof files42/sizeof *files42+extra44+dm029;i++){
  const char *p;
  if(dm029&&i>=sizeof files42/sizeof *files42)p=arena029[i-sizeof files42/sizeof *files42];
  else if(i>=sizeof files42/sizeof *files42)p=combat44[i-sizeof files42/sizeof *files42];
  else{
  if(strcasecmp(map,files42[i].map))continue;
   p=files42[i].path;
  }
  if(!strncasecmp(p,"sound/",6)){
   if(preloadSound32(p)>=0)sounds++;else miss++;
  }else{
   int n=FS_LoadFile(p,NULL);
   if(n<=0||count42>=sizeof raw42/sizeof *raw42||n+1>256*1024-bytes42){miss++;continue;}
   void*data=NULL;
   if(FS_LoadFile(p,&data)!=n||!data){free(data);miss++;continue;}
   unsigned key=pakHash(p)&255;
   raw42[count42].next=bucket42[key]-1;bucket42[key]=count42+1;
   raw42[count42].name=p;raw42[count42].data=data;raw42[count42++].size=n;bytes42+=n+1;
  }
 }
 Com_Printf("WARM42 %s sounds=%u files=%u bytes=%u deferred=%u pcm=%d\n",map,sounds,count42,bytes42,miss,totalSamples*2);
}
