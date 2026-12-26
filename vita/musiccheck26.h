#ifdef GLTEST
static void testMusic26(void){
 const char*sets[]={"tsr1","tsr2","trn1","kos1","kos2","kos3","sib1","sib2","sib3","irq1a","irq2a","irq3a","nyc1","nyc2","nyc3","sud1","sud2","sud3","jpn1","jpn2","jpn3","ger1","ger2","ger3","ger4"};
 int total=0;short block[1024];pause18=0;
 for(int i=0;i<25;i++){
  musicMode26(sets[i],1,i+1);assert(n26>0);mixBlock(block);
  for(int j=0;j<n26;j++){
   Music26*s=songs26+j;int request=s->type==0?s->trigger+3:s->type==1?2:3;
   musicMode26(sets[i],request,i+1);
   int nonzero=0;
   for(int k=0;k<320;k++){mixBlock(block);if(k>32)for(int z=0;z<1024;z++)nonzero+=block[z]!=0;}
   assert(s->target&&s->pos>0&&nonzero);
   int old=s->pos;pause18=1;mixBlock(block);assert(s->pos==old);pause18=0;
   s->pos=s->count;mixBlock(block);
   assert(s->done==(!s->type&&!s->loop));
   Com_Printf("SONG26 %s index=%d mode=%d rate=%d loop=%d nonzero=%d\n",sets[i],j,request,s->rate,!s->done,nonzero);total++;
  }
 }
 musicMode26("",1,26);assert(n26==0);Com_Printf("MUSICTEST26 tracks=%d\n",total);
}
#endif
