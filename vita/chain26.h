#ifdef GLTEST
static void chain26(void){
 const char*maps[]={"tsr1","tsr2","trn1","arm1","kos1","kos2","kos3","sib1","sib2","sib3","irq1a","irq2a","irq3a","arm2","nyc1","nyc2","nyc3","sud1","sud2","sud3","arm3","jpn1","jpn2","jpn3","irq1b","irq2b","irq3b","ger1","ger2","ger3","ger4"};
 const char*targets[]={"endcinematicb","","outrorelay","t14","endcinb","t377","endingb","t200","t215","t562","changelevel","t561","outro","t14","t321","t131","t36","t462","t222","t282","t14","t262","t549","endcin","t337","t309","t556","endlev","end_trigger","t112","t1100"};
 for(int loop=0;loop<2;loop++){
  startMission("tsr1",2);
  for(int i=0;i<31;i++){
   const char*m=maps[i];
   if(strcasecmp(m,sv.name))Com_Error(1,"chain expected %s got %s",m,sv.name);
   int fired=0,remote=0,active=0,n=0;
   for(;n<2200&&!mission15&&!strcasecmp(sv.name,m);n++){
    if(!cinematicActive()&&!fired&&n>=30&&*targets[i]){
     if(i==27){
      use26("t59");
      for(int k=0;k<250;k++)advance(100,scene.yaw,scene.pitch,0,0,0,0,0,0);
     }
     fired=use26(targets[i]);if(!fired)Com_Error(1,"runner %s",targets[i]);
    }
    advance(100,scene.yaw,scene.pitch,0,0,0,0,0,0);
    if(scene.remote)remote++;
    active+=!!cinematicActive();
    if(n%40==0)sample26(n);
   }
   Com_Printf("CHAIN26 loop=%d map=%s next=%s page=%d ticks=%d active=%d camera=%d tags=%u\n",loop,m,mission15?destination15:sv.name,mission15,n,active,remote,(unsigned)used);
   if(n==2200||(i==30&&mission15!=5))Com_Error(1,"chain stalled %s",m);
   if(mission15)renderRoute15(1);
  }
 }
 Com_Printf("CHAIN26 END\n");
}
#endif
