#!/usr/bin/env python3
"""
stream_ld_app.py
Waits for the bootloader's 'Send Away\\n' prompt over UART, encrypts the
loadable app binary with AES-128-GCM (matching nist_key in aes.c),
and streams it framed as:
  [0x02][2B LE total_len][12B IV][ciphertext][16B Tag][0x03].
"""

import os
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


NIST_KEY = bytes(range(16))

SBOX = [
    0x63, 0x7c, 0x77, 0x7b, 0xf2, 0x6b, 0x6f, 0xc5, 0x30, 0x01, 0x67, 0x2b, 0xfe, 0xd7, 0xab, 0x76,
    0xca, 0x82, 0xc9, 0x7d, 0xfa, 0x59, 0x47, 0xf0, 0xad, 0xd4, 0xa2, 0xaf, 0x9c, 0xa4, 0x72, 0xc0,
    0xb7, 0xfd, 0x93, 0x26, 0x36, 0x3f, 0xf7, 0xcc, 0x34, 0xa5, 0xe5, 0xf1, 0x71, 0xd8, 0x31, 0x15,
    0x04, 0xc7, 0x23, 0xc3, 0x18, 0x96, 0x05, 0x9a, 0x07, 0x12, 0x80, 0xe2, 0xeb, 0x27, 0xb2, 0x75,
    0x09, 0x83, 0x2c, 0x1a, 0x1b, 0x6e, 0x5a, 0xa0, 0x52, 0x3b, 0xd6, 0xb3, 0x29, 0xe3, 0x2f, 0x84,
    0x53, 0xd1, 0x00, 0xed, 0x20, 0xfc, 0xb1, 0x5b, 0x6a, 0xcb, 0xbe, 0x39, 0x4a, 0x4c, 0x58, 0xcf,
    0xd0, 0xef, 0xaa, 0xfb, 0x43, 0x4d, 0x33, 0x85, 0x45, 0xf9, 0x02, 0x7f, 0x50, 0x3c, 0x9f, 0xa8,
    0x51, 0xa3, 0x40, 0x8f, 0x92, 0x9d, 0x38, 0xf5, 0xbc, 0xb6, 0xda, 0x21, 0x10, 0xff, 0xf3, 0xd2,
    0xcd, 0x0c, 0x13, 0xec, 0x5f, 0x97, 0x44, 0x17, 0xc4, 0xa7, 0x7e, 0x3d, 0x64, 0x5d, 0x19, 0x73,
    0x60, 0x81, 0x4f, 0xdc, 0x22, 0x2a, 0x90, 0x88, 0x46, 0xee, 0xb8, 0x14, 0xde, 0x5e, 0x0b, 0xdb,
    0xe0, 0x32, 0x3a, 0x0a, 0x49, 0x06, 0x24, 0x5c, 0xc2, 0xd3, 0xac, 0x62, 0x91, 0x95, 0xe4, 0x79,
    0xe7, 0xc8, 0x37, 0x6d, 0x8d, 0xd5, 0x4e, 0xa9, 0x6c, 0x56, 0xf4, 0xea, 0x65, 0x7a, 0xae, 0x08,
    0xba, 0x78, 0x25, 0x2e, 0x1c, 0xa6, 0xb4, 0xc6, 0xe8, 0xdd, 0x74, 0x1f, 0x4b, 0xbd, 0x8b, 0x8a,
    0x70, 0x3e, 0xb5, 0x66, 0x48, 0x03, 0xf6, 0x0e, 0x61, 0x35, 0x57, 0xb9, 0x86, 0xc1, 0x1d, 0x9e,
    0xe1, 0xf8, 0x98, 0x11, 0x69, 0xd9, 0x8e, 0x94, 0x9b, 0x1e, 0x87, 0xe9, 0xce, 0x55, 0x28, 0xdf,
    0x8c, 0xa1, 0x89, 0x0d, 0xbf, 0xe6, 0x42, 0x68, 0x41, 0x99, 0x2d, 0x0f, 0xb0, 0x54, 0xbb, 0x16,
]

RCON = [0x00, 0x01, 0x02, 0x04, 0x08, 0x10, 0x20, 0x40, 0x80, 0x1b, 0x36]


