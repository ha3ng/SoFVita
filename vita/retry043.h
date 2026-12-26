// SPDX-License-Identifier: GPL-2.0-or-later
#if defined(VITA) || defined(GLTEST)
#ifndef VITA
#include <sys/stat.h>
#endif
static unsigned saves043[SLOTS],serial043;
static int restoreSlot043(int id){
 Slot *s=&slots[id];
 char path[96];fileName(path,id,"omv");
 FILE *fp=fopen(path,"rb");
 if(!fp)return 0;
 int ok=!fseek(fp,sizeof *s,SEEK_SET)&&restoreMission(fp);
 fclose(fp);
 return ok;
}
#endif

static void applySlot043(const Slot *s){
 poseEpoch++;fight=s->battle;inv=s->bag;zoom=1;visualKick=0;
 memset(marks,0,sizeof marks);yaw=s->yaw;pitch=s->pitch;skill=s->skill;remaining=s->remaining;
 memcpy(active,s->options,sizeof active);
 if(skill==5)memcpy(draft,active,sizeof draft);
}

#if defined(VITA) || defined(GLTEST)
// Existing slot dates have minute precision. Use file time for ties after
// relaunch, and the successful write order on coarse filesystems this run.
static uint64_t fileStamp043(int id){
 char path[96];fileName(path,id,"omv");
#ifdef VITA
 SceIoStat st;
 if(sceIoGetstat(path,&st)<0)return 0;
 SceDateTime t=st.st_mtime;
 return ((((((uint64_t)t.year*13+t.month)*32+t.day)*24+t.hour)*60+t.minute)*60+t.second)*1000000+t.microsecond;
#else
 struct stat st;
 if(stat(path,&st))return 0;
#ifdef __APPLE__
 return (uint64_t)st.st_mtimespec.tv_sec*1000000000+st.st_mtimespec.tv_nsec;
#else
 return (uint64_t)st.st_mtime;
#endif
#endif
}
static int newer043(int a,int b){
 for(int k=0;k<5;k++)if(slots[a].date[k]!=slots[b].date[k])return slots[a].date[k]>slots[b].date[k];
 if(saves043[a]!=saves043[b])return saves043[a]>saves043[b];
 uint64_t x=fileStamp043(a),y=fileStamp043(b);
 return x!=y?x>y:a>b;
}
static int retryCampaign043(void){
 if(arena18||!*scene.path)return 0;
 refresh();
 int order[SLOTS],n=0;
 for(int i=0;i<count;i++){
  int id=ids[i];
  if(!campaign044||slotRun044[id]!=campaign044||!sameStage043[id]||slots[id].options[0]<0||slots[id].options[0]>4)continue;
  int j=n++;
  while(j&&newer043(id,order[j-1])){order[j]=order[j-1];--j;}
  order[j]=id;
 }
 for(int j=0;j<n;j++){
  int id=order[j];
  if(restoreSlot043(id)&&scene.hp>0){
   applySlot043(&slots[id]);
   Com_Printf("RETRY043 restored slot=%d map=%s\n",id+1,scene.path);
   return id+1;
  }
  Com_Printf("RETRY043 invalid slot=%d\n",id+1);
 }
 Com_Printf("RETRY043 restart map=%s\n",scene.path);
 retry16(active[2]);poseEpoch++;visualKick=0;zoom=1;memset(marks,0,sizeof marks);
 return 0;
}
#endif
