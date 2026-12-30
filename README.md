# Entropy Bridge

I write a circuit in VHDL, write the same thing in C, and make them agree number by number.

The main example is a small FIR filter. The C version decides what the right answer is, then a simulation feeds the circuit the same 4,096 cycles, with pauses, resets and values that hit the limit. Around it there's a C library for Linux, macOS and Windows, and the other half of the project: a protocol and a few tools for studying external sources of randomness.

There's no board yet. Everything here runs in software or in simulation, so don't look for speed figures or measured entropy, and don't use it as a random number generator: for cryptography there's the one in your operating system, which `eb_system_random` calls.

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

The script works out the expected values with the C library, hands them to the VHDL testbenches and runs them. You can see [one run, sample by sample](https://aresbortolussi.github.io/progetti/entropy-bridge.html) on my site (in Italian).

## Tools

| Command | Effect |
|---|---|
| `entropy-bridge system 32 > random.bin` | Writes random bytes from the operating system. |
| `entropy-bridge inspect /dev/cu.usbmodemEXAMPLE` | Reads one diagnostic frame from a serial port. On Windows use `\\.\COM10`. |
| `python3 scripts/entropy_lab.py simulate --fault crc` | Checks how a simulated fault is reported. |
| `python3 scripts/entropy_lab.py capture PORT --frames 10` | Records counters and summaries from a device, never the raw bytes. |
| `python3 benchmarks/fir_cpu.py` | Times the FIR filter on the CPU. |

The Python tools need `EB_TEST_LIBRARY`, as above.

## A few rules I stuck to

If you ask for the FPGA and it isn't there, you get `EB_ACCEL_UNAVAILABLE`. The library won't quietly do the work on the CPU and let you think the board did it.

Simulated data is marked as such, and `eb_accept` refuses it, along with damaged frames, unknown flags and gaps in the sequence. The CRC is there for accidents; it won't stop someone who wants to fool you.

## Layout

| Path | Contents |
|---|---|
| `include/`, `src/` | Public API, protocol, serial port and DSP reference. |
| `gateware/` | FIR, CRC, health monitor and UART in VHDL, with their testbenches. |
| `tests/`, `scripts/` | C and Python tests, HDL verification, diagnostic tools. |
| `evidence/` | Recorded output of the tests and of a generic synthesis. |
| `docs/` | Filter, protocol and target board. |

## Documentation

- [Serial protocol, version 1](docs/PROTOCOL.md)
- [The FIR filter: rules and measurements](docs/FIR.md)
- [The board I'm aiming for, and what's missing](docs/BOARD.md)

## Where it comes from

It began as talk, back in 2018. I started working on it around 2024, in Berlin, after talking with others about how random numbers are made, and carried on in 2025 and 2026 talking it over with people on the Python Italia channel.

In 2026 I put the pieces in order with the help of AI, code included.

## Licence

The code is here to be read. To use it, copy it or build on it, [ask me first](LICENSE).
