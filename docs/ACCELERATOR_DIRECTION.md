# Portable FPGA accelerator direction — historical comparison

**Superseded decision:** XEM8305-AU15P is now the primary target. The shortlist
below is retained as history, not a pending board selection. Read
[XEM8305_DECISION.md](XEM8305_DECISION.md) and [XEM8305_CARRIER.md](XEM8305_CARRIER.md).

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
portable kernel. Host reference already exists as eb_crc32. HDL simulation was subsequently verified with GHDL (see below); no board integration or speedup claim is made.

## Verified software increment on macOS arm64

The portable gain-2 four-tap Q1.15 boxcar FIR is implemented in
`gateware/stream_fir4.vhd` and `src/dsp.c`, with a C ABI in `eb_dsp.h`.
It rounds nearest (ties away from zero), saturates to signed 16 bits, starts
with zero history and preserves history across input bubbles. A one-slot elastic
output register holds data under backpressure. Reset clears history and output.
`verify_hdl.py` executes GHDL against the C oracle for 4,096 deterministic cycles,
including boundary values, saturation, reset while stalled and output backpressure.
The existing CRC and health monitor testbenches also pass with GHDL 6.0.0.

`benchmarks/fir_cpu.py` records host preparation, C ABI/filter execution and host
result consumption for 16..65,536 samples. Machine-specific results are under
`evidence/`. There is no device backend measurement, transfer measurement,
optimized CPU comparison or FPGA speedup claim. CPU remains the executable backend.
The gain-2 filter is a numeric/transport baseline, not a production signal design.

## Carrier, thermal and licensing decision gates

All candidates remain within the nominal module/board envelope of 100 x 100 mm;
a complete carrier, connectors, cable bend radius and enclosure must also fit.
Tang/OrangeCrab can begin with onboard USB power; sensor carrier consumption and
regulator margins still need a budget. Cynthion port power roles must follow its
hardware documentation. XEM8305 requires a mating carrier and external 5..15 V
power through its expansion connectors; USB-C alone does not power a complete unit.

For each full design record rail current, FPGA junction estimate, ambient limit,
heatsink volume and airflow. No measured power/thermal values are available here.
Start with passive cooling only after a resource/switching estimate supports it.

OrangeCrab upstream LICENCE-CERN-OHL identifies CERN OHL v1.2; preserve notices and review
obligations for modified distributed boards. Cynthion is open hardware but its
hardware, gateware and host packages have separate licenses: inventory the exact
revisions before redistribution. Gowin tool licensing and macOS support remain
separate gates from Tang board ownership. XEM8305 needs review of AMD Vivado device
support and Opal Kelly FrontPanel SDK redistribution terms; do not infer a
commercial redistribution right from a download link. No vendor SDK is bundled.
The bare module specifications are not an approved portable product design.

Manufacturer pages rechecked for this increment:
https://docs.opalkelly.com/xem8305/specifications/
https://orangecrab-fpga.github.io/orangecrab-hardware/docs/r0.2.1/
https://www.greatscottgadgets.com/cynthion/
https://wiki.sipeed.com/hardware/en/tang/tang-nano-20k/nano-20k.html

License checked directly: https://github.com/orangecrab-fpga/orangecrab-hardware/blob/main/LICENCE-CERN-OHL
Cynthion repository metadata reports BSD-3-Clause; review each distributed component separately.
