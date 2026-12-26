// SPDX-License-Identifier: GPL-2.0-or-later
// One 2s window. Damage and floor work are nested within the primary stages.
extern unsigned sums039[19],peak039[19];
static void print039(const char *tag,const unsigned *x,unsigned n,unsigned elapsed){
 unsigned used=0;
 for(int i=0;i<10;i++)used+=x[i];
 Com_Printf("%s us=%u bot=%u pre=%u mgr=%u player=%u events=%u alive=%u dead=%u items=%u script=%u end=%u other=%u tail=%u actorMax=%u ent=%u group=%u dmg=%u hitsTotal=%u seat=%u hull=%u settle=%u\n",
 tag,x[10]/n,x[0]/n,x[1]/n,x[2]/n,x[3]/n,x[4]/n,x[5]/n,x[6]/n,x[7]/n,x[8]/n,x[9]/n,
 x[10]>used?(x[10]-used)/n:0,elapsed>x[10]?(elapsed-x[10])/n:0,x[11],x[12],x[13],x[14]/n,x[15],x[16]/n,x[17]/n,x[18]/n);
}
