# Release gates

## Host software implemented
- C17 shared/static library, bounded wire decoder and CRC reference test.
- POSIX and Windows serial adapters; POSIX tested through pseudo-terminal.
- OS random provider for Linux/macOS/Windows; Linux tested locally.
- CLI for OS random output and serial diagnostics.
- CMake build/install and prepared multi-OS workflow.

## Gateware component implemented
- Repetition test, binary adaptive-proportion window and startup gate.
- Sticky failure and reset, illustrative thresholds.
- Health and CRC testbenches pass with GHDL 6.0.0 on macOS arm64.
- FIR C/HDL equivalence passes 4,096 cycles including reset and backpressure.
- CPU batch timing and explicit simulation/diagnostic capture tools are implemented.

## Required before a working FPGA prototype
- XEM8305-AU15P variant/revision, approved SDK/examples and exported XDC verification.
- No purchase is authorized; physical validation awaits available hardware.
- Noise-source architecture and vendor primitives/placement constraints.
- CDC/sampling analysis. Do not directly use metastable signals as arbitrary logic.
- Portable UART/packetizer are simulated; board top-level/pin constraints remain open.
- Synthesis/timing report, resource budget and test on the actual board.

## Required before cryptographic hardware output
- Raw sample acquisition, min-entropy estimation and restart testing.
- Measured behavior across operating voltage/temperature/environment.
- RCT/APT thresholds derived from the source model; illustrative defaults are not valid evidence.
- Reviewed conditioning, fault handling and operational-mode policy.
- Threat model covering physical source manipulation, bridge/firmware substitution,
  compromised host and supply chain; CRC is not device authentication.
- Independent review; no certification claim without the actual process.

No all-clear is implied by successful host tests. Until these gates are met,
cryptographic callers use eb_system_random, not device payloads.

## Portable diagnostic UART increment

`diagnostic_packetizer.vhd`, `uart_tx.vhd` and `diagnostic_uart.vhd` implement
one-byte EB01 diagnostic frames, sequence counting and CRC with backpressure.
The default source flag is simulated. No source is instantiated: the integrator
must supply synchronous samples and reset. The UART testbench serializes two
frames at a reduced simulation divider; the host C decoder verifies payload,
CRC, flags and sequence, and eb_accept rejects the simulated frames.
The default divider 234 approximates 115200 baud from 27 MHz; it is a parameter,
not proof of a board clock or pin mapping. There is no complete noise-source image.
GHDL generic synthesis succeeds for FIR; that is not vendor place-and-route,
physical resource accounting, CDC sign-off or a board timing report.

## XEM8305 integration gates

The primary platform decision is final; exact speed grade, pin constraints, carrier
schematic/layout, power budget and thermal/mechanical assembly remain unfrozen.
See XEM8305_DECISION.md and XEM8305_CARRIER.md. FrontPanel SDK adapter and board
image are not implemented; runtime request fails explicitly. Separate the host
macOS build from supported x86-64 Linux/Windows Vivado implementation. Validate
loopback, partial transfer/timeouts/reconnect, FIR equivalence and full roundtrip
CPU→USB→FPGA→USB→CPU against optimized CPU before reporting acceleration.
