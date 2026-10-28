#define _POSIX_C_SOURCE 200809L
#include "entropybridge.h"
#include <string.h>
#include <limits.h>
#ifdef _WIN32
#include <windows.h>
#include <bcrypt.h>
#elif defined(__APPLE__)
#include <Security/Security.h>
#else
#include <errno.h>
#include <sys/random.h>
#endif

const char *eb_version(void) {return "0.1.0-dev";}
static uint32_t le32(const uint8_t *p) {
  return (uint32_t)p[0]|((uint32_t)p[1]<<8)|((uint32_t)p[2]<<16)|((uint32_t)p[3]<<24);
}
uint32_t eb_crc32(const void *buffer,size_t length) {
  const uint8_t *p=buffer;uint32_t crc=UINT32_MAX;
  for(size_t i=0;i<length;i++) {
    crc^=p[i];
    for(unsigned j=0;j<8;j++) crc=(crc>>1)^(0xedb88320u&(0u-(crc&1u)));
  }
  return ~crc;
}
eb_result eb_decode(const uint8_t *wire,size_t length,eb_frame *frame) {
  if(!wire||!frame) return EB_ARGUMENT;
  memset(frame,0,sizeof(*frame));
  if(length<20u||memcmp(wire,"EB01",4)) return EB_PROTOCOL;
  uint32_t n=le32(wire+4);
  if(n==0u||n>EB_MAX_PAYLOAD||length!=(size_t)n+20u) return EB_PROTOCOL;
  if(eb_crc32(wire,length-4u)!=le32(wire+length-4u)) return EB_PROTOCOL;
  frame->sequence=le32(wire+8);frame->flags=le32(wire+12);
  if(frame->flags&~(EB_FLAG_HEALTH_OK|EB_FLAG_SIMULATED)) {memset(frame,0,sizeof(*frame));return EB_PROTOCOL;}
  frame->length=n;memcpy(frame->payload,wire+16,n);return EB_OK;
}
eb_result eb_accept(const eb_frame *frame,uint32_t *expected) {
  if(!frame||!expected||!frame->length||frame->length>EB_MAX_PAYLOAD) return EB_ARGUMENT;
  if(frame->flags&~(EB_FLAG_HEALTH_OK|EB_FLAG_SIMULATED)) return EB_PROTOCOL;
  if(frame->flags&EB_FLAG_SIMULATED) return EB_EXPERIMENTAL;
  if(!(frame->flags&EB_FLAG_HEALTH_OK)) return EB_HEALTH;
  if(frame->sequence!=*expected) return EB_SEQUENCE;
  *expected+=1u;return EB_OK;
}
static void clear(void *p,size_t n) {volatile uint8_t *v=p;while(n--) *v++=0;}
eb_result eb_system_random(void *buffer,size_t length) {
  if(!buffer&&length) return EB_ARGUMENT;
  if(!length) return EB_OK;
  uint8_t *p=buffer;size_t done=0;
  while(done<length) {
    size_t chunk=length-done;if(chunk>1048576u) chunk=1048576u;
#ifdef _WIN32
    if(BCryptGenRandom(NULL,p+done,(ULONG)chunk,BCRYPT_USE_SYSTEM_PREFERRED_RNG)!=0) goto fail;
    done+=chunk;
#elif defined(__APPLE__)
    if(SecRandomCopyBytes(kSecRandomDefault,chunk,p+done)!=errSecSuccess) goto fail;
    done+=chunk;
#else
    ssize_t n=getrandom(p+done,chunk,0);
    if(n<0) {if(errno==EINTR) continue;goto fail;}
    if(!n) goto fail;
    done+=(size_t)n;
#endif
  }
  return EB_OK;
fail:
  clear(buffer,length);return EB_IO;
}
