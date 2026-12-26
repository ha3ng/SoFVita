#ifdef GLTEST
void wound20(void*inst,float time){
 glEnableClientState(GL_VERTEX_ARRAY);glEnableClientState(GL_TEXTURE_COORD_ARRAY);
 glEnable(GL_TEXTURE_2D);glTexEnvi(GL_TEXTURE_ENV,GL_TEXTURE_ENV_MODE,GL_MODULATE);
 static int phase23;
 if(!phase23++)VectorSet(modelLight18,.12f,.23f,.35f);
 else VectorSet(modelLight18,.85f,.72f,.55f);
 liveModel(inst,time);assert(!glGetError());
}
static void test20(void){
 extern void camera20(float*),door20(int);
 startMission("tsr1",2);
 syncScene(0,0);
 assert(!scene.remote&&primeIntro20()&&scene.remote&&!primeIntro20());
 syncScene(0,0);gpuWorld();actors();captionDraw16();capture11("intro20.rgba");
 for(int i=0;i<120&&!cinematicActive();i++)advance(17,90,0,0,0,0,0,0,0);
 skipCinema();
 vec3_t cam;
 for(int which=87;which>=86;which--){
 VectorSet(cam,which==87?36:20,which==87?1458:-648,which==87?-132:-352);
 camera20(cam);
 for(int i=0;i<21;i++){
  if(i==1)door20(which);
  for(int step=0;step<5;step++){
   advance(20,0,0,0,0,0,0,0,0);
   for(int n=0;n<scene.doors;n++)if(scene.brush[n].model==which)
    Com_Printf("ANGLE20 %d %.2f\n",which,scene.brush[n].angles[1]);
  }
  syncScene(17,0);yaw=180;pitch=0;gpuWorld();
  int found=0;
  for(int n=0;n<scene.doors;n++)if(scene.brush[n].model==which){
   Com_Printf("GATE20 %d %d yaw=%.2f\n",which,i,scene.brush[n].angles[1]);found++;
  }
  Com_Printf("VISIBLE20 %d count=%d\n",i,found);
  char name[48];snprintf(name,48,"door20-%d-%d.rgba",which,i);capture11(name);
 }
 }
 if(getenv("TEX23")){
  for(int i=0;i<3;i++){
   VectorSet(cam,40+i*8,1236,-126);camera20(cam);advance(17,0,0,0,0,0,0,0,0);syncScene(17,0);yaw=130;pitch=0;
   gpuWorld();actors();if(i==1)capture11(getenv("NOENV23")?"soda-off23.rgba":"soda23.rgba");Com_Printf("SODA23 frame=%d GL=%d\n",i,glGetError());
  }
 }
 vec3_t p,d={0,0,1};VectorMA(eye,86,forward,p);
 if(getenv("EXIT23")){
  for(int n=0;n<3;n++){
   VectorSet(d,1,0,n==0?0:n==1?.45f:-.45f);
   memset(effects16,0,sizeof effects16);probeFX16("environ/gb_exitw",p,d,0);
   Com_Printf("CASE23 n=%d\n",n);
   for(int i=0;i<=12;i++){
    for(int j=0;j<MAX_FX16;j++)effects16[j].age=i*100;
    gpuWorld();combatFX();
   }
  }
  Com_Printf("END23 GL=%d\n",glGetError());return;
 }
 const char*names[]={"gore/bloodcloud","gore/bloodcloud_s","gore/shotgun","gore/stumpblood","gore/mpgsplatter"};
 for(int n=0;n<5;n++){
  memset(effects16,0,sizeof effects16);probeFX16(names[n],p,d,0);
  for(int i=0;i<8;i++){
   for(int j=0;j<MAX_FX16;j++)effects16[j].age=i*100;
   gpuWorld();combatFX();
   if(n==4)for(int k=0;k<128;k++)if(pool18[k].key&&pool18[k].time>.001f)
    Com_Printf("MEAT20 t=%.2f dz=%.2f vz=%.2f az=%.2f\n",pool18[k].time,pool18[k].p[2]-p[2],pool18[k].v[2],pool18[k].a[2]);
  }
 }
 Com_Printf("TEST20 GL=%d\n",glGetError());
}
#endif
#ifdef GLTEST
void checkHead22(void){
 prepareFX();glEnableClientState(GL_VERTEX_ARRAY);glEnableClientState(GL_TEXTURE_COORD_ARRAY);
 glEnable(GL_TEXTURE_2D);
 for(int i=0;i<MAX_BREAK14;i++){
  Break14 *e=breaks14+i;if(!e->life||e->mat!=32)continue;
  Burst14 b;start14(&b,e);
  for(int age=0;age<=1200;age+=100){
   update14(&b,age);budget18=36;parts18=0;chips14(&b,e);
   Com_Printf("HEAD22 size=%d n=%d age=%d drawn=%d dz=%.2f GL=%d\n",e->size,b.count,age,parts18,b.chip[0].p[2]-e->p[2],glGetError());
  }
 }
}
#endif
