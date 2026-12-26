// SPDX-License-Identifier: GPL-2.0-or-later
// Touch reports are in panel coordinates even when the framebuffer is 720x408.
enum { HUD_W15=640,HUD_H15=363,TRAY_W15=130,TRAY_H15=95 };
static int touchItem15(int *held,int contacts,int x,int y,int width,int height,int enabled){
 int fresh=!*held&&contacts==1;
 *held=contacts>0;
 return fresh&&enabled&&x>=0&&y>=0&&x<width&&y<height&&
  x*HUD_W15<TRAY_W15*width&&y*HUD_H15>=(HUD_H15-TRAY_H15)*height;
}
#ifdef GLTEST
#include <assert.h>
static void touchTest15(void){
 int held=0;
 for(int i=0;i<3;i++){
  int w=(int[]){1920,960,720}[i],h=(int[]){1088,544,408}[i];
  #define TAP15(n,x,y,on) touchItem15(&held,n,x,y,w,h,on)
  assert(TAP15(1,w/10,h*9/10,1));
  for(int k=0;k<180;k++)assert(!TAP15(1,w/10,h*9/10,1));
  assert(!TAP15(0,0,0,1));
  assert(!TAP15(1,w-1,h-1,1)&&!TAP15(1,1,h-1,1));
  assert(!TAP15(0,0,0,1)&&!TAP15(1,1,h-1,0)&&!TAP15(1,1,h-1,1));
  assert(!TAP15(0,0,0,1)&&!TAP15(2,1,h-1,1)&&!TAP15(1,1,h-1,1));
  assert(!TAP15(0,0,0,1)&&!TAP15(1,10,h/2,1));
  assert(!TAP15(0,0,0,1)&&TAP15(1,1,h-1,1)&&!TAP15(0,0,0,1));
  #undef TAP15
 }
 Com_Printf("TOUCH15 OK panel, 960, 720, hold, release, slide, disabled, multi\n");
}
#endif
