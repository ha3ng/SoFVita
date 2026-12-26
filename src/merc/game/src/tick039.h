// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once
#if defined(__vita__) || defined(__arm__)
extern "C" unsigned int sceKernelGetProcessTimeLow(void);
static inline unsigned clock039(){return sceKernelGetProcessTimeLow();}
#else
#include <time.h>
static inline unsigned clock039(){
 struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);
 return unsigned(t.tv_sec)*1000000000u+unsigned(t.tv_nsec);
}
#endif
extern "C" unsigned tick039[19];
enum { BOT39,PRE39,MANAGER39,PLAYER39,EVENT39,ALIVE39,DEAD39,ITEM39,SCRIPT39,END39,
       TOTAL39,MAX39,ENTITY39,GROUP39,DAMAGE39,HITS39,SEAT39,HULL39,SETTLE39 };
struct Time039 {
 unsigned key,start;
 explicit Time039(unsigned k):key(k),start(clock039()){}
 ~Time039(){tick039[key]+=clock039()-start;}
};
