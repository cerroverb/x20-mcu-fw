/*
 * RC74XA controller MCU firmware v322 (FGA80101.RC74XA.322), bank A.
 * Hand decompilation, batch 16-usb-requests-1, read from decomp/all/fn_<addr>.dis (stock image).
 * RAM: g8xxxx = byte at 0x8xxxx (gp = 0x80000). Peripherals 0xf01xxx / 0xf02xxx (IT83xx map).
 * Status per function: DONE = every instruction accounted for. Conventions: decomp/CONVENTIONS.md.
 *
 * The batch name is wrong: none of these functions serves a USB control request. The batch was seeded from
 * inventory/pointer-tables.txt "table 0x19bcc n=9", which misreads the data:
 *   0x19bcc  bytes e0 f0 00 00: a zero-terminated key byte string {0xe0, 0xf0} (read by 0xa418 and 0xa4d2
 *            through movi #0x19bcc), not a code pointer. The word 0xf0e0 is these bytes.
 *   0x19bd0  the real word table, 8 entries, indexed only by 0xa6d8 (keyboard_key, src/09 key_code_out):
 *            code bit 7 set -> e = 0x190d8 + 2 * (code & 0x7f), handler = 0x19bd0[e[1]], call handler(e[0], mode).
 *            mode 0 = press, 1 = release, 2 = typematic repeat (inference from the byte sequences).
 *   0x19bf0  next data (0xf02f40, 0xf02f41, ...), USB register addresses, not part of the table.
 *   index  handler  codes using it (code:arg, from 0x190d8)
 *   0      0xa3f4   key_byte_mode (src/09). 80:83 93:84 c1:84, ae af bf c6-cf ef f1 f5 f9 fd :00, b0-bd keypad set,
 *                   f0 f4 f8 fc :30, f3 f7 fb ff :01
 *   1      0xa952   E0-prefixed key (not in a batch here). 81-87, 90, 94-ad, be, c0, c2-c5
 *   2      0xa418   unused by 0x190d8
 *   3      0xa4d2   unused by 0x190d8
 *   4      0xab22   91:00 (Pause / Break), 92:01 (arg != 2 also Pause; see below)
 *   5      0xa51e   88:02 89:04 8a:08 8c:10 8e:40 8f:20 (left modifier bits)
 *   6      0xabd8   8b:08 8d:10 (right Alt / Ctrl)
 *   7      0xa3e4   d0-ee : 00-1e (31 indices into 0x193c0, all no-op stubs)
 *   Codes f2, f6, fa, fe carry handler byte 0x93, past the 8 entries (0xa6d8 would read 0x19e1c). Whether
 *   those codes ever reach 0xa6d8 is not known.
 * Byte values are PS/2 scan code set 2 (inference from the standard set 2 codes: 12 LShift, 59 RShift,
 * 11 Alt, 14 Ctrl, E0 7C Print Screen, 84 Alt+SysRq, E1 14 77 E1 F0 14 F0 77 Pause, E0 7E E0 F0 7E Break).
 * Bytes go to the 64-byte ring 0x80200 through key_byte_put (0x9626, src/09).
 *
 * 0xf0e0 (in this batch) is not a function. It is the second instruction of the pair at 0xf0dc
 * (sethi r2, #0x3a9 / addi r2, r2, #0x800) inside 0xf07c, which batch 14-ev0-usb-3 covers; all/fn_0f07c.dis
 * already runs to 0xf132. 0xc656 (named in the task) is not a function either: it is "jal 0x123f0" for
 * command 0x13 inside the output report handler 0xbde2 (worklist DONE).
 *
 * USB descriptors: GET_DESCRIPTOR is 0x4e00, already DONE in src/12-ev0-usb-1.c (req_get_descriptor); it is
 * not repeated here. Re-checked against all/fn_04e00.dis: every address/length pair is a movi pair there,
 * and each length equals the descriptor's own bLength / wTotalLength / wDescriptorLength:
 *   device       0x601c  18
 *   config       0x5f74  166 (0xa6, g82066 == 0, 6 interfaces)   0x5ee4  141 (0x8d, g82066 != 0, 5 interfaces)
 *   string 0     0x5ee0  4      string 1 0x5eb4 44     string 2 0x5e98 26     string 0xee 0x5e64 18
 *   HID class    9 bytes: wIndex 0 -> 0x5f86 / 0x5ef6, wIndex != 0 -> 0x5f9f / 0x5f0f (g82066 0 / != 0)
 *   HID report   wIndex 0 0x5a5c 328 (g8205f == 1) or 0x19cf8 328, 1 0x5da4 48, 2 0x5bf4 190, 3 0x5dd4 65,
 *                4 0x5ba4 77, 5 0x5cb4 240 (sets g8201b = 1), other wIndex: zero-length reply.
 *   0x5c62 is not a descriptor start: it is offset 0x6e inside the interface 2 descriptor 0x5bf4.
 *   All seven HID report descriptors parse to their exact length with depth 0 (inventory/hid-descriptors.txt).
 * Correction to the src/12 header: every interface descriptor is class 3, subclass 1, protocol 1. The "proto 3"
 * there for interfaces 2 and 3 is the last byte, iInterface = 3; 0x4e00 serves no string 3 (returns 0x10092).
 */

