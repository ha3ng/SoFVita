// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once
#include "../tick039.h"
extern "C" unsigned damage042[20];
enum Phase042 { HUMAN042,TRACE042,ZONE042,FX042,MARK042,WOUND042,SEVER042,PAIN042,DEATH042 };
struct Scope042 {
 unsigned phase,begin;
 explicit Scope042(Phase042 p):phase(p),begin(clock039()){}
 ~Scope042(){
  unsigned dt=clock039()-begin;
  damage042[phase]+=dt;
  if(dt>damage042[phase+9])damage042[phase+9]=dt;
 }
};
