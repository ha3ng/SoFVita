static struct {Burst16 burst;int attack;} brass27[16];
static unsigned brassCursor27;
static int lightning27(void){
 int peak=0;
 for(int i=0;i<32;i++)if(trails27[i].bolt==1&&trails27[i].life>peak)peak=trails27[i].life;
 return peak>80?peak-80:0;
}
static void eject27(const Effect11*e){
 if((unsigned)e->value>=20||!muzzle13[1][e->value].hasShell)return;
 int i=brassCursor27++%16;
 brass27[i].attack=e->value;
 Burst16*b=&brass27[i].burst;
 *b=(Burst16){.seed=0x70000000u+brassCursor27,.scale=1};
 VectorMA(e->p,-12,e->dir,b->p);VectorCopy(e->dir,b->dir);
}
static void ejectPlayer27(int type,const float*pos){
 if(type<1||type>4||!casings27[type-1].hasShell)return;
 int i=brassCursor27++%16;
 brass27[i].attack=-type;
 Burst16*b=&brass27[i].burst;
 *b=(Burst16){.seed=0x70000000u+brassCursor27,.scale=1};
 VectorCopy(pos,b->p);VectorCopy(forward,b->dir);
 VectorCopy(rightVec,b->right20);VectorCopy(upVec,b->up20);
#ifdef GLTEST
 Com_Printf("SHELL27 type=%d xyz=%.2f %.2f %.2f\n",type,pos[0],pos[1],pos[2]);
#endif
}
static void shells27(void){
 static unsigned generation;
 static float last;
 if(generation!=generation15||last>gameTime){
  memset(brass27,0,sizeof brass27);generation=generation15;
 }
 float dt=fminf(.5f,fmaxf(0,gameTime-last));last=gameTime;
 for(int i=0;i<16;i++){
  if(!brass27[i].attack)continue;
  Burst16*b=&brass27[i].burst;
  int id=brass27[i].attack;
  fx_eft_particle_t*p=id<0?&casings27[-id-1].shell:&muzzle13[1][id].shell;
  float t=b->age*.001f;
  if(t>=mid13(p->life)){brass27[i].attack=0;continue;}
  vec3_t r,u;
  if(id<0){VectorCopy(b->right20,r);VectorCopy(b->up20,u);}
  else axes11(b->dir,r,u);
  // Keep simulating local brass outside the scope image.
  if(id>0||scene.gun!=6||zoom<2)emitter18(b,p,0,1,t,mid13(p->size[0]),r,u);
  b->age+=(int)(dt*1000+.5f);
 }
}
#include "arc011.h"
static void drawTrails27(void){
 for(int i=0;i<32;i++){
  Trail27*t=trails27+i;if(t->life<=0)continue;
  vec3_t dir,p,q;VectorSubtract(t->b,t->a,dir);
  if(t->bolt==2){arc011(t);
  }else if(t->bolt){
   glColor4f(.72f,.8f,1,t->life/180.f);
   VectorCopy(t->a,p);
   for(int j=1;j<=16;j++){
    VectorMA(t->a,j/16.f,dir,q);
    if(j<16){q[0]+=((j*97+i*31)%149)-74;q[1]+=((j*47+i*29)%139)-69;}
    line16(p,q,7,glow11);VectorCopy(q,p);
   }
  }else{
   float len=VectorNormalize(dir),age=110-t->life;
   if(len<1)continue;
   float end=fminf(len,age*len/80),start=fmaxf(0,end-72);
   VectorMA(t->a,end,dir,q);VectorMA(t->a,start,dir,p);
   glColor4f(1,.82f,.49f,fminf(.85f,t->life/30.f));
   line16(p,q,.55f,streak13?streak13:glow11);
  }
 }
}
