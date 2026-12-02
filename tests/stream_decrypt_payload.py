#!/usr/bin/env python3
"""
stream_decrypt_payload.py
Streams the 16-byte NIST ciphertext vector over UART to test aes_decrypt() on the MCU.
"""

import sys
import time
import glob
import argparse
from pathlib import Path

try:
    import serial
except ImportError:
    print("Error: pyserial is required. Install with: pip install pyserial")
    sys.exit(1)

# NIST FIPS-197 AES-128 Golden Ciphertext
CIPHERTEXT_VECTOR = bytes([
    0x69, 0xc4, 0xe0, 0xd8, 0x6a, 0x7b, 0x04, 0x30,
    0xd8, 0xcd, 0xb7, 0x80, 0x70, 0xb4, 0xc5, 0x5a
])

# Expected Plaintext after Decryption
EXPECTED_PLAINTEXT = bytes([
    0x00, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77,
    0x88, 0x99, 0xaa, 0xbb, 0xcc, 0xdd, 0xee, 0xff
])


def find_default_port():
    candidates = glob.glob("/dev/cu.usbserial-0001") + glob.glob("/dev/cu.usbserial*")
    return candidates[0] if candidates else "/dev/cu.usbserial-0001"


def main():
    parser = argparse.ArgumentParser(description="Stream ciphertext payload to test aes_decrypt")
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
        "--delay", "-d",
        type=float,
        default=0.005,
        help="Inter-byte delay in seconds (default: 0.005s)"
    )

    args = parser.parse_args()

    print("[*] NIST Ciphertext input vector (16 bytes):")
    print(f"    {CIPHERTEXT_VECTOR.hex(' ')}")
    print("[*] Expected Plaintext output after decryption:")
    print(f"    {EXPECTED_PLAINTEXT.hex(' ')}")

    print(f"\n[*] Opening serial port {args.port} @ {args.baud} baud...")
    try:
        ser = serial.Serial(args.port, args.baud, timeout=2.0)
    except serial.SerialException as e:
        print(f"Error opening port {args.port}: {e}")
        print("Tip: If busy, run 'killall screen' or check with 'lsof {args.port}'")
        sys.exit(1)

    time.sleep(0.1)

    print(f"[*] Streaming 16 ciphertext bytes...")
    for byte in CIPHERTEXT_VECTOR:
        ser.write(bytes([byte]))
        ser.flush()
        if args.delay > 0:
            time.sleep(args.delay)

    print("[*] Stream complete! Waiting for MCU response...")

    time.sleep(0.2)
    response = ser.read_all()
    if response:
        print(f"[*] Received {len(response)} bytes back from MCU:")
        print(f"    Hex:   {response.hex(' ')}")
        print(f"    ASCII: {response.decode('ascii', errors='replace')}")
        if response == EXPECTED_PLAINTEXT:
            print("[+] SUCCESS: Decrypted ciphertext matches expected plaintext exactly!")
    else:
        print("[*] No response received over UART (check LED on board for Pass/Fail status).")

    ser.close()


if __name__ == "__main__":
    main()
