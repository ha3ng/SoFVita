// SPDX-License-Identifier: GPL-2.0-or-later
#ifdef VITA
typedef struct {
 unsigned io[4],longest,voices,miss,voiceUs,logic;
 char path[96];
} Trace35;
static Trace35 frame35;
static void read35(const char*name,unsigned us){
 int type=!strncasecmp(name,"ghoul/",6)?0:!strncasecmp(name,"sound/",6)?1:
          !strncasecmp(name,"effects/",8)||!strncasecmp(name,"textures/",9)?2:3;
 frame35.io[type]+=us;
 if(us>frame35.longest){frame35.longest=us;snprintf(frame35.path,sizeof frame35.path,"%s",name);}
}
#endif
