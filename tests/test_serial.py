"""Host serial integration using a pseudo-terminal, not a claim of FPGA testing."""
import ctypes as c
import os
from pathlib import Path
import pty
import struct
import threading
import unittest
import zlib

class Frame(c.Structure):
    _fields_=[('sequence',c.c_uint32),('flags',c.c_uint32),('length',c.c_size_t),('payload',c.c_uint8*512)]

LIB=c.CDLL(os.environ['EB_TEST_LIBRARY'])
LIB.eb_device_open.argtypes=[c.c_char_p,c.POINTER(c.c_void_p)]
LIB.eb_device_open.restype=c.c_int
LIB.eb_device_read.argtypes=[c.c_void_p,c.POINTER(Frame),c.c_uint]
LIB.eb_device_read.restype=c.c_int
LIB.eb_device_close.argtypes=[c.c_void_p]
LIB.eb_device_close.restype=None

class SerialTests(unittest.TestCase):
    def setUp(self):
        self.master,self.slave=pty.openpty()
        self.device=c.c_void_p()
        self.assertEqual(LIB.eb_device_open(os.ttyname(self.slave).encode(),c.byref(self.device)),0)
    def tearDown(self):
        LIB.eb_device_close(self.device)
        os.close(self.master);os.close(self.slave)
    def wire(self,payload=b'example',flags=2):
        body=b'EB01'+struct.pack('<III',len(payload),17,flags)+payload
        return body+struct.pack('<I',zlib.crc32(body))
    def read(self,wire,timeout=100):
        if wire:os.write(self.master,wire)
        f=Frame()
        return LIB.eb_device_read(self.device,c.byref(f),timeout),f
    def test_valid_frame(self):
        result,f=self.read(self.wire())
        self.assertEqual(result,0)
        self.assertEqual((f.sequence,f.flags,bytes(f.payload[:f.length])),(17,2,b'example'))
    def test_crc_corruption_rejected_and_cleared(self):
        wire=bytearray(self.wire());wire[-1]^=1
        result,f=self.read(wire)
        self.assertEqual(result,-3);self.assertEqual(f.length,0)
    def test_truncation_times_out(self):
        result,f=self.read(self.wire()[:18])
        self.assertEqual(result,-2);self.assertEqual(f.length,0)
    def test_oversized_header_rejected(self):
        self.assertEqual(self.read(b'EB01'+struct.pack('<III',513,0,0))[0],-3)
    def test_timeout_bounded_argument(self):
        self.assertEqual(self.read(b'',60001)[0],-1)

if __name__=='__main__':unittest.main()
