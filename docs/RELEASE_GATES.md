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
- Testbench prepared. No local HDL simulator was available; CI has not run yet.

## Required before a working FPGA prototype
- Board purchase and revision check; no purchase performed.
- Noise-source architecture and vendor primitives/placement constraints.
- CDC/sampling analysis. Do not directly use metastable signals as arbitrary logic.
- UART transmitter, packetizer and top-level pin constraints.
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
