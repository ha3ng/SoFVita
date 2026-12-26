#ifdef GLTEST
static void matchTest018(void){
 extern void testKill018(int,int),camera20(float*),nearBot018(float*);
 assert(mkdir("testslots",0700)==0);
 assert(shadow018==1);
 preferences(0);assert(shadow018==1);
 for(int value=0;value<=2;value++){
  shadow018=value;preferences(1);shadow018=(value+1)%3;preferences(0);
  assert(shadow018==value);
 }
 Com_Printf("DEFAULT036 fresh=low saved=0,1,2 PASS\n");
 menu11();
 assert(shadow018==1);
 enter(SETTINGS,9);action(RIGHT);assert(shadow018==2);shadow018=0;preferences(0);assert(shadow018==2);
 pageShot16("settings018.rgba");
 action(LEFT);action(LEFT);assert(!shadow018);action(LEFT);assert(shadow018==2);
 for(language16=0;language16<5;language16++){
  char file[48];snprintf(file,sizeof file,"settings%d020.rgba",language16);pageShot16(file);
  for(int j=0;j<16;j++){const char*p=L018(j);while(*p){int qm=*p=='?';assert(glyph16(&p,0)->code!='?'||qm);}}
  for(int j=0;j<13;j++){dmCfg018[0]=j;const char*p=arenaMap018();assert(width16(p,0)<210);while(*p)assert(glyph16(&p,0)->code!='?');}
 }
 language16=0;dmCfg018[0]=0;enter(HOME,ROOT_GAME);action(OK);pageShot16("game018.rgba");
 action(BACK);action(DOWN);assert(selected==ROOT_BOTS);pageShot16("title019.rgba");
 action(OK);action(BACK);assert(page==HOME&&selected==ROOT_BOTS);action(OK);
 assert(page==MATCH018);
 for(int j=0;j<13;j++){
  assert(mapView021(j).data);
  char file[48];snprintf(file,sizeof file,"map%02d021.rgba",j);pageShot16(file);action(RIGHT);
 }
 Com_Printf("MAP021 13 previews PASS\n");action(LEFT);assert(dmCfg018[0]==12);action(RIGHT);action(DOWN);action(RIGHT);
 action(DOWN);action(LEFT);action(DOWN);action(DOWN);assert(selected==4&&rosterCount020==56);
 extern int model020(const char*);
 for(int i=0;i<56;i++){assert(portrait021(roster020[dmCfg018[4]]).data);action(RIGHT);}
 assert(!strcmp(roster020[dmCfg018[4]],"Mullins"));
 action(RIGHT);pageShot16("setup018.rgba");
 action(UP);action(UP);action(UP);assert(selected==1);
 action(RIGHT);action(RIGHT);action(RIGHT);action(RIGHT);assert(dmCfg018[1]==6);
 pageShot16("bots020.rgba");action(RIGHT);assert(dmCfg018[1]==0);action(RIGHT);action(RIGHT);
 action(UP);action(UP);assert(selected==5);
 action(OK);assert(page==PLAY&&arena18);syncScene(0,0);
 extern int resolve020(const char*);
 for(int i=0;i<rosterCount020;i++)assert(resolve020(roster020[i]));
 assert(model020("Lieutenant"));
 Com_Printf("ROSTER020 %d models and portraits, selected %s, body OK\n",rosterCount020,localSkin020);
 if(getenv("GORE021")){
  extern int blastBot021(int,float*);
  for(int i=0;i<70;i++)advance(100,90,0,0,0,0,0,0,0);
  assert(blastBot021(0,scene.eye));
  for(int i=0;i<28;i++)advance(100,90,0,0,0,0,0,0,0);
  assert(blastBot021(1,scene.eye));
  for(int i=0;i<110;i++)advance(100,90,0,0,0,0,0,0,0);
  Com_Printf("GORE021 match survived corpse recycling\n");return;
 }
 if(getenv("SIGHT020")){
  extern void equip27(int);
  int ids[]={3,2,8,4,5,6,9,7,10,11,12};
  for(int i=0;i<11;i++){
   equip27(ids[i]);
   for(int t=0;t<137;t++){
    aiming=t>=120;advance(17,90,0,0,0,0,0,0,0);syncScene(17,0);
    if(t==96||t==102||t==108||t==114){actors();continue;}
    if(t!=119&&t!=136)continue;
    assert(scene.gun==ids[i]);
    gpuWorld();actors();combatHUD();
    assert(aimAmount21==(float)aiming);
    {
     char f[64];snprintf(f,sizeof f,"w%02d-%d.rgba",ids[i],aiming);capture11(f);
     float p[3]={};extern int muzzleBolt13(float*);muzzleBolt13(p);
     Com_Printf("SIGHT020 %d gun=%d w=%d hp=%d aim=%.2f pose=%d xyz=%.2f %.2f %.2f\n",ids[i],scene.gun,equipped15,scene.hp,aimAmount21,scene.view34.first,p[0],p[1],p[2]);
    }
   }
  }
  return;
 }
 for(int i=0;i<90;i++)advance(100,90,0,0,0,0,0,0,0);
 vec3_t cam;nearBot018(cam);camera20(cam);advance(1,90,0,0,0,0,0,0,0);syncScene(0,0);
 yaw=90;pitch=16;gpuWorld();actors();combatHUD();capture11("combat018.rgba");assert(!glGetError());camera20(NULL);
 Feed024 saved=feed024;

 pushFeed024("Mullins","Lieutenant");pushFeed024("Sam","Slick");
 pushFeed024("Whisper","Mullins");pushFeed024("","Sam");pushFeed024("Princess","Slick");
 pushFeed024("Lieutenant","Princess");pushFeed024("Slick","Whisper");
 assert(feed024.count==5&&!strcmp(feed024.line[0],"Whisper  →  Mullins")&&!strcmp(feed024.line[1],"Sam  ×")&&!strcmp(feed024.line[4],"Slick  →  Whisper"));
 gpuWorld();actors();combatHUD();capture11("feed024.rgba");assert(!glGetError());
 saved.revision=feed024.revision+1;feed024=saved;
 Com_Printf("FEED024 7 inserts, newest five, self death PASS\n");
 enter(BOARD018,0);pageShot16("board018.rgba");action(DOWN);action(OK);action(BACK);assert(page==BOARD018);action(BACK);
 char name[16];
 int pre021=stats11[1];
 testKill018(1,ARENA_SLOTS);
 float deathStart=0;
 for(int i=0;i<40;i++){
  for(int sub=0;sub<6;sub++)advance(sub==5?15:17,90,0,0,0,0,0,0,0);
  assert(liveCount>0&&live[0].id==1);
  if(!i)deathStart=scene.yaw;
  if(i==6||i==12||i==19||i==28){syncScene(100,0);gpuWorld();actors();combatHUD();capture11(i==6?"fall021.rgba":i==12?"orbit021.rgba":i==19?"orbitB021.rgba":"orbitC021.rgba");}
 }
 assert(feed024.count>0);
 assert(scene.yaw-deathStart>60);
 Com_Printf("ORBIT021 rotation=%.1f\n",scene.yaw-deathStart);
 Com_Printf("DEAD018 hp=%d score=%d\n",scene.hp,scores18(ARENA_SLOTS,name));assert(scene.hp<=0);
 syncScene(17,0);gpuWorld();actors();combatHUD();capture11("dead021.rgba");
 Com_Printf("DEATH021 hp=%d gun=%d zoom=%.2f kick=%d\n",scene.hp,scene.gun,zoom,visualKick);
 assert(scene.gun==0&&zoom==1&&!visualKick&&!pendingShell27&&!fx11[0].life);
 if(getenv("BLAST032")){
  extern int breakCorpse032(int);
  int target032=1;
  if(getenv("QUEUE032")){
   void *body=live[0].inst;float savedYaw=yaw,savedPitch=pitch;
   vec3_t view;VectorCopy(scene.eye,view);camera20(view);
   advance(17,90,0,0,0,0,1,0,0);
   for(int i=0;i<5;i++)advance(100,90,0,0,0,0,0,0,0);
   syncScene(0,0);yaw=savedYaw;pitch=savedPitch;camera20(NULL);
   for(int i=0;i<liveCount;i++)if(live[i].inst==body)target032=live[i].id;
   Com_Printf("QUEUE032 id=%d hp=%d\n",target032,scene.hp);
   assert(scene.hp>0&&target032>ARENA_SLOTS);
  }
  for(int gone=0;gone<2;gone++){
   if(gone)assert(breakCorpse032(target032));
   for(int q=1;q<=2;q++){
    shadow018=q;gpuWorld();actors();glFinish();assert(!glGetError());
    int cast=0,tile=-1;
    for(int j=0;j<nc018;j++)if(casts018[j].a->id==target032&&casts018[j].opacity>0){cast++;tile=casts018[j].tile;}
    assert(cast==!gone&&(gone||q==1||tile>=0));
    Com_Printf("BLAST032 gone=%d q=%d cast=%d tile=%d\n",gone,q,cast,tile);
   }
  }
  return;
 }
 advance(17,90,0,0,0,0,1,0,0);
 for(int i=0;i<5;i++)advance(100,90,0,0,0,0,0,0,0);
 Com_Printf("RESPAWN018 hp=%d score=%d\n",scene.hp,scores18(ARENA_SLOTS,name));assert(scene.hp>0&&model020("Lieutenant"));
 for(int i=0;i<12;i++)advance(100,90,0,0,0,0,0,0,0);
 assert(stats11[1]==pre021&&scene.gun==3&&(!liveCount||live[0].id!=1));
 int ammo021=scene.ammo;
 for(int i=0;i<50;i++)advance(17,90,0,0,0,0,i==0,0,0);
 Com_Printf("LOCAL021 shots=%d ammo=%d->%d shell=%d\n",stats11[1]-pre021,ammo021,scene.ammo,pendingShell27);
 assert(stats11[1]==pre021+1&&scene.ammo==ammo021-1);
 for(int j=0;j<20&&!matchOver018();j++){
  testKill018(ARENA_SLOTS,1);
  for(int i=0;i<35;i++)advance(100,90,0,0,0,0,0,0,0);
 }
 assert(matchOver018()&&matchOver018());readTotal024();
 assert(total024.matches==1&&total024.wins==1&&total024.kills==5&&total024.deaths==1);
 char kd[24];ratio024(kd,sizeof kd,5,1);assert(!strcmp(kd,"5.00"));
 ratio024(kd,sizeof kd,5,0);assert(!strcmp(kd,"–"));
 ratio024(kd,sizeof kd,2,3);assert(!strcmp(kd,"0.67"));
 Com_Printf("STATS024 1 match, 1 win, 5 kills, 1 death, K/D 5.00 PASS\n");
 enter(RESULT018,0);pageShot16("result018.rgba");action(OK);assert(page==MATCH018);
 dmCfg018[1]=0;action(OK);assert(page==PLAY&&!feed024.count);syncScene(0,0);
 for(int i=0;i<60;i++)advance(100,90,0,0,0,0,0,0,0);
 int n=0;for(int i=2;i<=ARENA_SLOTS;i++){scores18(i,name);if(*name)n++;}
 Com_Printf("REMATCH018 bots=%d\n",n);assert(n==1);
 enter(BOARD018,2);action(OK);action(DOWN);action(OK);assert(page==HOME&&!arena18);
 enter(HOME,ROOT_STATS);action(OK);assert(page==STATS16&&total024.matches==1);
 for(int i=0;i<5;i++){language16=i;char f[40];snprintf(f,sizeof f,"stats%d024.rgba",i);pageShot16(f);}
 language16=0;action(BACK);
 startMission("tsr1",2);syncScene(0,0);primeIntro20();skipCinema();syncScene(0,0);assert(scene.hp>0);
 Com_Printf("MATCH018 settings, countdown, scoring, respawn, rematch, campaign PASS\n");
}
#endif
#ifdef GLTEST
static void league018(void){
 assert(!mkdir("testslots",0700));
 extern void botDump18(int);
 startMission("tsr1",2);syncScene(0,0);
 shadow018=2;dmCfg018[1]=6;
 int playerBefore=stats11[1],botBefore=stats11[2];
 for(int i=0;i<13;i++){
  dmCfg018[0]=i;assert(launch018());syncScene(0,0);
  for(int t=0;t<400;t++){
   advance(100,90,0,0,0,0,scene.hp<=0&&t%3==0,0,0);
   if(getenv("MOVE023")){extern void motion023(int);motion023(t);}
   if(getenv("CORPSE021")&&t%5==0){extern void corpseAudit021(int);corpseAudit021(t);}
   if(getenv("TRACE027")&&i<2&&t>=100&&t<220){
    extern void nearBot018(float*),camera20(float*);
    shadow018=getenv("LOW027")?1:2;vec3_t track;nearBot018(track);camera20(track);
    advance(0,90,0,0,0,0,0,0,0);syncScene(0,0);yaw=90;pitch=16;
    gpuWorld();actors();glFinish();assert(!glGetError());camera20(NULL);
   }
   if(t==60||t==399){
    botDump18(t);syncScene(100,0);gpuWorld();actors();combatHUD();glFinish();assert(!glGetError());
   }
  }
  char name[16];int n=0,frags=0;
  for(int j=2;j<=ARENA_SLOTS;j++){int s=scores18(j,name);if(name[0]){n++;frags+=s;}}
  Com_Printf("LEAGUE018 %s bots=%d points=%d hp=%d models=%d skins=%d\n",dmMaps018[i],n,frags,scene.hp,liveCount,skinCount);
  assert(n==7);enter(BOARD018,0);pageShot16("seven024.rgba");if(!i)pageShot16("seven020.rgba");action(BACK);
 }
 Com_Printf("ISOLATION021 idle local=%d world=%d shells=%d\n",stats11[1]-playerBefore,stats11[2]-botBefore,pendingShell27);
 assert(stats11[1]==playerBefore&&stats11[2]>botBefore&&!pendingShell27);
 dmCfg018[0]=0;dmCfg018[1]=1;dmCfg018[2]=5;dmCfg018[3]=1;
 assert(launch018());syncScene(0,0);
 for(int i=0;i<3000;i++){
  assert(!matchOver018());
  advance(100,90,0,0,0,0,scene.hp<=0&&i%3==0,0,0);
 }
 assert(matchOver018()&&matchSeconds018()==300);readTotal024();assert(total024.matches==1);
 leave018();startMission("tsr1",2);syncScene(0,0);
 assert(!arena18&&scene.hp>0);Com_Printf("TIME018 300 seconds, 2 bots, campaign PASS\n");
}
#endif
