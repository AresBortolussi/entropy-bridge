"""CPU end-to-end batch timing, including Python input preparation and C ABI.
No device transfer or FPGA benchmark is claimed. JSON output only.
"""
import ctypes as c
import json
import os
import platform
import statistics
import time
lib=c.CDLL(os.environ['EB_TEST_LIBRARY'])
class State(c.Structure):
    _fields_=[('history',c.c_int16*3)]
lib.eb_fir4_process.argtypes=[c.POINTER(State),c.POINTER(c.c_int16),c.POINTER(c.c_int16),c.c_size_t]
results=[]
for n in (16,256,4096,65536):
    end_to_end=[];kernel=[]
    for trial in range(101):
        start=time.perf_counter_ns()
        x=(c.c_int16*n)(*((i*7919)%65536-32768 for i in range(n)))
        y=(c.c_int16*n)();state=State()
        prepared=time.perf_counter_ns()
        assert lib.eb_fir4_process(c.byref(state),x,y,n)==0
        done=time.perf_counter_ns()
        # Materialize the result as a host consumer would.
        checksum=sum(y)
        end=time.perf_counter_ns()
        if trial:
            end_to_end.append(end-start);kernel.append(done-prepared)
    results.append(dict(samples=n,iterations=100,end_to_end_p50_ns=int(statistics.median(end_to_end)),
                        end_to_end_p95_ns=sorted(end_to_end)[94],c_abi_p50_ns=int(statistics.median(kernel)),checksum=checksum))
print(json.dumps(dict(backend='cpu',machine=platform.machine(),system=platform.system(),
    scope='host preparation + C FIR + host result consumption; no USB/device',
    device_measured=False,fpga_speedup=None,results=results),indent=2))
