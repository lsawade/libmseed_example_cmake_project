#!/usr/bin/env -S uv run
# /// script
# requires-python = ">=3.8"
# dependencies = [
#     "obspy>=1.4.0",
#     "matplotlib>=3.5.0",
#     "numpy>=1.20.0",
# ]
# ///
"""
Read and visualize miniSEED files using ObsPy.

This script uses uv's inline dependency feature to automatically
download and manage dependencies. No virtual environment needed!

Usage:
    uv run read_mseed.py [filename]
    python read_mseed.py [filename]  # if uv is installed

If no filename is provided, it will read 'output.mseed' by default.
"""

import sys
from pathlib import Path

# Import dependencies (automatically managed by uv)
import obspy
from obspy import read


def read_and_display_mseed(filename: str = "output.mseed") -> None:
    """
    Read a miniSEED file and display its contents.

    Args:
        filename: Path to the miniSEED file to read
    """
    filepath = Path(filename)

    # Check if file exists
    if not filepath.exists():
        print(f"Error: File '{filename}' not found.")
        print(f"Current directory: {Path.cwd()}")
        sys.exit(1)

    print(f"Reading miniSEED file: {filename}")
    print(f"File size: {filepath.stat().st_size} bytes")
    print("-" * 70)

    try:
        # Read the miniSEED file
        stream = read(str(filepath), format='MSEED')

        # Display stream information
        print(f"\nStream contains {len(stream)} trace(s):\n")
        print(stream)

        # Display detailed information for each trace
        for i, trace in enumerate(stream):
            print(f"\n{'='*70}")
            print(f"Trace {i+1} Details:")
            print(f"{'='*70}")
            print(f"  Network:      {trace.stats.network}")
            print(f"  Station:      {trace.stats.station}")
            print(f"  Location:     {trace.stats.location or '(empty)'}")
            print(f"  Channel:      {trace.stats.channel}")
            print(f"  Start time:   {trace.stats.starttime}")
            print(f"  End time:     {trace.stats.endtime}")
            print(f"  Sample rate:  {trace.stats.sampling_rate} Hz")
            print(f"  Samples:      {trace.stats.npts}")
            print(f"  Data type:    {trace.data.dtype}")
            print(f"  Data range:   [{trace.data.min()}, {trace.data.max()}]")

            # Display first 10 samples
            print(f"\n  First 10 samples:")
            print(f"    {trace.data[:10]}")

            if trace.stats.npts > 10:
                print(f"  Last 10 samples:")
                print(f"    {trace.data[-10:]}")

        stream.plot(block=True)
        
    except Exception as e:
        print(f"\nError reading miniSEED file: {e}")
        print(f"Error type: {type(e).__name__}")
        sys.exit(1)


def main():
    """Main entry point."""
    print("="*70)
    print("miniSEED File Reader")
    print(f"ObsPy Version: {obspy.__version__}")
    print("="*70)

    # Get filename from command line or use default
    if len(sys.argv) > 1:
        filename = sys.argv[1]
    else:
        filename = "output.mseed"
        print(f"\nNo filename provided, using default: {filename}")

    read_and_display_mseed(filename)

    print("\n" + "="*70)
    print("Done!")
    print("="*70)


if __name__ == "__main__":
    main()
