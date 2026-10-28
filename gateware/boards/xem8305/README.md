# XEM8305 board boundary

Primary board family: XEM8305-AU15P. No frozen XDC or vendor top is present yet.
See [decision](../../../docs/XEM8305_DECISION.md).
Keep okHost/vendor IP, pipe/FIFO integration, resets, clocks and physical constraints
here. Portable FIR/CRC/health monitor remain in gateware/. Do not fabricate pin
assignments or select -1E/-2E without the variant/revision and exported Pins data.
