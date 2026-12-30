# The board

The target is an [Opal Kelly XEM8305-AU15P](https://docs.opalkelly.com/xem8305/): an AMD Artix UltraScale+ on an 83 x 53 mm module with USB 3.0. I also looked at the Tang Nano 20K, the OrangeCrab and the Cynthion. The first two are cheaper, but their USB link is too slow for moving large batches, and the Cynthion is made for studying USB itself.

I don't have the board. What follows comes from the manuals and has to be checked against the real one. **It is not ready to be manufactured.**

## What's missing

1. The FrontPanel adapter. Today asking for the board returns `EB_ACCEL_UNAVAILABLE`.
2. The top-level design, the clocks and the pin constraints, in `gateware/boards/xem8305/`.
3. A build with Vivado, with its timing and resource reports. What passes today is a generic GHDL synthesis, which says nothing about timing.
4. Tests on the board: loopback, incomplete transfers, timeouts, reconnection, then the FIR filter against the C version.
5. A carrier board with its own power supply.

For entropy there's more to do: a noise source, its raw samples, an estimate of its min-entropy, tests over restarts, voltage and temperature, thresholds that come from those measurements, and an independent review. Until then nothing here should be used for cryptography.

## Tools

- The FrontPanel SDK is proprietary, requires an approved account and can't be redistributed whole. It isn't included here. Read the [distribution rules](https://docs.opalkelly.com/fpsdk/licensing/) before shipping anything.
- Its library runs on macOS, but Vivado doesn't: the build needs x86-64 Linux or Windows.
- The board exists in speed grades -1E and -2E. The Vivado part has to match the one you own: `xcau15p-ffvb676-1-e` or `xcau15p-ffvb676-2-e`.
- Vivado's licence terms change with the version. Check them for the exact release you install.

## USB and clocks

Data goes through FrontPanel pipes, whose clock runs at [100.8 MHz](https://docs.opalkelly.com/xem8305/usb-3-0-host-interface/). Either the filter uses that clock, or an asynchronous FIFO sits in between. Writes and reads have to overlap, or fit in the FIFOs: writing everything and reading later can lock up. USB doesn't carry JTAG, so debugging needs a separate 1.8 V connector.

## Power

The module doesn't take power from USB. It needs a clean supply on its expansion connectors.

| Item | Value |
|---|---|
| Input voltage | 5 to 15 V DC, 12 V recommended |
| Connector input rating | 4 A |
| Ripple | 50 mV peak to peak at most |
| Bank 64 I/O voltage | 0.95 to 1.90 V |
| Banks 84, 85 and 86 I/O voltage | 1.14 to 3.40 V |
| Power good (`XEM8305_PG`) and JTAG | 1.8 V, never pull up to 3.3 V |

The module's own protection trips at 5 A, above what the connector is rated for, so the carrier needs its own limit, a fuse or eFuse and reverse-polarity protection. The I/O supplies must come up after power good. Bank supplies can use the module's sequenced 1.8 V output, or an external regulator, but never both together. External drivers stay off until everything is up, and the design has to be checked on power-down and brownout too.

Main connections, to be checked against the [exported pin list](https://pins.opalkelly.com/pin_list/XEM8305):

| Signal | Contacts |
|---|---|
| Input supply | MC1 91, 93, 95, 97, 99 |
| Return | MC1 92, 94, 96, 98, 100 and every DGND contact |
| Power good | MC1 90 |
| VCCO_84, VCCO_64 | MC1 1 and 3, MC1 2 and 4 |
| Sequenced 1.8 V output | MC2 75, 77, 79 |
| JTAG TCK, TDI, TMS, TDO | MC2 1, 3, 5, 7 |

VCCO_85 and VCCO_86 have to be read from the full export before routing. The mating connectors are the ERF6 series, 5 mm high.

## Case and cooling

I'd like it to fit in about 100 x 100 mm of anodized aluminium, with the chip pressed against the case. Whether that works without a fan depends on a power estimate I can't make yet. Anodizing isn't a safe insulator: screws and standoffs need their own spacers, and the USB shell shouldn't be assumed to be connected to ground.
