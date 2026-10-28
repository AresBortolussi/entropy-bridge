#include "entropybridge.h"
#include <assert.h>
#include <string.h>
static void put(uint8_t *p,uint32_t v) {for(unsigned i=0;i<4;i++)p[i]=(uint8_t)(v>>(8*i));}
int main(void) {
  assert(eb_crc32("123456789",9)==0xcbf43926u);
  uint8_t wire[24]={0};memcpy(wire,"EB01",4);put(wire+4,4);put(wire+12,EB_FLAG_HEALTH_OK);
  memcpy(wire+16,"test",4);put(wire+20,eb_crc32(wire,20));
  eb_frame frame;uint32_t expected=0;
  assert(eb_decode(wire,24,&frame)==EB_OK);
  assert(frame.length==4&&!memcmp(frame.payload,"test",4));
  assert(eb_accept(&frame,&expected)==EB_OK&&expected==1);
  assert(eb_accept(&frame,&expected)==EB_SEQUENCE);
  frame.flags=EB_FLAG_SIMULATED|EB_FLAG_HEALTH_OK;
  assert(eb_accept(&frame,&expected)==EB_EXPERIMENTAL);
  frame.flags=0;assert(eb_accept(&frame,&expected)==EB_HEALTH);
  wire[16]^=1;assert(eb_decode(wire,24,&frame)==EB_PROTOCOL&&frame.length==0);
  wire[16]^=1;assert(eb_decode(wire,23,&frame)==EB_PROTOCOL);
  put(wire+4,513);assert(eb_decode(wire,24,&frame)==EB_PROTOCOL);
  assert(eb_decode(NULL,0,&frame)==EB_ARGUMENT);
  uint8_t bytes[64];assert(eb_system_random(bytes,sizeof bytes)==EB_OK);
  assert(eb_system_random(NULL,0)==EB_OK);
  assert(eb_system_random(NULL,4)==EB_ARGUMENT);
  return 0;
}
