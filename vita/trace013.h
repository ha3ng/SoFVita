// SPDX-License-Identifier: GPL-2.0-or-later
typedef struct {unsigned mesh041,submit041,shadow041,uploads041,brushes,build,model,peak,stage[11],count; int id;} Render013;
extern int c_brush_traces;
static Render013 render013;
#ifdef VITA
#define now013 sceKernelGetProcessTimeLow
#else
#include <time.h>
static unsigned now013(void){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return (unsigned)t.tv_sec*1000000u+t.tv_nsec/1000;}
#endif
unsigned modelClock013(void){return now013();}
unsigned buildTime013;
extern void stats013(unsigned*);
static unsigned last013;
static void step013(int stage){
 unsigned now=now013();render013.stage[stage]+=now-last013;last013=now;
}
