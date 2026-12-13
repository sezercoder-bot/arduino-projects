"""Summarize a SensorSerial recording without connecting to a board."""
import argparse
import csv
import json
from pathlib import Path


def summarize(stream):
    rows = csv.reader(stream, strict=True)
    if next(rows, []) != ["ms", "adc"]:
        raise ValueError("Expected ms,adc")
    first = last = None
    count = total = 0
    low, high = 1023, 0
    for row in rows:
        try:
            ms, adc = map(int, row)
            if not 0 <= ms < 2**32 or not 0 <= adc <= 1023:
                raise ValueError
            if last is not None and ms <= last:
                raise ValueError
        except ValueError as error:
            raise ValueError(f"Invalid sample on line {rows.line_num}") from error
        if first is None:
            first = ms
        last = ms
        count += 1
        total += adc
        low, high = min(low, adc), max(high, adc)
    if count == 0:
        raise ValueError("No samples")
    return {"samples": count, "duration_ms": last - first, "min_adc": low,
            "max_adc": high, "mean_adc": round(total / count, 2)}


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("csv", type=Path)
    args = parser.parse_args()
    try:
        with args.csv.open(encoding="utf-8-sig", newline="") as stream:
            print(json.dumps(summarize(stream), indent=2))
    except (OSError, ValueError, csv.Error) as error:
        parser.error(str(error))
