#ifndef ENTROPYBRIDGE_H
#define ENTROPYBRIDGE_H
#include <stddef.h>
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
#define EB_MAX_PAYLOAD 512u
#define EB_HEADER_BYTES 16u
#define EB_FLAG_HEALTH_OK 1u
#define EB_FLAG_SIMULATED 2u
typedef enum { EB_OK=0, EB_ARGUMENT=-1, EB_IO=-2, EB_PROTOCOL=-3,
               EB_HEALTH=-4, EB_SEQUENCE=-5, EB_EXPERIMENTAL=-6 } eb_result;
typedef struct {uint32_t sequence, flags;size_t length;uint8_t payload[EB_MAX_PAYLOAD];} eb_frame;
typedef struct eb_device eb_device;
/* USB bridge exposed as a serial port, 115200 8N1. Exclusive ownership expected.
   Read returns diagnostic frames only; caller must inspect flags. */
eb_result eb_device_open(const char *port,eb_device **device);
eb_result eb_device_read(eb_device *device,eb_frame *frame,unsigned timeout_ms);
void eb_device_close(eb_device *device);
/* Stable wire decoder, suitable for UART/USB adapters. Not authentication. */
uint32_t eb_crc32(const void *buffer,size_t length);
eb_result eb_decode(const uint8_t *wire,size_t length,eb_frame *frame);
/* Diagnostic acceptance only: rejects bad health, simulated and out-of-order frames.
   Even accepted bytes are NOT validated cryptographic entropy. */
eb_result eb_accept(const eb_frame *frame,uint32_t *expected_sequence);
/* OS CSPRNG; success fills the entire buffer, failure clears it. */
eb_result eb_system_random(void *buffer,size_t length);
const char *eb_version(void);
#ifdef __cplusplus
}
#endif
#endif
