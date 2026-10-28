# Minimal carrier and enclosure study — preliminary, not fabrication ready

Source basis: [power manual](https://docs.opalkelly.com/xem8305/powering-the-xem8305/),
[design guide](https://docs.opalkelly.com/xem8305/hardware-design-guide/),
[expansion connectors](https://docs.opalkelly.com/xem8305/expansion-connectors/),
[Pins](https://pins.opalkelly.com/pin_list/XEM8305) and
[mechanical specifications](https://docs.opalkelly.com/xem8305/specifications/).
Final schematic, regulator selection, current margins and layout require the full
pin export and exact hardware revision. No board or enclosure has been ordered.

## Version 1 power concept

Separate regulated 12 V DC supply -> keyed DC input -> fuse/eFuse, reverse-input
protection and filtering -> input-current measurement -> MC1 VDCIN. USB-C carries
data; never assume its VBUS powers the module. One input source only.

Official module limits: clean 5..15 V DC, 12 V recommended, 4 A connector input
rating, 50 mV peak-to-peak maximum ripple. The onboard 5 A current protection is
not permission to exceed the connector rating. Carrier protection/current limit
must respect connector, trace, contact and supply ratings including derating.
External VCCO rails must follow onboard power-good; XEM8305_PG is a 1.8 V signal.
HP bank 64 permits 0.95..1.90 V, HD banks 84/85/86 permit 1.14..3.40 V.

Initial I/O proposal: 1.8 V on all expansion banks, no external high-current loads.
The module's sequenced 1.8 V output can supply VCCO when carrier-connected, subject
to available rail-current budget. Do not also connect an external regulator to that
output. Alternative: separate low-noise VCCO regulator(s) with enable/level
translation driven by PG, checked thresholds, discharge and reverse-current
blocking. Select one topology after calculating bank/dynamic/decoupling demand.
Hold external drivers disabled until their rails and FPGA are valid; analyze power
down, brownout, hot-plug and back-powering as well as startup. Never use a 3.3 V
pull-up on the 1.8 V PG/JTAG domain.

## Connections to review against exported pinout

| Signal | Published carrier connection |
|---|---|
| VDCIN | MC1 91,93,95,97,99; distribute across all rated contacts |
| Return | MC1 92,94,96,98,100 and all applicable DGND contacts |
| Power good | MC1 90 |
| VCCO_84 / VCCO_64 | MC1 1,3 / 2,4 |
| Sequenced 1.8 V output | MC2 75,77,79 |
| JTAG TCK/TDI/TMS/TDO | MC2 1/3/5/7; 1.8 V interface |
| Internal SYSMON reference option | MC2 14 VREFP to MC2 16 GNDADC, per official guide |

VCCO_85/86 contacts must be taken from the complete export before routing. MC1 is
100 pins and MC2/MC3 are 80 pins each. Official mating series ERF6 uses a 5 mm mated
height for listed parts; orient footprints from the mating drawing, not a mirrored
screen image. Populate MC1 and MC2 for power/I/O/debug; MC3 can remain unused in the
first USB/FIR carrier, subject to mechanical support review. Do not route GTH,
PCIe or QSFP merely because the reference breakout includes them.

Provide labeled paired ground test points for input before/after protection,
VDCIN at MC1, each VCCO, 1.8 V and PG. Add current-sense provision with Kelvin pads
and optional bypass after reviewing burden voltage; include oscilloscope access
for ripple and startup/shutdown. Reserve isolated JTAG access, reset/recovery,
fan power footprint and optional temperature sensor pads. Probe access must remain
possible with the assembly installed. Avoid placing exposed supply pads under
conductive chassis features.

## Power and thermal worksheet to fill before selecting supply/heatsink

For each image record clock rates, toggle assumptions, LUT/FF/DSP/BRAM use, DDR4
use, USB/interface activity, bank capacitance and currents. Combine vendor power
estimate with regulator efficiencies, carrier conversion losses, fan and input
inrush. Calculate total input current and margins per rail and connector. DDR4
is not required by the initial small streaming FIR and must not be budgeted as
free. No numerical consumption estimate is claimed before this design exists.

Use P_total and maximum intended ambient to allocate allowed thermal resistances:
Tj = Tamb + P_device*(theta_jc + theta_interface + theta_spreader_to_ambient), with
coupled heating checked for FPGA, SDRAM and regulators. Validate estimates under
sustained worst-case traffic and blocked/reduced airflow once hardware exists.
Do not select passive-only cooling before the budget supports it.

## Anodized aluminium chassis

Target approximately 100 x 100 mm footprint; height remains undetermined. The
module itself is 83 x 53 mm. Fit-check STEP/mechanical drawing plus carrier, 5 mm
connector stack, mounting hardware, DC connector, USB-C plug/cable bend radius,
probe access and thermal assembly before claiming the target achieved. BRK8305
is a design reference, not a required final carrier or evidence of enclosure fit.

Use four supported corner mounting points with controlled standoff height and
mechanical loads off the mezzanine contacts. Module mounting holes are electrically
isolated, but screws, washers and carrier clearances still need a contact review.
Use insulating spacers/washers/barriers where needed: anodizing is not a dependable
safety insulator. Define a deliberate chassis/shield/ground connection and ESD
path; do not assume the USB shell is directly shorted to digital ground.

Proposed thermal path: device -> electrically appropriate interface pad -> machined
spreader -> chassis, with compression/load limits checked against the package.
Alternatively reserve fansink volume and carrier fan supply. Avoid stressing the
PCB through the heatsink and keep regulator/SDRAM heat in the analysis. Wall
thickness, venting and heatsink dimensions await power/thermal calculations.

A future single-cable version is a separate USB-C/PD design: role/PD negotiation,
source capabilities, voltage conversion, startup/inrush, protection, brownout and
combined data/power topology must be verified. No passive VBUS wiring or assumed
host power budget is approved by this study.
