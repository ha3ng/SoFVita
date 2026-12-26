// SPDX-License-Identifier: GPL-2.0-or-later
// Discover dialogue from this installation, including enemy/<voice>/<map>.
static int class32(const char*path,const char*map32){
 if(strncasecmp(path,"sound/",6))return -1;
 const char*p=path+6,*ext=strrchr(p,'.');
 if(!ext||(strcasecmp(ext,".wav")&&strcasecmp(ext,".adp")))return -1;
 int group;
 if(!strncasecmp(p,"enemy/",6)){
  group=0;p=strchr(p+6,'/');if(!p)return -1;p++;
 }else if(!strncasecmp(p,"speech/",7)){group=1;p+=7;}
 else if(!strncasecmp(p,"cin/",4)){group=2;p+=4;}
 else return -1;
 size_t n=strlen(map32);
 return !strncasecmp(p,map32,n)&&p[n]=='/'?group:-1;
}
static int findSound32(const char*path){
 // Validate the full key on each hit: sound slots are reused between maps.
 static unsigned short hints[1024];
 unsigned slot=pakHash(path)&1023;int last=hints[slot];
 if(last<entries&&!strcasecmp(path,bank[last].name))return last;
 for(int i=0;i<entries;i++)if(!strcasecmp(path,bank[i].name)){hints[slot]=i;return i;}
 return -1;
}
static int preloadSound32(const char*path){
 int k=findSound32(path);
 if(k>=0){stamp15[k]=++serialSound15;return bank[k].n?0:-1;}
 if(FS_LoadFile(path,NULL)<=0)return -1;
 for(k=FIXED15;k<entries&&bank[k].name[0];k++){}
 if(k==entries){if(entries>=512)return -1;entries++;}
 warming32=1;loadSound(k,path);warming32=0;
 if(!bank[k].n){bank[k]=(Sample){0};return -1;}
 stamp15[k]=++serialSound15;return 1;
}
// Bot matches mix voice sets from several campaigns. Reuse fixed sounds
// and active mixer slots before allocating any new PCM buffers.
static void warmArena031(const char*map){
 static const char*const paths[]={
  "sound/ambient/doors/norm/metal/garage/cls.wav",
  "sound/ambient/doors/norm/metal/garage/opn.wav",
  "sound/ambient/doors/norm/metal/swngrsty1/cls.wav",
  "sound/ambient/doors/norm/metal/swngrsty1/opn.wav",
  "sound/dm/armorpu.wav",
  "sound/dm/healthpu.wav",
  "sound/enemy/dth/arab/hit1.wav",
  "sound/enemy/dth/arab/hit2.wav",
  "sound/enemy/dth/arab/hit3.wav",
  "sound/enemy/dth/fem/hit1.wav",
  "sound/enemy/dth/fem/hit3.wav",
  "sound/enemy/dth/jpn/hit1.wav",
  "sound/enemy/dth/jpn/hit2.wav",
  "sound/enemy/dth/jpn/hit3.wav",
  "sound/enemy/dth/rad/hit1.wav",
  "sound/enemy/dth/rad/hit2.wav",
  "sound/enemy/dth/rad/hit3.wav",
  "sound/enemy/dth/russ/hit1.wav",
  "sound/enemy/dth/russ/hit2.wav",
  "sound/enemy/dth/russ/hit3.wav",
  "sound/impact/gore/impact1.wav",
  "sound/impact/gore/impact3.wav",
  "sound/impact/gore/spout.wav",
  "sound/player/jump.wav",
  "sound/weapons/flshgren/flshexp.wav",
  "sound/weapons/gpistol/cock.wav",
  "sound/weapons/gpistol/fire.wav",
  "sound/weapons/gren/bounce.wav",
 };
 enum { count=sizeof paths/sizeof paths[0] };
 int loaded=0,reused=0,before=totalSamples;
 for(int j=0;j<count;j++){
  int result=preloadSound32(paths[j]);
  if(result>0)loaded++;
  else if(!result)reused++;
  else Com_Printf("MISS031 %s %s\n",map,paths[j]);
 }
 Com_Printf("WARM031 %s ready=%d/%d loaded=%d reused=%d added_bytes=%d pcm_bytes=%d\n",
  map,loaded+reused,count,loaded,reused,2*(totalSamples-before),2*totalSamples);
}
#include "warm42.h"
#include "campaign033.h"
static void stageSounds033(const char*map){
 char name[64]={0};
 if(sscanf(map,"maps/%63[^.]",name)!=1)return;
 for(unsigned i=0;i<sizeof maps033/sizeof *maps033;i++)if(!strcasecmp(maps033[i],name)){
  int total=0,ready=0,added=0;
  for(unsigned j=0;j<sizeof sounds033/sizeof *sounds033;j++){
   if(!(sounds033[j].maps&(1u<<i)))continue;
   int k=preloadSound32(sounds033[j].path);
   total++;ready+=k>=0;added+=k>0;
   if(k<0)Com_Printf("DEFER033 %s %s\n",name,sounds033[j].path);
  }
  Com_Printf("STAGE033 %s ready=%d/%d added=%d bytes=%d slots=%d\n",name,ready,total,added,totalSamples*2,entries);
  return;
 }
}
static void warm32(const char*map32){
 char m[64]={0};
 if(sscanf(map32,"maps/%63[^.]",m)!=1)return;
 const char*death=!strncasecmp(m,"arm",3)||!strcasecmp(m,"tut1")?NULL:
  !strcasecmp(m,"tsr2")||!strncasecmp(m,"kos",3)||!strncasecmp(m,"sib",3)?"russ":
  !strncasecmp(m,"trn",3)||!strncasecmp(m,"sud",3)||!strncasecmp(m,"irq",3)?"arab":
  !strncasecmp(m,"ger",3)?"rad":!strncasecmp(m,"jpn",3)?"jpn":"skin";
 if(!strcasecmp(m,"tut1"))strcpy(m,"tut");
 if(!strcasecmp(m,"tsr2"))strcpy(m,"tsr1");
 int loaded[5]={0},skipped=0;
 for(int i=FIXED15;i<entries;i++)if(bank[i].name[0]&&!pins15[i]&&class32(bank[i].name,m)<0&&(!strncasecmp(m,"dm/",3)?strcasecmp(bank[i].name,"sound/misc/bumper.wav"):1)){
  totalSamples-=bank[i].stored32;free(bank[i].data);bank[i]=(Sample){0};
 }
 if(!strncasecmp(m,"dm/",3))warmArena031(m);
 for(int group=0;group<5;group++){
  if(group==3){
   if(cueGen32==generation15)for(int j=0;j<cueCount32;j++){
    int result=preloadSound32(cues32[j]);
    if(result<0)skipped++;else loaded[group]+=result;
   }
   continue;
  }
  for(int i=4;i>=0;i--)for(int j=0;j<packs[i].n;j++){
   const char*path=packs[i].files[j].name;
   if(group==4){
    if(!death||strncasecmp(path,"sound/enemy/dth/",16)||strncasecmp(path+16,death,strlen(death))||path[16+strlen(death)]!='/')continue;
   }else if(class32(path,m)!=group)continue;
   int result=preloadSound32(path);
   if(result<0)skipped++;else loaded[group]+=result;
  }
  if(group<3)loading13(94+group);
 }
 Com_Printf("WARM32 %s enemy=%d speech=%d cin=%d script=%d death=%d deferred=%d pcm=%d refs=%d\n",m,loaded[0],loaded[1],loaded[2],loaded[3],loaded[4],skipped,totalSamples*2,cueCount32);
 warm42(map32);
 if(strncasecmp(m,"dm/",3))stageSounds033(map32);
}
