#ifndef EB_DSP_H
#define EB_DSP_H
#include <stddef.h>
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
/* Four Q1.15 coefficients 16384 (0.5), gain 2 boxcar FIR. Zero history.
   Round nearest, ties away from zero; saturate signed 16 bit. In-place allowed. */
typedef struct { int16_t history[3]; } eb_fir4;
void eb_fir4_reset(eb_fir4 *state);
int eb_fir4_process(eb_fir4 *state, const int16_t *input, int16_t *output, size_t count);
#ifdef __cplusplus
}
#endif
#endif