def xtime(a: int) -> int:
    return ((a << 1) ^ 0x1B) & 0xFF if (a & 0x80) else (a << 1) & 0xFF


def key_expansion(key: bytes):
    w = [list(key[i : i + 4]) for i in range(0, 16, 4)]
    for i in range(4, 44):
        temp = list(w[i - 1])
        if i % 4 == 0:
            temp = [SBOX[b] for b in (temp[1:] + temp[:1])]
            temp[0] ^= RCON[i // 4]
        w.append([w[i - 4][j] ^ temp[j] for j in range(4)])
    return w


def aes128_encrypt_block(block: bytes, w) -> bytes:
    s = [[block[4 * c + r] for c in range(4)] for r in range(4)]

    def add_rk(rnd: int):
        for r in range(4):
            for c in range(4):
                s[r][c] ^= w[4 * rnd + c][r]

    add_rk(0)
    for rnd in range(1, 11):
        for r in range(4):
            for c in range(4):
                s[r][c] = SBOX[s[r][c]]
        s[1] = s[1][1:] + s[1][:1]
        s[2] = s[2][2:] + s[2][:2]
        s[3] = s[3][3:] + s[3][:3]
        if rnd < 10:
            for c in range(4):
                a0, a1, a2, a3 = s[0][c], s[1][c], s[2][c], s[3][c]
                t = a0 ^ a1 ^ a2 ^ a3
                s[0][c] ^= t ^ xtime(a0 ^ a1)
                s[1][c] ^= t ^ xtime(a1 ^ a2)
                s[2][c] ^= t ^ xtime(a2 ^ a3)
                s[3][c] ^= t ^ xtime(a3 ^ a0)
        add_rk(rnd)

    return bytes(s[r][c] for c in range(4) for r in range(4))


def gf128_mul(x: bytes, y: bytes) -> bytes:
    z = bytearray(16)
    v = bytearray(y)
    for d in range(128):
        if (x[d // 8] >> (7 - (d % 8))) & 1:
            for j in range(16):
                z[j] ^= v[j]
        lsb = v[15] & 1
        carry = 0
        for i in range(16):
            tb = v[i]
            v[i] = ((v[i] >> 1) | (carry << 7)) & 0xFF
            carry = tb & 1
        if lsb:
            v[0] ^= 0xE1
    return bytes(z)


def gctr(iv: bytes, initial_ctr: int, data: bytes, w) -> bytes:
    out = bytearray(len(data))
    ctr = initial_ctr
    for off in range(0, len(data), 16):
        cb = iv + ctr.to_bytes(4, "big")
        ks = aes128_encrypt_block(cb, w)
        chunk = min(16, len(data) - off)
        for k in range(chunk):
            out[off + k] = data[off + k] ^ ks[k]
        ctr = (ctr + 1) & 0xFFFFFFFF
    return bytes(out)


def ghash_update(y: bytearray, h: bytes, data: bytes):
    for off in range(0, len(data), 16):
        chunk = min(16, len(data) - off)
        for k in range(chunk):
            y[k] ^= data[off + k]
        y[:] = gf128_mul(bytes(y), h)


def aes128_gcm_encrypt(plaintext: bytes, iv: bytes, aad: bytes = b"", key: bytes = NIST_KEY):
    w = key_expansion(key)
    h = aes128_encrypt_block(bytes(16), w)
    ct = gctr(iv, 2, plaintext, w)
    y = bytearray(16)
    ghash_update(y, h, aad)
    ghash_update(y, h, ct)
    len_block = (len(aad) * 8).to_bytes(8, "big") + (len(ct) * 8).to_bytes(8, "big")
    ghash_update(y, h, len_block)
    tag = gctr(iv, 1, bytes(y), w)
    return ct, tag


def find_default_port():
    candidates = glob.glob("/dev/cu.usbserial-0001") + glob.glob("/dev/cu.usbserial*")
    return candidates[0] if candidates else "/dev/cu.usbserial-0001"


def main():
    parser = argparse.ArgumentParser(description="Stream AES-128-GCM encrypted ld_app binary over UART")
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
        default="ld_app.bin",
        help="Path to binary file to send (default: ld_app.bin)"
    )
    parser.add_argument(
        "--iv",
        default=None,
        help="Optional 12-byte IV as 24 hex characters (default: random)"
    )
    parser.add_argument(
        "--tamper",
        action="store_true",
        help="Flip 1 bit in the ciphertext to test bootloader tamper rejection"
    )
    parser.add_argument(
        "--delay", "-d",
        type=float,
        default=0.001,
        help="Inter-byte delay in seconds (default: 0.001s)"
    )
    parser.add_argument(
        "--timeout", "-t",
        type=float,
        default=30.0,
        help="Max seconds to wait for 'Send Away\\n' prompt (default: 30s)"
    )

    args = parser.parse_args()

    payload_path = Path(args.file)
    if not payload_path.exists():
        repo_root_payload = Path(__file__).resolve().parent.parent / args.file
        if repo_root_payload.exists():
            payload_path = repo_root_payload
        else:
            print(f"Error: Binary file '{args.file}' not found.")
            sys.exit(1)

    if args.iv is not None:
        iv = bytes.fromhex(args.iv)
        if len(iv) != 12:
            print("Error: --iv must be exactly 12 bytes (24 hex chars).")
            sys.exit(1)
    else:
        iv = os.urandom(12)

    raw_data = payload_path.read_bytes()
    ct, tag = aes128_gcm_encrypt(raw_data, iv, b"", NIST_KEY)

    if args.tamper:
        ct_mut = bytearray(ct)
        ct_mut[0] ^= 0x01
        ct = bytes(ct_mut)

    payload = iv + ct + tag

    if len(payload) == 0 or len(payload) > 1024:
        print(f"Error: Payload size {len(payload)} bytes exceeds APP_STAGE 1024-byte limit.")
        sys.exit(1)

    frame = b"\x02" + len(payload).to_bytes(2, "little") + payload + b"\x03"
    mode_str = "AES-128-GCM (TAMPERED)" if args.tamper else "AES-128-GCM"
    print(f"[*] Loaded {len(raw_data)} bytes from {payload_path} [{mode_str}]")
    print(f"[*] IV  (12B): {iv.hex(' ')}")
    print(f"[*] Tag (16B): {tag.hex(' ')}")
    print(f"[*] First 16B plaintext:  {raw_data[:16].hex(' ')}")
    print(f"[*] First 16B ciphertext: {ct[:16].hex(' ')}")
    print(f"[*] Framed packet: {len(frame)} bytes (0x02 + 2B len + 12B IV + {len(ct)}B ct + 16B tag + 0x03)")

    print(f"[*] Opening {args.port} @ {args.baud} baud...")
    try:
        ser = serial.Serial(args.port, args.baud, timeout=0.1)
    except serial.SerialException as e:
        print(f"Error opening port {args.port}: {e}")
        sys.exit(1)

    ser.reset_input_buffer()
    print("[*] Waiting for 'Send Away\\n' from bootloader (press reset on Tang Nano if already booted)...")

    rx_buf = bytearray()
    prompt = b"Send Away\n"
    deadline = time.monotonic() + args.timeout

    try:
        while True:
            if time.monotonic() > deadline:
                print("\n[!] Timed out waiting for 'Send Away\\n'.")
                ser.close()
                sys.exit(1)

            chunk = ser.read(64)
            if chunk:
                sys.stdout.write(chunk.decode("ascii", errors="replace"))
                sys.stdout.flush()
                rx_buf.extend(chunk)
                if prompt in rx_buf:
                    break

        print(f"\n[*] Prompt detected! Streaming {len(frame)} framed bytes...")
        for byte in frame:
            ser.write(bytes([byte]))
            ser.flush()
            if args.delay > 0:
                time.sleep(args.delay)

        print("[*] Stream complete! Listening for MCU response (Ctrl+C to exit)...")
        listen_until = time.monotonic() + 5.0
        while time.monotonic() < listen_until:
            chunk = ser.read(64)
            if chunk:
                sys.stdout.write(chunk.decode("ascii", errors="replace"))
                sys.stdout.flush()
                listen_until = time.monotonic() + 2.0
        print()
    except KeyboardInterrupt:
        print("\n[*] Exiting.")
    finally:
        ser.close()


if __name__ == "__main__":
    main()
