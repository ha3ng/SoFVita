#ifdef GLTEST
void audioCheck32(int init){
 if(init){if(!getenv("COLD32"))warm32(scene.path);Com_Printf("PLAY32\n");return;}
 short block[1024];
 if(getenv("CINE42")){for(int i=0;i<10;i++)mixBlock(block);}else if(head!=tail)mixBlock(block);
}
static void cacheTest32(void){
 const char*list[]={"tut1","tsr1","tsr2","trn1","arm1","kos1","kos2","kos3","sib1","sib2","sib3","irq1a","irq2a","irq3a","arm2","nyc1","nyc2","nyc3","sud1","sud2","sud3","arm3","jpn1","jpn2","jpn3","irq1b","irq2b","irq3b","ger1","ger2","ger3","ger4"};
 short block[1024];
 for(int m=0;m<32;m++){
  startMission(list[m],2);cutAudio13=1;mixBlock(block);warm32(scene.path);
  if(getenv("AUDIT033")){
   for(int j=0;j<entries;j++)if(bank[j].n)Com_Printf("HAS033 %s %s %d\n",list[m],bank[j].name,bank[j].stored32);
   for(int j=0;j<cueCount32;j++)Com_Printf("CUE033 %s %s\n",list[m],cues32[j]);
  }
  if(!m&&getenv("AUDIT033")){
   int saved=entries;
   const char*aliases[]={"/weapons/gpistol/reloadin.wav","\\weapons\\ipistol\\catch.wav"};
   for(int j=0;j<2;j++){
    unsigned q=head;
    runtimeSound(aliases[j],1);
    assert(head==q+1&&entries==saved&&bank[queue[q%64].id].n);
   }
   cutAudio13=1;mixBlock(block);Com_Printf("ALIAS033 PASS\n");
  }
  int count=0;
  for(int j=FIXED15;j<entries;j++)if(bank[j].n){
   Sample*s=bank+j;
   assert(s->stored32>0);
   Com_Printf("READY32 %s %s\n",list[m],s->name);
   if(s->adpFrames){
    int frames=s->adpFrames;
    short*ref=malloc(frames*2);assert(ref);
    ADP_DecodeTo((byte*)s->data,frames/2,ref,frames);
    Voice a={.n=s->n,.length=s->n,.base=s->data,.rate32=s->rate32,.frames033=frames};
    Voice b={.p=ref,.n=s->n,.length=s->n,.base=ref,.rate32=s->rate32,.stored32=frames};
    for(;a.n;a.n--,b.n--)assert(native033(&a)==native033(&b));
    free(ref);
    Com_Printf("MATCH033 %s %s samples=%d\n",list[m],s->name,s->n);
   }else if(s->rate32&&count==0){
    int k=entries++;assert(k<512);loadSound(k,s->name);
    assert(bank[k].n==s->n);
    int phase=0,pos=0;
    for(int a=0;a<s->n;a++){
     assert(pos<s->stored32);
     int v=(s->data[pos]*(48000-phase)+s->data[pos+1<s->stored32?pos+1:pos]*phase)/48000;
     if(a<64)v=v*a/64;if(s->n-a<240)v=v*(s->n-a)/240;
     assert(v==bank[k].data[a]);
     phase+=s->rate32;if(phase>=48000){phase-=48000;pos++;}
    }
    totalSamples-=bank[k].stored32;free(bank[k].data);bank[k]=(Sample){0};entries--;
    playSound(j,.8f);while(pins15[j])mixBlock(block);count++;
   }
  }
  assert(totalSamples<=8000000);
  Com_Printf("CACHE32 %s pcmcheck=%d samples=%d\n",list[m],count,totalSamples);
 }
}
#endif
