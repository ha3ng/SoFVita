static void check046(void){
 extern void subway046(int);
 startMission("tsr1",2);syncScene(0,0);
 for(int n=0;n<700;n++){
  advance(100,scene.yaw,scene.pitch,0,0,0,0,0,0);
  if(n>30&&!cinematicActive()&&!scene.remote)break;
 }
 extern void checkRecipient046(void);checkRecipient046();
 for(int n=0;n<=340;n++){
  subway046(n);
  advance(100,scene.yaw,scene.pitch,0,0,0,0,0,0);
  short samples[1024];for(int k=0;k<10;k++)mixBlock(samples);
 }
}
