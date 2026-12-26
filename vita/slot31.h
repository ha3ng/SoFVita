// SPDX-License-Identifier: GPL-2.0-or-later
// Persistent map effects have one record per entity slot. Refreshing a slot
// must not restart its particle clock or evict the same emitter every tick.
extern int bolt31(void*,float,int,float*);
static void slot31(edict_t*e,int ent,int slot){
 int id=e->s.effect_slots[slot],bolt=e->s.effect_slots[slot+1];
 if(skipping||id<1||id>=256||!*effectName16(id))return;
 vec3_t delta;VectorSubtract(e->s.origin,scene.eye,delta);
 float dist=DotProduct(delta,delta);if(dist>1650*1650)return;
 int key=ent*4+slot/3+1;
 Burst16*b=NULL,*replace=NULL;float worst=-1;
 for(int j=24;j<48;j++){
  Burst16*q=effects16+j;
  if(q->id&&q->source31==key){b=q;break;}
  if(!q->id){replace=q;worst=1e20f;continue;}
  vec3_t d;VectorSubtract(q->p,scene.eye,d);
  float score=DotProduct(d,d)+(q->limit-q->age<120?1650.f*1650:0);
  if(score>worst){worst=score;replace=q;}
 }
 if(!b){if(!replace||dist>=worst)return;b=replace;b->id=0;}
 if(b->id!=id)*b=(Burst16){.id=id,.source31=key,.loop=512,.oriented20=1,.seed=(unsigned)key*2654435761u+id};
 b->limit=b->age+230;
 b->scale=e->s.effect_slots[slot+2]/16.f;if(b->scale<=0||b->scale>8)b->scale=1;
 VectorCopy(e->s.origin,b->p);
 AngleVectors(e->s.angles,b->dir,b->right20,b->up20);
 if(!bolt||!e->ghoulInst)return;
 float mat[16];
 if(!bolt31(e->ghoulInst,gameTime,bolt,mat))return;
 vec3_t ang={-e->s.angles[0],e->s.angles[1],-e->s.angles[2]},f,r,u;
 AngleVectors(ang,f,r,u);
 float*dst[]={b->up20,b->right20,b->dir,b->p};
 for(int a=0;a<4;a++){
  const float*v=mat+4*a;
  for(int k=0;k<3;k++)dst[a][k]=v[0]*f[k]-v[1]*r[k]+v[2]*u[k]+(a==3?e->s.origin[k]:0);
  if(a!=3)VectorNormalize(dst[a]);
 }
#ifdef GLTEST
 Com_Printf("BOLT31 %d %d %.1f %.1f %.1f\n",ent,bolt,b->p[0],b->p[1],b->p[2]);
#endif
}
