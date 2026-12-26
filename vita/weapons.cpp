// SPDX-License-Identifier: GPL-2.0-or-later
#include "../src/merc/player/src/pm_local.h"
using namespace om;
static const int order[]={W_PISTOL1,W_KNIFE,W_PISTOL2,W_SHOTGUN,W_MPISTOL,W_ASSAULT,W_SNIPER,W_MACHINEGUN,W_SLUGGER,W_ROCKET,W_MPG,W_FLAMEGUN};
extern "C" int capacity(int w){return kWeapons[order[w]].clip;}
extern "C" int ammoType(int w){return kWeapons[order[w]].ammo1;}
extern "C" int ammoLimit(int w){return kAmmoMax[ammoType(w)];}
extern "C" int pickupSize(int w){return kAmmoPickup[ammoType(w)][1];}
extern "C" float baseSpread(int w){return kWeapons[order[w]].spread1;}
extern "C" float gunKick(int w){return kWeapons[order[w]].kick1;}

extern "C" int preview39(void *inventory,void *gun){
 auto *inv=static_cast<Inventory*>(inventory);
 return inv && gun && inv->st.predWeapon && inv->st.nextInst==gun && inv->st.inst!=gun;
}
