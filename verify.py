"""Read-only check of the user's extracted USA or Europe BOOT.BIN against sites.inc."""
from pathlib import Path
import hashlib
import re
import struct
import sys

def verify(data):
    digest = hashlib.sha256(data).hexdigest()
    europe = digest == '947bff725859c5858fa6b47aa28a92431966969b4d3b5637d71e2703e49163d1'
    if not europe and digest != '9776af4dc763ae6a2f5c07822147d8b69fddb8158100dc0930e89aa1ccef85f9':
        raise ValueError(f'Unsupported BOOT.BIN SHA256 {digest}')
    ph = struct.unpack_from('<I', data, 28)[0]
    kind, offset, virtual = struct.unpack_from('<III', data, ph)
    if (kind, virtual) != (1, 0):
        raise ValueError('Unexpected load segment')
    source = Path(__file__).with_name('sites.inc').read_text()
    edits = re.findall(r'\{(0x[\da-f]+),(0x[\da-f]+),\w+,(\w+)\}', source)
    if len(edits) != 20:
        raise ValueError('Review patch table')
    buttons = Path(__file__).with_name('modern.h').read_text()
    hooks = re.findall(r'\{(0x[\da-f]+),(0x[\da-f]+),(MOD_\w+)\}', buttons)
    if len(hooks) != 8:
        raise ValueError('Review button table')
    for site, original, hook in edits + hooks:
        location = offset + int(site, 16) - 0x08804000 - (0x20cc if europe else 0)
        word, delay = struct.unpack_from('<II', data, location)
        expected = int(original, 16)
        if hook != '0':
            expected = 0x0c000000 | ((expected - 0x08804000 - (0xac if europe else 0)) >> 2)
            button = hook.startswith('MOD_') and hook != 'MOD_manual_look'
            if delay != (0x8e84001c if hook.startswith("mount") else 0x8e64001c if button else 0x8e24001c):
                raise ValueError(f'Unexpected delay slot at {site}')
        if word != expected:
            raise ValueError(f'{site} got {word:08x}, expected {expected:08x}')
    print('Europe' if europe else 'USA', 'BOOT.BIN matches 28 camera and on-foot sites and 22 call delay slots.')

if __name__ == '__main__':
    verify(Path(sys.argv[1]).read_bytes())
