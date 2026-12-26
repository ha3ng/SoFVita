// SPDX-License-Identifier: GPL-2.0-or-later
extern void*child32(void*,int,int);
static float power32,decay32;
float shake32(void){return power32;}
void kick32(float amount,float decay){
 if(skipping||amount<=0||!isfinite(amount))return;
 power32=fminf(200,power32+amount);decay32=decay>0?decay:80;
#ifdef GLTEST
 if(getenv("TRACE32"))Com_Printf("SHAKE32 %d %.2f %.2f\n",frame,amount,decay32);
#endif
}
static void endTick32(void){
 static const float power[]={7,17,35,75,130};
 for(int i=1;i<ge->num_edicts;i++){
  edict_t*e=EDICT_NUM(i);
  if(!e->inuse||!e->s.event[0])continue;
  if(e==sv_player)for(int j=0;j<3;j++){
   int ev=e->s.event[j]&127;
   if(ev>=16&&ev<=20)kick32(power[ev-16],4.f*e->s.eventparm[j]);
   if(!(e->s.event[j]&128))break;
  }
  memset(e->s.event,0,sizeof e->s.event);
  memset(e->s.eventparm,0,sizeof e->s.eventparm);
 }
}
void VitaStory32(int id,const float*pos,int ent,int inst,int bolt,int rev,float scale,const float*dir,const float*end){
 if(id<=0||id>255||skipping||sv.state!=ss_game||!pos)return;
 vec3_t origin,axes[3];VectorCopy(pos,origin);
 int attached=0;
 if(ent>0&&ent<ge->num_edicts&&bolt>0){
  edict_t*e=EDICT_NUM(ent);
  void*ptr=e->inuse?child32(e->ghoulInst,inst,0):NULL;
  float mat[16];
  if(ptr&&bolt31(ptr,(frame+2)*.1f,bolt,mat)){
   vec3_t ang={-e->s.angles[0],e->s.angles[1],-e->s.angles[2]},f,r,u;
   AngleVectors(ang,f,r,u);
   for(int a=0;a<4;a++){
    const float*v=mat+a*4;
    float*dst=a==3?origin:axes[rev?(3-a)%3:2-a];
    for(int k=0;k<3;k++)dst[k]=v[0]*f[k]-v[1]*r[k]+v[2]*u[k]+(a==3?pos[k]:0);
    if(a!=3)VectorNormalize(dst);
   }
   attached=1;
  }
 }
#ifdef GLTEST
 if(getenv("TRACE32"))Com_Printf("EFFECT32 %d %s bolt=%d ok=%d scale=%.3f dir=%d end=%d\n",frame,effectName16(id),bolt,attached,scale,!!dir,!!end);
#endif
 if(end)queueFX16(id|256,origin,end,scale);
 else if(attached&&!dir)queueFX16(id|1024|2048,origin,&axes[0][0],scale);
 else if(scale!=1||attached)queueFX16(id|(attached?2048:0),origin,dir,scale);
 else VitaEffect(VFX_EFT,origin,dir,id);
}
int level32(int style,int tick){
 const char*s=sv.configstrings[SOF_CS_LIGHTS+style];
 if(!*s)return 12;
 int v=s[!s[1]?0:(unsigned)tick%strlen(s)]-'a';
 return v<0||v>25?12:v;
}
