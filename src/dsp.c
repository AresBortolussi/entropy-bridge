#include "eb_dsp.h"
#include <string.h>
void eb_fir4_reset(eb_fir4 *state) { if (state) memset(state,0,sizeof(*state)); }
int eb_fir4_process(eb_fir4 *state,const int16_t *input,int16_t *output,size_t count) {
  if (!state || (count && (!input || !output))) return -1;
  for (size_t i=0;i<count;i++) {
    int16_t x=input[i];
    int64_t acc=((int64_t)x+state->history[0]+state->history[1]+state->history[2])*16384;
    int64_t rounded=acc>=0?(acc+16384)/32768:-((-acc+16384)/32768);
    output[i]=(int16_t)(rounded>32767?32767:rounded< -32768?-32768:rounded);
    state->history[2]=state->history[1];state->history[1]=state->history[0];state->history[0]=x;
  }
  return 0;
}
