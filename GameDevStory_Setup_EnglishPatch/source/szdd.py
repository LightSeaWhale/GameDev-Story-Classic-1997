"""Microsoft COMPRESS.EXE (SZDD) reader/writer. 4096-byte LZSS window pre-filled with spaces."""
import struct
MAGIC = b'SZDD\x88\xF0\x27\x33\x41'
def parse(data):
    assert data[:9] == MAGIC, 'not SZDD'
    return data[9], struct.unpack_from('<I', data, 10)[0]       # missing-char, uncompressed size
def decompress(data):
    miss, size = parse(data)
    win = bytearray(b' ' * 4096); wp = 4096 - 16
    out = bytearray(); i = 14
    while len(out) < size and i < len(data):
        ctl = data[i]; i += 1
        for bit in range(8):
            if len(out) >= size: break
            if ctl & (1 << bit):                    # literal
                c = data[i]; i += 1
                out.append(c); win[wp] = c; wp = (wp + 1) & 4095
            else:                                   # match
                b1 = data[i]; b2 = data[i + 1]; i += 2
                pos = b1 | ((b2 & 0xF0) << 4); ln = (b2 & 0x0F) + 3
                for k in range(ln):
                    c = win[(pos + k) & 4095]
                    out.append(c); win[wp] = c; wp = (wp + 1) & 4095
                    if len(out) >= size: break
    return bytes(out[:size])
