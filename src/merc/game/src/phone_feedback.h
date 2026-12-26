// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once
// Events 1..19 are attack ids from player/src/pm_tables.cpp, including secondary fire.
enum { PHONE_RELOAD=20, PHONE_LAND, PHONE_HIT, PHONE_BLAST, PHONE_ARMOR };
#if defined(__ANDROID__) && !defined(OM_NO_PHONE)
void PhonePulse(edict_t *owner, int event, int amount);
void PhoneBlast(const float *center, float magnitude);
#else
inline void PhonePulse(edict_t *, int, int) {}
inline void PhoneBlast(const float *, float) {}
#endif
