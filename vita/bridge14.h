// SPDX-License-Identifier: GPL-2.0-or-later
Break14 breaks14[MAX_BREAK14];
unsigned serial14;
static void soundDebris37(const float*p,int m,int size,float d2,unsigned id){
  int glass=m==37||m==38;
  const char *sound=glass?(size==3?"impact/glassbreak/gbbig.wav":size==2?"impact/glassbreak/gbmed.wav":"impact/glassbreak/gbsmall.wav"):
   m>=14&&m<=16?"impact/break/wood.wav":(m>=28&&m<=32)||m==42?"impact/break/metal.wav":
   m==35?(id%3==0?"impact/gore/impact1.wav":id%3==1?"impact/gore/impact2.wav":"impact/gore/impact3.wav"):"impact/break/stone.wav";
  float gain=(glass?.6f:.9f)*(1-fmaxf(0,sqrtf(d2)-80)*(m==35?.003f:.0005f));
  if(m!=255&&gain>.01f)point012(p,sound,gain);
}
static void propFull37(int kind,const float *p,const float *dir,int value,const unsigned char *debris,const unsigned char *rgba){
 int water=0;
 if(kind==VFX_EFT){
  if(value&(256|1024)){queueFX16(value,p,dir,1);return;}
  if(value<1||value>=256)return;
  const char *name=sv.configstrings[SOF_CS_EFFECTS+value];
  if(!strcasecmp(name,"environ/toiletspout"))water=1;
  else if(!strcasecmp(name,"environ/k_waterspout3")||!strcasecmp(name,"environ/waterspurt"))water=2;
  else if(!strcasecmp(name,"environ/extinguisher1"))value=PROP_FOAM;
  else if(!strcasecmp(name,"environ/tv_smoke")||!strcasecmp(name,"environ/normalsmoke")||!strcasecmp(name,"environ/helismoke"))value=PROP_SMOKE;
  else if(!strcasecmp(name,"weapons/world/airexplode")||!strcasecmp(name,"weapons/world/autogundeath")){queueFX16(value,p,dir,1);VitaEffect(VFX_BLAST,p,NULL,-28);return;}
  else {queueFX16(value,p,dir,1);return;}
 }
 vec3_t delta;VectorSubtract(p,scene.eye,delta);
 float d2=DotProduct(delta,delta);if(d2>1300*1300)return;
 if(!water&&(value&255)==32&&!(value&(1<<24)))return;
 if(!rgba&&(water||(value&255)>=PROP_SPARK))for(int i=0;i<MAX_BREAK14;i++){
  Break14 *old=breaks14+i;
  if(old->life>0 && (water?old->water:(!old->water&&old->mat==(value&255)&&old->life>1500))){
   vec3_t sep;VectorSubtract(old->p,p,sep);if(DotProduct(sep,sep)<9)return;
  }
 }
 unsigned id=++serial14;
 // Keep three pairs independent of wall strikes and simultaneous explosions.
 static unsigned head40slot;
 unsigned index=(!water&&(value&255)==32)?WORLD_BREAK40+head40slot++%(MAX_BREAK14-WORLD_BREAK40):id%WORLD_BREAK40;
 Break14 *b=&breaks14[index];
 *b=(Break14){.water=water,.mat=value&255,.count=(value>>8)&255,.size=(value>>16)&255,.life=water?3000:(value&255)==PROP_CAN?5000:1600,.serial=id};
 VectorCopy(p,b->p);
 if(dir){VectorCopy(dir,b->dir);VectorNormalize(b->dir);}
 float gain=.65f*fmaxf(0,1-sqrtf(d2)/650.f);
 if(rgba){b->tinted37=1;memcpy(b->rgba37,rgba,4);}
 if(debris){
  b->debris37=1;
  for(int j=0;j<3;j++)b->extent37[j]=(int)(.85f*debris[j]);
  b->surface37=debris[3];
  soundDebris37(p,b->surface37,b->size,d2,id);
 }else if(gain>.01f){
  if(water)point012(p,"ambient/gen/wtrfx/spraybig.wav",gain);
  else if(b->mat>0&&b->mat<=31){
   const char *sound=b->mat==31?"impact/break/ceramic.wav":b->mat==7?"impact/glassbreak/gbsmall.wav":b->mat>=8&&b->mat<=11?"impact/break/metal.wav":b->mat>=17&&b->mat<=20?"impact/break/wood.wav":"impact/break/stone.wav";
   point012(p,sound,gain);
  }
 }
#ifdef GLTEST
 Com_Printf("BREAK14 id=%u water=%d mat=%d count=%d xyz=%.0f %.0f %.0f dir=%.1f %.1f %.1f\n",id,water,b->mat,b->count,p[0],p[1],p[2],b->dir[0],b->dir[1],b->dir[2]);
#endif
}
static void propEvent14(int kind,const float *p,const float *dir,int value){
 propFull37(kind,p,dir,value,NULL,NULL);
}
