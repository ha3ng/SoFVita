#ifdef GLTEST
int thrown38;
static void knife38(void){
 for(int k=0;k<10;k++){
  startMission("tsr1",2);
  for(int i=0;i<120&&!cinematicActive();i++)advance(17,90,0,0,0,0,0,0,0);
  skipCinema();
  for(int i=0;i<120;i++)advance(17,90,0,0,0,0,0,0,0);
  equip18(1);
  for(int i=0;i<100+k;i++)advance(17,90,0,0,0,0,0,0,0);
  int ms=(int[]){16,17,33,50,17,17,17,100,33,16}[k];
  int duration=(int[]){16,85,132,250,1020,1700,2550,1400,990,96}[k];
  int ammo=scene.ammo,gun=scene.gun;
  thrown38=0;
  int was=0;
  for(int t=0;t<duration+2200;t+=ms){
   int up=t<duration&&k%3!=1,left=t<duration&&(k%3==1||(k%3==2&&t>=ms));
   int cmd=attack38(scene.gun,up,left,0,was);was=up||left;
   advance(ms,90,10,0,0,0,cmd,0,0);
  }
  int first=thrown38;
  for(int i=0;i<130;i++)advance(17,90,10,0,0,0,attack38(scene.gun,0,!i,0,i==1),0,0);
  if(gun!=1||first!=1||thrown38!=2||attack38(3,0,1,0,0)||attack38(3,1,0,0,1)!=2)fatal("knife throw count");
  Com_Printf("KNIFE38 %d gun=%d ms=%d held=%d first=%d second=%d ammo=%d->%d\n",k,gun,ms,duration,first,thrown38-first,ammo,scene.ammo);
 }
}
#endif
