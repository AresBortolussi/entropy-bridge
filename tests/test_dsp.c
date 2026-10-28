#include "eb_dsp.h"
#include <assert.h>
#include <stdint.h>
int main(void) {
 eb_fir4 state;eb_fir4_reset(&state);
 int16_t x[]={32767,32767,32767,32767,-32768,-32768,-32768,-32768};
 int16_t y[8];assert(eb_fir4_process(&state,x,y,8)==0);
 assert(y[0]==16384&&y[1]==32767&&y[3]==32767&&y[7]==-32768);
 eb_fir4_reset(&state);int16_t tie=-1;assert(!eb_fir4_process(&state,&tie,&tie,1));assert(tie==-1);
 assert(eb_fir4_process(0,x,y,8)==-1);assert(eb_fir4_process(&state,0,y,1)==-1);
 assert(!eb_fir4_process(&state,0,0,0));return 0;
}
