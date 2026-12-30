"""Validate the generated Intel HEX file (checksums, range, vectors)."""
from pathlib import Path
import sys

path = Path(sys.argv[1] if len(sys.argv) > 1 else "stm32_ir_nec.hex")
mem = {}
upper = 0

for ln, line in enumerate(path.read_text().splitlines(), 1):
    if not line.startswith(":"):
        raise SystemExit(f"line {ln}: missing ':'")
    raw = bytes.fromhex(line[1:])
    if sum(raw) & 0xFF:
        raise SystemExit(f"line {ln}: bad checksum")
    n, addr, typ = raw[0], (raw[1] << 8) | raw[2], raw[3]
    data = raw[4:4 + n]
    if typ == 0:
        base = upper + addr
        for i, value in enumerate(data):
            mem[base + i] = value
    elif typ == 4:
        upper = ((data[0] << 8) | data[1]) << 16
    elif typ == 1:
        break

if not mem:
    raise SystemExit("empty HEX")

start, end = min(mem), max(mem)
print(f"HEX OK: {len(mem)} bytes, 0x{start:08X}..0x{end:08X}")


def word(addr):
    return int.from_bytes(bytes(mem[addr + i] for i in range(4)), "little")


print(f"initial SP     = 0x{word(0x08000000):08X}")
print(f"Reset_Handler  = 0x{word(0x08000004):08X}")
print(f"SysTick_Handler= 0x{word(0x08000000 + 15 * 4):08X}")
print(f"EXTI9_5_IRQ    = 0x{word(0x08000000 + 39 * 4):08X}")

assert start == 0x08000000
assert word(0x08000000) == 0x20005000
assert word(0x08000004) & 1 == 1
assert word(0x08000000 + 15 * 4) & 1 == 1
assert word(0x08000000 + 39 * 4) & 1 == 1
print("vector table sanity checks passed")
