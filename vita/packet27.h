// SPDX-License-Identifier: GPL-2.0-or-later
// Consume only single-player temp entities not already emitted by the direct hooks.
static struct {int n,pc,lifetime;int ns,sh[2];unsigned char b[12];vec3_t p[2],dir;} msg27;
Trail27 trails27[32];
Story38 storyFx38[12];
static void emit38(int type,int arg,const float*p){
 static unsigned serial;
 int slot=0;
 for(int i=0;i<12;i++){
  if(!storyFx38[i].type){slot=i;break;}
  if(storyFx38[i].age+(storyFx38[i].type==44?0:2500)>storyFx38[slot].age+(storyFx38[slot].type==44?0:2500))slot=i;
 }
 Story38*e=storyFx38+slot;
 *e=(Story38){.type=type,.arg=arg,.seed=++serial,.rgb={1,1,1}};
 VectorCopy(p,e->p);
#ifdef GLTEST
 if(getenv("TRACE37"))Com_Printf("EMIT38 %d %d\n",type,arg);
#endif
}
static void pos27(const float*p){
 if(p&&msg27.pc<2){VectorCopy(p,msg27.p[msg27.pc]);msg27.pc++;}
}
static void emitTrail011(const float*p,const float*q,int bolt,int sceneArc011){
 static unsigned index;
 Trail27*t=trails27+(index++%32);
 VectorCopy(p,t->a);VectorCopy(q,t->b);t->life=bolt==2?200:bolt?180:110;t->bolt=bolt;
 t->seed=index*2654435761u;t->seg=sceneArc011?3+t->seed%3:6;
}
static void trail27(const float*p,const float*q,int bolt){emitTrail011(p,q,bolt,0);}
static void packet27(void){
 const int type=msg27.b[1];
 if(!skipping&&sv.state==ss_game&&msg27.n>=2&&msg27.b[0]==1){
#ifdef GLTEST
  if(getenv("TRACE37"))Com_Printf("TE37 %d\n",type);
#endif
  const float*p=msg27.p[0];char s[80];vec3_t d;
  VectorSubtract(p,scene.eye,d);
  float volume=.6f*audible38(p);
  if(type==65&&msg27.pc==2)trail27(p,msg27.p[1],0);
  else if(type==9&&msg27.n>2){
   snprintf(s,sizeof s,"weapons/fx/flyby/flyby%d.wav",1+rand27(4));
   runtimeSound(s,1-msg27.b[2]/320.f);
  }else if(type==16){
   int n=1+rand27(3);
   for(int i=0;i<n;i++){
    vec3_t a,b;
    for(int k=0;k<2;k++)a[k]=b[k]=scene.eye[k]+(rand27(2)?1:-1)*(1000+rand27(3001));
    a[2]=scene.eye[2]+2800+rand27(1201);b[2]=scene.eye[2]-500-rand27(701);
    trail27(a,b,1);
   }

  }else if(msg27.pc){
   if(type==0||type==10||type==14){
    float gain=.6f*(1-fmaxf(0,VectorLength(d)-80)*.003f);
    if(gain>0)point012(p,rand27(2)?"ambient/gen/electric/spark1.wav":"ambient/gen/electric/spark2.wav",gain);
    VitaEffect(VFX_CHIPS,p,msg27.dir,(type==10?PROP_WHITE:PROP_SPARK)|(14<<8));
    VitaEffect(VFX_BLAST,p,NULL,type==10?-371:-372);
   }else if(type==13){
    VitaEffect(VFX_BLAST,p,NULL,-373);
   }else if(type==18&&msg27.n>=9){
    // WriteDir(NULL) emits a zero byte, WriteDir(vector) stores a direction.
    const unsigned char *a=msg27.b+msg27.n-7;
    int chunk=a[2]&&a[2]<=34?a[2]:8,size=a[1]?a[1]:1;
    if(chunk!=32)propFull37(VFX_CHIPS,p,msg27.dir,chunk|(a[0]<<8)|(size<<16),a+3,NULL);
    else {
     VitaEffect(VFX_FLESH,p,msg27.dir,a[0]);
     soundDebris37(p,a[6],size,DotProduct(d,d),rand27(3));
    }
   }else if(type==19){
    static const unsigned char blast[4]={0,0,0,255};
    propFull37(VFX_CHIPS,p,msg27.pc==2?msg27.p[1]:NULL,16|(10<<8)|(1<<16),blast,NULL);
   }else if(type==48&&msg27.ns){
    int count=msg27.sh[0]&255;
    propEvent14(VFX_CHIPS,p,NULL,PROP_PAPER|((count?count:5+rand27(6))<<8));
   }else if(type==50&&msg27.ns==2&&msg27.pc==2){
    int count=msg27.sh[1]&255,speed=msg27.sh[0]&255;
    if(!count)count=1+rand27(4);
    propEvent14(VFX_CHIPS,p,msg27.p[1],PROP_CAN|(count<<8)|(speed<<16));
   }else if(type==45&&msg27.n>=6){
    propFull37(VFX_CHIPS,p,NULL,PROP_DUST,NULL,msg27.b+2);
   }else if(type==8&&msg27.n>=3){
    vec3_t q;VectorMA(p,msg27.b[2],msg27.dir,q);
    if(VectorLength(msg27.dir)>.01f)emitTrail011(p,q,2,1);
   }else if(type==58||type==59){
    if(volume>0)point012(p,type==58?"ambient/models/phone/hit.wav":"ambient/models/trashcan/lidspin.wav",volume/.6f);
   }else if((type==46||type==55||type==56)&&msg27.n>=4){
    if(type!=56||msg27.b[3]!=2)VitaEffect(VFX_BLAST,p,NULL,256+msg27.b[2]);
    if(msg27.b[3])point012(p,type==46?"impact/explosion/small.wav":type==55?"impact/explosion/med.wav":"impact/explosion/big.wav",volume/.6f);
   }else if(type==26&&msg27.n>=3){
    if(volume>0)emit38(type,msg27.b[2],p);
   }else if(type==52&&msg27.ns&&msg27.sh[0]>0){
    if(volume>0)emit38(type,msg27.sh[0],p);
   }else if(type==44&&msg27.n>=3){
    emit38(type,msg27.b[2],p);
    point012(p,"weapons/c4/c4exp.wav",volume/.6f);
   }else if(type==54){
    snprintf(s,sizeof s,"weapons/fx/rics/ric%d.wav",1+rand27(3));
    if(volume>0)point012(p,s,volume);
   }else if(type==32){
    if(volume>0)point012(p,"weapons/knife/impact.wav",volume);
    VitaEffect(VFX_CHIPS,p,msg27.dir,PROP_WHITE|(6<<8));
   }else if(type==15||type==28||type==53){
    vec3_t end,zero={0};VectorCopy(p,end);end[2]-=256;
    sof_trace_t tr;trace(p,zero,zero,end,NULL,1,&tr);
    if(tr.fraction<1&&!tr.startsolid){
     static unsigned stamp;Effect11*e=fx11+8+(stamp++%(FX_CAP-8));
     int ms=msg27.lifetime>0?msg27.lifetime:10000;
     *e=(Effect11){.kind=27,.value=type,.life=ms,.duration=ms};
     VectorCopy(tr.endpos,e->p);VectorCopy(tr.plane.normal,e->dir);
    }
   }else if(type==34&&msg27.pc==2){
    vec3_t zero={0};
    for(int i=0;i<10;i++){
     vec3_t dir,end;
     for(int j=0;j<3;j++)dir[j]=msg27.p[1][j]/32.f+(rand27(2001)-1000)*(j==2?.00008f:.00015f);
     VectorMA(p,256+rand27(385),dir,end);
     sof_trace_t tr;trace(p,zero,zero,end,sv_player,0x6000003,&tr);
     if(tr.fraction<1&&!tr.startsolid&&(!tr.ent||tr.ent==EDICT_NUM(0))&&!(tr.surface&&(tr.surface->flags&4)))
      VitaEffect(VFX_IMPACT,tr.endpos,tr.plane.normal,1);
    }
   }
  }
 }
 memset(&msg27,0,sizeof msg27);
}
