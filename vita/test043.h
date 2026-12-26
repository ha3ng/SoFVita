// SPDX-License-Identifier: GPL-2.0-or-later
// Host regression, only in a fresh test directory.
#ifdef GLTEST
#include <sys/stat.h>
static void testRetry043(void){
 extern void killPlayer043(void);
 assert(!mkdir("testslots",0700));
 startMission("tsr1",2);syncScene(0,0);primeIntro20();skipCinema();
 for(int i=0;i<20;i++)advance(100,90,0,0,0,0,0,0,0);
 syncScene(0,0);skill=2;remaining=5;
 assert(writeSlot(4)&&remaining==4);
 for(int i=0;i<6;i++)advance(100,90,0,180,0,0,0,0,0);
 syncScene(0,0);assert(writeSlot(1)&&remaining==3);
 Scene saved=scene;extern void origin043(float*);float before[3],after[3];origin043(before);
 killPlayer043();advance(100,90,0,0,0,0,0,0,0);syncScene(0,0);
 assert(!fight.hp);remaining=0;skill=0;
 assert(retryCampaign043()==2);syncScene(0,0);
 Com_Printf("CHECK043 old %.2f %.2f %.2f hp=%d ammo=%d new %.2f %.2f %.2f hp=%d ammo=%d\n",saved.eye[0],saved.eye[1],saved.eye[2],saved.hp,saved.ammo,scene.eye[0],scene.eye[1],scene.eye[2],scene.hp,scene.ammo);
 assert(fight.hp&&skill==2&&remaining==3&&scene.hp==saved.hp&&scene.gun==saved.gun&&scene.ammo==saved.ammo);
 for(int i=0;i<3;i++)assert(fabsf(scene.eye[i]-saved.eye[i])<1);
 origin043(after);assert(!memcmp(before,after,sizeof before));
 Com_Printf("CHECK043 player origin exact %.3f %.3f %.3f\n",after[0],after[1],after[2]);
 assert(!primeIntro20());
 memset(saves043,0,sizeof saves043);
 assert(retryCampaign043()==2&&remaining==3);
 char path[96];fileName(path,1,"omv");
 FILE *f=fopen(path,"r+b");assert(f&&!fseek(f,-1,SEEK_END));
 int b=fgetc(f);assert(b!=EOF&&!fseek(f,-1,SEEK_END));fputc(b^1,f);fclose(f);
 assert(retryCampaign043()==5&&remaining==4);
 startMission("tut1",2);syncScene(0,0);
 assert(!retryCampaign043()&&!strcmp(scene.path,"maps/tut1.bsp"));
 startMission("tsr1",2);syncScene(0,0);
 fileName(path,4,"omv");assert(remove(path)==0);
 assert(!retryCampaign043()&&!strcmp(scene.path,"maps/tsr1.bsp"));
 assert(primeIntro20());
 fileName(path,1,"omv");assert(remove(path)==0);
 assert(!retryCampaign043()&&primeIntro20());
 Com_Printf("PASS043 death, latest, reload, corruption, other stage, deleted, empty, opening camera\n");
}
#endif
