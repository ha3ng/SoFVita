#ifndef VITA
#include "more07.h"
#include <assert.h>
#include <sys/stat.h>
static void capture(const char *name){
 render();if(page)menu();
 FILE *fp=fopen(name,"wb");assert(fp);fwrite(pixels,4,W*H,fp);fclose(fp);
}
static void testMenu(void){
 assert(mkdir("testslots",0700)==0);
 enter(HOME,ROOT_SETTINGS);action(OK);action(DOWN);action(DOWN);assert(page==SETTINGS&&selected==2);
 action(RIGHT);assert(fastMode);fastMode=0;readResolution();assert(fastMode);
 action(LEFT);assert(!fastMode);action(BACK);assert(page==HOME);
 enter(PAUSE,ROOT_SETTINGS);action(OK);selected=2;action(OK);assert(fastMode);action(OK);assert(!fastMode);action(BACK);assert(page==PAUSE);enter(HOME,0);
 Com_Printf("Both resolution menus and preference reload passed\n");
 Slot legacy={.magic=0x31564d4f,.skill=2,.remaining=3};
 unsigned hash=2166136261u;
 for(size_t i=0;i<offsetof(Slot,battle);i++)hash=(hash^((byte*)&legacy)[i])*16777619u;
 FILE *oldFile=fopen(PREFIX "tsr1-1.omv","wb");assert(oldFile);
 fwrite(&legacy,1,offsetof(Slot,battle),oldFile);fwrite(&hash,4,1,oldFile);fclose(oldFile);
 refresh();assert(count==1&&slots[0].remaining==3&&slots[0].battle.hp==100);
 legacy.magic=0x32564d4f;legacy.battle=fight;hash=2166136261u;
 for(size_t i=0;i<offsetof(Slot,bag);i++)hash=(hash^((byte*)&legacy)[i])*16777619u;
 oldFile=fopen(PREFIX "tsr1-1.omv","wb");assert(oldFile);
 fwrite(&legacy,1,offsetof(Slot,bag),oldFile);fwrite(&hash,4,1,oldFile);fclose(oldFile);
 refresh();assert(count==1&&slots[0].bag.weapon==GLOCK&&slots[0].battle.hp==fight.hp);
 remove(PREFIX "tsr1-1.omv");refresh();assert(!count);
 Com_Printf("Legacy slot import passed\n");
 capture("home.rgba");
 changeGun(EAGLE);inv.armor=37;inv.zone=1;fight.hp=64;fight.ammo=7;fight.enemy[0].hp=-1;
 enter(PAUSE,0);action(BACK);assert(page==PLAY);
 enter(PAUSE,0);action(OK);selected=3;action(OK);assert(page==SAVE);action(OK);
 assert(page==PLAY&&remaining==4);refresh();assert(count==1);
 enter(PAUSE,0);action(OK);selected=2;action(OK);capture("load.rgba");action(DELETE_KEY);action(BACK);assert(count==1&&page==LOAD);
 changeGun(GLOCK);inv.armor=0;inv.zone=0;fight.hp=99;fight.ammo=1;fight.enemy[0].hp=20;
 float old=eye[1];for(int i=0;i<20;i++)movePlayer(-1,0,0,16);
 assert(fabsf(eye[1]-old)>5);
 action(OK);assert(page==RESTORE);action(DOWN);action(OK);assert(fabsf(eye[1]-old)<1);assert(inv.zone==1&&inv.weapon==EAGLE&&inv.armor==37);assert(fight.hp==64&&fight.ammo==7&&fight.enemy[0].hp==-1);
 enter(PAUSE,0);action(OK);selected=3;action(OK);action(DOWN);action(OK);assert(page==OVER);action(DOWN);action(OK);
 assert(page==PLAY&&remaining==3);refresh();assert(count==1&&slots[0].remaining==3);
 enter(PAUSE,0);action(OK);selected=2;action(OK);action(DELETE_KEY);action(DOWN);action(OK);assert(!count&&page==LOAD);
 action(BACK);assert(page==GAME16);action(BACK);assert(page==PAUSE);
 for(int i=0;i<5;i++){enter(PAUSE,0);action(OK);selected=1;action(OK);selected=i;action(OK);assert(page==BEGIN);action(DOWN);action(OK);assert(remaining==quotas[4-i]);}
 enter(PAUSE,0);action(OK);selected=3;action(OK);action(OK);assert(page==SAVE&&!rows());
 enter(PAUSE,0);action(OK);selected=1;action(OK);selected=5;action(OK);capture("custom.rgba");action(RIGHT);selected=5;action(OK);action(DOWN);action(OK);
 assert(remaining==8&&skill==5);
 for(int i=0;i<SLOTS;i++){enter(PAUSE,0);action(OK);selected=3;action(OK);action(OK);assert(page==PLAY);}
 refresh();assert(count==SLOTS&&freeSlot==-1&&remaining==2);
 enter(PAUSE,0);action(OK);selected=3;action(OK);assert(rows()==6);selected=5;action(OK);assert(page==OVER);action(BACK);assert(page==SAVE&&remaining==2);
 enter(PAUSE,0);action(OK);selected=2;action(OK);while(count){action(DELETE_KEY);action(DOWN);action(OK);}
 enter(HOME,ROOT_SETTINGS);action(OK);action(OK);assert(gyro);action(DOWN);action(OK);assert(!rear);action(BACK);assert(page==HOME);
 Com_Printf("Six slots, full list, overwrite cancellation and controls passed\n");
 enter(PAUSE,ROOT_EXIT);action(OK);action(BACK);assert(page==PAUSE);selected=ROOT_EXIT;action(OK);action(DOWN);action(OK);assert(page==-1);
 remove(PREFIX "resolution.cfg");gyro=0;rear=1;preferences(0);assert(gyro&&!rear);remove(PREFIX "controls.cfg");
 assert(!rmdir("testslots"));
 Com_Printf("All session checks passed\n");
}
#endif

static void testBattle(void){ arsenalTest();
 assert(fight.n==3);
 battleStep(16,1,0,0);assert(fight.ammo==17&&fight.hit&&alive()==2);
 battleStep(250,0,0,1);assert(fight.reload);
 battleStep(1050,0,0,0);assert(!fight.reload&&fight.ammo==18&&fight.stock==95);
 encounter(0,2);for(int i=0;i<150;i++)battleStep(16,0,0,0);
 assert(fight.hp<100&&fight.enemy[0].p[1]<1150);
 fight.enemy[0].p[1]=eye[1]+55;battleStep(16,0,1,0);battleStep(185,1,0,0);assert(!alive()&&fight.knife);
 encounter(0,4);for(int i=0;i<1400;i++)battleStep(16,0,0,0);assert(!fight.hp);
 encounter(2,2);Com_Printf("Pistol, reload, pursuit, damage, knife, death checks passed\n");
}
