# Serial protocol, version 1

Fields are little-endian. The link is 115200 baud, 8N1.

| Field | Size | Meaning |
|---|---|---|
| Magic | 4 bytes | ASCII `EB01`. |
| Payload length | u32 | From 1 to 512. |
| Sequence | u32 | Increases by one for each frame, modulo 2^32. |
| Flags | u32 | Bit 0: the device reports health OK. Bit 1: simulated source. |
| Payload | variable | Diagnostic bytes. |
| CRC | u32 | CRC-32/ISO-HDLC over header and payload. |

Unknown flags and malformed frames are rejected. `eb_accept` also checks health, simulation and sequence; the caller keeps the expected sequence number.

After a framing error or a partial read, close the port, open it again and reset the device before retrying. Do not share the port with another process.

The CRC and the counter do not authenticate the device and do not stop a deliberate substitution or replay. Never send keys over this link.

## Health monitor

`gateware/health_monitor.vhd` applies a repetition test and an adaptive-proportion test to a binary source, with a startup gate and a failure that stays latched until reset. Its thresholds are laboratory values, not derived from a measured min-entropy estimate.

```sh
ghdl -a --std=08 gateware/health_monitor.vhd gateware/tb_health_monitor.vhd
ghdl -e --std=08 tb_health_monitor
ghdl -r --std=08 tb_health_monitor --assert-level=error --stop-time=5us
```