/* ---------------------------------------------------------------- key byte strings */

/* 0x967c send a zero-terminated byte string through key_byte_put. After the first full-ring failure the
 * remaining bytes are dropped. Returns 0, or 0x80 when a byte did not fit. DONE */
u8 key_string_put(const u8 *s)
{
	u8 err = 0;
	u8 b;
	while ((b = *s++) != 0 && err == 0) {
		if (key_byte_put(b) == 0)                /* 0x9626 */
			err = 0x80;
	}
	return err;
}

/* ---------------------------------------------------------------- 0x19bd0 key code handlers */

/* 0xa3e4 handler 7: call the word table 0x193c0[arg](mode), no bounds check. The 31 entries (args 0-0x1e,
 * codes 0xd0-0xee) point at 0x7f50-0x7f90, each a single ret5, so these codes send nothing. DONE */
void key_stub_call(u8 arg, u8 mode)
{
	void (*f)(u8) = ((void (**)(u8))0x193c0)[arg];
	f(mode);
}

/* 0xa418 handler 2 (unused by 0x190d8): E0-prefixed key with the shift state undone around it.
 * g800bd bit 1 = left shift down, bit 2 = right shift down (set by 0xa51e). DONE */
void key_ext_unshifted(u8 key, u8 mode)
{
	if (mode == 1) {
		key_string_put((const u8 *)0x19bcc);                  /* e0 f0 */
		key_byte_put(key);
		if ((g800bd >> 1) & 1) key_string_put((const u8 *)"\xe0\x12");   /* 0x19bac/0x19bae via stack */
		if ((g800bd >> 2) & 1) key_string_put((const u8 *)"\xe0\x59");   /* 0x19bb0/0x19bb2 via stack */
		return;
	}
	if (mode == 0) {
		if ((g800bd >> 1) & 1) key_string_put((const u8 *)"\xe0\xf0\x12"); /* 0x19ba4 via stack */
		if ((g800bd >> 2) & 1) key_string_put((const u8 *)"\xe0\xf0\x59"); /* 0x19ba8 via stack */
	}
	key_byte_put(0xe0);                                       /* mode 0 and mode >= 2 */
	key_byte_put(key);
}

/* 0xa4d2 handler 3 (unused by 0x190d8): Print Screen style. Press e0 12 e0 <key>, release
 * e0 f0 <key> e0 f0 12, other modes e0 <key>. The strings are copied to the stack from 0x19bb4 / 0x19ba4. DONE */
void key_prtsc_style(u8 key, u8 mode)
{
	if (mode == 1) {
		key_string_put((const u8 *)0x19bcc);                  /* e0 f0 */
		key_byte_put(key);
		key_string_put((const u8 *)"\xe0\xf0\x12");           /* 0x19ba4 */
		return;
	}
	if (mode == 0)
		key_string_put((const u8 *)"\xe0\x12\xe0");           /* 0x19bb4 */
	else
		key_byte_put(0xe0);
	key_byte_put(key);
}

