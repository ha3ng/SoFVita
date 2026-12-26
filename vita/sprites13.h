// SPDX-License-Identifier: GPL-2.0-or-later
#include "../src/merc/engine/src/client/fx/fx_eft.h"
typedef struct {GLuint tex;float rgba[4],life,size,end,spread,delay,spin;int flags,smoke,spark;} Sprite13;
typedef struct {Sprite13 layer[8];int count,hasShell;fx_eft_particle_t shell;char sound21[FX_NAME_LEN];float gain21;} Muzzle13;
static Muzzle13 muzzle13[2][20],casings27[4];
static Sprite13 cloud13;
static GLuint drop13,streak13;
static int defs13,textures13;
static int pinned012;
static struct {char path[96];GLuint id;int dark;} spriteCache012[160];
static void releaseSprites012(void){
 if(!pinned012)return;
 while(textures13>pinned012)glDeleteTextures(1,&spriteCache012[--textures13].id);
}
static GLuint spriteMode28(const char *name,int dark){
 char path[96];snprintf(path,sizeof path,"%.75s%s",name,strstr(name,".m32")?"":".m32");
 if(strncmp(path,"textures/sprites/",17)||strstr(path,".."))return 0;
 for(int i=0;i<textures13;i++)if(spriteCache012[i].dark==dark&&!strcmp(spriteCache012[i].path,path))return spriteCache012[i].id;
 if(textures13>=160)return 0;
 void *data=NULL;int len=FS_LoadFile(path,&data);GLuint id=0;
 if(len>=768){
  int *p=data,w=p[129],h=p[145],off=p[161];
  if(w>0&&h>0&&w<=512&&h<=512&&off>=768&&off<=len-w*h*4){
   // Several original blood masks are opaque right up to a tile edge.
   // Feather the coverage once on upload, never the stored PAK texture.
   if(w>1&&h>1&&(!strcasecmp(path,"textures/sprites/powder.m32")||strstr(path,"/bldglob"))){
    byte*rgba=(byte*)data+off;
    for(int y=0;y<h;y++)for(int x=0;x<w;x++){
     float u=2.f*x/(w-1)-1,v=2.f*y/(h-1)-1;
     float a=fminf(1,fmaxf(0,(1-u*u-v*v)*1.85f));
     rgba[4*(y*w+x)+3]*=a*a*(3-2*a);
    }
   }
   if(w>1&&h>1&&(strstr(path,"/sparkpart")||strstr(path,"/gb_fire")||
      strstr(path,"/gb_flame")||strstr(path,"/flameball")||strstr(path,"/firestreak")||
      dark||strstr(path,"/smoke")||strstr(path,"/expfire"))){
    byte*rgba=(byte*)data+off;
    for(int y=0;y<h;y++)for(int x=0;x<w;x++){
     float a=fminf(1,9*fminf(fminf(x,w-1-x)/(w-1),fminf(y,h-1-y)/(h-1)));
     rgba[4*(y*w+x)+3]*=a*a*(3-2*a);
    }
   }
   // GL_ONE_MINUS_SRC_COLOR uses RGB alone, including at transparent edges.
   if(dark)for(int i=0;i<w*h;i++){
    byte*r=(byte*)data+off+4*i;
    for(int k=0;k<3;k++)r[k]=(r[k]*r[3]+127)/255;
   }
   id=upload(w,h,(byte*)data+off,0);
   if(id){spriteCache012[textures13].dark=dark;strcpy(spriteCache012[textures13].path,path);spriteCache012[textures13++].id=id;}
  }
 }
 free(data);return id;
}
static GLuint sprite13(const char*name){return spriteMode28(name,0);}
static float mid13(fx_range_t r){return (r.min+r.max)*.5f;}
#include "shotfx33.h"
static void eft13(const char *name,Muzzle13 *m){
 char path[128];snprintf(path,sizeof path,"effects/%s.eft",name);
 void *raw=NULL;int len=FS_LoadFile(path,&raw);fx_eft_t def;char err[80];
 if(len>0&&!FX_ParseEft(raw,len,&def,err,sizeof err,NULL)){
  defs13++;
  for(int i=0;i<def.count;i++){
   fx_eft_prim_t *pr=def.prims+i;if(m&&pr->type==FXP_SOUND&&pr->u.sound.name[0]&&pr->u.sound.name[0]!='.'){
    memcpy(m->sound21,pr->u.sound.name,FX_NAME_LEN);m->sound21[FX_NAME_LEN-1]=0;
    m->gain21=mid13(pr->u.sound.volume);
   }
   if(pr->type!=FXP_EMITTER)continue;
   fx_eft_particle_t *p=&pr->u.emitter.p;
   p->graphic[FX_NAME_LEN-1]=0;
#ifdef GLTEST
   if(m)Com_Printf("MZ27 %s %s size=%.3f-%.3f end=%.3f-%.3f life=%.3f flags=%x type=%d\n",name,p->graphic,p->size[0].min,p->size[0].max,p->size[1].min,p->size[1].max,mid13(p->life),p->flags,p->ptype);
#endif
   if(m&&!strncmp(p->graphic,"items/projectiles/shell",23)){
    m->shell=*p;m->hasShell=1;continue;
   }
   if(m&&m->count==8)continue;
   Sprite13 *s=m?m->layer+m->count:&cloud13;
   if(s->tex||!(s->tex=sprite13(p->graphic)))continue;
   for(int id=3;id<20;id++){
    if(m==&muzzle13[0][id])shotLayers33[id][m->count]=*pr;
    if(m==&muzzle13[1][id])npcLayers011[id][m->count]=*pr;
   }
   if(m)m->count++;
   s->spread=.5f*(p->size[0].max-p->size[0].min);
   s->smoke=strstr(p->graphic,"smoke")||strstr(p->graphic,"smk");
   s->spark=strstr(p->graphic,"sprk")||strstr(p->graphic,"spark");
   for(int j=0;j<4;j++)s->rgba[j]=fminf(1,fmaxf(0,mid13(p->rgba[j])/255));
   s->delay=mid13(pr->trigger);s->spin=mid13(p->angle_vel);s->life=mid13(p->life);s->flags=p->flags;
   s->size=mid13(p->size[0]);s->end=mid13(p->size[1]);
  }
 }
 free(raw);
}
static void loadSprites13(void){
 shotClock33();
 static const char *names[]={NULL,NULL,NULL,"pistol1","pistol2","machinepistol","assaultrifle","sniper",NULL,"autoshot","autoalt","shotgun","machinegun","phos","rocket","rocket_alt","mpgbeam1","mpg","flamegun","flamerelease"};
 for(int i=3;i<20;i++)if(names[i])for(int npc=0;npc<2;npc++){
  char path[96];snprintf(path,sizeof path,"weapons/%s/%s",npc?"othermz":"playermz",npc&&i==7?"sniperenemy":npc&&i==17?"mpgenemy":names[i]);
  eft13(path,&muzzle13[npc][i]);
 }
 const char*cases[]={"shell","shell_s","shell_l","shellbig"};
 for(int i=0;i<4;i++){
  char path[80];snprintf(path,sizeof path,"weapons/playermz/%s",cases[i]);
  eft13(path,&casings27[i]);
 }
 eft13("gore/bloodcloud",NULL);
 drop13=sprite13("textures/sprites/bldglob5");
 streak13=sprite13("textures/sprites/sparkpart");
 Com_Printf("FX13 EFT=%d M32=%d pistol=%u shotgun=%u cloud=%u drop=%u\n",defs13,textures13,muzzle13[0][3].layer[0].tex,muzzle13[0][11].layer[0].tex,cloud13.tex,drop13);
}
void shotSound21(int id,const float*p){
 if((unsigned)id>=20)return;
 Muzzle13*m=&muzzle13[1][id];if(!m->sound21[0])return;
 vec3_t d;VectorSubtract(p,scene.eye,d);
 float dist=VectorLength(d);
 if(dist>1900)return;
 float gain=fminf(1,m->gain21>0?m->gain21:1)*.82f/(1+dist*.0023f);
 spatial012(p,m->sound21,gain,0,0,0,1);
#ifdef GLTEST
 Com_Printf("SOUND21 id=%d name=%s gain=%.3f\n",id,m->sound21,gain);
#endif
}
static float light13(const Effect11 *e){
 if(!e->life)return 0;
 if(e->kind==VFX_FLASH18)return fmaxf(0,1-(e->duration-e->life)*.01f);
 if(e->kind==VFX_BLAST)return (float)e->life/e->duration;
 if(e->value==5)return 0;
 return fmaxf(0,1-(e->duration-e->life)/90.f);
}
static float radius13(const Effect11 *e){
 if(e->kind==VFX_BLAST&&e->value==-411)return 128;
 if(e->kind==VFX_BLAST&&e->value<=-371)return e->value==-371?128:160;
 return e->kind==VFX_FLASH18?192:e->kind==VFX_BLAST?240:e->value==11?224:e->value==3?178:205;
}
static void spriteDraw13(Sprite13 *s,const float *p,const float *r,const float *u,float size,float alpha){
 if(!s->tex||alpha<=0)return;
 glBlendFunc(GL_SRC_ALPHA,(s->flags&FXF_ADDITIVE)?GL_ONE:GL_ONE_MINUS_SRC_ALPHA);
 glColor4f(s->rgba[0],s->rgba[1],s->rgba[2],s->rgba[3]*alpha);
 patchQuad(p,r,u,size,s->tex);
}
static void muzzleDraw13(Effect11 *e,const float *p,const float *r,const float *u,int npc){
 Muzzle13 *m=&muzzle13[npc][(unsigned)e->value<20?e->value:0];
 float elapsed=.001f*(e->duration-e->life);
 // The view axes have unit length in weapon space. patchQuad takes half extents.
 float phase=((e->seed27*2654435761u)>>16)/65535.f;
 for(int i=0;i<m->count;i++){
  Sprite13*s=m->layer+i;
  int once=s->flags&FXF_ONE_FRAME;
  if(!npc&&!once)continue;
  if(npc&&!once){
   int type=npcLayers011[e->value][i].u.emitter.p.ptype;
   if(type==FXPT_LINE||type==FXPT_ORIENTED)continue;
  }
  float age=elapsed-s->delay;
  if(age<0||(once&&(e->shown&(1<<i))))continue;
  if(once)e->shown|=1<<i;
#ifdef GLTEST
  if(!npc&&once&&getenv("TRACE32"))Com_Printf("ONCE32 %u %d age=%.3f\n",e->seed27,i,age);
#endif
  float t=once?0:age/fmaxf(.01f,s->life);
  if(t>=1)continue;
  float start=s->size+s->spread*(2*phase-1);
  float radius=s->flags&FXF_NO_SCALING?start:start+(s->end-start)*t;
  if(radius<=0)continue;
  vec3_t q;VectorCopy(p,q);
  if(!npc){
   unsigned seed=e->seed27*2654435761u+i*7759;
   fx_eft_particle_t*d=&shotLayers33[e->value][i].u.emitter.p;
   fx_eft_emitter_t*em=&shotLayers33[e->value][i].u.emitter;
   for(int j=0;j<bound(em->elements,34);j++){
   vec3_t x,y;rotate33(pick33(d->start_angle,&seed),r,u,x,y);
   float scale=(em->flags&FXE_SCALE_ELEMENT)?em->escale[0]+(em->escale[1]-em->escale[0])*(j+1)/em->elements:1;
   VectorCopy(p,q);
   if(em->style==4)VectorMA(p,j*em->dist_per_unit,flashForward34,q);
   if(d->flags&FXF_NO_ZBUFFER)glDisable(GL_DEPTH_TEST);
   spriteDraw13(s,q,x,y,(j?pick33(d->size[0],&seed):radius)*scale,1);
   if(d->flags&FXF_NO_ZBUFFER)glEnable(GL_DEPTH_TEST);
   }
   continue;
  }
  if(s->smoke){VectorMA(q,age*9,u,q);VectorMA(q,-age*2,r,q);}
  if(s->spark){
   for(int j=-1;j<=1;j+=2){
    VectorMA(p,j*age*40,r,q);VectorMA(q,age*26,u,q);
    spriteDraw13(s,q,r,u,radius,1-t);
   }
  }else if(s->spin){
   float cs=cosf(s->spin*age),sn=sinf(s->spin*age);vec3_t x,y;
   for(int k=0;k<3;k++){x[k]=r[k]*cs+u[k]*sn;y[k]=u[k]*cs-r[k]*sn;}
   spriteDraw13(s,q,x,y,radius,1-t);
  }else spriteDraw13(s,q,r,u,radius,1-t);
 }
 if(npc&&m->count)npcParticles011(e);
 e->shown|=1<<16;
 glBlendFunc(GL_SRC_ALPHA,GL_ONE);
}
