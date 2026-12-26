// SPDX-License-Identifier: GPL-2.0-or-later
#include "events16.h"
#include "bridge14.h"
static void trail27(const float*,const float*,int);
#include "impact38.h"
#include "vending36.h"
// Advance the hand before dispatching an item use. The game still owns
// inventory, aim, spawn, sound, physics and fuse. Placement has no wind-up.
enum { RELEASE014=200, END014=600 };
static int pending014,delay014,wait014,duration014;
static void clearThrow014(void){pending014=delay014=wait014=scene.throwMs18=0;}
Effect11 fx11[FX_CAP];
int fired11,stats11[7];
void VitaEffect(int kind,const float*p,const float*dir,int value){
 if(!p||skipping||sv.state!=ss_game||kind<1||kind>VFX_SURFACE38)return;
 if(kind==VFX_SURFACE38){surface38(p,value);return;}
 if(kind==VFX_IMPACT&&value==39)vendingHit36(p,dir);
 if(kind==VFX_THROW18){
  scene.throwMs18=pending014?RELEASE014:1;
  pending014=delay014=wait014=0;return;
 }
 if(kind==VFX_FLASH18){
  point012(p,"weapons/flshgren/flshexp.wav",.6f*audible38(p));
  vec3_t d;VectorSubtract(p,scene.eye,d);
  Com_Printf("FLASH18 dist=%.1f xyz=%.1f %.1f %.1f\n",VectorLength(d),p[0],p[1],p[2]);
 }
 if(kind==VFX_CHIPS||kind==VFX_EFT){propEvent14(kind,p,dir,value);return;}
 static unsigned muzzle,puff,mark,seq27;
 int slot,ms;
 switch(kind){
 case VFX_FLASH18:slot=1+muzzle++%3;ms=565;break;
 case VFX_PLAYER:slot=0;ms=value==11?1250:value==3||value==4?2050:850;fired11=value;break;
 case VFX_MUZZLE:case VFX_BLAST:slot=1+muzzle++%3;ms=kind==VFX_BLAST?(value==-373?165:value>=256||value==-371||value==-372?500:220):400;break;
 case VFX_FLESH:slot=4+puff++%4;ms=700;break;
 default:slot=8+mark++%(FX_CAP-8);ms=kind==VFX_SPLAT?11000:5500;break;
 }
 Effect11*e=fx11+slot;*e=(Effect11){.seed27=++seq27,.kind=kind,.value=value,.life=ms,.duration=ms};VectorCopy(p,e->p);
 if(kind==VFX_MUZZLE){
  e->shooter21=value>>8;e->value=value&255;
  shotSound21(e->value,p);
 }
 if(dir){VectorCopy(dir,e->dir);VectorNormalize(e->dir);}
 if(kind==VFX_PLAYER)VectorMA(e->p,18,e->dir,e->p);
 if(kind<=VFX_BLAST)stats11[kind]++;
}
