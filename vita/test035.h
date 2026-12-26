#ifdef GLTEST
static unsigned char ref035[3][ROOT_COUNT][PW19*PH19*4],got035[PW19*PH19*4];
static void test035(void){
 Nav16 n={0};
 assert(navTimed035(&n,128,128,1,0,1)==1);
 assert(!navTimed035(&n,128,128,1,244999,1));
 assert(navTimed035(&n,128,128,1,245000,1)==1);
 assert(!navTimed035(&n,128,128,1,334999,1));
 assert(navTimed035(&n,128,128,1,335000,1)==1);
 assert(navTimed035(&n,128,128,-1,335001,1)==-1);
 assert(!navTimed035(&n,128,128,0,335002,1));
 assert(navTimed035(&n,128,248,0,335003,1)==1);
 int count=0,maxDiff=0;
 for(language16=0;language16<5;language16++)for(int origin=HOME;origin<=PAUSE;origin++){

  enter(origin,0);
  for(int pass=0;pass<2;pass++)for(int k=0;k<3;k++){
   spin16=k*53;
   for(int j=0;j<rows();j++){
    titleSurface17();
    unsigned char *ref=ref035[k][selected];
    if(!pass){menu();gpuOverlay(1,0);}
    else drawRoot035();
    glReadPixels(0,0,PW19,PH19,GL_RGBA,GL_UNSIGNED_BYTE,pass?got035:ref);
    assert(glGetError()==GL_NO_ERROR);
    if(pass){
     for(int i=0;i<PW19*PH19*4;i++){
      int d=abs((int)got035[i]-ref[i]);
      if(d>maxDiff)maxDiff=d;
      if(d>2){fprintf(stderr,"Mismatch lang=%d page=%d row=%d x=%d y=%d delta=%d\n",language16,page,selected,i/4%PW19,543-i/4/PW19,d);abort();}
     }
     count++;
    }
    action(DOWN);
   }
   assert(!selected);
  }
  drop035();
 }
 language16=0;enter(HOME,0);
 for(int pass=0;pass<2;pass++){
  titleSurface17();if(pass)drawRoot035();glFinish();
  clock_t start=clock();
  for(int i=0;i<100;i++){
   action(DOWN);titleSurface17();if(pass)drawRoot035();else{menu();gpuOverlay(1,0);}
  }
  glFinish();printf("MENU035 %d CPU avg %.2f us\n",pass,1e4*(clock()-start)/CLOCKS_PER_SEC);
 }
 drop035();printf("ROOT035 matched %d maxDiff=%d\n",count,maxDiff);assert(count==135);
}
#endif
