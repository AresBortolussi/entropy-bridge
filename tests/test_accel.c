#include "eb_accel.h"
#include "entropybridge.h"
#include <assert.h>
#include <string.h>
int main(void) {
 eb_accel *cpu=NULL,*sim=NULL,*hw=NULL;
 assert(eb_accel_open(EB_BACKEND_FRONTPANEL,&hw)==EB_ACCEL_UNAVAILABLE && !hw);
 assert(eb_accel_open((eb_backend)99,&hw)==EB_ACCEL_INVALID && !hw);
 assert(!eb_accel_open(EB_BACKEND_CPU,&cpu));
 assert(!eb_accel_open(EB_BACKEND_SIMULATOR,&sim));
 assert(strcmp(eb_accel_backend_name(cpu),eb_accel_backend_name(sim)));
 int16_t x[]={-32768,-1,0,1,32767,32767,32767,32767},a[8],b[8];
 assert(!eb_accel_fir4(cpu,x,a,8));
 assert(eb_accel_fir4(sim,NULL,b,1)==EB_ACCEL_INVALID);
 assert(!eb_accel_fir4(sim,x,b,3));assert(!eb_accel_fir4(sim,x+3,b+3,5));
 assert(!memcmp(a,b,sizeof(a)));
 assert(!eb_accel_reset(cpu));memcpy(b,x,sizeof(x));
 assert(!eb_accel_fir4(cpu,b,b,8));assert(!memcmp(a,b,sizeof(a)));
 assert(eb_accel_fir4(cpu,x,b,EB_ACCEL_MAX_SAMPLES+1u)==EB_ACCEL_INVALID);
 eb_accel_close(cpu);eb_accel_close(sim);
 eb_stream_stats *s=NULL;uint64_t count,h[256];uint32_t crc;
 assert(!eb_stream_stats_open(&s));assert(!eb_stream_stats_read(s,&count,&crc,h));assert(!count && !crc);
 const uint8_t data[]="123456789";
 assert(!eb_stream_stats_update(s,data,4));assert(!eb_stream_stats_update(s,NULL,0));
 assert(eb_stream_stats_update(s,NULL,1)==EB_ACCEL_INVALID);
 assert(!eb_stream_stats_update(s,data+4,5));assert(!eb_stream_stats_read(s,&count,&crc,h));
 assert(count==9 && crc==0xcbf43926u && h['1']==1 && h[0]==0);
 assert(!eb_stream_stats_reset(s));
 uint8_t all[256];for (unsigned i=0;i<256;i++) all[i]=(uint8_t)i;
 for(unsigned i=0;i<7;i++) assert(!eb_stream_stats_update(s,all,256));
 assert(!eb_stream_stats_read(s,&count,&crc,h));assert(count==1792);
 for(unsigned i=0;i<256;i++) assert(h[i]==7);
 uint8_t joined[1792];
 for(unsigned i=0;i<7;i++) memcpy(joined+i*256,all,256);
 assert(crc==eb_crc32(joined,sizeof(joined)));
 eb_stream_stats_close(s);return 0;
}
