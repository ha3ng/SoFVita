#ifdef GLTEST
static void turn037(void){
 extern void visit034(float*,int);
 extern int bypass037,measure037;extern unsigned batch037[2],calls037;
 extern unsigned frozenHits037,frozenMiss037,frozenVerts037;
 FILE *f=fopen(getenv("ROUTE037"),"r");assert(f);
 startMission("tsr1",2);syncScene(0,0);primeIntro20();skipCinema();
 vec3_t pos;int n=0;
 while(fscanf(f,"%f,%f,%f",pos,pos+1,pos+2)==3){
  visit034(pos,0);
  for(int j=0;j<20;j++){
   if(j==10)visit034(pos,1);
   advance(100,90,0,0,0,0,0,0,0);
  }
  n++;
 }
 fclose(f);assert(n==68);
 for(int i=0;i<70;i++)advance(100,90,0,0,0,0,0,0,0);
 static byte ref[960*544*4],out[960*544*4];
 unsigned times[2]={0};int frames=0,images=0;
 for(int j=0;j<48;j++){
  if(j%6==0){advance(100,90,0,0,0,0,0,0,0);syncScene(17,0);}
  yaw=180+7.5f*j;pitch=15;zoom=1;
  int capture=j%4==0;
  for(int pass=0;pass<2;pass++){
   bypass037=pass^(j&1);measure037=pass&&!capture;
   gpuWorld();if(!capture)glViewport(0,0,16,9);
   render013=(Render013){0};buildTime013=0;liveActors();
   times[bypass037]+=buildTime013;
   if(capture)glReadPixels(0,0,960,544,GL_RGBA,GL_UNSIGNED_BYTE,pass?out:ref);
   glFinish();assert(!glGetError());
  }
  if(capture){assert(!memcmp(ref,out,sizeof ref));images++;}
  frames++;
 }
 printf("TURN037 frames=%d matched=%d hits=%u miss=%u verts=%u build_us=%u -> %u\n",frames,images,frozenHits037,frozenMiss037,frozenVerts037,times[1],times[0]);fflush(stdout);
 printf("BATCH037 corpses=%u repeats=32 prepare_us=%u -> %u\n",calls037,batch037[1],batch037[0]);fflush(stdout);
 assert(calls037&&frozenHits037&&frozenVerts037);
}
#endif
