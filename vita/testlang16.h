#ifdef GLTEST
static void testLanguages16(void){
 const int expected[]={UI_GAME16,-1,UI_SET,UI_STATS16,UI_EXIT};
 const int pages[]={GAME16,MATCH018,SETTINGS,STATS16,QUIT};
 for(int lang=0;lang<5;lang++){
  language16=lang;
  for(int origin=HOME;origin<=PAUSE;origin++){
   enter(origin,0);assert(rows()==(origin==HOME?5:4));
   action(UP);assert(selected==ROOT_EXIT);action(DOWN);assert(selected==0);
   for(int i=0;i<ROOT_COUNT;i++){
    if(origin==PAUSE&&i==ROOT_BOTS)continue;
    assert(selected==i&&rootChoices47[i].label==expected[i]&&icons16[i].data);
    if(i==ROOT_BOTS){char file[48];snprintf(file,sizeof file,"title%d019.rgba",lang);pageShot16(file);}
    action(OK);
    assert(page==pages[i]);
    if(i==ROOT_GAME){
     action(DOWN);action(DOWN);action(DOWN);assert(selected==(origin==HOME?4:3));
     action(UP);assert(selected==2);
    }
    action(BACK);
    assert(page==origin&&selected==i);
    action(RIGHT);
   }
   assert(selected==0);
   if(origin==PAUSE){action(BACK);assert(page==PLAY);}
  }
 }
 language16=0;
 Com_Printf("ROOT019 5 title and 4 pause choices, 5 languages, title and pause, navigation, back and cancel PASS\n");
 Nav16 n={0};assert(nav16(&n,128,249,0,0)==1);
 assert(!nav16(&n,128,250,0,100000));assert(nav16(&n,128,250,0,360000)==1);
 assert(!nav16(&n,128,128,0,400000));assert(nav16(&n,10,128,0,420000)==-2);
 enter(HOME,0);action(LEFT);assert(selected==ROOT_EXIT);action(RIGHT);assert(selected==0);
 action(DOWN);action(DOWN);pageShot16("highlight16.rgba");action(OK);assert(page==SETTINGS);selected=8;
 package16("tsr1");package16("weapons");
 for(int i=0;i<5;i++){
  assert(language16==i);
  char path[64];snprintf(path,sizeof path,"language%d.rgba",i);pageShot16(path);
  Com_Printf("LANG16 %d %s %s\n",i,menus16[i][UI_GAME16],string16(100<<8));
  assert(*string16(100<<8));action(RIGHT);language16=0;languageConfig16(0);assert(language16==(i+1)%5);
 }
 action(BACK);assert(page==HOME);Com_Printf("NAV16 and language persistence OK\n");
}
#endif
#ifdef GLTEST
static void stageNames016(void){
 const char *keys[]={"tsr1","tsr2","trn1","arm1","kos1","kos2","kos3","sib1","sib2","sib3","irq1a","irq2a","irq3a","arm2","nyc1","nyc2","nyc3","sud1","sud2","sud3","arm3","jpn1","jpn2","jpn3","irq1b","irq2b","irq3b","ger1","ger2","ger3","ger4","tut1"};
 for(int i=0;i<32;i++){
  char path[64];snprintf(path,sizeof path,"maps/%s.bsp",keys[i]);
  int id=mapLabel15(path);assert(id==UI_MAP15_0+i&&mapLabel15(keys[i])==id);
  for(int l=0;l<5;l++){
   const char *s=menus16[l][id];assert(*s&&width16(s,1)<142);
   for(int k=0;k<i;k++)assert(strcmp(s,menus16[l][UI_MAP15_0+k]));
   while(*s)assert(glyph16(&s,1)->code!='?');
  }
  Com_Printf("STAGE016 %s %s\n",keys[i],menus16[0][id]);
 }
 assert(mapLabel15("maps/TSR1.bsp")==UI_MAP15_0&&mapLabel15("unknown")==UI_TITLE16);
 assert(mkdir("testslots",0700)==0);
 enter(HOME,0);action(OK);assert(page==GAME16&&selected==0);
 pageShot16("order016.rgba");action(DOWN);action(OK);assert(page==NEW);
 startMission("tsr1",2);syncScene(0,0);primeIntro20();skipCinema();
 for(int i=0;i<20;i++)advance(100,90,0,0,0,0,0,0,0);
 syncScene(0,0);remaining=5;skill=2;assert(writeSlot(0));refresh();
 assert(count==1&&slotStage016[0]==UI_MAP15_0);
 enter(PAUSE,ROOT_GAME);action(OK);
 assert(page==GAME16&&root16==PAUSE&&language16==0);
 assert(!strcmp(menus16[language16][mapLabel15(scene.path)],"뉴욕 지하철"));
 pageShot16("pausegame016.rgba");
 action(BACK);
 enter(SAVE,1);pageShot16("save016.rgba");
 startMission("tut1",2);syncScene(0,0);refresh();enter(LOAD,0);
 assert(mapLabel15(scene.path)==UI_MAP15_31&&slotStage016[0]==UI_MAP15_0);
 pageShot16("load016.rgba");action(OK);assert(page==RESTORE);
 pageShot16("confirm016.rgba");
 char path[96];fileName(path,0,"omv");FILE*fp=fopen(path,"rb");
 assert(fp&&!fseek(fp,sizeof(Slot),SEEK_SET)&&restoreMission(fp));fclose(fp);
 assert(mapLabel15(scene.path)==UI_MAP15_0);
 Com_Printf("SLOT016 160 labels, current and saved stages, restore PASS\n");
}
#endif
