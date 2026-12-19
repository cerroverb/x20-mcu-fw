"""usbdesc.py BIN ADDR...: parse the USB configuration descriptor at each ADDR and print interfaces, HID
descriptors and endpoints (address, type, max packet, interval)."""
import sys

image = open(sys.argv[1], 'rb').read()
TYPES = {0: 'control', 1: 'iso', 2: 'bulk', 3: 'interrupt'}
for arg in sys.argv[2:]:
    a = int(arg, 16)
    total = image[a + 2] | image[a + 3] << 8
    print('config %#x total %d interfaces %d' % (a, total, image[a + 4]))
    p = a
    while p < a + total:
        length, kind = image[p], image[p + 1]
        d = image[p:p + length]
        if kind == 4:
            print('  interface %d alt %d endpoints %d class %02x/%02x/%02x' % (d[2], d[3], d[4], d[5], d[6], d[7]))
        elif kind == 0x21:
            print('    HID report descriptor length %d' % (d[7] | d[8] << 8))
        elif kind == 5:
            print('    endpoint %02x %s max packet %d interval %d' % (d[2], TYPES[d[3] & 3], d[4] | d[5] << 8, d[6]))
        elif kind == 0x0b:
            print('  interface association first %d count %d' % (d[2], d[3]))
        elif kind != 2:
            print('  descriptor type %#x length %d' % (kind, length))
        p += length
