// SPDX-License-Identifier: GPL-2.0-or-later
// Pick the next test encounter from hostile spawn records in the original BSP.
static int advanceZone(void){
 if(inv.zone>=2||alive())return 0;
 Guard next[4]={0};int n=0;
 char *base=CM_EntityString(),*s=base;
 while(n<fight.n&&(s=strstr(s,"\"m_nyc_mskinhead"))){
  char *a=s,*end=strchr(s,'}');if(!end)break;
  while(a>base&&*a!='{')a--;
  char *o=strstr(a,"\"origin\"");s=end+1;
  float x,y,z;
  if(!o||o>end||sscanf(o+10,"%f %f %f",&x,&y,&z)!=3)continue;
  if(inv.zone==0){
   if(x< -200||x>230||y<1250||y>1550)continue;
  }else if(x<500||x>1000||y<900||y>1500)continue;
  int ok=0;for(int h=-44;h<=28;h+=8)if(floorAt(x,y,z+h,next[n].p)&&fabsf(next[n].p[2]-z)<64){ok=1;break;}if(!ok)continue;
  next[n].hp=90;next[n].wait=1700+430*n;n++;
 }
 if(!n)return 0;
 inv.zone++;inv.notice=3+inv.zone;inv.noticeMs=3800;
 memcpy(fight.enemy,next,sizeof next);fight.n=n;inv.quiet=0;poseEpoch++;
 Com_Printf("Zone %d: %d guards\n",inv.zone+1,n);
 return 1;
}
