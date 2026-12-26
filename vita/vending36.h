// SPDX-License-Identifier: GPL-2.0-or-later
// Vending material 39 uses its own cooldown, independent of texture stages.
typedef struct {vec3_t p,n;int life,next;} Vend36;
static struct {Vend36 fx[8];unsigned seed,cursor;int wait,cans;} vending36;
static unsigned roll36(unsigned n){
 vending36.seed=vending36.seed*1664525u+1013904223u;
 return (vending36.seed>>8)%n;
}
static void vendingHit36(const float*p,const float*n){
 if(!n||vending36.wait||vending36.cans)return;
 vending36.wait=300;
 Vend36*v=&vending36.fx[vending36.cursor++%8];
 VectorMA(p,5,n,v->p);VectorCopy(n,v->n);
 v->life=4000+roll36(4001);v->next=1000;
 queueFX16(ei("environ/wallspark"),p,n,1);
 if(roll36(20)<5){
  propEvent14(VFX_CHIPS,v->p,n,PROP_CAN|((2+roll36(3))<<8)|(50<<16));
  vending36.cans=3000;
 }
 if(roll36(20)<5)propEvent14(VFX_CHIPS,v->p,n,PROP_SPARK|((4+roll36(7))<<8)|(211<<16));
#ifdef GLTEST
 Com_Printf("VEND36 life=%d cans=%d\n",v->life,vending36.cans);
#endif
}
static void vendingTick36(int ms){
 vending36.wait=vending36.wait>ms?vending36.wait-ms:0;
 vending36.cans=vending36.cans>ms?vending36.cans-ms:0;
 for(int i=0;i<8;i++){
  Vend36*v=&vending36.fx[i];if(v->life<=0)continue;
  v->life-=ms;v->next-=ms;
  if(v->life<=0||v->next>0)continue;
  v->next=300+roll36(1401);

  if(roll36(2)){
   vec3_t tangent,a,b,axis;VectorCopy(v->n,axis);
   if(VectorNormalize(axis)>0)PerpendicularVector(tangent,axis);else VectorSet(tangent,1,0,0);
   VectorMA(v->p,-(10.f+roll36(6)),tangent,a);VectorMA(v->p,10.f+roll36(6),tangent,b);
   VectorMA(a,4+.001f*roll36(4001),axis,a);VectorMA(b,4+.001f*roll36(4001),axis,b);
   trail27(a,b,2);
  }else{
   propEvent14(VFX_CHIPS,v->p,v->n,PROP_WHITE|((8+roll36(8))<<8)|(211<<16));
   electric38(v->p);
  }
 }
}
