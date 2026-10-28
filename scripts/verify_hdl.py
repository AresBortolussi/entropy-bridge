"""Run actual GHDL simulations against the built C reference, deterministic seed."""
import ctypes as c
import os
from pathlib import Path
import random
import subprocess
import tempfile
ROOT=Path(__file__).resolve().parents[1]
lib=c.CDLL(os.environ['EB_TEST_LIBRARY'])
class State(c.Structure):
    _fields_=[('history',c.c_int16*3)]
lib.eb_fir4_process.argtypes=[c.POINTER(State),c.POINTER(c.c_int16),c.POINTER(c.c_int16),c.c_size_t]
lib.eb_fir4_process.restype=c.c_int
lib.eb_fir4_reset.argtypes=[c.POINTER(State)]
ghdl=os.environ.get('GHDL','ghdl')
with tempfile.TemporaryDirectory(prefix='eb-hdl-') as directory:
    work=Path(directory)
    rng=random.Random(20261028); state=State(); occupied=False; last=0
    rows=[]
    for cycle in range(4096):
        reset=cycle%503==0; valid=rng.randrange(4)!=0; ready=rng.randrange(3)!=0
        sample=([-32768]*8+[32767]*8+[-1,0,1])[cycle%19] if cycle<100 else rng.randrange(-32768,32768)
        if reset:
            lib.eb_fir4_reset(c.byref(state));occupied=False;last=0
        elif not occupied or ready:
            occupied=valid
            if valid:
                x=c.c_int16(sample);y=c.c_int16()
                assert lib.eb_fir4_process(c.byref(state),c.byref(x),c.byref(y),1)==0
                last=y.value
        rows.append(f'{int(reset)} {int(valid)} {int(ready)} {sample} {int(occupied)} {last}\n')
    (work/'fir_vectors.txt').write_text(''.join(rows))
    for name in ('health_monitor','stream_crc32','stream_fir4'):
        subprocess.run([ghdl,'-a','--std=08',str(ROOT/'gateware'/f'{name}.vhd'),str(ROOT/'gateware'/f'tb_{name}.vhd')],cwd=work,check=True)
        subprocess.run([ghdl,'-e','--std=08',f'tb_{name}'],cwd=work,check=True)
        subprocess.run([ghdl,'-r','--std=08',f'tb_{name}','--assert-level=error','--stop-time=100us'],cwd=work,check=True)

    sources=['uart_tx','diagnostic_packetizer','diagnostic_uart','tb_diagnostic_uart']
    subprocess.run([ghdl,'-a','--std=08',*[str(ROOT/'gateware'/f'{name}.vhd') for name in sources]],cwd=work,check=True)
    subprocess.run([ghdl,'-e','--std=08','tb_diagnostic_uart'],cwd=work,check=True)
    subprocess.run([ghdl,'-r','--std=08','tb_diagnostic_uart','--assert-level=error','--stop-time=100us'],cwd=work,check=True)
    wire=bytes(int(line) for line in (work/'diagnostic_wire.txt').read_text().splitlines())
    assert len(wire)==42, 'UART simulation did not finish'
    class Frame(c.Structure):
        _fields_=[('sequence',c.c_uint32),('flags',c.c_uint32),('length',c.c_size_t),('payload',c.c_uint8*512)]
    lib.eb_decode.argtypes=[c.POINTER(c.c_uint8),c.c_size_t,c.POINTER(Frame)]
    lib.eb_accept.argtypes=[c.POINTER(Frame),c.POINTER(c.c_uint32)]
    for index,payload in enumerate((0xa5,0x5a)):
        raw=(c.c_uint8*21).from_buffer_copy(wire[index*21:(index+1)*21]);frame=Frame()
        assert lib.eb_decode(raw,21,c.byref(frame))==0
        assert (frame.sequence,frame.flags,frame.length,frame.payload[0])==(index,3,1,payload)
        expected=c.c_uint32(index)
        assert lib.eb_accept(c.byref(frame),c.byref(expected))==-6, 'simulated frame was accepted'
    print('UART wire output validated by C protocol decoder; simulation rejected by acceptance API')
