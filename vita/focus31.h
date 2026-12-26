#ifdef GLTEST
extern void inspect31(const char*);
void view31(const char*m,int ent,int id,const float*pos,int sample){
 float best=-1;
 vec3_t center;VectorCopy(pos,center);
 const char*name=effectName16(id);
 center[2]+=strstr(name,"rain")||strstr(name,"drip")||strstr(name,"debris")?-44:12;
 for(int i=0;i<8;i++){
  float a=i*.78539816f;vec3_t to={center[0]-140*cosf(a),center[1]-140*sinf(a),center[2]+8};
  trace_t hit=ray(center,to);if(hit.fraction<=best)continue;
  best=hit.fraction;yaw=i*45;pitch=3;
  for(int j=0;j<3;j++)eye[j]=center[j]+.85f*best*(to[j]-center[j]);
 }
 if(best<=0){VectorCopy(pos,eye);eye[0]-=90;yaw=pitch=0;}
 zoom=1;scene.remote=1;fastMode=postEnabled=0;
 for(int t=0;t<2;t++){
  for(int j=0;j<MAX_FX16;j++)if(effects16[j].id)effects16[j].age=t?345:165;
  gpuWorld();actors();shot31(m,sample*2+20+t);
  Com_Printf("FOCUS31 %s %d %s %d %d %.2f\n",m,ent,name,sample*2+20+t,drawn16,best);
 }
}
#endif
