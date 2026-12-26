#ifdef GLTEST
static void press026(int dm,int mode){
 extern void equip27(int),protect026(void);
 for(int pass=0;pass<5;pass++){
  if(dm)beginArena18("dm/nycdm1",0);else{startMission("tsr1",2);primeIntro20();skipCinema();}
  syncScene(17,0);
  int ms=(int[]){17,17,33,33,16}[pass],n=(int[]){1,7,37,4,6}[pass];
  int guns[]={10,6,8,3,2,7,9,4,5,1,11,12};
  for(int k=0;k<12;k++){
   int g=guns[k];
   if(mode==2&&(g==2||g==3||g==4||g==5||g==8))continue;
   protect026();equip27(g);
   for(int j=0;j<2600+pass*23;j+=ms)advance(ms,90,-12,0,0,0,0,0,0);
   int gun=scene.gun,ammo=scene.ammo,before=stats11[1];
   for(int j=0;j<3400;j+=ms)advance(ms,90,-12,0,0,0,(j<n*ms||(pass==4&&j>=1600&&j<1600+n*ms))?mode:0,0,0);
   Com_Printf("PRESS026 dm=%d mode=%d hold=%d id=%d gun=%d hp=%d ammo=%d->%d shots=%d\n",dm,mode,n*ms,g,gun,scene.hp,ammo,scene.ammo,stats11[1]-before);
  }
 }
}
#endif
