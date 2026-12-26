// SPDX-License-Identifier: GPL-2.0-or-later
// Resolve original EFT records once per map. Bound transient work for Vita.
typedef struct {fx_eft_t data;GLuint tex[FX_MAX_PRIMS];int tried,valid,limit28;} Def16;
static Def16 library16[256];
static int drawn16,beams16;
#include "blast38.h"
static Def16*resolveFX16(int id){
 Def16*f=library16+id;const char*n=effectName16(id);
 if(!*n||f->tried)return f;
 f->tried=1;char path[128],err[96];snprintf(path,sizeof path,"effects/%.90s.eft",n);
 void*raw=NULL;int len=FS_LoadFile(path,&raw);
 if(len>0&&!FX_ParseEft(raw,len,&f->data,err,sizeof err,NULL)){
  f->valid=1;
  for(int j=0;j<f->data.count;j++){
   fx_eft_prim_t*q=f->data.prims+j;
   float tail=mid13(q->trigger)+(q->type==FXP_LIGHT?fmaxf(.05f,mid13(q->u.light.life)):.12f);
   if(tail*1000>f->limit28)f->limit28=(int)fminf(6000,ceilf(tail*1000));
   if(q->type==FXP_EMITTER){
    char*g=q->u.emitter.p.graphic;g[FX_NAME_LEN-1]=0;
    for(char*s=g;*s;s++){if(*s=='\\')*s='/';if(*s>='A'&&*s<='Z')*s+=32;}
    fx_eft_particle_t*p=&q->u.emitter.p;
    f->tex[j]=spriteMode28(g,!!(p->flags&FXF_SUBTRACTIVE));
    float end=mid13(q->trigger)+((p->flags&FXF_ONE_FRAME)?.04f:mid13(p->life));
    if(itemBlast38(n))end+=mid13(q->u.emitter.duration);
    if(end*1000>f->limit28)f->limit28=(int)fminf(6000,ceilf(end*1000));
   }
  }
 }
 free(raw);return f;
}
static void resetParticles012(void);
static void preload16(void){
 releaseSprites012();resetParticles012();
 memset(library16,0,sizeof library16);int good=0,total=0;
 for(int i=1;i<256;i++)if(*effectName16(i)){total++;good+=resolveFX16(i)->valid;}
 Com_Printf("FX16 definitions %d/%d textures %d\n",good,total,textures13);
}
static void line16(const float*a,const float*b,float w,GLuint tex){
 vec3_t across,axis,sight,p[4];VectorSubtract(b,a,axis);VectorSubtract(eye,a,sight);
 CrossProduct(axis,sight,across);if(VectorNormalize(across)<.01f)VectorCopy(rightVec,across);
 VectorMA(a,-w,across,p[0]);VectorMA(a,w,across,p[1]);VectorMA(b,-w,across,p[2]);VectorMA(b,w,across,p[3]);
 float uv[8]={0,0,0,1,1,0,1,1};
 glBindTexture(GL_TEXTURE_2D,tex);glVertexPointer(3,GL_FLOAT,0,p);glTexCoordPointer(2,GL_FLOAT,0,uv);
 glDrawArrays(GL_TRIANGLE_STRIP,0,4);beams16++;
}
static float sample16(fx_range_t range,unsigned*seed){return range.min+(range.max-range.min)*rand14(seed);}
#include "particle011.h"
#include "flow31.h"
#include "emit18.h"
#include "exit23.h"
static void drawEffects16(void){
 drawn16=beams16=0;
 if(laserCount28){
  GLuint beam=sprite13("textures/sprites/beam");
  float wave=sinf(gameTime*3.927f);
  glBlendFunc(GL_SRC_ALPHA,GL_ONE);
  for(int i=0;i<laserCount28;i++){
   Laser28*l=lasers28+i;
   glColor4f(0,70/255.f,1,.22f+.06f*wave);line16(l->lens,l->tip,3.2f,beam?beam:glow11);
   glColor4f(20/255.f,90/255.f,1,.46f+.08f*wave);line16(l->lens,l->tip,1.15f,beam?beam:glow11);
  }
 }
 for(int k=0;k<MAX_FX16;k++){
  Burst16*b=effects16+k;if(!b->id)continue;
  Def16*f=resolveFX16(b->id);if(!f->valid){b->id=0;continue;}
  vec3_t delta,r,u;VectorSubtract(b->p,eye,delta);
  float dist=VectorLength(delta);
  if(k<48&&!b->loop&&b->limit<f->limit28)b->limit=f->limit28;
  // Nonvisual triggers must fire even when an explosion is behind the camera.
  if(!b->loop)for(int j=0;j<f->data.count;j++){
   fx_eft_prim_t*q=f->data.prims+j;
   if((q->type!=FXP_FEEDBACK&&q->type!=FXP_SOUND)||(b->played&(1<<j))||b->age*.001f<mid13(q->trigger))continue;
   b->played|=1<<j;
   if(q->type==FXP_FEEDBACK){
    float amount=mid13(q->u.feedback.shake);
    if(amount>.05f&&dist<600)kick32(amount*200*(1-dist/600),80);
   }else if(dist<980){
    q->u.sound.name[FX_NAME_LEN-1]=0;
    spatial012(b->p,q->u.sound.name,fminf(1,mid13(q->u.sound.volume))*(1-dist/980),0,0,0,0);
   }
  }
  if(!b->beam&&!visibleSphere(delta,230))continue;
#ifdef GLTEST
  if(getenv("FLAME27")){
   const char*name=effectName16(b->id);
   if(!b->age)Com_Printf("DEF27 %s p=%.1f d=%.1f\n",name,DotProduct(delta,forward),dist);
   if(getenv("OMIT")&&strstr(name,getenv("OMIT")))continue;
  }
#endif
  const char*fx32=effectName16(b->id);
  int blast32=!strncasecmp(fx32,"weapons/world/",14)&&strstr(fx32,"explode");
  int item38=itemBlast38(fx32);
  int gore20=!strncasecmp(effectName16(b->id),"gore/",5);
  if(b->oriented20){VectorCopy(b->right20,r);VectorCopy(b->up20,u);}
  else if(gore20){
   axes11(b->dir,r,u); VectorScale(u,-1,u);
   VectorScale(r,-1,r);
  }else axes11(b->dir,r,u);

  float sec=b->age*.001f;
  for(int i=0;i<f->data.count&&drawn16<36;i++){
   fx_eft_prim_t*q=f->data.prims+i;float t=sec-mid13(q->trigger);if(t<0)continue;
   if(q->type==FXP_LIGHT){
#ifdef GLTEST
    if(getenv("NOLIGHT"))continue;
#endif
    fx_eft_light_t*l=&q->u.light;float life=mid13(l->life);
    if(life<=0||mid13(l->radius)<=0)continue;
    float a=1-t/(life<1.f/30?.05f:life);if(a<=0)continue;
    glBlendFunc(GL_SRC_ALPHA,GL_ONE);glColor4f(mid13(l->rgb[0])/255.f,mid13(l->rgb[1])/255.f,mid13(l->rgb[2])/255.f,a);
    float radius32=fminf(100,mid13(l->radius)*.4f);
    if(blast32)radius32=fminf(radius32,.43f*fmaxf(0,DotProduct(delta,forward)-2));
    patchQuad(b->p,rightVec,upVec,halo30(b->p,radius32),glow11);drawn16++;continue;
   }
   if(q->type==FXP_DECAL&&!(b->played&(1<<i))){
    b->played|=1<<i;
    if(item38){scorch38(b,&q->u.decal);continue;}
    vec3_t end;VectorCopy(b->p,end);end[2]-=120;
    trace_t hit=ray(b->p,end);
    if(hit.fraction<1)VitaEffect(strstr(effectName16(b->id),"gore/")?VFX_SPLAT:VFX_IMPACT,hit.endpos,hit.plane.normal,1);
   }
   if(q->type!=FXP_EMITTER)continue;
   fx_eft_emitter_t*em=&q->u.emitter;fx_eft_particle_t*p=&em->p;
   if(b->source31){
    float repeat=mid13(f->data.repeat);
    if((p->ptype==FXPT_SPRITE||p->ptype==FXPT_LINE)&&em->style<=1&&!(p->flags&FXF_ONE_FRAME)){
     flow31(b,em,t,repeat,f->tex[i],i,dist);continue;
    }
    t=fmodf(t,fmaxf(repeat,mid13(p->life)+.001f));
   }
   float begin38=t,delay38=mid13(em->delay);
   int bursts38=item38&&delay38>.001f?1+bound((int)((mid13(em->duration)+.0001f)/delay38),7):1;
   for(int wave38=0;wave38<bursts38&&drawn16<36;wave38++){
   t=begin38-delay38*wave38;if(t<0)break;
   unsigned seed=b->seed*7723+i*459+wave38*8719u;
   float life=fmaxf(.04f,mid13(p->life));if(t>=life)continue;
   // A one-frame particle must not keep growing while later bursts overlap.
   if(p->flags&FXF_ONE_FRAME){
    if(b->played&(1<<i))continue;
    b->played|=1<<i;t=0;
   }
   float frac=t/life,alpha=fminf(1,mid13(p->rgba[3])/255.f)*(1-frac);
   float size=fminf(118,fmaxf(.25f,(mid13(p->size[0])*(1-frac)+mid13(p->size[1])*frac)*b->scale));
   if(p->flags&FXF_NO_SCALING)size=mid13(p->size[0])*b->scale;
   if(p->ptype==FXPT_LINE||p->ptype==FXPT_ORIENTED||p->ptype==FXPT_SPRITE)alpha=fminf(1,mid13(p->rgba[3])/255.f)*alpha011(p,frac);
   if(!strncmp(effectName16(b->id),"gore/",5)&&strstr(p->graphic,"/powder")){
    if(t>=.32f)continue;size=fminf(6,size*.42f);alpha*=.45f*(1-t/.32f);
   }
#ifdef GLTEST
   if(getenv("FLAME27")&&!b->age)Com_Printf("PART27 %s %s size=%.1f style=%d type=%d count=%d flags=%x\n",effectName16(b->id),p->graphic,size,em->style,p->ptype,em->elements,p->flags);
   if(getenv("NOPART")&&strstr(p->graphic,getenv("NOPART")))continue;
#endif
   GLuint tex=f->tex[i]?f->tex[i]:glow11;
   if(blast32&&dist<96){
    // Keep a nearby flash from saturating the entire view at the first tick.
    float fade=fminf(1,dist/96.f);
    alpha*=.38f+.62f*fade;
    if(p->flags&FXF_ONE_FRAME)size=fminf(size,dist*.60f);
    if(p->flags&FXF_SUBTRACTIVE)alpha*=fade;
   }
   // A very near one-frame flare crosses the camera plane on oblique shots.
   // Retain the timed light but use a soft radial falloff at that distance.
   if(blast32&&strstr(p->graphic,"/flare4")&&DotProduct(delta,forward)<size*2){
    tex=glow11;alpha*=.45f;
    size=fminf(size,.38f*fmaxf(0,DotProduct(delta,forward)-2));
   }
   if((p->flags&FXF_SUBTRACTIVE)&&!b->beam){
    // Darken RGB only. Inverting the opaque smoke alpha punches a hole in the frame.
    glBlendFuncSeparate(GL_ZERO,GL_ONE_MINUS_SRC_COLOR,GL_ZERO,GL_ONE);
    glColor4f(alpha*mid13(p->rgba[0])/255.f,alpha*mid13(p->rgba[1])/255.f,alpha*mid13(p->rgba[2])/255.f,1);
   }else{
   glBlendFunc(GL_SRC_ALPHA,(p->flags&FXF_ADDITIVE)||b->beam?GL_ONE:GL_ONE_MINUS_SRC_ALPHA);
   glColor4f(mid13(p->rgba[0])/255.f,mid13(p->rgba[1])/255.f,mid13(p->rgba[2])/255.f,alpha);
   }
   if(em->style==4&&p->ptype==FXPT_SPRITE&&!strcasecmp(effectName16(b->id),"environ/gb_exitw")){
    exit23(b,em,seed,t,frac,tex);drawn16++;continue;
   }
   if(p->ptype==FXPT_LINE&&b->beam&&p->point2==1){line16(b->p,b->end,size,tex);drawn16++;continue;}
   int directional=p->ptype==FXPT_LINE||p->ptype==FXPT_ORIENTED;
   vec3_t origin011,front011,right011,up011;
   VectorCopy(b->p,origin011);VectorCopy(b->dir,front011);VectorCopy(r,right011);VectorCopy(u,up011);
   int elements=em->elements;
   if(directional){
    if(!b->oriented20)axes011(front011,right011,up011);
    if(em->style==2&&b->beam&&em->dist_per_unit>0){
     vec3_t span;VectorSubtract(b->end,b->p,span);
     elements=(int)fminf(32,VectorLength(span)/em->dist_per_unit);
    }else if(em->style==5&&b->beam){VectorCopy(b->end,origin011);}
    else if(em->style>=6&&em->style<=8){
     vec3_t end;VectorCopy(b->p,end);
     if(em->style==8){VectorMA(b->p,512,front011,end);}
     else end[2]+=em->style==6?-512:512;
     trace_t tr=ray(b->p,end);
     if(!tr.startsolid){
      VectorCopy(tr.endpos,origin011);
      if(em->style==8&&tr.fraction<1){VectorCopy(tr.plane.normal,front011);axes011(front011,right011,up011);}
     }
    }
   }
   int count=bound(elements,item38||directional?32:b->loop?3:9);if(count<1)count=1;
   if(p->ptype==FXPT_GHOUL||p->ptype==FXPT_DEBRIS){
    emitter18(b,p,i,count,t,size,r,u);continue;
   }
   int line011=p->ptype==FXPT_LINE;
   vec3_t pos[32],velocity38[32];float sizes[32];
#ifdef GLTEST
   if(item38&&getenv("TRACE38"))Com_Printf("BATCH38 %s %d %d %d %d %d\n",fx32,i,wave38,count,b->age,!!f->tex[i]);
#endif
   for(int j=0;j<count;j++){
    float age=t;if(count>1&&strstr(effectName16(b->id),"fthrower"))age=fmodf(t+j*life/count,life);
    VectorCopy(origin011,pos[j]);
    if(directional&&b->beam&&em->style==2){
     for(int k=0;k<3;k++)pos[j][k]+=(b->end[k]-b->p[k])*(j+1.f)/count;
    }
    vec3_t vel011={0},acc011={0};
    if(((blast32||item38)&&em->style==1)||(directional&&(em->style==1||em->style==2||em->style==4))){
     for(int ax=0;ax<3;ax++){
      float offset=em->rmin[ax]+rand14(&seed)*(em->rmax[ax]-em->rmin[ax]);
      const float*basis=ax==0?front011:ax==1?right011:up011;
      if(!ax&&em->style==4)offset+=j*em->dist_per_unit;
      VectorMA(pos[j],offset,basis,pos[j]);
     }
    }
    for(int ax=0;ax<3;ax++){
     float speed38=sample16(p->vel[ax],&seed),acc38=sample16(p->accel[ax],&seed);
     float travel=speed38*age,accel=.5f*acc38*age*age;
     const float*basis=ax==0?front011:ax==1?right011:up011;
     if(line011){
      VectorMA(vel011,speed38,basis,vel011);
      if(p->flags&FXF_ABS_ACCEL)acc011[ax]=acc38;
      else VectorMA(acc011,acc38,basis,acc011);
      if(p->point2==3)travel=0;
     }
     if(p->flags&FXF_ABS_ACCEL){
      pos[j][ax]+=accel;
     }else travel+=accel;
     VectorMA(pos[j],travel,basis,pos[j]);
    }
    if(line011){
     unsigned lenSeed=seed^0x7feb352du;
     segment011(p->point2,vel011,acc011,age,sample16(p->endscale,&lenSeed),velocity38[j]);
    }
    if(gore20){
     // Fine spray loses speed quickly. No sustained lift even for upward-facing wounds.
     for(int k=0;k<2;k++)pos[j][k]=b->p[k]+(pos[j][k]-b->p[k])/(1+4*age);
     float dz=fminf(0,pos[j][2]-b->p[2]);
     pos[j][2]=b->p[2]+dz-age*(10+100*age);
    }
#ifdef GLTEST
    if(gore20&&!j)Com_Printf("SPRAY20 %s t=%.2f dz=%.2f\n",effectName16(b->id),age,pos[j][2]-b->p[2]);
#endif
    sizes[j]=directional?size:size*(.8f+.4f*rand14(&seed));
    if(blast32&&p->ptype==FXPT_SPRITE){
     vec3_t rel;VectorSubtract(pos[j],eye,rel);
     float z=DotProduct(rel,forward);
     sizes[j]=fminf(sizes[j],fmaxf(0,(z-2.f)*.55f));
    }
    if(sizes[j]>40&&strstr(p->graphic,"/gb_sgmflash"))sizes[j]=halo30(pos[j],sizes[j]);
   }
   if(line011)lines38(pos,velocity38,count,size,tex);
   else{
    int oriented=p->ptype==FXPT_ORIENTED;
    const float*x=oriented?r:rightVec,*y=oriented?u:upVec;

    unsigned rot=b->seed*7723+i*459;
    float angle=sample16(p->start_angle,&rot);
    angle+=t*sample16(p->angle_vel,&rot);
    float ratio=1;
    if(!(p->flags&FXF_WIDTH_EQ_HEIGHT)){
     float k=p->flags&FXF_NO_SCALING?0:frac;
     ratio=fmaxf(0,fminf(118,(mid13(p->size[2])*(1-k)+mid13(p->size[3])*k)*b->scale))/fmaxf(size,.01f);
    }
    vec3_t ar,au;float cs=cosf(angle),sn=sinf(angle);
    for(int d=0;d<3;d++){ar[d]=ratio*(cs*x[d]+sn*y[d]);au[d]=cs*y[d]-sn*x[d];}
    if(oriented){orient011(p->point2,front011,right011,up011,angle,ar,au);VectorScale(ar,ratio,ar);}
    for(int base=0;base<count;base+=9)sprayAxes28(pos+base,sizes+base,bound(count-base,9),tex,ar,au);
   }
   drawn16++;
   }
  }
 }
 glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
}
static int lightning27(void);
static void screenFX16(void){
 int bolt=lightning27();
 if(!bolt&&!scene.goggles&&!(scene.blend[3]>.001f))return;
 float p[]={-1,-1,0,1,-1,0,-1,1,0,1,1,0},uv[8]={0};
 glMatrixMode(GL_PROJECTION);glLoadIdentity();glMatrixMode(GL_MODELVIEW);glLoadIdentity();
 glDisable(GL_DEPTH_TEST);glDisable(GL_ALPHA_TEST);glEnable(GL_BLEND);
 glBindTexture(GL_TEXTURE_2D,white14);glTexEnvi(GL_TEXTURE_ENV,GL_TEXTURE_ENV_MODE,GL_MODULATE);
 glVertexPointer(3,GL_FLOAT,0,p);glTexCoordPointer(2,GL_FLOAT,0,uv);
 if(scene.goggles){
  glBlendFunc(GL_DST_COLOR,GL_SRC_COLOR);glColor4f(.13f,1,.18f,1);glDrawArrays(GL_TRIANGLE_STRIP,0,4);
  glBlendFunc(GL_ONE,GL_ONE);glColor4f(.01f,.1f,.01f,1);glDrawArrays(GL_TRIANGLE_STRIP,0,4);
 }
 glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
 if(bolt){glColor4f(.7f,.7f,1,.004f*bolt);glDrawArrays(GL_TRIANGLE_STRIP,0,4);}
 if(scene.blend[3]>0){glColor4f(scene.blend[0],scene.blend[1],scene.blend[2],scene.blend[3]);glDrawArrays(GL_TRIANGLE_STRIP,0,4);}
 glDisable(GL_BLEND);glColor4f(1,1,1,1);glTexEnvi(GL_TEXTURE_ENV,GL_TEXTURE_ENV_MODE,GL_REPLACE);
}
