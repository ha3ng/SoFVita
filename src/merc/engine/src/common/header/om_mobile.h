/* SPDX-License-Identifier: GPL-2.0-or-later */
#ifndef OM_MOBILE_H
#define OM_MOBILE_H
#include <math.h>
/* A brief staggered glance, not continuous rear vision. Farther targets must
 * be closer to the side. The rear blind spot remains even at 100 units. */
static inline int OM_GuardGlance(float d2,float dot,float z,float now,int id)
{
    if (d2 > 160.f*160.f || fabsf(z) > .5f) return 0;
    if (dot < (d2 <= 110.f*110.f ? -.97f : -.70f)) return 0;
    return fmodf(now + (float)(id % 17)*.137f,2.4f) < .45f;
}
/* Deliver a newly reported pistol impulse immediately. The recovery curve,
 * remote views and all other weapons keep normal snapshot interpolation. */
static inline float OM_WeaponKick(float old,float current,float lerp,int type,int enabled)
{
    if (enabled && (type==2 || type==3) && current < old && current<0) return current;
    return old + lerp*(current-old);
}
#endif
