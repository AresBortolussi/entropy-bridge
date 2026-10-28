"""Bounded diagnostic frame reports and explicitly labelled transport simulation.
No entropy estimate, certification or cryptographic source claim.
"""
import argparse
import ctypes as c
import hashlib
import json
import os
from pathlib import Path
import random
import struct
import zlib

class Frame(c.Structure):
    _fields_=[('sequence',c.c_uint32),('flags',c.c_uint32),('length',c.c_size_t),('payload',c.c_uint8*512)]

def main():
    p=argparse.ArgumentParser(description=__doc__)
    sub=p.add_subparsers(dest='command',required=True)
    sim=sub.add_parser('simulate');sim.add_argument('--seed',type=int,default=1);sim.add_argument('--frames',type=int,default=10)
    sim.add_argument('--fault',choices=['none','crc','health','sequence','stuck'],default='none')
    capture=sub.add_parser('capture');capture.add_argument('port');capture.add_argument('--frames',type=int,default=10)
    args=p.parse_args()
    if not 1<=args.frames<=1000:p.error('frames must be 1..1000')
    lib=c.CDLL(os.environ['EB_TEST_LIBRARY'])
    lib.eb_decode.argtypes=[c.POINTER(c.c_uint8),c.c_size_t,c.POINTER(Frame)]
    lib.eb_device_open.argtypes=[c.c_char_p,c.POINTER(c.c_void_p)]
    lib.eb_device_read.argtypes=[c.c_void_p,c.POINTER(Frame),c.c_uint]
    lib.eb_device_close.argtypes=[c.c_void_p]
    device=c.c_void_p();rng=random.Random(getattr(args,'seed',1));records=[];expected=None
    if args.command=='capture' and lib.eb_device_open(args.port.encode(),c.byref(device))!=0:
        p.exit(2,'Cannot open diagnostic device\n')
    try:
        for i in range(args.frames):
            frame=Frame()
            if args.command=='simulate':
                payload=bytes(64) if args.fault=='stuck' else rng.randbytes(64)
                seq=i+(1 if args.fault=='sequence' and i else 0)
                flags=2 if args.fault=='health' else 3
                wire=b'EB01'+struct.pack('<III',len(payload),seq,flags)+payload
                crc=zlib.crc32(wire)^(1 if args.fault=='crc' else 0)
                wire+=struct.pack('<I',crc)
                raw=(c.c_uint8*len(wire)).from_buffer_copy(wire)
                status=lib.eb_decode(raw,len(wire),c.byref(frame))
            else:
                status=lib.eb_device_read(device,c.byref(frame),1000)
                if status: records.append(dict(index=i,decode_status=status));break
            entry=dict(index=i,decode_status=status)
            if not status:
                payload=bytes(frame.payload[:frame.length])
                entry.update(sequence=frame.sequence,health_reported=bool(frame.flags&1),
                    simulated=bool(frame.flags&2),bytes=len(payload),sha256=hashlib.sha256(payload).hexdigest(),
                    sequence_contiguous=expected is None or frame.sequence==expected,
                    distinct_byte_values=len(set(payload)))
                expected=(frame.sequence+1)&0xffffffff
            records.append(entry)
    finally:
        if device: lib.eb_device_close(device)
    print(json.dumps(dict(report_version=1,source=args.command,seed=getattr(args,'seed',None),
        fault=getattr(args,'fault',None),cryptographic_entropy_validated=False,records=records),indent=2,sort_keys=True))
    return 0
if __name__=='__main__':raise SystemExit(main())
