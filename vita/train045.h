static void train045(const char*m){
 startMission(m,2);syncScene(0,0);
 if(!strcmp(m,"tsr1")){extern void checkRide045(void);checkRide045();return;}
 extern const char*style045(int);int counts[256]={0};for(int a=0;a<nstyles32;a++){dface46_t*f=(dface46_t*)PTR(6)+styled32[a];for(int i=0;i<4&&f->styles[i]<255;i++)counts[f->styles[i]]++;}for(int i=0;i<255;i++)if(counts[i])Com_Printf("STYLE045 %d count=%d %s\n",i,counts[i],style045(i));
 for(int n=0;n<700;n++){
  advance(100,scene.yaw,scene.pitch,0,0,0,0,0,0);if(strcasecmp(MAP,scene.path))break;syncScene(100,0);
  if(n>40&&!scene.remote&&!cinematicActive())break;
  updateLight32(0);
  if(n%50&&n!=2&&n!=15&&n!=30&&n!=285&&n!=290){if(trn.built){gpuWorld();glFinish();}continue;}
  gpuWorld();actors();glFinish();assert(!glGetError());
  char path[64];snprintf(path,sizeof path,"frame%03d.rgba",n);capture11(path);
  Com_Printf("FRAME045 %d eye %.1f %.1f %.1f draws %d tris %d styles %d\n",n,eye[0],eye[1],eye[2],gpuDraws,gpuTris,nstyles32);
 } 
 Com_Printf("CHECK045 %s swaps=%d uploads=%d patches=%d land=%d images=%d\n",m,swaps045,uploads045,patches045,trn.built,count045);
 assert(swaps045>10&&!uploads045);
 if(!strcmp(m,"trn1"))assert(trn.built&&count045==6);
}
