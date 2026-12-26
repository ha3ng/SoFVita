// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once
enum {VFX_PLAYER=1,VFX_MUZZLE,VFX_FLESH,VFX_SPLAT,VFX_IMPACT,VFX_BLAST,VFX_CHIPS,VFX_EFT,VFX_THROW18,VFX_FLASH18,VFX_SURFACE38};
enum { PROP_SPARK=40, PROP_WHITE, PROP_PAPER, PROP_CAN, PROP_DUST, PROP_FOAM, PROP_SMOKE, PROP_LID };
#if defined(__vita__) || defined(GLTEST)
#ifdef __cplusplus
extern "C" void VitaEffect(int,const float*,const float*,int) __attribute__((weak));
#define VITA_FX(k,p,d,v) do { if(VitaEffect) VitaEffect(k,p,d,v); } while(0)
#else
void VitaEffect(int,const float*,const float*,int);
#endif
#else
#define VITA_FX(k,p,d,v) ((void)0)
#endif

#if (defined(__vita__) || defined(GLTEST)) && defined(__cplusplus)
extern "C" void VitaStory32(int,const float*,int,int,int,int,float,const float*,const float*) __attribute__((weak));
#define VITA_STORY32(...) do {if(VitaStory32)VitaStory32(__VA_ARGS__);}while(0)
#else
#define VITA_STORY32(...) ((void)0)
#endif
