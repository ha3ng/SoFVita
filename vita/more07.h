// SPDX-License-Identifier: GPL-2.0-or-later
#include <assert.h>
static void arsenalTest(void){
 encounter(2,2);
 for(int stage=1;stage<=2;stage++){
  for(int k=0;k<fight.n;k++)fight.enemy[k].hp=0;
  assert(advanceZone()&&inv.zone==stage&&alive()>0);
  for(int k=0;k<fight.n;k++)Com_Printf("BSP guard %.0f %.0f %.0f\n",fight.enemy[k].p[0],fight.enemy[k].p[1],fight.enemy[k].p[2]);
 }
 const int sizes[]={18,0,9,8,32,40,6,40,10};
 for(int w=0;w<GUNS;w++){
  encounter(0,1);fight.n=0;changeGun(w);
  assert(capacity(w)==sizes[w]&&fight.ammo==sizes[w]);
  battleStep(181,1,0,0);assert(inv.shots==1&&cue==guns[w].sfx);
  assert(bank[cue].n>0);
  if(w!=BLADE){
   assert(fight.ammo==sizes[w]-1);
   int held=fight.stock;
   battleStep(guns[w].period,0,0,1);assert(fight.reload>0);
   battleStep(guns[w].reloadTime,0,0,0);assert(fight.stock==held-1&&fight.ammo==sizes[w]);
  }
 }
 encounter(0,2);fight.n=0;fight.stock=0;changeGun(INGRAM);assert(fight.stock==0);
 changeGun(SPAS);fight.ammo=1;battleStep(200,0,0,1);battleStep(610,0,0,0);
 assert(fight.reload>0&&fight.ammo==2);battleStep(17,1,0,0);assert(!fight.reload&&fight.ammo==1);
 changeGun(SIG);aiming=1;battleStep(300,0,0,0);assert(zoom>3);aiming=0;
 changeGun(GLOCK);assert(fight.stock==0);
 fight.hp=50;
 for(int k=1;k<=3;k++){inv.loot[0]=(Loot){{eye[0],eye[1],eye[2]-54},k};takeSupplies();assert(!inv.loot[0].kind);}
 assert(inv.armor==50&&fight.hp==75&&fight.stock==16);
 encounter(2,2);
 Com_Printf("Nine weapon capacities, fire sounds, reload, shell interruption, shared reserve, zoom, ammo, armor and healing passed\n");
}
