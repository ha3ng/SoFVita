// SPDX-License-Identifier: GPL-2.0-or-later
// Local visual simulation, independent of the game RNG and collision entities.
typedef struct {vec3_t p,v,start;float gravity,radius,spin,yaw011;int asleep;} Chip14;
typedef struct {unsigned serial;int age,count,paper,can36;float floor;vec3_t rgb;Chip14 chip[20];} Burst14;
static Burst14 burst14[MAX_BREAK14];
static GLuint mist14,white14,fire37,boom37,explode37,dirt38,streak38;
static GLuint blue011,lit011,flare011;
static void load14(void){
 blue011=sprite13("textures/sprites/sparkpartblue");
 lit011=sprite13("textures/sprites/lit");
 flare011=sprite13("textures/sprites/flare");
 uint32_t white=~0u;
 white14=upload(1,1,&white,0);
 dirt38=sprite13("textures/sprites/dirt");streak38=sprite13("textures/sprites/firestreak");
 boom37=sprite13("textures/sprites/boom5");explode37=sprite13("textures/sprites/explode1");
 fire37=sprite13("textures/sprites/expfire1");
 mist14=sprite13("textures/sprites/smoke2");
}
static float rand14(unsigned *state){
 *state=1664525u * (*state)+1013904223u;
 return (*state>>8)*(1.f/16777216.f);
}
static void start14(Burst14 *b,Break14 *e){
 unsigned seed=e->serial;
 *b=(Burst14){.serial=seed,.rgb={.65f,.65f,.65f}};
 lightBelow(0,e->p[0],e->p[1],e->p[2]+8,e->p[2]-256,b->rgb,96);
 vec3_t bottom;VectorCopy(e->p,bottom);bottom[2]-=110;
 trace_t floorHit=ray(e->p,bottom);
 b->floor=floorHit.startsolid?e->p[2]-22:floorHit.endpos[2]+.7f;
 if(e->water)return;
 b->can36=e->mat==PROP_CAN;
 b->paper=e->mat==PROP_PAPER;
 b->count=e->count>20?20:e->count;
 for(int j=0;j<b->count;j++){
  Chip14 *c=b->chip+j;VectorCopy(e->p,c->p);
  float angle=6.2831853f*rand14(&seed),speed=56+rand14(&seed)*95;
  c->v[0]=speed*cosf(angle);c->v[1]=speed*sinf(angle);c->v[2]=70+rand14(&seed)*145;
  c->radius=(1.1f+rand14(&seed)*2.4f)*(e->size>=2?1.28f:1);
  c->gravity=b->can36?300:800;
  if(e->mat==32){
   // Adjacent serials otherwise give almost identical first trajectories.
   angle=6.2831853f*((j+.4f*rand14(&seed))/b->count+e->serial*.381966f);
   float speed40=96+rand14(&seed)*56;
   c->radius=(e->size==1?2.48f:1.05f)*(.88f+.24f*rand14(&seed));
   VectorSet(c->v,cosf(angle)*speed40,sinf(angle)*speed40,62+rand14(&seed)*56);
   c->gravity=620;
   // Lift a floor-level impact clear of the surface without crossing walls.
   vec3_t up40;VectorCopy(e->p,up40);up40[2]+=6;
   trace_t safe40=ray(up40,e->p);
   if(!safe40.startsolid){
    VectorCopy(safe40.endpos,c->p);
    c->p[2]=fminf(up40[2],c->p[2]+c->radius);
   }
  }
  if(b->paper){
   float q=70*rand14(&seed);
   c->v[0]=cosf(angle)*q;c->v[1]=sinf(angle)*q;c->v[2]=180+60*rand14(&seed);
   for(int k=0;k<3;k++)c->p[k]+=k==2?1+4*rand14(&seed):8*rand14(&seed)-4;
   c->radius=3.4f;
  }
  if(e->debris37){
   for(int k=0;k<3;k++)c->p[k]+=(2*rand14(&seed)-1)*e->extent37[k];
   if(e->surface37==37){
    float q=50+50*rand14(&seed);
    for(int k=0;k<3;k++)c->v[k]=q*(e->dir[k]+.1f*rand14(&seed)-.05f);
    c->v[2]+=100+200*rand14(&seed);c->gravity=400;
   }else if(e->surface37==35){
    for(int k=0;k<2;k++)c->v[k]=200*rand14(&seed)-100;
    c->v[2]=110*rand14(&seed)-10;c->gravity=400;
   }else{
    for(int k=0;k<3;k++)c->v[k]=600*rand14(&seed)-300;
    if(e->surface37==255){c->v[2]=600+1400*rand14(&seed);c->gravity=1600;}
   }
  }
  VectorCopy(c->p,c->start);
  if(e->mat==PROP_LID)c->radius=5;
  if(e->mat==7)c->radius*=.72f;
  if(e->mat==PROP_SPARK||e->mat==PROP_WHITE){VectorMA(c->v,80,e->dir,c->v);c->radius=.65f;}
  c->spin=rand14(&seed)*20-10;
  if(b->can36){
   float speed=(.32f+1.28f*rand14(&seed))*e->size;
   for(int k=0;k<3;k++)c->v[k]=(int)(65*rand14(&seed))-32+speed*(e->dir[k]+.2f*rand14(&seed)-.1f);
   c->spin=(int)(1801*rand14(&seed))-900;
  }
 }
}
static void update14(Burst14 *b,int age){
 int elapsed=age-b->age;b->age=age;
 while(elapsed>0){
  int step=elapsed>34?34:elapsed;elapsed-=step;float dt=step*.001f;
  for(int j=0;j<b->count;j++){
   Chip14 *c=b->chip+j;if(c->asleep)continue;
   vec3_t end;c->v[2]-=c->gravity*dt;VectorMA(c->p,dt,c->v,end);
   if(b->can36){
    // FX_AddDebris model 21, collision class 5. Preserve the last clear position.
    vec3_t lo={-4,-2,-3},hi={4,2,3};
    trace_t tr=CM_BoxTrace(c->p,end,lo,hi,0,MASK_SOLID);
    if(tr.fraction>.99f&&!tr.startsolid){VectorCopy(end,c->p);}
    else{
     if(tr.surface&&(tr.surface->flags&(SURF_SKY|SURF_NODRAW))){c->asleep=2;continue;}
     float vn=DotProduct(c->v,tr.plane.normal);
     VectorMA(c->v,-1.8f*vn,tr.plane.normal,c->v);VectorScale(c->v,.7f,c->v);
     if(fabsf(c->v[0])<30&&fabsf(c->v[1])<30&&fabsf(c->v[2])<30){VectorClear(c->v);c->asleep=1;}
    }
    // A 0.9 multiplier every display frame erased nearly all spin in
    // half a second at 60 Hz. Keep the launch spin through free flight.
    c->yaw011+=dt*c->spin;
    if(tr.startsolid||tr.fraction<=.99f)c->spin*=.7f;
    if(c->asleep)c->spin=0;
    continue;
   }
   trace_t hit=ray(c->p,end);
   if(hit.startsolid){c->asleep=2;continue;}
   VectorCopy(hit.endpos,c->p);
   if(hit.fraction<1){
    VectorMA(c->p,.45f,hit.plane.normal,c->p);
    float v=DotProduct(c->v,hit.plane.normal);
    VectorMA(c->v,-1.55f*v,hit.plane.normal,c->v);VectorScale(c->v,.67f,c->v);
    c->spin*=.6f;
    if(hit.plane.normal[2]>.65f&&fabsf(c->v[2])<34){c->asleep=1;c->spin=0;}
   }
  }
 }
}
#include "chunks18.h"
static void chips14(Burst14 *b,const Break14 *e){
 static LightV verts[20*12];int n=0;
 const int tri[]={0,1,2,0,3,1,1,3,2,2,3,0};
 float light=flashAmount(e->p);if(solid18(e,b,light))return;
 static const unsigned colors[]={0xadb5b9,0xac784c,0x77472a,0xac7543,0x93918a,0x766e67,0xa24d36,0xb6e7f2,0xc4c5c6,0x686873,0x9e5535,0xeeeeff,0x90704a,0x967348,0x5d412d,0x69605a,0x626265,0xbf8a50,0x80542d,0x636264,0xc6bba4,0x352e29,0x906340,0x613a25,0xca995a,0x888889,0x555559,0xc4bdad,0x4b8050,0xf68d3b,0xbb3c28,0xf6f7ed};
 unsigned color=e->mat<32?colors[e->mat]:e->mat==32?0x932724:e->mat==PROP_CAN?0xd34432:e->mat==PROP_LID?0x9a9fa8:0xeee7d8;
 int spark=e->mat==PROP_SPARK||e->mat==PROP_WHITE;
 if(spark&&b->age>330)return;
 for(int i=0;i<b->count;i++){
  Chip14 *c=b->chip+i;if(c->asleep==2)continue;
  float a=b->age*.001f*c->spin+i*2.4f,h=c->asleep?0:a*1.7f;
  float s=c->radius*fminf(1,e->life*.004f),x=cosf(a),y=sinf(a),z=sinf(h),w=cosf(h);
  vec3_t r={x*s,y*s,0},u={-y*w*s,x*w*s,z*s},v[4];
  VectorMA(c->p,-1,r,v[0]);VectorMA(c->p,.95f,r,v[1]);VectorMA(c->p,.82f,u,v[2]);
  VectorMA(c->p,-.47f,u,v[3]);v[3][2]+=.36f*s;
  if(spark)VectorMA(c->p,-.032f,c->v,v[0]);
  for(int j=0;j<12;j++){
   LightV *q=&verts[n++];VectorCopy(v[tri[j]],q->p);
   float shade=(1-.12f*(j/3))*(.78f+.21f*w);
   for(int k=0;k<3;k++){
    float base=((color>>(16-8*k))&255)/255.f;
    q->rgba[k]=spark?(e->mat==PROP_WHITE?(k==0?.55f:k==1?.76f:1):k==0?1:k==1?.58f:.12f):base*fminf(1,(b->rgb[k]+light)*shade+(e->mat==7?.29f:.08f));
   }
   q->rgba[3]=spark?1-b->age/330.f:e->mat==7?.68f:1;
  }
 }
 if(!n)return;
 glBindTexture(GL_TEXTURE_2D,white14);
 glVertexPointer(3,GL_FLOAT,sizeof(LightV),verts[0].p);
 glTexCoordPointer(2,GL_FLOAT,sizeof(LightV),verts[0].uv);
 glEnableClientState(GL_COLOR_ARRAY);glColorPointer(4,GL_FLOAT,sizeof(LightV),verts[0].rgba);
 glDepthMask(!spark&&e->mat!=7);glDrawArrays(GL_TRIANGLES,0,n);glDepthMask(GL_FALSE);
 glDisableClientState(GL_COLOR_ARRAY);
}
static void water14(Burst14 *b,const Break14 *e,int age){
 float now=age*.001f,alpha=fminf(1,e->life*.003f);
 float l=.5f+.5f*b->rgb[2];
 vec3_t points[9],axis={-e->dir[0],-e->dir[1],0};float sizes[9];
 if(e->water==1){axis[0]=0;axis[1]=0;}
 float speed=e->water==1?186:145;
 float duration=(speed+sqrtf(speed*speed+1600*fmaxf(0,e->p[2]-b->floor)))/800;
 float travel=e->water==1?0:65;
 // Continuous stream, with a narrower highlight and a broken tail.
 for(int pass=0;pass<2;pass++){
  float strip[34][3],uv[34][2]={{0}};
  vec3_t across;CrossProduct(forward,upVec,across);
  for(int k=0;k<=16;k++){
   float u=k/16.f,t=u*fminf(now,duration),jitter=sinf(35*t-14*now)*(.35f+u*.6f);
   vec3_t p;VectorMA(e->p,travel*t,axis,p);p[2]+=t*(speed-400*t);
   if(e->water==1){p[1]+=16*t;p[0]-=21*t*t;}
   VectorMA(p,jitter,across,p);
   float w=(pass?.32f:1.08f)*(1.2f-.7f*u);
   VectorMA(p,w,across,strip[2*k]);VectorMA(p,-w,across,strip[2*k+1]);
  }
  glBindTexture(GL_TEXTURE_2D,white14);glColor4f(.62f*l,.84f*l,l,alpha*(pass?.59f:.32f));
  glVertexPointer(3,GL_FLOAT,0,strip);glTexCoordPointer(2,GL_FLOAT,0,uv);glDrawArrays(GL_TRIANGLE_STRIP,0,34);
 }
 for(int j=0;j<3;j++){
  int count=0;
  for(int k=0;k<9;k++){
   float t=duration*fmodf((k+.37f*j)/9.f+now/duration,1);
   if(t>now)continue;
   float phase=k*7.4f+3*j+now*5;
   float spread=t*(j==0?4:19);
   vec3_t p;VectorMA(e->p,t*travel,axis,p);
   if(e->water==1){p[1]+=16*t;p[0]-=21*t*t;}
   p[0]+=spread*sinf(phase);p[1]+=spread*cosf(phase);
   p[2]+=t*(speed-400*t);
   VectorCopy(p,points[count]);sizes[count++]=j==0?3.f+6*t:.62f+1.1f*t;
  }
  if(count){
   glColor4f(.67f*l,.83f*l,l,alpha*(j==0?.54f:.9f));
   sprayBatch13(points,sizes,count,j==0&&mist14?mist14:glow11);
  }
 }
 if(now>=duration){
  for(int j=0;j<9;j++){
   float t=fmodf(now*3+j*.31f,1);
   vec3_t p;VectorMA(e->p,duration*travel,axis,p);
   if(e->water==1){p[1]+=16*duration;p[0]-=21*duration*duration;}
   p[0]+=t*14*cosf(4*j);p[1]+=t*14*sinf(4*j);p[2]=b->floor+22*t*(1-t);
   VectorCopy(p,points[j]);sizes[j]=2+4*t;
  }
  glColor4f(.66f*l,.82f*l,l,.37f*alpha);sprayBatch13(points,sizes,9,mist14?mist14:glow11);
 }
}
static void smoke37(const float*o,float t,const float*rgb,const unsigned char*color){
 if(t>=.6f)return;
 vec3_t p[1];VectorCopy(o,p[0]);p[0][2]+=t*(30+50*t);
 float size=10+.6f*t;
 glColor4f(rgb[0]*color[0]/255.f,rgb[1]*color[1]/255.f,rgb[2]*color[2]/255.f,color[3]*(1-t/.6f)/255.f);
 sprayBatch13(p,&size,1,mist14?mist14:glow11);
}
static void burning37(const Break14*e,float t){
 if(t>=1)return;
 vec3_t p[7];float size[7];int n=0;
 unsigned seed=e->serial;
 for(int i=0;i<7;i++){
  float life=i<4?.6f+.2f*rand14(&seed):.8f+.2f*rand14(&seed);
  float v=(i<4?450:600)*rand14(&seed);
  VectorMA(e->p,t*v,e->dir,p[n]);
  for(int k=0;k<2;k++)p[n][k]+=t*(600*rand14(&seed)-300);
  p[n][2]+=t*(120-300*t);
  if(t<life){size[n]=(i<4?12:8)*(1-t/life);n++;}
 }
 if(!n)return;
 glColor4f(.33f,.29f,.25f,.55f*(1-t));sprayBatch13(p,size,n,mist14?mist14:glow11);
 glBlendFunc(GL_SRC_ALPHA,GL_ONE);glColor4f(1,.7f,.36f,1-t);
 sprayBatch13(p,size,n,fire37?fire37:glow11);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
}
#include "spark011.h"
static void props14(void){
 for(int i=0;i<MAX_BREAK14;i++){
  Break14 *e=breaks14+i;if(e->life<=0)continue;
  vec3_t d;VectorSubtract(e->p,eye,d);
  if(!visibleSphere(d,125)||DotProduct(d,d)>950*950)continue;
  Burst14 *b=burst14+i;
  int age=(e->water?3000:e->mat==PROP_CAN?5000:1600)-e->life;
  if(e->size==211&&(e->mat==PROP_WHITE||e->mat==PROP_SPARK)){sparks011(e,age);continue;}
  if(b->serial!=e->serial)start14(b,e);
  if(e->tinted37){smoke37(e->p,age*.001f,b->rgb,e->rgba37);continue;}
  if(e->debris37){
   static const unsigned char gray[]={170,170,170,200};
   if(e->surface37==255)burning37(e,age*.001f);
   else for(int j=0;j<b->count;j+=5)smoke37(b->chip[j].start,age*.001f,b->rgb,gray);
  }
  if(e->water)water14(b,e,age);
  else if(e->mat==PROP_SMOKE||e->mat==PROP_DUST||e->mat==PROP_FOAM){
   vec3_t p[9];float sz[9],t=age*.001f;
   for(int j=0;j<9;j++){
    VectorCopy(e->p,p[j]);float r=t*(j+3);
    p[j][0]+=r*sinf(8*j+t);p[j][1]+=r*cosf(8*j+t);p[j][2]+=t*(j+2)*(e->mat==PROP_FOAM?1.7f:3.5f);
    sz[j]=3.5f+r;
   }
   float c=e->mat==PROP_FOAM?.95f:e->mat==PROP_DUST?.64f:.37f;
   glColor4f(c,c,c,.36f*e->life/1600.f);sprayBatch13(p,sz,9,mist14?mist14:glow11);
  }
  else if(age-b->age<=300||e->mat==32){update14(b,age);chips14(b,e);}
 }
}
