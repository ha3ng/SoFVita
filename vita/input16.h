typedef struct {int dir;unsigned next;} Nav16;
static int navTimed035(Nav16*n,int x,int y,int dpad,unsigned now,int root){
 int dir=dpad;
 if(!dir){
  int ax=abs(x-128),ay=abs(y-128),threshold=n->dir?48:78;
  if(ax>threshold||ay>threshold)dir=ay>=ax?(y<128?-1:1):(x<128?-2:2);
 }
 if(!dir){*n=(Nav16){0};return 0;}
 if(dir!=n->dir){n->dir=dir;n->next=now+(root?245000:350000);return dir;}
 if((int)(now-n->next)<0)return 0;
 n->next=now+(root?90000:135000);return dir;
}
static int nav16(Nav16*n,int x,int y,int dpad,unsigned now){return navTimed035(n,x,y,dpad,now,0); }
