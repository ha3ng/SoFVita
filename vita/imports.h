// Local-only host. Network and platform presentation callbacks are inert.
// Match SV_RemoveSound. PCM remains pinned for any active mixer voices.
static void local_soundremove(const char *name){
 if(!name)return;
 if(*name=='/'||*name==92)name++;
 if(!*name)return;
 for(int i=1;i<OM_MAX_SOUNDS;i++){
  char*s=sv.configstrings[OM_CS_SOUND(i)];
  if(*s&&!strcasecmp(s,name)){s[0]=0;return;}
 }
}
static int local_addressbanned(const char *address){return 0;}
static void local_ghoulregisterall(void){}
static void local_setrendermodel(sof_edict_t *ent, const char *name){}
static void local_bprintf(int printlevel, const char *fmt, ...){NOTICE27();}
static void local_cprintf(sof_edict_t *ent, int printlevel, const char *fmt, ...){
 if(ent&&ent!=sv_player)return;
 // A null recipient is the server console (including G3 animation diagnostics).
 if(!ent){
  char buf[1024];va_list ap;va_start(ap,fmt);vsnprintf(buf,sizeof buf,fmt,ap);va_end(ap);
  Com_Printf("%s",buf);return;
 }
 NOTICE27();
}
static void local_clprintf(sof_edict_t *to, sof_edict_t *from, int printlevel,
			const char *fmt, ...){if(to&&to!=sv_player)return;NOTICE27();}
static void local_welcomeprint(sof_edict_t *ent){}
static void local_centerprintf(sof_edict_t *ent, const char *fmt, ...){if(ent&&ent!=sv_player)return;NOTICE27();}
static void local_cinprintf(sof_edict_t *ent, int x, int y, int textspeed,
			const char *text){noticeText27(text);}
static void local_captionprint(int printlevel, int id){caption16(id);}
static void local_captionprintent(sof_edict_t *ent, int id){caption16(id);}
static void local_forceconnotify(void){}
static void local_sound(sof_edict_t *ent, int channel, int soundindex, float volume,
			float attenuation, float timeofs, int local){soundAt(ent?ent->s.origin:NULL,soundindex,volume,attenuation,ent?ent->s.number:0,channel,timeofs,local);}
static void local_positioned_sound(const float *origin, sof_edict_t *ent, int channel,
			int soundindex, float volume, float attenuation, float timeofs,
			int local){soundAt(origin,soundindex,volume,attenuation,ent?ent->s.number:0,channel,timeofs,local);}
static void local_loadingprogress(float fraction, int flag){if(flag&&fraction>0&&fraction<=.34f)loading13(34+(int)(fraction*66));}
static void local_multicast(const float *origin, int to){packet27();}
static void local_multicastexclude(const float *origin, int to, int excluded){packet27();}
static void local_unicast(sof_edict_t *ent, int reliable){packet27();}
static void local_WriteChar(int c){}
static void local_WriteByte(int c){if(msg27.n<(int)sizeof msg27.b)msg27.b[msg27.n++]=c;}
static void local_WriteShort(int c){if(msg27.ns<2)msg27.sh[msg27.ns++]=c;}
static void local_WriteLong(int c){msg27.lifetime=c;}
static void local_WriteFloat(float f){}
static void local_WriteString(const char *s){}
static void local_WritePosition(const float *pos){pos27(pos);}
static void local_WriteDir(const float *dir){if(dir){VectorCopy(dir,msg27.dir);}}
static void local_WriteAngle(float f){}
static void local_ReliableWriteByteToClient(int c, int clientnum){}
static void local_ReliableWriteDataToClient(const void *data, int length,
			int clientnum){}
static int local_DirToByte(const float *dir){return 0;}
static void local_SendPlayernameColors(sof_edict_t *ent, int length, int count,
			const void *data){}
static void local_SP_Register(const char *package){package16(package);}
static void local_SP_Print(sof_edict_t *ent, int id, ...){
 // SV_SP_Print in sv_strings.c only dispatches to real clients or broadcasts.
 if(ent&&ent!=sv_player)return;
 if(arena18){
  // DM_GENERIC layout commands (gm_internal.h) target the PC scoreboard.
  // BOARD018 reads scores directly. Never format these as subtitles.
  switch(id){
   case 43: // LAYOUT_RESET ("*")
   case 44: case 45: case 55: // client, team, spectator
   case 57: case 72: // CTF client, Conquer team
#ifdef GLTEST
    Com_Printf("LAYOUT030 %d\n",id);
#endif
    return;
  }
 }
 char buf[1024];va_list args;va_start(args,id);
 int n=format011(buf,sizeof buf,id,args);va_end(args);
 if(n)display011(id,buf);
}
static void local_SP_Print_Obit(sof_edict_t *ent, int id, ...){
 if(!arena18||sv.state!=ss_game)return;
 // gm_clients.cpp passes one client number for world/self deaths and two
 // for weapon kills. Never treat the localized message as a printf template.
 va_list args;va_start(args,id);
 int victim=va_arg(args,int),k=id&255;
 int attacker=((k>=22&&k<=41)||k==48||k==56)?va_arg(args,int):0;
 va_end(args);
 char a[16],b[16];scores18(victim,b);scores18(attacker,a);
 if(!*b)return;
 if(victim==1)matchDeaths024++;else if(attacker==1)matchKills024++;
 pushFeed024(a,b);
#ifdef GLTEST
 Com_Printf("KILL018 %d %s\n",id,feed024.line[feed024.count-1]);
#endif
}
static int local_SP_SPrint(char *buf, int capacity, int id, ...){va_list args;va_start(args,id);int n=format011(buf,capacity,id,args);va_end(args);return n;}
static const char * local_SP_GetStringText(int id){return string16(id);}
static void local_dedicatedprint(const char *text){}
static void local_UnloadPlayerDLL(int isclient){}
#include "chunks.h"

