#ifndef EB_ACCEL_H
#define EB_ACCEL_H
#include <stddef.h>
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
#define EB_ACCEL_ABI_VERSION 1u
#define EB_ACCEL_MAX_SAMPLES 1048576u
typedef enum { EB_BACKEND_CPU=0, EB_BACKEND_SIMULATOR=1, EB_BACKEND_FRONTPANEL=2 } eb_backend;
typedef enum { EB_ACCEL_OK=0, EB_ACCEL_INVALID=-1, EB_ACCEL_UNAVAILABLE=-2,
 EB_ACCEL_NOMEM=-3, EB_ACCEL_OVERFLOW=-4 } eb_accel_status;
typedef struct eb_accel eb_accel;
/* No automatic fallback. On failure *out is NULL. CPU and simulator share the
   numeric oracle; simulator is a software model, never an FPGA timing model.
   Handles are single-threaded; independent handles may run concurrently. */
int eb_accel_open(eb_backend backend, eb_accel **out);
void eb_accel_close(eb_accel *ctx);
const char *eb_accel_backend_name(const eb_accel *ctx);
int eb_accel_reset(eb_accel *ctx);
/* History persists between calls; exact in-place operation allowed, other
   overlap unsupported. Validation failure leaves state/output unchanged. */
int eb_accel_fir4(eb_accel *ctx, const int16_t *in, int16_t *out, size_t count);
/* Opaque streaming CRC-32/ISO-HDLC and unsigned-byte histogram. */
typedef struct eb_stream_stats eb_stream_stats;
int eb_stream_stats_open(eb_stream_stats **out);
void eb_stream_stats_close(eb_stream_stats *ctx);
int eb_stream_stats_reset(eb_stream_stats *ctx);
int eb_stream_stats_update(eb_stream_stats *ctx, const uint8_t *data, size_t count);
int eb_stream_stats_read(const eb_stream_stats *ctx, uint64_t *count,
 uint32_t *crc, uint64_t histogram[256]);
#ifdef __cplusplus
}
#endif
#endif
