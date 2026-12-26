static void fixtureTest14(void){
 extern void fixturePosition14(int);
 for(int n=0;n<3;n++){
  startMission("tsr1",2);
  for(int i=0;i<120&&!cinematicActive();i++)advance(17,90,0,0,0,0,0,0,0);
  skipCinema();fixturePosition14(n);
  unsigned prev=serial14;int water=0,chips=0,first=-1;
  for(int i=0;i<360;i++){
   advance(17,(float[]){0,180,-90}[n],(float[]){52,19,21}[n],0,0,0,i>=65&&i%39==26&&first<0,0,0);
   if(fired11)Com_Printf("TEST14 n=%d shot=%d eye=%.0f %.0f %.0f yaw=%.0f pitch=%.0f\n",n,i,scene.eye[0],scene.eye[1],scene.eye[2],scene.yaw,scene.pitch);
   if(i==64){syncScene(17,0);gpuWorld();actors();char file[50];snprintf(file,50,"before14-%d.rgba",n);capture11(file);}
   if(serial14!=prev){
    prev=serial14;
    for(int k=0;k<MAX_BREAK14;k++)if(breaks14[k].life>0){
     if(breaks14[k].water){water=1;if(first<0)first=i;}else chips=1;
    }
   }
   if(first>=0 && (i-first==11||i-first==38||i-first==22)){
    syncScene(17,0);gpuWorld();actors();
    if(i-first==11||i-first==38){
     char file[50];snprintf(file,50,"break14-%d-%d.rgba",n,i-first);capture11(file);
    }
   }
   if(first>=0&&i-first>40)break;
  }
  Com_Printf("RESULT14 n=%d water=%d chips=%d GL=%x\n",n,water,chips,glGetError());
 }
}
