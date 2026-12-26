// SPDX-License-Identifier: GPL-2.0-or-later
// Startup diagnostics stay synchronous. During play only the worker touches the file.
#include <stdatomic.h>
#ifdef VITA
#include <psp2/io/fcntl.h>
#include <psp2/kernel/threadmgr.h>
#endif
enum { capacity43=65536 };
static char bytes43[capacity43];
static atomic_uint head43,tail43,drops43,peakWrite43,stop43;
static atomic_flag producer43=ATOMIC_FLAG_INIT;
static void enqueue43(const char *s,unsigned n){
 if(atomic_flag_test_and_set(&producer43)){atomic_fetch_add(&drops43,1);return;}
 unsigned h=atomic_load(&head43),space=capacity43-(h-atomic_load(&tail43));
 if(n>space)atomic_fetch_add(&drops43,1);
 else{
  unsigned i=h%capacity43,k=capacity43-i;if(k>n)k=n;
  memcpy(bytes43+i,s,k);memcpy(bytes43,s+k,n-k);
  atomic_store(&head43,h+n);
 }
 atomic_flag_clear(&producer43);
}
static void drain43(int fd){
 unsigned t=atomic_load(&tail43),end=atomic_load(&head43);
 while(t!=end){
  unsigned i=t%capacity43,n=capacity43-i;if(n>end-t)n=end-t;
  unsigned start=sceKernelGetProcessTimeLow();
  int written=sceIoWrite(fd,bytes43+i,n);
  unsigned dt=sceKernelGetProcessTimeLow()-start;
  if(dt>atomic_load(&peakWrite43))atomic_store(&peakWrite43,dt);
  if(written<=0)break;
  t+=written;atomic_store(&tail43,t);
 }
}
#ifdef VITA
static int fd43=-1,worker43=-1;
static int writer43(SceSize size,void *args){
 while(!atomic_load(&stop43)){
  sceKernelDelayThread(200000);
  drain43(fd43);
 }
 return 0;
}
static void startJournal43(void){
 if(!journal)return;
 fclose(journal);journal=NULL;
 fd43=sceIoOpen("ux0:data/sof/boot.log",SCE_O_WRONLY|SCE_O_APPEND,0777);
 if(fd43<0)return;
 worker43=sceKernelCreateThread("OMJournal",writer43,0x10000110,0x10000,0,0,NULL);
 if(worker43>=0&&sceKernelStartThread(worker43,0,NULL)<0){
  sceKernelDeleteThread(worker43);worker43=-1;
 }
}
static void finishJournal43(void){
 if(fd43<0)return;
 atomic_store(&stop43,1);
 if(worker43>=0){
  sceKernelWaitThreadEnd(worker43,NULL,NULL);sceKernelDeleteThread(worker43);
 }
 drain43(fd43);sceIoClose(fd43);fd43=-1;
}
#endif
