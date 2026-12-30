# Entropy Bridge

A C17 library and a set of VHDL modules that must agree bit for bit. The C code defines the expected numbers, and simulation checks the circuits against them before any board exists.

- **DSP:** a fixed-point FIR filter in C and the matching VHDL kernel, compared over 4,096 cycles with stalls, resets and saturation.
- **Entropy research:** a framed serial protocol, a health monitor and diagnostic tools for external noise sources.
- **Host library:** a portable C API for Linux, macOS and Windows.

**Status:** software and simulation work. There is no physical board yet, so nothing here measures hardware speed or real entropy. This is **not a validated random number generator**: for cryptography use the operating system generator, which `eb_system_random` exposes.

## Build

You need CMake and a C17 compiler.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
cmake --install build --prefix ./install --config Release
```

Link against `entropybridge`; the static target on Windows is `entropybridge_static`.

## Check the circuits against C

You need [GHDL](https://github.com/ghdl/ghdl). Set `GHDL` if it is not on the PATH, and use `.dylib` on macOS.

```sh
export EB_TEST_LIBRARY="$PWD/build/libentropybridge.so"
python3 scripts/verify_hdl.py
```

The script asks the C library for the expected samples, generates the VHDL testbench data and runs the simulation. [An example with its samples](https://aresbortolussi.github.io/progetti/entropy-bridge.html) is on the portfolio, in Italian.

## Tools

| Command | Effect |
|---|---|
| `entropy-bridge system 32 > random.bin` | Writes random bytes from the operating system. |
| `entropy-bridge inspect /dev/cu.usbmodemEXAMPLE` | Reads one diagnostic frame from a serial port. On Windows use `\\.\COM10`. |
| `python3 scripts/entropy_lab.py simulate --fault crc` | Checks how a simulated fault is reported. |
| `python3 scripts/entropy_lab.py capture PORT --frames 10` | Records counters and summaries from a device, never the raw bytes. |
| `python3 benchmarks/fir_cpu.py` | Times the FIR filter on the CPU. |

The Python tools need `EB_TEST_LIBRARY`, as above.

## Rules the code follows

- A missing accelerator is an error. Asking for the FPGA returns `EB_ACCEL_UNAVAILABLE`; the work never moves to the CPU in silence.
- Simulated data carries a flag, and `eb_accept` rejects it.
- Damaged frames, unknown flags and gaps in the sequence are rejected. A CRC detects accidents, not an attacker.

## Layout

| Path | Contents |
|---|---|
| `include/`, `src/` | Public API, protocol, serial port and DSP reference. |
| `gateware/` | FIR, CRC, health monitor and UART in VHDL, with their testbenches. |
| `tests/`, `scripts/` | C and Python tests, HDL verification, diagnostic tools. |
| `evidence/` | Recorded output of the tests and of a generic synthesis. |
| `docs/` | Protocol, target board and open work. |

## Documentation

- [Serial protocol, version 1](docs/PROTOCOL.md)
- [What is missing before real hardware](docs/RELEASE_GATES.md)
- [Target board: Opal Kelly XEM8305-AU15P](docs/XEM8305_DECISION.md) and [its carrier](docs/XEM8305_CARRIER.md)
- [Accelerator design and boards considered](docs/ACCELERATOR_DIRECTION.md)
