// Host-only fixed views. Compare geometry submitted and framebuffer bytes, not emulated FPS.
static void perf25(void){
 extern void camera20(float*),door20(int);
 const char*dir=getenv("PERF25");assert(dir);
 startMission("tsr1",2);
 for(int i=0;i<120&&!cinematicActive();i++)advance(17,90,0,0,0,0,0,0,0);
 skipCinema();
 float cams[][3]={{1534,1329,-170},{1295,1377,-170},{1307,1255,-170},{48,1236,-126},{36,1458,-132},{20,-648,-352}};
 for(int n=0;n<6;n++){
  camera20(cams[n]);
  if(n>=4)door20(n==4?87:86);
  for(int j=0;j<8;j++){
   advance(100,0,0,0,0,0,0,0,0);syncScene(17,0);
   yaw=n>=4?180:45*j+ (n==3?-5:0);pitch=n<3?8:0;
   gpuWorld();actors();
   char path[128];snprintf(path,sizeof path,"%s/%d-%d.rgba",dir,n,j);capture11(path);
   Com_Printf("PERF25 %d %d draws=%d tris=%d env=%d glass=%d verts=%d\n",n,j,gpuDraws,gpuTris,num23-nglass23,nglass23,used23);
  }
 }
 camera20(NULL);
}
