// SPDX-License-Identifier: GPL-2.0-or-later
#define WORLD_BREAK40 12
#define MAX_BREAK14 (WORLD_BREAK40+6)
typedef struct {float p[3],dir[3];int water,mat,count,size,life;unsigned serial;int debris37,surface37,tinted37;unsigned char extent37[3],rgba37[4];} Break14;
extern Break14 breaks14[MAX_BREAK14];
extern unsigned serial14;

typedef struct {float p[3],rgb[3];int type,arg,age;unsigned seed;} Story38;
extern Story38 storyFx38[12];
