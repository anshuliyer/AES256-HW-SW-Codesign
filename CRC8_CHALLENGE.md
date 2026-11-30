# Problem: Hardware-Accelerated CRC-8 Stream Hasher

## Problem Description
You are given an incoming byte stream. Your goal is to design a cyclic redundancy checksum (CRC-8) calculation engine that computes a running 8-bit digest of the stream.

The engine uses the standard ATM polynomial:
$$P(x) = x^8 + x^2 + x + 1 \quad (\text{binary: } \texttt{0x07})$$
with an initial state of $S_0 = \texttt{0x00}$.

---

## Formal Transition Function
Given a current state $S_{k-1} \in [0, 255]$ and an incoming byte $B \in [0, 255]$:

1. Combine state with incoming byte:
   $$T_0 = S_{k-1} \oplus B$$
2. For each bit step $i \in [0, 7]$:
   $$T_{i+1} = \begin{cases} 
      (T_i \ll 1) \oplus \texttt{0x07} & \text{if MSB}(T_i) == 1 \\
      (T_i \ll 1) & \text{if MSB}(T_i) == 0
   \end{cases}$$
3. The new state is:
   $$S_k = T_8 \pmod{256}$$

---

## Constraints
* Stream length: $1 \le N \le 256$ bytes
* Software baseline complexity: $O(8 \cdot N)$ bit operations
* Target hardware accelerator complexity: $O(N)$ cycles (1 cycle per byte)

---

## Test Vectors

### Example 1
* **Input:** `data = [0x31, 0x32, 0x33, 0x34]` (ASCII `"1234"`)
* **Output:** `0x44`

### Example 2
* **Input:** `data = [0x00]`
* **Output:** `0x00`

### Example 3
* **Input:** `data = [0x01]`
* **Output:** `0x07`

---

## Progression Roadmap (DSA-to-Silicon Pipeline)

- [ ] **Phase 1 (Your Current Task): Pure Software Implementation**
  - Implement `uint8_t crc8_update(uint8_t crc, uint8_t byte)` in `firmware/main.c`.
  - Process the 4-byte test vector `data = {0x31, 0x32, 0x33, 0x34}`.
  - Verify `final_crc == 0x44` (light up the LED as pass/fail assertion).

- [ ] **Phase 2: Hybrid Acceleration**
  - Move the 8-step polynomial division loop into a Verilog combinational/pipelined block.
  - Software passes a byte via bus; hardware computes $S_k$ in 1 cycle.

- [ ] **Phase 3: Stream Control & Handshake**
  - Add `start`, `valid`, and `done` flags to the hardware block.
  - MCU streams blocks and reads the final digest when `done` asserts.

- [ ] **Phase 4: Full UART Integration**
  - Pipe incoming bytes directly from the UART RX buffer into the hardware hasher.
