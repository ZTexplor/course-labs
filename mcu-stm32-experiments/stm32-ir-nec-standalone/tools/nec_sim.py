"""Host-side check of the NEC edge-interval decoder used in main.c.

This does not execute the firmware; it feeds the same interval thresholds
with a synthetic NEC frame and checks the resulting 32-bit word.
"""
from dataclasses import dataclass


@dataclass
class Decoder:
    last: int = 0
    bitcnt: int = 0
    code: int = 0
    receiving: bool = False

    def edge(self, dt: int):
        self.last = dt
        if dt < 300:
            return None
        if 10000 <= dt <= 20000:
            if dt >= 12500:
                self.bitcnt = 0
                self.code = 0
                self.receiving = True
            else:
                self.receiving = False
            return None
        if not self.receiving:
            return None
        if 800 <= dt <= 1500:
            pass
        elif 1800 <= dt <= 2800:
            self.code |= 1 << self.bitcnt
        else:
            self.receiving = False
            return None
        self.bitcnt += 1
        if self.bitcnt >= 32:
            self.receiving = False
            addr = self.code & 0xFF
            naddr = (self.code >> 8) & 0xFF
            cmd = (self.code >> 16) & 0xFF
            ncmd = (self.code >> 24) & 0xFF
            if (addr ^ naddr) == 0xFF and (cmd ^ ncmd) == 0xFF:
                return self.code
        return None


def frame(addr: int, cmd: int):
    bits = []
    for value in (addr, addr ^ 0xFF, cmd, cmd ^ 0xFF):
        bits.extend((value >> i) & 1 for i in range(8))
    return bits


def main():
    bits = frame(0x00, 0x45)
    d = Decoder()
    out = d.edge(50000)          # idle gap, arbitrary
    out = d.edge(13500)          # leader: 9 ms low + 4.5 ms high
    for bit in bits:
        out = d.edge(2250 if bit else 1125)
    assert out == 0xBA45FF00, hex(out) if out else out

    # A repeat code must not produce a key event.
    assert d.edge(11250) is None
    assert d.edge(11250) is None

    # LSB-first ordering: address 0x12, command 0x34 -> 0xCB34ED12.
    d = Decoder()
    d.edge(50000)
    d.edge(13500)
    out = None
    for bit in frame(0x12, 0x34):
        out = d.edge(2250 if bit else 1125)
    assert out == (0x34 ^ 0xFF) << 24 | 0x34 << 16 | (0x12 ^ 0xFF) << 8 | 0x12
    print("NEC interval decoder simulation passed:", hex(out))


if __name__ == "__main__":
    main()
