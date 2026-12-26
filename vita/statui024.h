// SPDX-License-Identifier: GPL-2.0-or-later
static void drawStats024(void){
 static const char *const titles[4][5]={
  {"경기","단독 1위","처치","사망","K/D"},
  {"Matches","Wins","Kills","Deaths","K/D"},
  {"Spiele","Siege","Kills","Tode","K/D"},
  {"Parties","Victoires","Éliminations","Morts","K/D"}
 };
 label(UI_STATS16,26,12,GREEN);
 for(int i=0;i<9;i++){
  char s[24];snprintf(s,sizeof s,"%d",stats16[i]);
  textUI16(menus16[language16][UI_S0+i],40,36+i*15,WHITE,1);
  textUI16(s,437-width16(s,1),36+i*15,WHITE,1);
 }
 rect(28,174,424,1,0xff434b39);
 textUI16(L018(0),30,176,GREEN,1);
 unsigned v[]={total024.matches,total024.wins,total024.kills,total024.deaths};
 for(int i=0;i<5;i++){
  const char *t=titles[language16==4?1:language16][i];
  char s[32];if(i==4)ratio024(s,sizeof s,v[2],v[3]);else snprintf(s,sizeof s,"%u",v[i]);
  int x=70+i*85;
  textUI16(t,x-width16(t,1)/2,192,DIM,1);
  textUI16(s,x-width16(s,1)/2,208,WHITE,1);
#ifdef GLTEST
  while(*t)assert(glyph16(&t,1)->code!='?');
#endif
 }
}
