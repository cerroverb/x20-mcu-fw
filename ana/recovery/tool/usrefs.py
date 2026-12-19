"""usrefs.py EXE NEEDLE: list the user strings loaded (ldstr) near every ldstr of a string containing NEEDLE."""
import struct, sys

image = open(sys.argv[1], 'rb').read()
needle = sys.argv[2]
meta = image.find(b'BSJB')
version_len = struct.unpack_from('<I', image, meta + 12)[0]
pos = meta + 16 + version_len + 2
stream_count = struct.unpack_from('<H', image, pos)[0]
pos += 2
streams = {}
for _ in range(stream_count):
    offset, size = struct.unpack_from('<II', image, pos)
    end = image.index(b'\0', pos + 8)
    streams[image[pos + 8:end].decode()] = (meta + offset, size)
    pos = (end + 4) & ~3
us_start, us_size = streams['#US']


def user_string(offset):
    at = us_start + offset
    length = image[at]
    if length & 0xc0 == 0x80:
        length = (length & 0x3f) << 8 | image[at + 1]
        at += 2
    elif length & 0xc0 == 0xc0:
        return None
    else:
        at += 1
    if length == 0 or length > us_size:
        return None
    return image[at:at + length - 1].decode('utf-16le', 'replace')


def ldstr_sites():
    at = image.find(b'\x72')
    while at >= 0:
        token = struct.unpack_from('<I', image, at + 1)[0]
        if token >> 24 == 0x70 and (token & 0xffffff) < us_size:
            text = user_string(token & 0xffffff)
            if text is not None:
                yield at, text
        at = image.find(b'\x72', at + 1)


sites = list(ldstr_sites())
for index, (at, text) in enumerate(sites):
    if needle in text:
        print('--- ldstr at file offset 0x%x' % at)
        for near_at, near_text in sites[max(0, index - 12):index + 12]:
            if abs(near_at - at) < 600:
                print('  0x%x %r' % (near_at, near_text))
