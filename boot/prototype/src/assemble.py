#!/usr/bin/env python3
"""Assemble the XALL v0 prototype into a small binary and a C include."""
import sys
from pathlib import Path

ops = {
    'LDI': (1, 'ri'), 'WIDTH': (2, 'r'), 'INC': (3, 'r'),
    'ADD': (4, 'rr'), 'JNC': (5, 't'), 'JNZ': (6, 'rt'),
    'CMP': (7, 'rr'), 'JNE': (8, 't'), 'SYS': (9, 'i'),
    'HALT': (10, 'i'),
}
labels, lines = {}, []
for raw in Path(sys.argv[1]).read_text().splitlines():
    line = raw.split(';', 1)[0].strip()
    if not line:
        continue
    if line.endswith(':'):
        name = line[:-1]
        if name in labels:
            raise ValueError(f'duplicate label: {name}')
        labels[name] = len(lines)
    else:
        lines.append(line.replace(',', ' ').split())
if not 1 <= len(lines) <= 255:
    raise ValueError('program length must be 1..255 instructions')
data = bytearray(b'XALL\x00' + bytes([len(lines)]))
for name, *args in lines:
    op, signature = ops[name]
    if len(args) != len(signature):
        raise ValueError(f'invalid operands for {name}')
    row = [op]
    for kind, token in zip(signature, args):
        value = (('r0', 'r1', 'r2', 'r3').index(token) if kind == 'r'
                 else labels[token] if kind == 't' else int(token, 0))
        if not 0 <= value <= 255 or (kind == 't' and value >= len(lines)):
            raise ValueError(f'operand out of range: {token}')
        row.append(value)
    data.extend(row + [0] * (3 - len(row)))
Path(sys.argv[2]).write_bytes(data)
Path(sys.argv[3]).write_text(','.join(f'0x{x:02x}' for x in data) + '\n')
