// SPDX-License-Identifier: GPL-2.0-or-later
// Link and API table test only. Do not start the server without real imports.
#include "../src/merc/game/src/g_local.h"
extern "C" game_export_t *GetGameAPI(game_import_t*);
extern "C" void *GetPlayerServerAPI(void*,void*);
extern "C" void *GetPlayerClientAPI(void*,void*);
extern "C" int bounds039(void*,float,float*,float*,int){return 0;}
static cvar_t fallback;
static cvar_t *probeCvar(const char*,const char*,int,cvarcallback_t){return &fallback;}
int main(){
 game_import_t api={};api.cvar=probeCvar;
 auto *g=GetGameAPI(&api);
 if(!g||g->apiversion!=GAME_API_VERSION||!g->RunFrame||!g->SpawnEntities||!g->ClientThink)return 1;
 if(!GetPlayerServerAPI(nullptr,nullptr)||!GetPlayerClientAPI(nullptr,nullptr))return 2;
 return 0;
}

extern "C" void pieceBounds015(void*,float,float*,float*){}
