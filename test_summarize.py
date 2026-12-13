from io import StringIO
import unittest

from summarize import summarize


class SensorTests(unittest.TestCase):
    def test_fixture(self):
        with open("sample.csv", newline="") as stream:
            self.assertEqual(summarize(stream), dict(samples=5, duration_ms=1008,
                             min_adc=0, max_adc=1023, mean_adc=511.8))

    def test_invalid_samples(self):
        for row in ["", "0,1024", "0,-1", "0,12\n0,13", "3,4\n1,2", "ms,adc"]:
            with self.subTest(row=row), self.assertRaises(ValueError):
                summarize(StringIO("ms,adc\n" + row))

    def test_single_reading(self):
        self.assertEqual(summarize(StringIO("ms,adc\n12,34"))["duration_ms"], 0)
