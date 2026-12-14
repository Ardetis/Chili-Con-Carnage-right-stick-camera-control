"""Read-only check of the user's extracted USA BOOT.BIN against sites.inc."""
from pathlib import Path
import hashlib
import re
import struct
import sys

def verify(data):
    digest = hashlib.sha256(data).hexdigest()
    if digest != '9776af4dc763ae6a2f5c07822147d8b69fddb8158100dc0930e89aa1ccef85f9':
        raise ValueError(f'Unsupported BOOT.BIN SHA256 {digest}')
    ph = struct.unpack_from('<I', data, 28)[0]
    kind, offset, virtual = struct.unpack_from('<III', data, ph)
    if (kind, virtual) != (1, 0):
        raise ValueError('Unexpected load segment')
    source = Path(__file__).with_name('sites.inc').read_text()
    edits = re.findall(r'\{(0x[\da-f]+),(0x[\da-f]+),\w+,(\w+)\}', source)
    if len(edits) != 14:
        raise ValueError('Review patch table')
    for site, original, hook in edits:
        location = offset + int(site, 16) - 0x08804000
        word, delay = struct.unpack_from('<II', data, location)
        expected = int(original, 16)
        if hook != '0':
            expected = 0x0c000000 | ((expected - 0x08804000) >> 2)
            if delay != 0x8e24001c:
                raise ValueError(f'Unexpected delay slot at {site}')
        if word != expected:
            raise ValueError(f'{site} got {word:08x}, expected {expected:08x}')
    print('USA BOOT.BIN matches all 14 sites and 8 call delay slots.')

if __name__ == '__main__':
    verify(Path(sys.argv[1]).read_bytes())
