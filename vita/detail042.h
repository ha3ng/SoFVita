// SPDX-License-Identifier: GPL-2.0-or-later
extern unsigned damage042[20],codec042[7],vertex042[13];
static void reset042(void){
 memset(damage042,0,sizeof damage042);memset(codec042,0,sizeof codec042);
 memset(vertex042,0,sizeof vertex042);
}
static void report042(void){
 unsigned *c=codec042,*v=vertex042,*d=damage042;
 Com_Printf("CHUNK042 reuse=%u fresh=%u decode_us=%u max_us=%u max_verts=%u normals_us=%u normals=%u\n",c[0],c[1],c[2],c[3],c[6],c[4],c[5]);
 Com_Printf("VERT042 totals_us sample=%u transform=%u uv=%u expand=%u build=%u peak_us build=%u sample=%u transform=%u uv=%u expand=%u decode=%u mark_reuse=%u mark_new=%u\n",v[0],v[1],v[2],v[3],v[4],v[5],v[6],v[7],v[8],v[9],v[10],v[11],v[12]);
 Com_Printf("HIT042 zones=%u direct=%u totals_us human=%u trace=%u zone=%u fx=%u mark=%u wound=%u sever=%u pain=%u death=%u\n",d[18],d[19],d[0],d[1],d[2],d[3],d[4],d[5],d[6],d[7],d[8]);
 Com_Printf("HITMAX042 us human=%u trace=%u zone=%u fx=%u mark=%u wound=%u sever=%u pain=%u death=%u\n",d[9],d[10],d[11],d[12],d[13],d[14],d[15],d[16],d[17]);
}
