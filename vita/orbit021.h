// SPDX-License-Identifier: GPL-2.0-or-later
// Only the presentation camera orbits. Never send its angles as player input.
static float orbitRay021(edict_t*p,vec3_t focus,float theta,float elevation,vec3_t out){
 vec3_t low={-8,-8,-8},high={8,8,8},end;
 float reach=105*cosf(elevation);
 VectorSet(end,focus[0]+reach*cosf(theta),focus[1]+reach*sinf(theta),focus[2]+105*sinf(elevation));
 sof_trace_t tr;trace(focus,low,high,end,p,MASK_SOLID,&tr);
 float fraction=tr.startsolid||tr.allsolid?0:tr.fraction;
 for(int j=0;j<3;j++)out[j]=focus[j]+fraction*(end[j]-focus[j]);
 return fraction;
}
static void orbit021(edict_t*p,int dead){
 static unsigned gen;
 static int start=-1;
 static float base,radius,lifting;
 static int last;
 static vec3_t anchor;
 if(gen!=generation15){gen=generation15;start=-1;}
 if(!dead){start=-1;return;}
 int now=frame*100+elapsed;
 vec3_t center;VectorCopy(p->s.origin,center);
 // Dead movement updates the hull height at 10 Hz. Follow its support instead.
 vec3_t down,zero={0};VectorCopy(center,down);down[2]-=48;
 sof_trace_t floorHit;trace(center,zero,zero,down,p,MASK_SOLID,&floorHit);
 if(!floorHit.startsolid&&floorHit.fraction<1)center[2]=floorHit.endpos[2]+26;
 if(start<0||now<last){
  VectorCopy(center,anchor);last=now;radius=1;lifting=0;
  start=now;float savedYaw=scene.yaw;
  float best=-1;
  for(int i=0;i<12;i++){
   float a=savedYaw*.017453293f+1.05f+i*.5235988f;
   vec3_t tmp;
   float score=orbitRay021(p,center,a,.49f,tmp)+.55f*orbitRay021(p,center,a+.78f,.56f,tmp);
   if(score>best){best=score;base=a;}
  }
 }
 float dt=(now-last)*.001f;last=now;
 for(int i=0;i<3;i++){
  float delta=center[i]-anchor[i];
  if(fabsf(delta)>.25f)anchor[i]+=delta*(1-expf(-12*dt));
  center[i]=anchor[i];
 }
 float t=(now-start)*.001f,theta=base+.63f*t;
 center[2]-=9*fminf(1,t*.6f);
 float elevation=.49f+.16f*fminf(t*.5f,1);
 float space=orbitRay021(p,center,theta,elevation,scene.eye);
 float target=0;
 if(space<.72f){
  float lift=(.72f-space)*1.38f;vec3_t high;
  if(orbitRay021(p,center,theta,elevation+lift,high)>space)target=lift;
 }
 lifting+=(target-lifting)*(1-expf(-7*dt));
 if(lifting>.0001f){elevation+=lifting;space=orbitRay021(p,center,theta,elevation,scene.eye);}
 radius=fminf(space,radius+dt*1.8f);
 if(space>radius)for(int i=0;i<3;i++)scene.eye[i]=center[i]+(scene.eye[i]-center[i])*radius/space;
#ifdef GLTEST
 if(getenv("CORPSE021"))Com_Printf("CAM022 %d %.4f %.4f %.4f\n",now,anchor[2],scene.eye[2],radius);
#endif
 scene.yaw=theta*57.29578f+180;scene.pitch=elevation*57.29578f;
}
