#include "eb_accel.h"
#include "eb_dsp.h"
#include <stdlib.h>
#include <string.h>
struct eb_accel { eb_backend backend; eb_fir4 fir; };
struct eb_stream_stats { uint64_t count, histogram[256]; uint32_t crc; };
/* SDK adapter is deliberately unavailable until compiled/tested against an
   approved SDK and a versioned board image; never route hardware to CPU. */
int eb_accel_open(eb_backend backend, eb_accel **out) {
 if (!out) return EB_ACCEL_INVALID;
 *out=NULL;
 if (backend==EB_BACKEND_FRONTPANEL) return EB_ACCEL_UNAVAILABLE;
 if (backend!=EB_BACKEND_CPU && backend!=EB_BACKEND_SIMULATOR) return EB_ACCEL_INVALID;
 eb_accel *ctx=calloc(1,sizeof(*ctx)); if (!ctx) return EB_ACCEL_NOMEM;
 ctx->backend=backend; *out=ctx; return EB_ACCEL_OK;
}
void eb_accel_close(eb_accel *ctx) { free(ctx); }
const char *eb_accel_backend_name(const eb_accel *ctx) {
 return !ctx?"invalid":ctx->backend==EB_BACKEND_CPU?"cpu-reference":"simulator-software-oracle";
}
int eb_accel_reset(eb_accel *ctx) {
 if (!ctx) return EB_ACCEL_INVALID;
 eb_fir4_reset(&ctx->fir); return EB_ACCEL_OK;
}
int eb_accel_fir4(eb_accel *ctx,const int16_t *in,int16_t *out,size_t count) {
 if (!ctx || count>EB_ACCEL_MAX_SAMPLES || (count && (!in || !out))) return EB_ACCEL_INVALID;
 return eb_fir4_process(&ctx->fir,in,out,count);
}
int eb_stream_stats_open(eb_stream_stats **out) {
 if (!out) return EB_ACCEL_INVALID;
 *out=calloc(1,sizeof(**out)); if (!*out) return EB_ACCEL_NOMEM;
 return eb_stream_stats_reset(*out);
}
void eb_stream_stats_close(eb_stream_stats *ctx) { free(ctx); }
int eb_stream_stats_reset(eb_stream_stats *ctx) {
 if (!ctx) return EB_ACCEL_INVALID;
 memset(ctx,0,sizeof(*ctx)); ctx->crc=UINT32_MAX; return EB_ACCEL_OK;
}
int eb_stream_stats_update(eb_stream_stats *ctx,const uint8_t *data,size_t count) {
 if (!ctx || (count && !data)) return EB_ACCEL_INVALID;
 if (count>UINT64_MAX-ctx->count) return EB_ACCEL_OVERFLOW;
 for (size_t i=0;i<count;i++) {
  ctx->histogram[data[i]]++; ctx->crc^=data[i];
  for (unsigned b=0;b<8;b++) ctx->crc=(ctx->crc>>1)^((ctx->crc&1)?UINT32_C(0xedb88320):0);
 }
 ctx->count+=count; return EB_ACCEL_OK;
}
int eb_stream_stats_read(const eb_stream_stats *ctx,uint64_t *count,uint32_t *crc,uint64_t histogram[256]) {
 if (!ctx || !count || !crc || !histogram) return EB_ACCEL_INVALID;
 *count=ctx->count; *crc=ctx->crc^UINT32_MAX;
 memcpy(histogram,ctx->histogram,sizeof(ctx->histogram)); return EB_ACCEL_OK;
}
