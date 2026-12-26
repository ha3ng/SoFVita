static void render38(void){
 extern void send38(int,float*);
 startMission("tsr1",2);syncScene(0,0);primeIntro20();skipCinema();syncScene(0,0);
 assert(dirt38&&streak38&&mist14&&fire37&&explode37);
 short block[1024];
 cutAudio13=1;mixBlock(block);
 for(int i=0;i<16;i++)voice27("ambient/gen/electric/spark1.wav",.1f,0,0,0,0);
 mixBlock(block);
 int occupied=0;for(int i=0;i<16;i++)occupied+=!!voices[i].n;
 assert(occupied==16);
 float p[]={999,661,-158};
 VectorSet(scene.eye,917,674,-155);
 for(int j=0;j<3;j++){
  int type=(int[]){44,26,52}[j];
  send38(type,p);mixBlock(block);
  if(!j){
   int heard=0;for(int i=0;i<16;i++)if(voices[i].n&&voices[i].priority==1&&!strcasecmp(bank[voices[i].id].name,"sound/weapons/c4/c4exp.wav"))heard++;
   assert(heard==1);Com_Printf("MIX38 busy=%d blast=%d\n",occupied,heard);
  }
  int count=0;
  for(int k=0;k<12;k++)if(storyFx38[k].type==type)count++;
  assert(count);
  for(int step=0;step<7;step++){
   for(int k=0;k<12;k++)if(storyFx38[k].type)storyFx38[k].age=step*110;
   VectorCopy(scene.eye,eye);yaw=-10;pitch=2;zoom=1;
   gpuWorld();actors();glFinish();assert(glGetError()==GL_NO_ERROR);
  }
  memset(storyFx38,0,sizeof storyFx38);
 }
 Com_Printf("RENDER38 OK\n");
}
static void supply38(void){
 extern int utility38(int),inventory28(int,int);
 startMission("tsr1",2);syncScene(0,0);primeIntro20();skipCinema();
 for(int i=0;i<120;i++)advance(17,90,0,0,0,0,0,0,0);
 for(int k=0;k<2;k++){
  int item=utility38(k);
  if(!inventory28(item,0))inventory28(item,k?100:2);
  for(int j=0;j<12&&scene.item!=item;j++)
   for(int i=0;i<45;i++)advance(17,90,0,0,0,0,0,0,!i?4:0);
  assert(scene.item==item);
  for(int step=0;step<=k;step++){
   for(int i=0;i<50;i++)advance(17,90,0,0,0,0,0,0,!i?5:0);
   syncScene(17,0);gpuWorld();actors();screenFX16();glFinish();assert(!glGetError());
   Com_Printf("UTILITY38 item=%d hp=%d night=%d\n",item,scene.hp,!!scene.goggles);
   if(k)assert(!!scene.goggles==!step);else assert(scene.hp==85);
  }
 }
}
static void impactTest38(void){
 extern void fire36(float*,float*,int),slash38(float*,float*);
 extern int hitProp14(const char*,float*);
 startMission("tsr1",2);syncScene(0,0);primeIntro20();skipCinema();syncScene(0,0);
 float p[]={999,661,-158},dir[]={0,-1,0};
 short block[1024];
 for(int test=0;test<3;test++){
  advance(100,90,0,0,0,0,0,0,0);
  cutAudio13=1;mixBlock(block);memset(fx11,0,sizeof fx11);
  VectorCopy(p,scene.eye);
  if(test==0)fire36(p,dir,0);
  else if(test==1){
   trace_t tr=ray(p,(float[]){999,540,-158});assert(tr.fraction<1);
   float q[3];VectorMA(tr.endpos,-12,dir,q);slash38(q,dir);
  }else assert(hitProp14("misc_generic_comp_monitor",scene.eye)>0);
  int slash=0,hole=0,playing=0,peak=0;
  for(int j=8;j<FX_CAP;j++)if(fx11[j].kind==VFX_IMPACT){
   if(fx11[j].value==384)slash++;else hole++;
  }
  for(int k=0;k<8;k++){
   gate26=0;mixBlock(block);
   for(int j=0;j<1024;j++)if(abs(block[j])>peak)peak=abs(block[j]);
   for(int j=0;j<16;j++)if(voices[j].n&&voices[j].gain>0){
    const char*n=bank[voices[j].id].name;
    if(!strncasecmp(n,"sound/impact/",13))playing=1;
   }
  }
  Com_Printf("IMPACT38 test=%d slash=%d bullet=%d playing=%d peak=%d\n",test,slash,hole,playing,peak);
  assert(playing&&peak>0);
  if(!test)assert(hole&&!slash&&damage36(2685));
  if(test==1)assert(!hole&&slash&&sprite13("textures/sprites/slash"));
 }
}
