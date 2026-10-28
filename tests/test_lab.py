import json
from pathlib import Path
import subprocess
import sys
import unittest
ROOT=Path(__file__).resolve().parents[1]
class Lab(unittest.TestCase):
    def report(self,fault):
        result=subprocess.run([sys.executable,str(ROOT/'scripts/entropy_lab.py'),'simulate','--frames','4','--fault',fault],capture_output=True,text=True,check=True)
        return json.loads(result.stdout)
    def test_reproducible_simulation_and_fault_reports(self):
        normal=self.report('none');self.assertEqual(normal,self.report('none'))
        self.assertEqual(normal['source'],'simulate');self.assertFalse(normal['cryptographic_entropy_validated'])
        self.assertTrue(all(r['simulated'] for r in normal['records']))
        self.assertTrue(all(r['decode_status']==-3 for r in self.report('crc')['records']))
        self.assertFalse(self.report('sequence')['records'][1]['sequence_contiguous'])
        self.assertTrue(all(not r['health_reported'] for r in self.report('health')['records']))
        self.assertTrue(all(r['distinct_byte_values']==1 for r in self.report('stuck')['records']))
