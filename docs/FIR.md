# The FIR filter

A filter with four coefficients, all equal to 0.5. I chose it because you can redo the sums by hand and it still runs into rounding, saturation and state. It's there to test the method, not to filter a real signal.

## The rules both versions follow

- Input and output are signed 16-bit integers. Each coefficient is 16384 in Q1.15 format, so the total gain is 2.
- The history starts at zero, carries over from one batch to the next and is cleared by a reset. It only moves when a sample is accepted.
- The sum is rounded to the nearest value; exact halves move away from zero.
- The result stops at -32768 and 32767.

The C version is in `src/dsp.c`, the circuit in `gateware/stream_fir4.vhd`. `scripts/verify_hdl.py` runs both for 4,096 cycles, with extreme values, pauses and a reset while the output is waiting.

## How I'll measure speed

There's no board yet, so there is nothing to report. When there is, the clock starts before the data is copied and stops when the CPU has read and checked the result: a circuit that is fast on its own proves nothing if the USB trip costs more. The comparison has to be with optimized C on the same input, and I'll write down batch size, number of runs, median and 95th percentile, and the point where the board starts to win, if there is one.

`benchmarks/fir_cpu.py` only times the CPU side, called from Python.
