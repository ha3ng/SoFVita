// SPDX-License-Identifier: GPL-2.0-or-later
typedef struct {vec3_t p;int hp,wait,flash,fall,walk;} Guard;
typedef struct {
 int hp,ammo,stock,knife,delay,reload,hit,hurt,tick,n,power;
 Guard enemy[4];
} Battle;
static Battle fight;
static unsigned poseEpoch;
static int cue=-1;
static int alive(void){
 int n=0;for(int i=0;i<fight.n;i++)n+=fight.enemy[i].hp>0;return n;
}
static trace_t ray(const float *a,const float *b){
 vec3_t zeroes={0};return CM_BoxTrace(a,b,zeroes,zeroes,0,MASK_SHOT);
}
static int floorAt(float x,float y,float z,float *p){
 vec3_t a={x,y,z+22},b={x,y,z-168},lo={-10,-10,0},hi={10,10,63};
 trace_t tr=CM_BoxTrace(a,b,lo,hi,0,MASK_MONSTERSOLID);
 if(tr.startsolid||tr.allsolid||tr.fraction>=1||tr.plane.normal[2]<.65f)return 0;
 VectorCopy(tr.endpos,p);p[2]+=.25f;return 1;
}
static int dec(int x,int dt){return x>dt?x-dt:0;}
#include "arsenal.h"
#include "zones.h"
static void encounter(int density,int power){
 inventoryStart(&inv);zoom=1;visualKick=0;memset(marks,0,sizeof marks);
 placeSupplies();
 poseEpoch++;fight=(Battle){.hp=100,.ammo=capacity(0),.stock=inv.reserve[ammoType(0)],.power=bound(power,4)};
 const float points[][3]={{-576,1150,16},{-536,1240,16},{-620,1320,16},{-472,1568,-100},{-672,1640,-100},{-576,1080,16}};
 for(int i=0;i<6&&fight.n<1+bound(density,3);i++){
  Guard *e=fight.enemy+fight.n;
  if(!floorAt(points[i][0],points[i][1],points[i][2],e->p))continue;
  e->hp=90;e->wait=2100+fight.n*750;fight.n++;
 }
}
static void battleStep(int dt,int trigger,int swap,int reload){
 Battle *b=&fight;cue=-1;if(!b->hp){visualKick=0;return;}
 b->tick=(b->tick+dt)%60000;b->delay=dec(b->delay,dt);b->hurt=dec(b->hurt,dt);b->hit=dec(b->hit,dt);
 if(!alive()&&inv.zone<2&&b->n>0&&inv.quiet<2000){
  inv.quiet+=dt;if(inv.quiet>=2000&&!advanceZone())inv.zone=2;
 }
 extraCue=-1;weaponStep(dt,trigger,swap,reload);
 for(int i=0;i<b->n;i++){
  Guard *e=b->enemy+i;e->flash=dec(e->flash,dt);
  if(e->hp<=0){e->fall=bound(e->fall+dt,1500);continue;}
  vec3_t from={e->p[0],e->p[1],e->p[2]+51};
  float dx=eye[0]-from[0],dy=eye[1]-from[1],d=hypotf(dx,dy);e->walk=0;
  if(d>900||ray(from,eye).fraction<1)continue;
  if(d>98){
   float step=dt*.047f/d;vec3_t next;
   if(floorAt(from[0]+dx*step,from[1]+dy*step,e->p[2],next)&&fabsf(next[2]-e->p[2])<19){
    vec3_t lo={-10,-10,0},hi={10,10,62};
    trace_t t=CM_BoxTrace(e->p,next,lo,hi,0,MASK_MONSTERSOLID);
    if(!t.startsolid&&t.fraction==1){VectorCopy(next,e->p);e->walk=1;}
   }
  }
  if(!(e->wait=dec(e->wait,dt))){
   e->flash=175;e->wait=2250-b->power*225+i*120;
   int damage=4+2*b->power,shield=bound(damage/2,inv.armor);
   inv.armor-=shield;b->hp=dec(b->hp,damage-shield);b->hurt=180;extraCue=6;if(!b->hp)visualKick=0;
  }
 }
}
