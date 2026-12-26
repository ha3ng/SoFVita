// SPDX-License-Identifier: GPL-2.0-or-later
// Only opaque upward facing BSP polygons that survived the main view.
typedef struct {int id;const float *shift;} Receiver018;
static Receiver018 floors018[2048];
static int nf018;
static void collect018(int id,const dface46_t*f,const dplane_t*p,const Brush*b){
 if(!shadow018||nf018>=2048||faces[id].num<3||faces[id].num>64)return;
 if((f->side?-p->normal[2]:p->normal[2])<.63f)return;
 if(b&&(b->angles[0]||b->angles[1]||b->angles[2]))return;
 floors018[nf018++]=(Receiver018){id,b?b->p:NULL};
}
