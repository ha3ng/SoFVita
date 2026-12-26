// SPDX-License-Identifier: GPL-2.0-or-later
// The server may return to idle before the in-view animation finishes.
static void viewClock34(void *gun){
 extern Clip34 clip34(void*,float);
 static unsigned gen;
 static int weapon,start,last,active;
 int now=frame*100+elapsed;
 // PrepareNextInstance exposes a provisional idle while the previous weapon
 // is still being put away. Use the same resting pose as the draw fallback.
 extern void *VitaInventory39(void);
 extern int preview39(void*,void*);
 int pending=preview39(VitaInventory39(),gun);
 Clip34 next=pending?(Clip34){0}:clip34(gun,(frame+2)*.1f+elapsed*.001f);
#ifdef GLTEST
 if(pending&&getenv("TRACE34"))Com_Printf("PREVIEW39 %d \n",scene.gun);
#endif
 Clip34 *out=&scene.view34;
 if(gen!=generation15||weapon!=scene.gun||now<last||scene.remote||!next.count){
  active=0;*out=(Clip34){0};
 }
 gen=generation15;weapon=scene.gun;last=now;
 if(scene.remote||!next.count)return;
 if(next.action){
  if(!active||next.first!=out->first||next.stamp!=out->stamp)start=now;
  *out=next;
  out->phase=(now-start)/out->ms;
  if(out->loop)out->phase=fmodf(out->phase,out->count);
  else out->phase=fminf(out->phase,out->count-1);
 }else if(out->action&&now-start<out->count*out->ms){
  out->phase=(now-start)/out->ms;
 }else *out=next;
 active=next.action;
#ifdef GLTEST
 if(getenv("TRACE34"))Com_Printf("CLOCK34 %d %d %d %.3f %.3f\n",weapon,out->first,out->count,out->ms,out->phase);
#endif
}
