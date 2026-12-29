# Entropy Bridge

Development-stage C17 library and FPGA research platform for inspecting external
entropy sources. This is **not a validated hardware random number generator**.
The operating-system random backend is usable now; hardware APIs expose diagnostic
frames only. No claim of FIPS/NIST certification, quantum randomness, tamper
resistance, or superiority to the OS generator is made.

## Build and use

```
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
cmake --install build --prefix ./install --config Release
```

Static/shared libraries and `entropybridge.h` are installed. Link against
`entropybridge` (Windows static target: `entropybridge_static`). The OS backend
uses Linux getrandom, macOS SecRandomCopyBytes or Windows BCryptGenRandom.
No custom DRBG or hybrid combiner is implemented.

```
entropy-bridge system 32 > random.bin
entropy-bridge inspect /dev/cu.usbmodemEXAMPLE
```

`system` produces OS random bytes. `inspect` reads one diagnostic frame over a
115200 8N1 serial port exposed by the USB bridge. On Windows use a Win32 COM path
(for example `\\.\COM10`). The library configures the serial link, performs bounded
reads, validates lengths and CRC, and restores POSIX terminal settings on close.
After any framing/partial-read error, close/reopen and reset the producer before
retrying. Do not share a port with another process. CI builds the library and runs
the C tests on Linux, macOS and Windows; serial capture from a physical device is
not verified on any platform.

## Protocol v1

Little-endian packet: ASCII `EB01` (4), payload length u32 (1..512), sequence u32,
flags u32, payload, CRC-32/ISO-HDLC u32 over header+payload. Flag 1: device reports
health OK; flag 2: simulated source. Unknown flags and malformed frames are rejected.
`eb_accept` checks health, simulation and sequence continuity; callers own the
expected sequence. Sequence wrap is modulo 2^32. CRC and counters do not authenticate
the device and cannot prevent deliberate substitution or replay by an attacker.
Do not send keys or trust identity on the basis of this protocol.

## Hardware target and honest boundary

Primary FPGA target: **Opal Kelly XEM8305-AU15P**, USB 3.0 through its USB-C
FrontPanel data interface, with separate carrier power. Tang Nano, SYZYGY Hub and
other candidates are no longer primary targets. Variant and constraints are not
frozen. See [verified decision/toolchain register](docs/XEM8305_DECISION.md) and
[minimal carrier/chassis study](docs/XEM8305_CARRIER.md).

The public C ABI remains independent of the SDK; a future internal FrontPanel
adapter may use C++. `eb_accel.h` provides explicit CPU and software simulator
backends plus streaming CRC/count/histogram. Selecting FrontPanel currently fails
with `EB_ACCEL_UNAVAILABLE`; it never executes a disguised CPU job. Hardware
transport, FPGA image and end-to-end USB benchmarks remain unimplemented.

`gateware/health_monitor.vhd` provides a binary-source repetition/adaptive-proportion
monitor with a startup gate and latched failure. Thresholds are illustrative lab
parameters, not derived from a measured min-entropy estimate. It is a component,
not a complete FPGA image. Testbench:

```
ghdl -a --std=08 gateware/health_monitor.vhd gateware/tb_health_monitor.vhd
ghdl -e --std=08 tb_health_monitor
ghdl -r --std=08 tb_health_monitor --assert-level=error --stop-time=5us
```

No physical board was available for validation. Missing before hardware operation:
source-specific noise circuit, sampling/CDC design, vendor placement constraints,
board-specific top-level integration and verified pin mapping. Portable diagnostic
packetizer/UART components are now simulated against the C decoder; they do not
instantiate a physical noise source. Missing before cryptographic
use: measured entropy, restart/environment tests, justified health thresholds,
reviewed conditioning and integration, and independent security review.

The simulator/PTY tests exercise transport only and never establish physical
entropy. Do not label simulated bytes as hardware output. No raw/noise data is
silently substituted for operating-system random output.

## Tests

C tests cover CRC reference vector, packet limits/corruption, health/simulation/
sequence rejection and OS API behavior. POSIX serial tests use a pseudo-terminal:

```
EB_TEST_LIBRARY="$PWD/build/libentropybridge.so" python3 -m unittest discover -s tests -p 'test_*.py' -v
```

On macOS use the `.dylib` path. Hardware throughput, temperature behavior and
USB-C cable interoperability are explicitly unmeasured.

## DSP and Entropy Lab

The explicit CPU FIR backend and matching portable VHDL kernel are described in
[the accelerator direction](docs/ACCELERATOR_DIRECTION.md). Build with CMake;
`eb_dsp.h` is installed alongside the host API. No FPGA offload is selected silently.

```
EB_TEST_LIBRARY="$PWD/build/libentropybridge.dylib" python3 scripts/verify_hdl.py
EB_TEST_LIBRARY="$PWD/build/libentropybridge.dylib" python3 benchmarks/fir_cpu.py
EB_TEST_LIBRARY="$PWD/build/libentropybridge.dylib" python3 scripts/entropy_lab.py simulate --fault crc
EB_TEST_LIBRARY="$PWD/build/libentropybridge.dylib" python3 scripts/entropy_lab.py capture /dev/cu.usbmodemEXAMPLE --frames 10
```

Set `GHDL` to the simulator executable when it is not on PATH. Linux uses `.so`.
Entropy Lab outputs reproducible JSON with source/simulation flags, sequence and
CRC failures and diagnostic summaries. Capture is explicitly requested, bounded
to 1,000 frames, and never used as OS random output. No raw payload is persisted.
Simulated stuck/health/sequence/CRC faults test reporting, not physical entropy.
GHDL simulation, CTest, OS random and PTY transport now pass on macOS arm64;
see `evidence/` for recorded results. Board synthesis, timing and physical testing
remain open, as do the cryptographic release gates.

## Mappa del repository

La [mappa delle cartelle](DIRECTORY_MAP.md) collega le guide dei percorsi mantenuti.
