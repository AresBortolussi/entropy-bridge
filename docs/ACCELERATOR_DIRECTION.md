# Portable FPGA accelerator direction — 2026-10-28

This extends the project beyond entropy research without claiming an implemented
general-purpose accelerator. Existing host library/protocol work remains reusable.

## Shortlist grounded in manufacturer/project documentation

| Board | Physical envelope | Link | Role |
|---|---|---|---|
| Tang Nano 20K | 54.04 x 22.55 mm | USB-C bridge; current project UART path | Low-cost bring-up and entropy/control prototype |
| OrangeCrab r0.2.1, ECP5 85F option | 50.8 x 22.86 mm | USB-C, FPGA full-speed USB 12 Mbit/s | Compact open-hardware DSP/streaming prototype; host bandwidth limited |
| Cynthion | Enclosure 72 x 60 x 15 mm | USB-C, USB 2.0 high-speed | USB protocol research and streaming acquisition; not a USB4 analyzer |
| Opal Kelly XEM8305-AU15P | Module 83 x 53 mm | USB-C, USB 3.0/FX3/FrontPanel | Higher-throughput accelerator target; needs carrier/power and SDK review |

Specifications, not measured performance of our implementation. XEM8305 dimensions
are from the dedicated specifications page: other product tables show inconsistent
mechanical figures. Carrier/enclosure/thermal envelope must be checked separately.
The module takes power through expansion connectors (5..15 V), so it is not a
finished USB-powered pocket device. Do not purchase it as a plug-in dongle.
OrangeCrab USB bandwidth makes bulk host-memory offload a poor default choice.
Cynthion is strongest when USB research itself is the product requirement.

Sources:
- https://orangecrab-fpga.github.io/orangecrab-hardware/docs/r0.2.1/
- https://github.com/orangecrab-fpga/orangecrab-hardware
- https://www.greatscottgadgets.com/cynthion/
- https://www.greatscottgadgets.com/2023/06-30-updated-cynthion-enclosure/
- https://docs.opalkelly.com/xem8305/specifications/
- https://docs.opalkelly.com/xem8305/introduction/

## Architecture

Portable C ABI -> explicit backend (CPU/reference, simulation, USB UART/bulk or
vendor SDK adapter) -> versioned capabilities -> bounded jobs/streaming kernels.
Keep board definitions, constraints, clocks, transport and portable VHDL separate.
Prefer full-image profiles at first: do not promise dynamic partial reconfiguration.
SDK licensing, redistributability and toolchain compatibility are release gates.

## First workloads and their purpose

1. **Streaming integrity and statistics.** CRC-32 plus counters/histograms over
   captured streams. CRC is an engineering baseline, not cryptographic hashing.
2. **Fixed-point DSP.** FIR filtering, decimation, threshold/event detection on
   directly acquired sensor data. Include saturation/rounding behavior and C oracle.
3. **Entropy research.** Existing source monitoring remains an independent profile;
   high-switching DSP logic may perturb the physical noise source, so do not run
   both and assume the previous entropy characterization still applies.
4. **Security analysis.** Authorized USB protocol capture/validation, using Cynthion
   when that is the target. No implication of USB4/Thunderbolt capture support.

Do not add a generic AI accelerator before there is a concrete model, quantization
and memory/throughput budget. Do not promise AES/SHA offload outperforms modern
CPU hardware instructions; measure the whole path first.

## Acceptance tests

- C reference and HDL simulation match for random vectors and boundary cases.
- Backpressure, reset-mid-frame, timeout, corrupt frame and reconnect tests.
- Report host preprocessing + transfer + FPGA + return latency, not FPGA cycles alone.
- Compare against optimized CPU implementation; include throughput, p50/p95 latency,
  power, resources, timing and crossover batch size. Do not invent results.
- If USB overhead dominates, retain CPU backend or move acquisition/preprocessing
  onto the FPGA. A faster fabric cannot compensate for an unsuitable data path.

## Implemented increment in this update

`gateware/stream_crc32.vhd` and its known-vector testbench are provided as a first
portable kernel. Host reference already exists as eb_crc32. HDL simulation remains
pending on a machine with GHDL; no board integration or speedup claim is made.
