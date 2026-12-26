// SPDX-License-Identifier: GPL-2.0-or-later
Burst16 effects16[MAX_FX16];
const char*effectName16(int id){return id>0&&id<256?sv.configstrings[SOF_CS_EFFECTS+id]:"";}
static void queueFX16(int flags,const float*p,const float*d,float scale){
 int id=flags&255,beam=flags&256,loop=flags&512;
 const char*name=effectName16(id);
 if(!*name||skipping||!p)return;
 if(!(flags&2048)&&!beam&&(!strncasecmp(name,"weapons/playermz/",17)||(!strncasecmp(name,"weapons/othermz/",16)&&strcasecmp(name+16,"heli")&&strcasecmp(name+16,"tank")&&strcasecmp(name+16,"gb_dekmz"))))return;
 vec3_t delta;VectorSubtract(p,scene.eye,delta);
 if(!beam&&DotProduct(delta,delta)>1650*1650)return;
 int trip=beam&&d&&!strcasecmp(name,"environ/tripbeam");
 int lo=trip?48:loop?24:0,hi=trip?MAX_FX16:lo+24,slot=lo;
 if(trip)for(int i=lo;i<hi;i++){
  Burst16*b=effects16+i;
  if(b->id==id&&!memcmp(p,b->p,sizeof(vec3_t))&&!memcmp(d,b->end,sizeof(vec3_t))){slot=i;goto refresh32;}
 }
 for(int i=lo;i<hi;i++){
  Burst16*b=effects16+i;
  if(!b->id){slot=i;break;}
  if(b->age>effects16[slot].age)slot=i;
 }
 refresh32: ;
 static unsigned serial;
 Burst16*b=effects16+slot;
 *b=(Burst16){.id=id,.limit=trip?125:loop?430:1900,.beam=beam,.loop=loop,.scale=scale>0&&scale<=8?scale:1,.seed=++serial};
 VectorCopy(p,b->p);
 if(beam&&d){VectorCopy(d,b->end);VectorSubtract(d,p,b->dir);}
 else if(d)VectorCopy(d,b->dir);
 if(VectorNormalize(b->dir)<.001f){
  if(!strncasecmp(name,"gore/",5))b->dir[0]=1;else b->dir[2]=1;
 }
 if((flags&1024)&&d){
  VectorCopy((d+3),b->right20);VectorCopy((d+6),b->up20);b->oriented20=1;
 }
#ifdef GLTEST
 if(!strncasecmp(name,"gore/",5))Com_Printf("GORE20 %s bolt=%d dir=%.2f %.2f %.2f\n",name,b->oriented20,b->dir[0],b->dir[1],b->dir[2]);
#endif
}
#ifdef GLTEST
void inject16(const char*name,const float*p,const float*d,int beam){
 VitaEffect(VFX_EFT,p,d,ei(name)|(beam?256:0));
}
#endif
