#!/usr/bin/env python3
"""
stream_payload.py
Streams a binary payload over UART to the Tang Nano 4K FPGA SoC.
"""

import sys
import time
import glob
import argparse
from pathlib import Path

try:
    import serial
except ImportError:
    print("Error: pyserial is required. Install it with: pip install pyserial")
    sys.exit(1)


def find_default_port():
    candidates = glob.glob("/dev/cu.usbserial-0001") + glob.glob("/dev/cu.usbserial*")
    return candidates[0] if candidates else "/dev/cu.usbserial-0001"


def main():
    parser = argparse.ArgumentParser(description="Stream binary payload over UART")
    parser.add_argument(
        "--port", "-p",
        default=find_default_port(),
        help=f"Serial port device (default: {find_default_port()})"
    )
    parser.add_argument(
        "--baud", "-b",
        type=int,
        default=115200,
        help="Baud rate (default: 115200)"
    )
    parser.add_argument(
        "--file", "-f",
        default="bins/payload.bin",
        help="Path to binary file to send (default: bins/payload.bin)"
    )
    parser.add_argument(
        "--delay", "-d",
        type=float,
        default=0.005,
        help="Inter-byte delay in seconds (default: 0.005s)"
    )

    args = parser.parse_args()

    payload_path = Path(args.file)
    if not payload_path.exists():
        repo_root_payload = Path(__file__).resolve().parent.parent.parent / args.file
        if repo_root_payload.exists():
            payload_path = repo_root_payload
        else:
            print(f"Error: Payload file '{args.file}' not found.")
            sys.exit(1)

    data = payload_path.read_bytes()
    print(f"[*] Loaded {len(data)} bytes from {args.file}")
    print(f"[*] Hex: {data.hex(' ')}")

    print(f"[*] Opening serial port {args.port} @ {args.baud} baud...")
    try:
        ser = serial.Serial(args.port, args.baud, timeout=2.0)
    except serial.SerialException as e:
        print(f"Error opening port {args.port}: {e}")
        print("Tip: If busy, run 'killall screen' or check with 'lsof {args.port}'")
        sys.exit(1)

    time.sleep(0.1)  # Brief settling delay

    print(f"[*] Streaming {len(data)} bytes...")
    for i, byte in enumerate(data):
        ser.write(bytes([byte]))
        ser.flush()
        if args.delay > 0:
            time.sleep(args.delay)

    print("[*] Stream complete!")

    # Check for any response
    time.sleep(0.2)
    response = ser.read_all()
    if response:
        print(f"[*] Received {len(response)} bytes back from MCU:")
        print(f"    Hex:   {response.hex(' ')}")
        print(f"    ASCII: {response.decode('ascii', errors='replace')}")
    else:
        print("[*] No response received from MCU (timeout).")

    ser.close()


if __name__ == "__main__":
    main()
