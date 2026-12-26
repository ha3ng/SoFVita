#ifdef GLTEST
extern void stageSam26(void);
extern int use26(const char*target);
extern void sample26(int);
static void test26(const char*m){
 const char*target=getenv("TARGET26");
 int render=getenv("DRAW26")!=NULL;
 if(getenv("DEBUG26"))put("g6b_debug","1");
 startMission(m,2);
 extern int track38(int,int,float*);
 int story=getenv("STORY38")!=NULL,requested=story?atoi(getenv("STORY38")):0;
 if(story)track38(-1,0,scene.eye);
 extern void audioCheck32(int);
 int audioTest=getenv("AUDIO32")!=NULL;
 if(audioTest)audioCheck32(1);
 int n=0,entry=0,exit=0,trigger=0,views=0;
 int audit=getenv("REEL32")!=NULL,shots=0,oldFade=0,oldShake=0,last=-60;
 if(audit)sample26(-1);
 if(getenv("GL42")){extern void view42(int);view42(-1);}
 for(;n<2400;n++){
  if(mission15||strcasecmp(sv.name,m))break;
  int active=cinematicActive();
  if(story)track38(n,0,scene.eye);
  if(getenv("NEAR38")){float p[3];if(sscanf(getenv("NEAR38"),"%f %f %f",p,p+1,p+2)==3)VectorCopy(p,scene.eye);}
  if(story&&requested&&!trigger&&(getenv("EARLY38")||(!active&&n>=30))){
   trigger=track38(n,requested,scene.eye);if(!trigger)break;
   track38(n,0,scene.eye);
  }
  if(!story&&!active&&!trigger&&n>=30){
   if(!target||!*target)break;
   if(!strcmp(m,"ger1")&&!strcmp(target,"endlev")){
    use26("t59");
    for(int k=0;k<250;k++)advance(100,scene.yaw,scene.pitch,0,0,0,0,0,0);
   }
   if(!strcmp(m,"tut1")&&getenv("STAGE26"))stageSam26();
   trigger=use26(target);if(!trigger)break;
  }
  if(getenv("STAGE26")&&!strcmp(m,"tut1")&&(n==180||n==230))use26("t22");
  if(getenv("CINE42"))Com_Printf("C42 %d %d %d\n",n,active,scene.remote);
  advance(100,scene.yaw,scene.pitch,0,0,0,0,0,0);
  if(getenv("CINE42")){
   for(int j=0;j<4;j++)if(credit16[j].path[0]&&credit16[j].age<=.1f)Com_Printf("ART42 %s\n",credit16[j].path);
   if(getenv("GL42")){extern void view42(int);view42(n);}
  }
  if(audioTest)audioCheck32(0);
  if(!trigger)entry+=!!cinematicActive();else exit+=!!cinematicActive();
  if(getenv("CLIP26")&&exit&&!cinematicActive())break;
  if(scene.remote)views++;
  if(audit){
   int fade=scene.blend[3]>.01f,shake=shake32()>0,newfx=0;
   for(int j=0;j<24;j++)if(effects16[j].id&&!effects16[j].age)newfx=1;
   if(fade!=oldFade||shake!=oldShake||newfx||active!=cinematicActive())Com_Printf("CUE32 %d %d %d %d %d\n",n,cinematicActive(),fade,shake,newfx);
   if((!target||!*target||trigger)&&shots<16&&(n==0||active!=cinematicActive()||(n-last>=4&&((fade&&!oldFade)||(shake&&!oldShake)||newfx))||(cinematicActive()&&n-last>=65)||(trigger&&!shots))){
    sample26(n);last=n;shots++;
   }
   oldFade=fade;oldShake=shake;
  }else if(render&&(n%20==0||active!=cinematicActive()))sample26(n);
  if(n%100==0)Com_Printf("TICK26 %d remote=%d active=%d hp=%d tags=%u\n",n,scene.remote,cinematicActive(),scene.hp,(unsigned)used);
 }
 Com_Printf("DONE26 %s map=%s page=%d dest=%s ticks=%d intro=%d outro=%d camera=%d trigger=%d hp=%d tags=%u\n",m,sv.name,mission15,*destination15?destination15:"-",n,entry,exit,views,trigger,scene.hp,(unsigned)used);
}
#endif
