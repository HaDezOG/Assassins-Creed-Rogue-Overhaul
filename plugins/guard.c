#include <assert.h>
typedef unsigned long long Q, ULONGLONG;
static ULONGLONG lastPauseDraw;
typedef struct { Q player,entity; ULONGLONG since,seen; } LoadGuard;
static LoadGuard session;
static int stablePlayer(LoadGuard *g,Q c,Q e,ULONGLONG now){
 if(!c||!e){*g=(LoadGuard){0};return 0;}
 if(g->player!=c || g->entity!=e || now-g->seen>1000)*g=(LoadGuard){c,e,now,now};
 g->seen=now;
 return now-g->since>=3500;
}
static int waitPause(ULONGLONG now){ULONGLONG last=lastPauseDraw;return last && now-last<350;}
typedef struct { ULONGLONG epoch; float x,y; int tracking,ready; ULONGLONG sample; } PlayGate;
static int readyToEdit(PlayGate *gate,ULONGLONG epoch,ULONGLONG now,int valid,float x,float y){
 if(!valid || !(x>-1000000 && x<1000000 && y>-1000000 && y<1000000)){
   *gate=(PlayGate){0};return 0;
 }
 if(!gate->tracking || gate->epoch!=epoch){
   *gate=(PlayGate){epoch,x,y,1,0,now};return 0;
 }
 if(gate->ready && gate->epoch==epoch && now>=epoch)return 1;
 float dx=x-gate->x,dy=y-gate->y,dist=dx*dx+dy*dy;
 if(dist>900){gate->x=x;gate->y=y;gate->sample=now;return 0;}
 if(now>=epoch && now-epoch>=8500 && now-gate->sample>=1500 && dist>=1)gate->ready=1;
 return gate->ready;
}

int main(){
 LoadGuard a={0};PlayGate g={0};
 for(int i=1;i<3501;i+=500)assert(!stablePlayer(&a,1,2,i));
 assert(stablePlayer(&a,1,2,3501));
 assert(!readyToEdit(&g,1,3501,1,0,0));
 assert(!readyToEdit(&g,1,8500,1,3,0));
 assert(readyToEdit(&g,1,8501,1,3,0));
 assert(!readyToEdit(&g,1,8502,0,3,0));
 assert(!readyToEdit(&g,1,9000,1,3,0));
 assert(!readyToEdit(&g,1,9001,1,6,0));
 assert(!readyToEdit(&g,1,11000,1,200,0));
 assert(!readyToEdit(&g,1,11001,1,202,0));
 assert(readyToEdit(&g,1,12500,1,202,0));
 assert(!stablePlayer(&a,2,3,13000));
 assert(!readyToEdit(&g,13000,13000,1,20,20));
 assert(!stablePlayer(&a,0,0,13500));
 return 0;
}