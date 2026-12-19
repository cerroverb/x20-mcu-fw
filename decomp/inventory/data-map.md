# Data map of RC74XA firmware v322, bank A (ana/keyA.bin, 0x20000 bytes)

Every uncovered non-0xff region (inventory/gaps.txt) classified as code or data. This file lists the
data regions, grouped by purpose. Code regions are in inventory/code-gaps.txt. Addresses are flash
offsets. "read by" names the consumer functions from inventory/flash-data-refs*.txt and the decomp
comments in per_tick.c / src/*.c.

Gap-byte accounting (28360 non-0xff gap bytes): data 12191, zero padding 11207, code 4638, unknown 324.
0xff padding outside all bodies: 14895. The settings/calibration records at flash 0x3c000-0x3d000+ lie
outside this 0x20000 bank image, so no gap covers them here.

## Boot header and version strings
- 0x00004-0x00100 (252 B, 220 zero): boot header. Signature bytes 0xa5a5.. / 0x5a5a / 0x5555 at 0x80 and
  ASCII "IT8297-BOOT-V1.1" at 0x90. Read by the boot code (bank last-KiB / 0xc00 crt0).
- 0x02000-0x02030 (48 B): device id / build strings. 0x2000 read by 0x11f48. 0x2010 holds the version
  string "FGA80101.RC74XA.322", read by 0x3e92 and 0xaca0.

## CPU vector and interrupt dispatch tables
- 0x02900-0x02948 (CPU vector dispatch table 0x2900, 17 words): index 0 -> 0x2a38, index 1 -> 0x2d00
  (INTC), indices 2-16 -> 0x2a42..0x2a5e. Read by vector_entry 0x2948 (src/17-table-targets-1.c).
- 0x03222-0x03300 (222 B): zero padding before the table below.
- 0x03300-0x036c0 (interrupt handler dispatch table 0x3300, 240 entries, default target 0x3712): read by
  irq_dispatch 0x2d00 (decoded in src/04-interrupts-1.c). Known targets 0x36c0..0x3ada (pointer-tables.txt).

## USB and HID descriptors (device, config, strings, reports) 0x05a1c-0x06030
Served by GET_DESCRIPTOR handler 0x4e00 (and MS-OS by 0x5182); lengths match wDescriptorLength in the
configs. Parsed in inventory/hid-descriptors.txt. Items in the block:
- 0x05a1c: short descriptor read by 0x59fc.
- 0x05a5c (0x148): HID report descriptor, interface 0 lighting (usage page 0x0059, report IDs 1-6),
  g8205f==1 variant.
- 0x05ba4 (0x4d): HID report descriptor, interface 4 (vendor page 0xff82, IDs 193/194).
- 0x05bf4 (0xbe): HID report descriptor, interface 2 (vendor pages 0xff31 / 0x0c / 0xff89).
- 0x05cb4 (0xf0): HID report descriptor, interface 5 gamepad (page 0x01, sets g8201b).
- 0x05da4 (0x30): HID report descriptor, interface 1 (consumer / keys, pages 0x01 / 0x09).
- 0x05dd4 (0x41): HID report descriptor, interface 3 keyboard (page 0x07).
- 0x05e18: MS-OS descriptor, read by 0x5182.
- 0x05e64 / 0x05e98 / 0x05eb4 / 0x05ee0: USB string descriptors (incl. the language-id string), read by 0x4e00.
- 0x05ee4 (141 B): configuration descriptor B. 0x05f74 (166 B): configuration descriptor A. 0x0601c (18 B):
  device descriptor. HID class descriptors sit inline before each report. All read by 0x4e00.

## Loader (bank last KiB, mapped at 0x0) vectors and descriptors
- 0x1dc00-0x1dca0 (160 B): jump-vector table mapped at 0x0. Word 0 = "j +0x2100" (application reset), the
  rest "j" to 0x14cx handlers. These are the reset/exception entry words the CPU fetches from 0x0.
- 0x1dd00-0x1de38: small loader routines (classed as code in code-gaps.txt; listed here only as the loader
  area boundary).
- 0x1edac-0x1f000 (596 B): zero padding.
- 0x1f2fa-0x1f3b2 and 0x1f3bd-0x1f3d8: loader USB descriptors (device descriptor 12 01 00 02..., then
  config 09 02 22 00...). Used by the DFU/loader enumeration at 0x1e000.

## Light / effect and axis lookup tables (0x19034-0x1ccec)
All data; the code that reads them is below 0x19000 (batches 05, 09-13, 16-22). Many are byte or halfword
curve tables whose unit is not determined ("unit unknown").
- 0x19034-0x190d4: 8 records of 5 u32 (axis response seeds {k,a,b,1000,k}), read by 0x6ea8; plus the small
  pointer tables 0x19038-0x190c8 (2-3 words each).
- 0x190d8: 2-byte entries {arg, handler} indexed by key code &0x7f, read by 0x0a6d8 (src/09).
- 0x191b8-0x19307: 42 pairs {u32 flags(0x20/0x30), u32 table} for key codes 0x9c-0xe0, read by 0xa7ec;
  0x19308-0x193af are the 4-byte data items those pairs point to (src/19).
- 0x193c0 (31 words 0x7f50-0x7f90): key-stub dispatch table, called by handler 7 (0xa3e4) of 0x19bd0 (src/16/17).
- 0x194d4 / 0x194ec / 0x1950c: handler tables; 0x1950c is the button table (20-byte entries, per_tick
  button_scan). 0x19514-0x1967c: button entries, word pairs (press 0x11636 / release 0x11ddc, or 0xfad8 /
  0x13326). Read by 0x881e and the button scanner.
- 0x19688: ASCII "ITE Tech. Inc." string, read by 0x3bb8 / 0x7efe / 0x18826 and strlen 0x18ee0 (lock token).
- 0x19698 (event handler table, 32 words): read by per_tick event loop 0x9562. 0=0xd3c6, 1=0x95c4 (report
  scheduler/USB), 2=0x9222 (empty), etc.
- 0x19718: GPIO setup table, 75 entries {u32 register, u8 value, pad[3]}, read by 0x8744 (src/05).
- 0x19970 / 0x19980 / 0x199e0: per-I2C-channel tables (0x19980 + ch*32, 0x199e0 + ch*0x2c), read by 0x90bc,
  0x9c5a and the EC-link code (src/02, src/10).
- 0x19a64: I2C/SMBus block setup table, 31 entries {u32 register, u8 value, pad[3]}, read by 0x9c24 (src/05).
- 0x19b68 / 0x19b70: pointer to I2C status register 0xf01c0b, read by 0xad1a. 0x19ba4-0x19bb3: keyboard
  make/break byte strings (e0 12, e0 59, e0 f0 12, ...), read by 0xa418 / 0xa4d2 (src/16). 0x19bac: table
  {0x12e0, 0x59e0}. 0x19bcc: key string {e0 f0}.
- 0x19bd0 (keyboard key-code handler table, 8 words {0xa3f4,0xa952,0xa418,0xa4d2,0xab22,0xa51e,0xabd8,0xa3e4}):
  indexed only via 0x0a6d8 (src/09, src/16).
- 0x19bf0: USB endpoint register table, 16 bytes per endpoint (0xf02f40, 0xf02f41, ...), read by 0x4aea /
  0x4bc0 (per_tick FIFO copy).
- 0x19c70: signed-byte lookup table, read by 0xb566 on the g8052d==0 path (src/13).
- 0x19cf8 (0x148): HID report descriptor, interface 0 alternate (page 0xff59), g8205f!=1 variant, read by 0x4e00.
- 0x19d0c-0x19e23: small effect byte tables and running-pointer curves read by the LED effect code (src/09-10,19).
- 0x19e40 / 0x19e60 / 0x19e80 / 0x19ea0 / 0x19eb8: LED fade / breathe curve byte tables. 0x19e60 = 0,8,16..232,255;
  0x19e80 = 255,232..8,0; 0x19eb8 = 72-entry curve 0..127. Read by 0xbde2, 0xd742, 0xdbe4, 0xe30e, 0xdee2 (src/09-10,20).
- 0x19f00 / 0x19fc0: read by 0xe970. 0x1a074 / 0x1a11c / 0x1a674: read by 0xf658. The blocks 0x19f64-0x1a7e9 and
  0x1a846-0x1b1d1 are LED-effect colour / fade data tables (byte and halfword curves, unit unknown) read by the
  effect routines in src/09, 10, 19, 20, 22.
- 0x1ae9a-0x1b1d1: contains tan table 0x1b178 = tan(i*0.5deg)*256 for i=0..89 (read by 0x1039a, per_tick angle),
  and 0x1b168 (read by 0x12ed6).
- 0x1b1d2-0x1b24c: angle table 0x1b1d4, s16 indexed 0..360, read by the atan path 0x103be (per_tick).
- 0x1b24d-0x1b42c: contains the tangent table 0x1b274 (atan / angle lookup).
- 0x1b42d-0x1c25d: axis / trigger calibration default tables. Includes 0x1b4cc response-curve points
  (14 28 3c 50 x4, linear; copied to 0x82044 by init 0x685e), 0x1b528 / 0x1b54c / 0x1b6f0
  (read by 0x685e), and the WUI table 0x1bc5c (read by 0x155dc, src/21).
- 0x1c25c, 0x1c26a-0x1c7ac: SMBus register command tables, repeating 22-byte records (per-register write
  sequences). 0x1c25c is indexed by smb_write_verify (gap code 0x1585c, src/21).
- 0x1c7b6-0x1c888: data (register sequence block).
- 0x1c89c (light-effect dispatch table, 16 words indexed by the per-LED mode nibble via 0x17726): 0x1705e,
  0x17a30, 0x17a80, 0x176c4, 0x1648c(x6), 0x17afc, 0x17076, 0x1648e. Read by 0x17726 (src/17).
- 0x1c8dc: light-level scale byte table, read by 0x16e78 / light_level (src/11, 17).
- 0x1c924: colour-wave colour table, read by 0x17370 (src/11).
- 0x1cc27-0x1ccec: contains the pulse curve 0x1cc90 (bytes 0xff, 0xfa, ... falling), read by 0x17aa8 / 0x17e62
  and the per_tick pulse step (duty = table[step] * level / 255).

## Per-axis config and switch jump tables (0x10f24-0x14c60)
Four near-identical per-stick/trigger config blocks, each a data record plus a halfword jump table of
code offsets (0x104, 0x10e, 0x118, ...):
- 0x10f24, 0x11060-0x110e5 (+ table 0x1108c), 0x110e8-0x11100 (table), read by 0x10ef4.
- 0x112c0, 0x11400-0x11485 (+ table 0x1142c), 0x11488-0x114a0 (table), read by 0x1128c.
- 0x116f0, 0x1182c-0x118b1 (+ table 0x11858), 0x118b4-0x118cc (table), read by 0x116be.
- 0x11a84, 0x11bbc-0x11c41 (+ table 0x11be8), 0x11c44-0x11c5c (table), read by 0x11a54.
- 0x130bc-0x1310c: table read by 0x1305c. 0x14c10-0x14c60: table read by 0x14bd8.

## Small data constants in the low code area
- 0x0463c-0x04696: data read by 0x45e8.
- 0x080f4-0x08124: I2C command table 0x80f4, read by 0x80d0 and 0xafe2.
- 0x0b070-0x0b08e: lookup read by 0xb01c. 0x0b77c-0x0b794: lookup read by 0xb73e.
- 0x0febc-0x0ff0c: table read by 0xfe80. 0x100bc-0x1010c: table read by 0x10080.

## Zero padding (neither code nor data)
All-zero gaps: 0x00144-0x00238, 0x0027c-0x003e8, 0x0042c-0x00800, 0x00942-0x00c00, 0x1edac-0x1f000. Plus
zero runs inside mixed gaps (e.g. 0x03222-0x03300 before the interrupt table, and ~0x21e9-0x2400 before main).
Total zero in gaps: 11207 bytes.

## Unknown / unresolved
- 0x167bd-0x1685e (161 B) and 0x168af-0x1696c (189 B): not referenced by any function, no clean instruction
  run ending in ret5/pop25, and not a decoded pointer table. The bytes form repeating 32-bit word patterns
  (e.g. 0x84cf0840, 0x84d00840, 0x84d10840 incrementing) interleaved with short values, next to the SSPI
  block 0x16490-0x165da. Best inference: an SSPI command/data table or dead data. Classified unknown (324 B total).
