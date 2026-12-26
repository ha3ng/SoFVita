#ifdef GLTEST
static void intro41(void){
 startMission("tsr1",2);syncScene(0,0);
 assert(primeIntro20());syncScene(0,0);
 Com_Printf("PLAY41 samples=%d\n",totalSamples);
 short block[1024];
 for(int j=0;j<2400&&scene.remote;j++){
  Com_Printf("T41 %d\n",j*100);
  advance(100,90,0,0,0,0,0,0,0);syncScene(100,0);
  if(j<22||!(j%10)){gpuWorld();actors();captionDraw16();glFinish();assert(!glGetError());}
  for(int k=0;k<9+(j%8<3);k++)mixBlock(block);
 }
 Com_Printf("END41 samples=%d remote=%d\n",totalSamples,scene.remote);
}
#endif
