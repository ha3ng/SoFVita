#ifdef GLTEST
static void tour35(const char*map){
 extern void camera20(float*);
 short block[1024];
 startMission(map,2);syncScene(0,0);
 Com_Printf("BEGIN35 %s %d %u\n",map,skinCount,skinBytes15);
 if(strcmp(map,"tsr1")){gpuWorld();actors();glFinish();assert(!glGetError());return;}
 primeIntro20();skipCinema();syncScene(0,0);
 float cams[][3]={{-575,976,77},{-575,976,75},{-575,976,75},{-575,976,75},{-531,1073,75},{-577,1256,55},{-589,1541,-44},{-589,1541,-44},{-565,1607,-52},{-397,1682,-51},{-422,1473,-65},{-422,1454,-71},{-227,1261,-108},{-86,1288,-108},{-47,1262,-107},{-12,1435,-107},{-34,1446,-108},{-121,1467,-108},{-174,1472,-107},{24,1461,-108},{114,1505,-108},{307,1260,-108},{337,1159,-108},{337,987,-108},{560,1092,-108},{736,732,-107},{934,842,-156},{958,902,-155},{932,1028,-156},{932,1028,-156},{961,1102,-156},{923,1179,-156},{923,1179,-156},{1103,1085,-156},{1307,1048,-155},{1399,1099,-156},{1399,1134,-156}};
 for(unsigned n=0;n<sizeof(cams)/sizeof(*cams);n++){
  camera20(cams[n]);
  for(int k=0;k<4;k++){
   advance(100,90,0,0,0,0,n>=4&&n<14&&k==1,0,0);
   for(int i=0;i<10;i++)mixBlock(block);
   syncScene(100,0);yaw=90*k;pitch=0;
   Com_Printf("DRAW35 %u %d\n",n,k);
   gpuWorld();actors();glFinish();assert(!glGetError());
   Com_Printf("END35 %d %d\n",skinCount,surfaces);
  }
 }
 camera20(NULL);Com_Printf("PASS35 %d %u\n",skinCount,skinBytes15);
}
#endif
