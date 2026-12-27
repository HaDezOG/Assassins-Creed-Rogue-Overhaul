#include <assert.h>
#include <stdio.h>
#include "../common/bc1_safety.h"
#include "../common/red_blades_mode.h"
int main(void) {
  uint32_t a,b,i; size_t row,rows;
  a=3;b=7;i=0xe4e4e4e4; rogue_bc1_endpoints(9,2,&a,&b,&i);
  assert(a==7 && b==3 && i==0xb1b1b1b1);
  a=7;b=3;i=0xe4e4e4e4; rogue_bc1_endpoints(2,9,&a,&b,&i);
  assert(a==3 && b==7 && i==0xe1e1e1e1);
  a=0;b=0;i=UINT32_MAX; rogue_bc1_endpoints(9,2,&a,&b,&i);
  assert(a>b);
  a=7;b=7;i=UINT32_MAX; rogue_bc1_endpoints(2,9,&a,&b,&i);
  assert(a<=b && i==UINT32_MAX);
  assert(rogue_bc1_pitch(1024,256,2048,&row,&rows) && row==2048 && rows==64);
  assert(rogue_bc1_pitch(1024,256,4096,&row,&rows) && row==2048 && rows==64);
  assert(!rogue_bc1_pitch(1024,256,1024,&row,&rows));
  assert(rogue_bc1_pitch(1,1,8,&row,&rows) && row==8 && rows==1);
  assert(!rogue_bc1_pitch(0,1,8,&row,&rows));
  assert(rogue_red_owner(1,0,1,1,1)==ROGUE_RED_HUD);
  assert(rogue_red_owner(1,0,1,0,1)==ROGUE_RED_STANDALONE);
  assert(rogue_red_owner(1,1,1,1,1)==ROGUE_RED_EXPERIMENTAL);
  assert(rogue_red_owner(1,1,0,1,1)==ROGUE_RED_NONE);
  assert(rogue_red_owner(0,0,1,0,0)==ROGUE_RED_NONE);
  puts("BC1 and red-blades ownership regression checks passed"); return 0;
}
