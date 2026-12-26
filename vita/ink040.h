// SPDX-License-Identifier: GPL-2.0-or-later
// Cache non-transparent pixels. Preserve the original draw and rounding order,
// including a second line's shadow where it overlaps the previous line.
typedef struct {const Letter16 *g; int n; uint16_t pixels[36*40];} Ink040;
static void line040(const char *line,int x,int y,int small){
 static Ink040 slots[128];
 for(int pass=0;pass<9;pass++){
  int k=pass==8?4:pass>=4?pass+1:pass;
  int left=x+k%3-1,top=y+k/3-1;
  const char *s=line;
  while(*s&&left<W){
   const Letter16 *g=glyph16(&s,small);
   Ink040 *c=slots+((g->code*37u+small*13u)&127);
   if(c->g!=g){
    c->g=g;c->n=0;
    for(int j=0;j<40;j++)for(int i=0;i<36;i++){
     int alpha=ink19(g,i,j);
     if(alpha)c->pixels[c->n++]=(j<<10)|(i<<4)|(alpha/17);
    }
   }
   for(int i=0;i<c->n;i++){
    unsigned code=c->pixels[i],u=2*left+((code>>4)&63),v=2*top+(code>>10);
    if(u>=PW19||v>=PH19)continue;
    uint32_t *p=panel19+v*PW19+u;
    if(pass!=8 && !(*p&0xffffff)){*p=0xff000000;continue;}
    unsigned a=(code&15)*17,ink=pass==8?WHITE:0,color=0xff000000;
    for(int b=0;b<=16;b+=8)color|=((((ink>>b)&255)*a+((*p>>b)&255)*(255-a))/255)<<b;
    *p=color;
   }
   left+=g->w;
  }
 }
}
