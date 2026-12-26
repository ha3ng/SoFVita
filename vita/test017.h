#ifdef GLTEST
static void test017(void){
 assert(!mkdir("testslots",0700));
 read17();assert(valid17(binds17));
 for(int i=0;i<NB17;i++)assert(actions17(1u<<i)==(1u<<i));
 for(int l=0;l<5;l++){
  language16=l;
  for(int i=0;i<NA17+5;i++){
   const char *s=B17(i);while(*s)assert(glyph16(&s,1)->code!='?');
  }
  enter(HOME,ROOT_SETTINGS);action(OK);action(UP);assert(page==SETTINGS&&selected==10);
  if(!l)pageShot16("settings017.rgba");
  action(OK);assert(page==BIND17);
  action(DOWN);action(DOWN);action(OK);
  for(int i=0;i<5;i++)action(DOWN);
  assert(pick17==ITEM17&&selected==RELOAD17);
  char file[48];snprintf(file,sizeof file,"picker%d017.rgba",l);pageShot16(file);
  action(BACK);assert(binds17[RELOAD17]==RELOAD17);action(BACK);assert(page==SETTINGS&&selected==10);
 }
 language16=0;enter(PAUSE,ROOT_SETTINGS);action(OK);action(UP);action(OK);
 action(DOWN);action(DOWN);action(OK);
 for(int i=0;i<5;i++)action(DOWN);
 action(OK);assert(!error17);
 defaults17(binds17);read17();assert(binds17[RELOAD17]==ITEM17&&binds17[ITEM17]==RELOAD17);
 pageShot16("assigned017.rgba");
 package16("tut");
 for(int l=0;l<5;l++){
  language16=l;
  for(int j=0;j<46;j++){
   const char *q=tutorial017(j);if(!q)continue;
   while(*q){int question=*q=='?';assert(glyph16(&q,1)->code!='?'||question);}
  }
  assert(strstr(tutorial017(20),"L + △")&&strstr(tutorial017(21),"△")&&strstr(tutorial017(36),"↓"));
 }
 language16=0;
 unsigned tri=actions17(1<<2),down=actions17(1<<7);
 assert(play17(tri,tri,3,0,0).weapon==5&&!play17(tri,0,3,0,0).weapon);
 assert(play17(down,down,3,0,0).weapon==1);
 assert(play17(tri|2,tri,3,0,0).weapon==4);
 assert(play17(2,2,1,0,0).attack==2&&play17(2,0,1,0,0).attack==0);
 assert(play17(0,0,1,1,1).weapon==4&&play17(0,0,1,1,1).jump);
 action(DELETE_KEY);action(BACK);assert(binds17[2]==ITEM17);
 action(DELETE_KEY);action(OK);read17();assert(binds17[2]==RELOAD17);
 for(int i=0;i<NB17;i++)for(int j=0;j<NA17;j++){
  selected=i;action(OK);while(pick17!=j)action(DOWN);action(OK);
  assert(!error17&&valid17(binds17)&&binds17[i]==j);
  assert(actions17(1u<<i)==(j==NONE17?0:1u<<j));
 }
 action(DELETE_KEY);action(OK);action(BACK);action(BACK);assert(page==PAUSE);
 unsigned char saved[NB17];memcpy(saved,binds17,NB17);assert(commit17(saved));
 FILE*f=fopen(CFG17,"wb");assert(f);fputc(1,f);fclose(f);memset(binds17,0,NB17);read17();assert(!memcmp(saved,binds17,NB17)&&valid17(binds17));assert(commit17(saved));
 Com_Printf("BIND017 143 assignments, swap, hold, combo, reset, cancel, persistence and recovery PASS\n");
}
#endif
