// SPDX-License-Identifier: GPL-2.0-or-later
// Host test uses regular user commands and the original TSR1 map entities.
#ifdef GLTEST
void fixturePosition14(int n){
 static const float positions[][3]={{1534,1329,-192},{1295,1377,-192},{1307,1255,-192}};
 edict_t *p=sv_player;
 for(int k=0;k<3;k++){p->s.origin[k]=positions[n][k];p->client->ps.pmove.origin[k]=positions[n][k]*8;p->client->ps.pmove.velocity[k]=0;}
 SV_LinkEdict(p);
}
#endif
