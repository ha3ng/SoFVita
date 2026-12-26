// SPDX-License-Identifier: GPL-2.0-or-later
// Completed matches only. Scores include penalties, so count kills from obituaries.
typedef struct {unsigned matches,wins,kills,deaths;} Total024;
static Total024 total024;
static int finished024;
static void readTotal024(void){
 Total024 t={0};
 FILE *f=fopen(PREFIX "botstats.cfg","rb");
 if(f){
  if(fscanf(f,"SOF1 %u %u %u %u",&t.matches,&t.wins,&t.kills,&t.deaths)!=4||t.wins>t.matches)t=(Total024){0};
  fclose(f);
 }
 total024=t;
}
static int complete024(void){
 if(finished024)return 1;
 finished024=1;
 char name[16];int score=scores18(1,name),win=1,opponents=0;
 for(int i=2;i<=ARENA_SLOTS;i++){
  int other=scores18(i,name);
  if(!*name)continue;
  opponents++;if(other>=score)win=0;
 }
 if(!opponents)return 1;
 readTotal024();
 total024.matches++;total024.wins+=win;
 total024.kills+=matchKills024;total024.deaths+=matchDeaths024;
 FILE *f=fopen(PREFIX "botstats.cfg","wb");
 int ok=0;
 if(f){
  ok=fprintf(f,"SOF1 %u %u %u %u\n",total024.matches,total024.wins,total024.kills,total024.deaths)>0;
  if(fclose(f))ok=0;
 }
 if(!ok)Com_Printf("Bot stats save failed\n");
 return 1;
}
static void ratio024(char *s,size_t n,unsigned kills,unsigned deaths){
 if(deaths)snprintf(s,n,"%.2f",(double)kills/deaths);
 else snprintf(s,n,"–");
}
