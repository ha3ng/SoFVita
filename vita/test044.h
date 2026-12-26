// SPDX-License-Identifier: GPL-2.0-or-later
#ifdef GLTEST
static void start044(void){
 enter(NEW,2);action(OK);assert(page==BEGIN);action(DOWN);action(OK);
 assert(page==PLAY&&!campaign044);
 syncScene(0,0);assert(primeIntro20());skipCinema();
 for(int j=0;j<20;j++)advance(100,90,0,0,0,0,0,0,0);
 syncScene(0,0);assert(fight.hp);
}
static void manual044(int id){
 refresh();int i=0;while(i<count&&ids[i]!=id)i++;assert(i<count);
 enter(LOAD,i);action(OK);assert(page==RESTORE&&target==id);
 action(DOWN);action(OK);assert(page==PLAY&&campaign044);
 syncScene(0,0);
}
static void legacy044(int id){
 char path[96];fileName(path,id,"omv");
 FILE *f=fopen(path,"wb");assert(f);
 assert(fwrite(&candidate,sizeof candidate,1,f)==1&&storeMission(f));
 assert(!fclose(f));
}
static unsigned fingerprint044(int id){
 char path[96];fileName(path,id,"omv");FILE *f=fopen(path,"rb");assert(f);
 unsigned h=2166136261u;int b;
 while((b=fgetc(f))!=EOF)h=(h^(unsigned)b)*16777619u;
 assert(!ferror(f));fclose(f);return h;
}
static void death044(void){
 extern void killPlayer043(void);killPlayer043();
 advance(100,90,0,0,0,0,0,0,0);syncScene(0,0);assert(!fight.hp);
}
static void test044(void){
 assert(!mkdir("testslots",0700));
 start044();assert(writeSlot(0));uint64_t a=campaign044;
 assert(a&&writeSlot(1)&&campaign044==a);unsigned old=fingerprint044(1);
 legacy044(4);legacy044(5);unsigned legacy=fingerprint044(4);
 enter(NEW,2);action(OK);action(BACK);assert(campaign044==a);
 start044();death044();assert(!retryCampaign043()&&primeIntro20());
 assert(fingerprint044(1)==old);
 Com_Printf("PASS044 new game ignores A and legacy, cancel preserved A\n");
 skipCinema();for(int j=0;j<20;j++)advance(100,90,0,0,0,0,0,0,0);
 syncScene(0,0);assert(writeSlot(2));uint64_t b=campaign044;
 assert(b&&a!=b);death044();assert(retryCampaign043()==3);
 manual044(0);assert(campaign044==a&&retryCampaign043()==2);
 manual044(2);assert(campaign044==b&&retryCampaign043()==3);
 assert(writeSlot(0)&&campaign044==b);manual044(1);
 assert(campaign044==a&&retryCampaign043()==2);
 Com_Printf("PASS044 manual A/B selection, latest matching save, overwrite isolated\n");
 manual044(4);uint64_t c=campaign044;
 assert((c>>63)&&c!=slotRun044[5]&&retryCampaign043()==5);
 syncScene(0,0);assert(writeSlot(3)&&campaign044==c);
 memset(saves043,0,sizeof saves043);newCampaign044();
 manual044(3);assert(campaign044==c&&retryCampaign043()==4);
 manual044(5);assert(campaign044!=c&&retryCampaign043()==6);
 assert(fingerprint044(4)==legacy&&fingerprint044(1)==old);
 Com_Printf("PASS044 separate legacy slots, descendants, preserved files\n");
 root16=HOME;enter(GAME16,0);action(OK);
 assert(!campaign044&&!strcmp(scene.path,"maps/tut1.bsp"));
 Com_Printf("PASS044 training starts separately\n");
}
#endif