static char * local_cvar_info(int flagmask){return carryInfo15(flagmask);}
static void local_FS_CreatePath(const char *path){}
static sof_game_import_t imports={
 .modelindex=mi,
 .soundindex=si,
 .effectindex=ei,
 .imageindex=ii,
 .soundremove=local_soundremove,
 .addressbanned=local_addressbanned,
 .ghoulregisterall=local_ghoulregisterall,
 .setmodel=setmodel,
 .setrendermodel=local_setrendermodel,
 .argc=argcLocal,
 .argv=argvLocal,
 .args=argsLocal,
 .bprintf=local_bprintf,
 .dprintf=logtext,
 .cprintf=local_cprintf,
 .clprintf=local_clprintf,
 .welcomeprint=local_welcomeprint,
 .centerprintf=local_centerprintf,
 .cinprintf=local_cinprintf,
 .captionprint=local_captionprint,
 .captionprintent=local_captionprintent,
 .forceconnotify=local_forceconnotify,
 .sound=local_sound,
 .positioned_sound=local_positioned_sound,
 .damagetexture=SV_DamageTexture,
 .getmaterials=SV_MaterialList,
 .loadingprogress=local_loadingprogress,
 .multicast=local_multicast,
 .multicastexclude=local_multicastexclude,
 .unicast=local_unicast,
 .WriteChar=local_WriteChar,
 .WriteByte=local_WriteByte,
 .WriteShort=local_WriteShort,
 .WriteLong=local_WriteLong,
 .WriteFloat=local_WriteFloat,
 .WriteString=local_WriteString,
 .WritePosition=local_WritePosition,
 .WriteDir=local_WriteDir,
 .WriteAngle=local_WriteAngle,
 .SZ_WriteByte=w1,
 .SZ_WriteShort=w2,
 .SZ_WriteLong=w4,
 .ReliableWriteByteToClient=local_ReliableWriteByteToClient,
 .ReliableWriteDataToClient=local_ReliableWriteDataToClient,
 .DirToByte=local_DirToByte,
 .SendPlayernameColors=local_SendPlayernameColors,
 .SP_Register=local_SP_Register,
 .SP_Print=local_SP_Print,
 .SP_Print_Obit=local_SP_Print_Obit,
 .SP_SPrint=local_SP_SPrint,
 .SP_GetStringText=local_SP_GetStringText,
 .trace=trace,
 .tracefilter=filtered,
 .pointcontents=SV_PointContents,
 .regiondistance=SV_RegionDistance,
 .inPVS=SV_InPVS,
 .inPHS=SV_InPHS,
 .SetAreaPortalState=CM_SetAreaPortalState,
 .AreasConnected=CM_AreasConnected,
 .GetGhoul=gh,
 .NewPlayerModelInfo=OMGhoul_NewPlayerModel,
 .LoadGhoulFile=OMGhoul_LoadFile,
 .ReadLine=OMGhoul_GetLine,
 .PreloadGSQ=OMGhoul_PreloadList,
 .RegisterGSQSequences=OMGhoul_RegisterList,
 .TurnOffPartsFromGSQ=OMGhoul_PartsOff,
 .configstring=config,
 .SZ_Init=szinit,
 .SZ_Clear=clear,
 .SZ_Write=writebuf,
 .error=fatal,
 .dedicatedprint=local_dedicatedprint,
 .LoadPlayerDLL=gamePlayer,
 .UnloadPlayerDLL=local_UnloadPlayerDLL,
 .flrand=fr,
 .irand=ir,
 .linkentity=SV_LinkEdict,
 .unlinkentity=SV_UnlinkEdict,
 .BoxEdicts=SV_AreaEdicts,
 .Pmove=SV_Pmove,
 .TagMalloc=allocTag,
 .TagFree=drop,
 .FreeTags=freeTags,
 .WriteChunk=local_WriteChunk,
 .ReadChunk=local_ReadChunk,
 .cvar=var,
 .cvar_set=put,
 .cvar_setvalue=putf,
 .cvar_forceset=put,
 .cvar_info=local_cvar_info,
 .cvar_value=Cvar_VariableValue,
 .FS_LoadFile=load,
 .FS_FreeFile=FS_FreeFile,
 .FS_Gamedir=directory,
 .FS_CreatePath=local_FS_CreatePath,
 .FS_FileExists=exists,
 .AddCommandString=queueCommand,
 .playercontext=&sv_playercontext};
