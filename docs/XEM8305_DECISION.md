# XEM8305 primary platform — 2026-10-28

Decision: Opal Kelly XEM8305-AU15P is the primary FPGA platform. SYZYGY Hub,
Tang Nano, OrangeCrab and Cynthion are historical alternatives, not primary targets.
Preserve existing CPU, protocol, UART and portable HDL work. No hardware purchase.

## Verification register

| Item | Official evidence checked | Freeze status |
|---|---|---|
| Manual | [XEM8305 manual](https://docs.opalkelly.com/xem8305/) | Reviewed online; archive exact revision/date with final design |
| PCB | [Lifecycle](https://docs.opalkelly.com/xem8305/product-lifecycle/) lists AXX, identified on silkscreen | Actual unit/revision unavailable; firmware version is a different identifier |
| Variant | [FrontPanel IP configuration](https://docs.opalkelly.com/fphdl/vivado-ip-core/technical-reference/configuration-parameters/) distinguishes -1E and -2E | Do not choose speed grade silently: xcau15p-ffvb676-1-e or xcau15p-ffvb676-2-e must match ordered variant and IP BOARD |
| Pinout | [Pins](https://pins.opalkelly.com/pin_list/XEM8305), CSV/XDC export | Reviewed power connections; export, hash and review full mapping before schematic/XDC freeze |
| Examples | [Getting started](https://docs.opalkelly.com/xem8305/getting-started/), [PipeTest](https://docs.opalkelly.com/fpsdk/samples-and-tools/sample-pipetest/) | Sources supplied with SDK; prebuilt board bitfiles published separately |
| Downloads | [Pins downloads](https://pins.opalkelly.com/downloads) lists 20241010-FP534-XEM8305-AU15P.zip | Direct download returned HTTP 403 here; contents and compatibility with SDK 6.1.0 NOT verified |
| SDK | [Release notes](https://docs.opalkelly.com/fpsdk/release-notes/) list 6.1.0 C/C++ on macOS 11+, Intel/Apple Silicon | Approved customer registration required; no approved SDK installed/compiled in this increment |
| License | [Distribution rules](https://docs.opalkelly.com/fpsdk/licensing/), [FPLA](https://www.opalkelly.com/about-us/frontpanel-license/) | Proprietary SDK, not part of our source distribution. Full SDK redistribution prohibited; allowed runtime deployment has conditions and device restrictions. Inventory exact runtime/notices before shipping |
| Vendor synthesis | [Board file](https://docs.opalkelly.com/xem8305/vivado-board-file/) requires Vivado 2021.1.1+ for Artix UltraScale+ | Board file version is not PCB revision. Pin exact Vivado/IP/board-file versions after actual build |

Do not equate a listed download with a locally verified example. Acquire approved
SDK access through the user's existing account when available; do not create
accounts, accept agreements or contact support implicitly.

## macOS host versus FPGA implementation

FrontPanel's macOS host library handles configuration and USB communication;
it does not synthesize VHDL or run place-and-route. The published SDK build matrix
supports macOS Intel and Apple Silicon. Our C library and GHDL simulations run
locally on this Apple Silicon Mac; vendor SDK execution is still untested.

Plan vendor builds on a separate x86-64 Linux machine (for example an exact Ubuntu
22.04 maintenance release supported by the chosen Vivado) or supported Windows
x64. macOS is absent from [AMD's supported OS matrix](https://www.amd.com/en/support/adaptive-socs-and-fpgas/installer-info-general.html).
An ARM Linux container on this Mac is not a supported x86-64 Vivado workstation;
x86 emulation is not an accepted implementation environment without verification.
No Vivado installation was found on PATH. GHDL synthesis is generic structural
analysis, not AU15P placement, routing, timing closure or a bitstream.

License depends on release: [UG973 2025.2](https://docs.amd.com/r/2025.2-English/ug973-vivado-release-notes-install-license/Supported-Devices)
lists AU15P in Standard support. [AMD licensing FAQ](https://www.amd.com/en/products/software/adaptive-socs-and-fpgas/licensing-faq.html)
distinguishes license-free Standard from 2026.1+ BASIC, which requires a free annual
license file. Check the exact release, device tier and any IP licenses; do not
carry forward a blanket claim that all current Vivado versions need no license.

## Architecture and implementation boundary

Public headers remain C with C++ linkage guards; `eb_accel.h` introduces ABI
version 1, opaque handles, explicit backend selection and bounded FIR requests.
Keep symbols additive; never expose SDK classes, STL or C++ exceptions to C callers.
The CPU backend is the numeric reference. The simulator is explicitly named
`simulator-software-oracle`: it uses the same C oracle, not a USB/FPGA timing model.
Independent VHDL equivalence is checked by GHDL. Existing serial diagnostics are
legacy lab tooling and are not the XEM8305 USB data transport.

The FrontPanel backend currently returns EB_ACCEL_UNAVAILABLE, with no automatic
CPU fallback. Implement the internal adapter in C++ if needed after obtaining the
SDK headers/library: catch exceptions, own SDK handles internally, translate SDK
errors, check model/serial and bitstream capability/version, set bounded timeouts,
check complete pipe transfer lengths, reset/reopen after partial jobs, reject stale
sequence IDs, and invalidate output on error. Do not retry a stateful FIR job
without explicit state reset/recovery. The adapter and board image remain open.

Place vendor wrapper, clocks, reset synchronizers and exported XDC under
`gateware/boards/xem8305/`; existing kernel VHDL remains vendor independent.
Use USB 3.0 on the module USB-C port via FrontPanel pipes, not UART. The
[host interface manual](https://docs.opalkelly.com/xem8305/usb-3-0-host-interface/)
specifies a 100.8 MHz pipe clock: use that domain or explicit asynchronous FIFOs.
BOARD_READY is FPGA Y22; it is distinct from carrier power-good. Use the official
okHost/interface constraints. The USB data interface does not provide Vivado JTAG;
a separate 1.8 V JTAG header/cable is needed for ILA/debug.

Initial image profiles: communication/loopback diagnostics; FIR plus integrity
counters; separate experimental entropy research. CRC/histograms detect transfer
faults and describe data; they do not authenticate a device or prove entropy.
No characterized noise source exists. OS random remains the cryptographic default.

## FIR and benchmark contract

Preserve the four-tap gain-2 boxcar baseline: each Q1.15 coefficient is 16384,
signed 16-bit input/output, zero initial history, nearest rounding with ties away
from zero and saturation to [-32768,32767]. Accumulation fits signed 32 bits for
these fixed coefficients; C uses int64_t. History advances only for accepted
samples, persists across batches, and clears on reset. This concrete numeric
baseline is not an application-specific production filter design.

Before claiming acceleration compare identical inputs/initial state/output against
optimized CPU C, including exact equivalence, impulse/step/extremes and random
vectors. Device trial stopwatch starts before packing/copying input and ends after
USB write, FPGA completion, USB read, validation, unpacking and CPU consumption.
Record separate setup/configuration, warm-up and steady-state costs; include
single-job roundtrip, sustained throughput, p50/p95, sample count, batch size,
repeats, machine/USB topology/cable, SDK/firmware/image versions and errors.
Drain/read concurrently with writes or use bounded jobs sized to FIFO capacity;
blind write-then-read can deadlock. Report CPU crossover only after real runs.
The existing Python CPU benchmark includes Python preparation/consumption and is
not an optimized-CPU versus FPGA result. No USB/device timing has been measured.
