"""hidparse.py BIN ADDR LEN: print a HID report descriptor as one summary line per main item, with the
usage page, usages, report id, report size and count in effect."""
import sys

image = open(sys.argv[1], 'rb').read()
addr, length = int(sys.argv[2], 16), int(sys.argv[3], 0)
data = image[addr:addr + length]
glob = {'page': 0, 'id': 0, 'size': 0, 'count': 0, 'lmin': 0, 'lmax': 0}
usages = []
depth = 0
i = 0
while i < len(data):
    prefix = data[i]
    size = (0, 1, 2, 4)[prefix & 3]
    val = int.from_bytes(data[i + 1:i + 1 + size], 'little')
    tag, kind = prefix >> 4, (prefix >> 2) & 3
    i += 1 + size
    if kind == 1:
        key = {0: 'page', 1: 'lmin', 2: 'lmax', 7: 'size', 8: 'id', 9: 'count'}.get(tag)
        if key:
            glob[key] = val
    elif kind == 2:
        if tag == 0:
            usages.append('%x' % val)
        elif tag in (1, 2):
            usages.append(('min' if tag == 1 else 'max') + '%x' % val)
    elif kind == 0:
        name = {8: 'Input', 9: 'Output', 0xb: 'Feature', 0xa: 'Collection', 0xc: 'EndCollection'}.get(tag, 'main%x' % tag)
        if name == 'EndCollection':
            depth -= 1
            print('  ' * depth + 'end')
        else:
            print('  ' * depth + '%s(%#x) page %#x id %d size %d count %d usages %s' % (
                name, val, glob['page'], glob['id'], glob['size'], glob['count'], ','.join(usages)))
            if name == 'Collection':
                depth += 1
        usages = []
print('parsed %d of %d bytes, final depth %d' % (i, length, depth))
