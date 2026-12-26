#ifdef GLTEST
static void panel36(const char*path){
 VectorSet(eye,917,674,-155);yaw=-44;pitch=9;zoom=1;
 gpuWorld();glFinish();assert(!glGetError());capture11(path);
}
static void soda36(void){
 extern void fire36(float*,float*,int);
 startMission("tsr1",2);syncScene(17,0);primeIntro20();skipCinema();syncScene(17,0);
 assert(blue011&&flare011&&lit011);
 int indices[]={2685,2696,2688,2693};
 float points[][3]={{999,661,-158},{999,661,-190},{927,585,-158},{927,585,-190}};
 float dirs[][3]={{0,-1,0},{1,0,0}};
 panel36("intact.rgba");assert(details012==0);
 postEnabled=1;panel36("detail.rgba");assert(details012>0);
 Com_Printf("DETAIL012 surfaces=%d\n",details012);postEnabled=0;
 for(int i=0;i<4;i++){
  int k=indices[i];assert(!damage36(k));
  fire36(points[i],dirs[i/2],i%2);
  Com_Printf("HIT36 %d tex=%d variant=%s\n",k,damage36(k),SV_Variant36(SV_Image36(k))?SV_Variant36(SV_Image36(k)):"-");
  assert(damage36(k)&&!damage36(4319));
  panel36((const char*[]){"top.rgba","front.rgba","side.rgba","both.rgba"}[i]);
 }
 FILE*out=tmpfile();assert(out&&storeMission(out));rewind(out);
 assert(restoreMission(out));fclose(out);syncScene(0,0);
 for(int i=0;i<4;i++)assert(damage36(indices[i]));
 panel36("saved.rgba");
 extern void camera20(float*);
 float cam[]={966,677,-159};
 camera20(cam);
 int cans=0,arc=0,blue=0;
 for(int i=0;i<65;i++){
  advance(100,90,0,0,0,0,0,0,0);syncScene(100,0);
  if(i%4==0&&!cans)fire36(points[0],dirs[0],0);
  for(int j=0;j<32;j++)if(trails27[j].life>0&&trails27[j].bolt==2)arc=1;
  for(int j=0;j<MAX_BREAK14;j++)if(breaks14[j].mat==PROP_WHITE&&breaks14[j].life>0)blue=breaks14[j].count;
  for(int j=0;j<MAX_BREAK14;j++)if(breaks14[j].mat==PROP_CAN&&breaks14[j].life>0){
   assert(breaks14[j].count>=2&&breaks14[j].count<=4);cans=breaks14[j].count;
  }
  yaw=-66;pitch=5;gpuWorld();actors();glFinish();assert(!glGetError());
  if(cans&&getenv("DATA014"))for(int j=0;j<MAX_BREAK14;j++)if(breaks14[j].mat==PROP_CAN&&breaks14[j].life>0){
   Chip14*c=burst14[j].chip;Com_Printf("CAN014 %d %.1f %.1f %.1f spin=%.2f yaw=%.2f rest=%d\n",i,c->p[0],c->p[1],c->p[2],c->spin,c->yaw011,c->asleep);
  }
  if(cans&&i<35){char file[48];snprintf(file,sizeof file,"can-%d.rgba",i);capture11(file);}
 }
 Com_Printf("BURST36 cans=%d arc=%d\n",cans,arc);
 Com_Printf("SPARK011 particles=%d\n",blue);assert(cans&&arc&&blue>=8&&blue<=15);camera20(NULL);
 startMission("tsr1",2);syncScene(0,0);
 for(int i=0;i<4;i++)assert(!damage36(indices[i]));
 Com_Printf("PASS36 four panels, unaffected neighbor, restore and restart\n");
}
#endif
#ifdef GLTEST
static void mapTest36(const char*name){
 extern int damageTest36(int);
 startMission(name,2);syncScene(17,0);
 texinfo_t*t=PTR(5);int total=0,panels=0;
 for(int i=0;i<COUNT(5,texinfo_t);i++){
  int n=0;
  for(int j=0;j<8;j++)if(damageTest36(i)){
   assert(damage36(i)&&SV_Variant36(SV_Image36(i)));
   Com_Printf("STAGE36 %d %.32s %s\n",i,t[i].texture,SV_Variant36(SV_Image36(i)));
   n++;total++;
  }
  if(n)panels++;
 }
 gpuWorld();actors();glFinish();assert(!glGetError());
 Com_Printf("MAP36 %s surfaces=%d stages=%d\n",name,panels,total);
}
#endif