/* 0xab22 handler 4: Print Screen / Pause. Stack copies: sp+4 = 0x19bc4..0x19bc9 "e0 7e e0 f0 7e",
 * sp+0xc = 0x19bb8..0x19bc0 "e1 14 77 e1 f0 14 f0 77". g80025 = modifier bits read here: bit 3 Alt-like
 * (sends 0x84 SysRq), bit 4 Ctrl-like (sends Break), bits 1 and 2 (shift, inference).
 * arg == 2: sub_98be always returns 1, so only "a952(0x7c, mode)" runs; the g80025 branch is dead code.
 * arg != 2: press only. DONE */
void key_prtsc_pause(u8 arg, u8 mode)
{
	if (arg == 2) {
		if (sub_98be() == 0) {                                /* always 1: block below never runs */
			if ((g80025 >> 3) & 1) { key_byte_mode(0x84, mode); return; }   /* 0xa3f4 */
			if (!((g80025 >> 4) & 1) && !((g80025 >> 1) & 1) && !((g80025 >> 2) & 1)) {
				if (mode == 1) {
					sub_a952(0x7c, 1);
					sub_a952(0x12, 1);
				} else {
					sub_a952(0x12, mode);
					sub_a952(0x7c, mode);
				}
				return;
			}
		}
		sub_a952(0x7c, mode);                                 /* E0-prefixed key */
		return;
	}
	if (mode != 0)
		return;
	if ((g80025 >> 4) & 1)
		key_string_put((const u8 *)"\xe0\x7e\xe0\xf0\x7e");   /* Ctrl held: Break */
	else
		key_string_put((const u8 *)"\xe1\x14\x77\xe1\xf0\x14\xf0\x77");  /* Pause */
}

/* 0xa51e handler 5: left modifiers. Sends one scan code by priority 0x02 -> 0x12, 0x08 -> 0x11, 0x10 -> 0x14,
 * 0x04 -> 0x59 (none for 0x20 / 0x40), then records the bits in g800bd. Bit 0x40 (GUI, inference) calls
 * 0x7b6a on press and 0x7b8a on release. Mode >= 2 does nothing. DONE */
void key_modifier_left(u8 bits, u8 mode)
{
	if (!(mode < 2))
		return;
	u8 code = 0;
	if (bits & 2)         code = 0x12;
	else if (bits & 8)    code = 0x11;
	else if (bits & 0x10) code = 0x14;
	else if (bits & 4)    code = 0x59;
	if (code)
		key_byte_mode(code, mode);                            /* 0xa3f4 */
	if (mode == 0) {
		g800bd |= bits;
		if ((bits >> 6) & 1)
			gui_key_flag_set();                               /* 0x7b6a */
	} else {
		if (bits & 0x40)
			sub_7b8a();
		g800bd &= ~bits;
	}
}

/* 0xabd8 handler 6: right Alt (bit 3 -> E0 11) and right Ctrl (bit 4 -> E0 14) through 0xa952, both when both
 * bits are set, then g800bd |= bits (press) or &= ~bits (release). Mode >= 2 does nothing. DONE */
void key_modifier_right(u8 bits, u8 mode)
{
	if (!(mode < 2))
		return;
	if ((bits >> 3) & 1) sub_a952(0x11, mode);
	if (bits & 0x10)     sub_a952(0x14, mode);
	if (mode == 0)
		g800bd |= bits;
	else
		g800bd &= ~bits;
}

/* 0x7b6a set g806de bit 3 when g803ca != 0, else bit 7. Called on a GUI-bit press (0xa51e); 0x7b8a clears the
 * bit (bit 3, or bit 7 via fexti33 #6) and sends more bytes on release (not read here). Meaning of g806de unknown. DONE */
void gui_key_flag_set(void)
{
	if (g803ca != 0)
		g806de |= 8;
	else
		g806de |= 0x80;
}
