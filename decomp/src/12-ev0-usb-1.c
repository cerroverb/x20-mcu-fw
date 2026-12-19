/*
 * RC74XA controller MCU firmware v322 (FGA80101.RC74XA.322), bank A.
 * Hand decompilation, batch 12-ev0-usb-1 (event 0 USB path), read from decomp/all/fn_<addr>.dis (stock image).
 * RAM: g8xxxx = byte at 0x8xxxx (gp = 0x80000). Peripherals 0xf01xxx / 0xf02xxx (IT83xx map).
 * Status per function: DONE = every instruction accounted for. Conventions: decomp/CONVENTIONS.md.
 *
 * USB controller registers 0xf02fxx: ref/it83xx-registers.h names only P0MCR (0xf02fe4); every register used
 * here is "name unknown". Roles below come from how the code uses them (inference):
 *   0xf02f40 + 4*ep  endpoint control (EP0 0xf02f40). Bit 3 is read and written by GET_STATUS and
 *                    SET/CLEAR_FEATURE(ENDPOINT_HALT), so it is the halt (stall) bit (inference).
 *   0xf02f41 EP0 status, 0xf02f42 EP0 transaction type (0 SETUP, 1 IN, 2 OUT, per usb_service).
 *   0xf02f60 / 0xf02f62 / 0xf02f63  EP0 receive FIFO data / count high / count low (inference).
 *   0xf02f80 / 0xf02f82 / 0xf02f83  second receive FIFO, same layout (inference).
 *   0xf02f64, 0xf02f74, 0xf02f84, 0xf02f94 written 1 at bus reset (FIFO flush, inference).
 *   0xf02f52 status, 0xf02f54 device address (usb_service writes u->b0 there after SET_ADDRESS).
 *
 * struct usbctl at *(gp+0x4b8), fields as used in this batch (byte unless noted):
 *   +0x00 b0   address from SET_ADDRESS, written to 0xf02f54 at the status stage (usb_service)
 *   +0x01 b1   EP0 stage: 0 idle, 1 IN data, 2 OUT data, 3 IN data done / status armed, 4 SET_ADDRESS status
 *   +0x02 b2   EP0 halt flag (SET/CLEAR_FEATURE ENDPOINT_HALT with wIndex 0, GET_STATUS)
 *   +0x03 b3   bus reset handled flag (0x51d8)
 *   +0x08 p8   EP0 IN data pointer (u32), +0x0c h12 bytes left (u16), +0x0e b14 last chunk length,
 *   +0x0f b15  EP0 data toggle for the next chunk
 *   +0x11 b17  configuration value (SET/GET_CONFIGURATION)
 *   +0x15 b21  remote wakeup enabled (SET/CLEAR_FEATURE DEVICE_REMOTE_WAKEUP, GET_STATUS bit 1)
 *
 * Error codes returned by the request handlers (meaning by position, inference): 0x10086 request not
 * supported, 0x10087 endpoint >= 8, 0x10088 endpoint 7, 0x10089 endpoint not configured, 0x1008a bad
 * recipient, 0x1008d bad feature, 0x1008e TEST_MODE, 0x10091 config index != 0, 0x10092 / 0x10093 bad
 * descriptor type or index, 0x100a3 / 0x100a4 EP0 send failed.
 *
 * USB descriptors served by 0x4e00 (decoded from ana/keyA.bin):
 *   device 0x601c (18): USB 2.00, class 0, EP0 64 bytes, VID 0x0b05, PID 0x1b4c, bcdDevice 0x0002,
 *     strings manufacturer 1, product 2, no serial, 1 configuration.
 *   config 0x5f74 (0xa6, when g82066 == 0): 6 interfaces, attributes 0xe0 (self powered, remote wakeup),
 *     bMaxPower 0x32. config 0x5ee4 (0x8d, when g82066 != 0): the same without interface 5.
 *     All interfaces are HID 1.10, one IN interrupt endpoint each, 64 bytes:
 *     if 0  boot 1 proto 1, report 0x148 bytes, EP 0x85 interval 1
 *     if 1  boot 1 proto 1, report 0x30,  EP 0x82 interval 4
 *     if 2  boot 1 proto 3, report 0xbe,  EP 0x83 interval 1 and OUT EP 0x04 interval 1
 *     if 3  boot 1 proto 3, report 0x41,  EP 0x81 interval 1
 *     if 4  boot 1 proto 1, report 0x4d,  EP 0x86 interval 4
 *     if 5  boot 1 proto 1, report 0xf0,  EP 0x87 interval 1 (config 0x5f74 only)
 *   strings: 0 0x5ee0 (language 0x0409), 1 0x5eb4 "ASUSTeK Computer Inc.", 2 0x5e98 "N-KEY Device",
 *     0xee 0x5e64 "MSFT100" with vendor code 0x7f (Microsoft OS 1.0 string).
 *   HID report descriptors (first top-level usage page:usage, report IDs):
 *     if 0  0x5a5c (g8205f == 1) page 0x0059:01 (lighting), IDs 1-6; otherwise 0x19cf8, identical except
 *           byte 2 (page 0xff59, vendor).
 *     if 1  0x5da4 page 0x0001:02 (mouse), ID 0x0a
 *     if 2  0x5bf4 page 0xff31:76 (vendor), IDs 0x5a, 0x02, 0xa5, 0x5d, 0x5e
 *     if 3  0x5dd4 page 0x0001:06 (keyboard), ID 1
 *     if 4  0x5ba4 page 0xff82:cf (vendor), IDs 0xc1, 0xc2
 *     if 5  0x5cb4 page 0x0001:05 (gamepad), IDs 0x0b, 0x0d
 */

/* ---------------------------------------------------------------- C library helpers */

/* 0x3b98 memcmp(a, b, n): returns 0 when equal, else 1 if the first differing byte of a is greater
 * (unsigned), -1 if smaller. The loop end test is beqs38 against r5 = a + n. DONE */
int memcmp(const u8 *a, const u8 *b, u32 n)
{
	const u8 *end = a + n;
	while (a != end) {
		u8 x = *a++, y = *b++;
		if (x != y)
			return (y < x) ? 1 : -1;
	}
	return 0;
}

/* ---------------------------------------------------------------- vendor debug reports (ID 0xa5, interface 2) */

/* Buffer 0x8045c, 32 bytes: [0] report ID, [1] command, [2..4] 24-bit address (low, mid, high),
 * [5] count (clamped to 10), [6..] data. g80458 = unlocked flag. */

/* 0x3bb8 SET_REPORT for the 0xa5 debug report (called from 0x53e2). Copies 32 bytes from src into 0x8045c.
 * While locked, the report must carry the string at 0x19688 ("ITE Tech. Inc.", length from strlen 0x18ee0,
 * compared without its terminator) from byte 1 on; a match sets g80458 = 1. While unlocked, the command at
 * byte 1 runs. Every command other than 5-9 and 0x40-0x43 locks again (g80458 = 0). Returns 0. DONE */
int debug_set_report(const u8 *src)
{
	memcpy(&g8045c, src, 0x20);                                 /* 0x3b74 */
	if (g80458 == 0) {
		u32 n = strlen((const char *)0x19688);                  /* 0x18ee0 */
		if (memcmp(&g8045d, (const u8 *)0x19688, n) == 0)
			g80458 = 1;
		return 0;
	}
	u8 cmd = g8045d;
	u32 addr = (g80460 << 16) + (g8045f << 8) + g8045e;
	switch (cmd) {
	case 5: case 7:                                             /* reads, served by debug_get_report */
	case 0x40: case 0x41: case 0x42:
		break;
	case 6:                                                     /* write memory, memcpy */
		if (!(g80461 < 11)) g80461 = 10;
		memcpy((u8 *)addr, &g80462, g80461);
		break;
	case 8:                                                     /* write memory, byte loop */
		if (!(g80461 < 11)) g80461 = 10;
		for (u8 i = 0, n = g80461; (u8)(n - 1 - i) != 0xff; i++)   /* runs g80461 times */
			((u8 *)addr)[i] = (&g80462)[i];
		break;
	case 9:                                                     /* enter the ITE loader */
		REG8(0xf01100) = 0x10;                                  /* ISR0, acknowledge bit 4 */
		REG8(0xf01c08) = 0;                                     /* SMBus slave address off (see enter_loader) */
		sspi_regs_1663c();                                      /* 0x1663c */
		spi_regs_188f6();                                       /* 0x188f6 */
		sub_12fae(1);
		enter_loader();                                         /* 0x4c4e, does not return */
		break;
	case 0x43:                                                  /* USB reconnect, inference from the writes */
		ep0_send_zlp();                                         /* 0x4c30 */
		delay_call(1);                                          /* 0xa3dc */
		REG8(0xf02f50) = 8;                                     /* USB controller register, name unknown */
		delay_call(100);
		REG8(0xf01f01) |= 0x20;                                 /* register not in the header */
		REG8(0xf01f07) = 0;                                     /* register not in the header */
		break;
	default:
		g80458 = 0;
		break;
	}
	return 0;
}

/* 0x3cfa GET_REPORT for the 0xa5 debug report (called from 0x4462). Command 5 (memcpy) and 7 (byte loop)
 * read g80461 bytes (clamped to 10) from the 24-bit address into 0x80462. While locked, 32 bytes of 0xff
 * are written from 0x8045d: this is one byte past the end of the 32-byte buffer (0x8045d-0x8047c).
 * Always copies the 32 bytes at 0x8045c to out and returns 0x20. DONE */
int debug_get_report(u8 *out)
{
	if (g80458 == 0) {
		memset(&g8045d, 0xff, 0x20);                            /* 0x3b88 */
	} else if (g8045d == 5 || g8045d == 7) {
		if (!(g80461 < 11)) g80461 = 10;
		u32 addr = (g80460 << 16) + (g8045f << 8) + g8045e;
		if (g8045d == 5)
			memcpy(&g80462, (u8 *)addr, g80461);
		else
			for (u8 i = 0, n = g80461; (u8)(n - 1 - i) != 0xff; i++)
				(&g80462)[i] = ((u8 *)addr)[i];
	}
	memcpy(out, &g8045c, 0x20);
	return 0x20;
}

/* ---------------------------------------------------------------- vendor feature report at 0x806a4 */

/* Buffer 0x806a4, 32 bytes: [0] report ID, [1] command g806a5, [2] g806a6, [3] g806a7, [4] g806a8,
 * [5] g806a9 (count, clamped to 0x1a), [6..] g806aa data. */

/* 0x3e48 read g806a9 bytes (clamped to 0x1a) from peripheral address 0xf00000 + (g806a7 << 8 | g806a6)
 * into 0x806aa. The store index is formed as p - off + 0xff100006, which wraps to i + 6.
 * Callers 0x3f2c (command 7) and 0xaef2. r0 is left as the end address (callers ignore it, inference). DONE */
void periph_read_to_806aa(void)
{
	if (!(g806a9 < 0x1b)) g806a9 = 0x1a;
	u16 off = (g806a7 << 8) + g806a6;
	for (u8 i = 0, n = g806a9; (u8)(n - 1 - i) != 0xff; i++)
		(&g806aa)[i] = REG8(0xf00000 + off + i);
}

/* 0x3e92 command 5 of the 0x806a4 report: fill 0x806aa from a source chosen by (g806a6, g806a7).
 * Returns len (the argument, 0x20 from the only caller), or 0x20 on the version string path. DONE */
int feature_read_block(int len)
{
	if (!(g806a9 < 0x1b)) g806a9 = 0x1a;
	u8 lo = g806a6, hi = g806a7;
	if (lo == 0x20 && hi == 0x31) {
		memcpy(&g806aa, (u8 *)0x3c030, 0x10);                  /* per-unit flash data (README: from 0x3c000) */
		memcpy(&g806ba, (u8 *)0x3c090, 2);
		return len;
	}
	if (lo == 0x30 && hi == 0x20) {
		memcpy(&g806aa, (u8 *)0x3c020, g806a9);
		return len;
	}
	if (lo == 3 && hi == 0x31) {                                /* firmware version string */
		u8 n = count_nonzero_20((u8 *)0x2010);                  /* 0xaedc, "FGA80101.RC74XA.322" -> 19 */
		g806aa = n;
		memcpy(&g806ab, (u8 *)0x2010, n);
		return 0x20;
	}
	/* any other pair: high byte < 0xc0 reads peripheral space, otherwise RAM (unsigned slti) */
	u32 base = (hi < 0xc0) ? 0xf00000 : 0x80000;
	memcpy(&g806aa, (u8 *)(base + (hi << 8) + lo), g806a9);
	return len;
}

/* 0x3f2c GET_REPORT for the vendor feature report at 0x806a4 (every ID other than 1, 9, 0xa5, 0xc1 once
 * g80404 != 0; caller 0x4462). Works only while g80a3f != 0 (read through sethi 0x80, not gp); otherwise
 * bytes 1-31 become 0xff. Copies len bytes of 0x806a4 to out and returns len (0x20; command 5 returns
 * what 0x3e92 returns, also 0x20). DONE */
int feature_get_report(u8 *out)
{
	int len = 0x20;
	if (g80a3f == 0) {
		memset(&g806a5, 0xff, 0x1f);
		goto copy;
	}
	switch (g806a5) {
	case 5:
		len = feature_read_block(0x20);                         /* 0x3e92 */
		break;
	case 7:
		periph_read_to_806aa();                                 /* 0x3e48 */
		break;
	case 0x9b:                                                  /* per-unit flash reads */
		if (g806a6 == 0) {
			if (g806a7 == 1)
				sub_633c((u8 *)0x3c036, g806a8, &g806a9);       /* see 13-ev0-usb-2 */
		} else if (g806a6 == 1) {
			if (g806a7 == 1)
				sub_633c((u8 *)0x3c050, g806a8, &g806a9);
			else if (g806a7 == 2) {
				memcpy(&g806a9, (u8 *)0x3d001, 4);
				memcpy(&g806ad, (u8 *)0x3d0d1, 4);
			}
		}
		break;
	case 0x9d:
		sub_aef2(g806a6);                                       /* see 13-ev0-usb-2 */
		break;
	case 0x9e:
		if (g806a6 == 0)
			g806a7 = sub_b35e();                                /* see 13-ev0-usb-2 */
		break;
	case 0xc0:
		if (g806a6 == 0)      g806a8 = 1;
		else if (g806a6 == 1) g806a8 = g827c2;
		else if (g806a6 == 7) g806a8 = g8205f;
		break;
	case 0xd0:                                                  /* reply staged at 0x82100 (33 bytes) */
		switch (g806a6) {
		case 1:
			g82100 = 1;
			memcpy(&g806a8, &g82100, g806a7 + 2);
			break;
		case 2:
			*(u16 *)&g806a8 = le16(&g82100);                    /* lhi / shi.gp, 0x806a8-0x806a9 */
			g806aa = g82102;
			break;
		case 3:
			sub_f8d0();                                         /* r0 = 3 at the call (left from the compare) */
			g806a9 = 1;
			if (g806a7 == 1)      memcpy(&g806aa, &g82100, 0x18);
			else if (g806a7 == 2) memcpy(&g806aa, &g82118, 8);
			g8244a = 1;                                         /* every_1s saves 0x82449 to flash when set */
			break;
		case 5:
			if (g806a7 != 4) break;
			g82101 = g82007;
			g82102 = g82008;
			g82103 = le16(&g82148) >> 8;                        /* big-endian copies of two u16 */
			g82104 = (u8)le16(&g82148);
			g82105 = le16(&g8214a) >> 8;
			g82106 = (u8)le16(&g8214a);
			g82109 = g82071;
			g8210a = g82072;
			g82107 = g82108 = 0xff;
			g8210b = g821c2;
			g8210c = g821c1;
			g8210d = g821c4;
			g8210e = g821c3;
			g82100 = 0x13;
			g8210f = g82110 = 0xff;
			memcpy(&g806a8, &g82100, 16);                       /* lmw.bim / smw.bim r2-r5 */
			g806b8 = 0xff;
			break;
		case 7:
			g82100 = 1; g82101 = g8205d; g82102 = g8205e;
			memcpy(&g806a7, &g82100, 3);
			break;
		case 0xa:
			g82100 = 1; g82101 = g821f7; g82102 = g821f8;
			memcpy(&g806a7, &g82100, 3);
			break;
		}
		memset(&g82100, 0, 0x21);                               /* every sub-command */
		break;
	case 0xd1:
		if (g806a6 == 7)
			sub_fbdc(&g806a8);
		else if (g806a6 == 0x1b) {
			g806a8 = 0xff; g806a9 = 0x3f; g806aa = 0;
		} else if (g806a6 == 0x22) {
			g806a8 = 3; g806a9 = 2;
		}
		break;
	case 0xdf:
		if (g806a6 == 2)
			sub_14420(&g806a7);
		break;
	}
copy:
	memcpy(out, &g806a4, len);
	return len;
}

/* 0x4462 GET_REPORT for interface 2 (caller 0x484c). id = report ID, wlen = host wLength (r1), buf = r2.
 * IDs 1 and 9 ((id & 0xf7) == 1), or any ID while g80404 == 0: one byte g806a0, returned alone when
 * wlen == 1, otherwise as {1, g806a0}. Else 0xc1: {0xc1, 0xd0d8 output}, 0xa5: debug report,
 * others: the 0x806a4 feature report. Result is truncated to 16 bits (zeh33). DONE */
int if2_get_report(u8 id, u16 wlen, u8 *buf)
{
	if ((id & 0xf7) == 1 || g80404 == 0) {
		if (wlen == 1) { buf[0] = g806a0; return 1; }
		buf[1] = g806a0;
		buf[0] = 1;
		return 2;
	}
	int n;
	if (id == 0xc1) {
		buf[0] = 0xc1;
		n = sub_d0d8(buf + 1) + 1;
	} else if (id == 0xa5)
		n = debug_get_report(buf);                              /* 0x3cfa */
	else
		n = feature_get_report(buf);                            /* 0x3f2c */
	return (u16)n;
}

/* ---------------------------------------------------------------- key code queue and the type 2 report */

/* 0x4500 pop one entry from the 8-entry u16 queue at 0x8068c (read index g8068a, write index g80689).
 * Returns 0xffff when empty. The entry is read with lh, so it is sign-extended. DONE */
int keycode_pop(void)
{
	u8 rd = g8068a;
	if (rd == g80689)
		return 0xffff;
	u8 next = rd + 1;
	g8068a = (next < 8) ? next : 0;
	return (s16)le16(&g8068c + 2 * rd);
}

/* 0x45e8 type 2 report builder (report_for, by 0x803e0; argument r0 unused). Takes one queued key code:
 *   empty (0xffff)           -> return 0
 *   bit 15 clear, <= 0x3fff  -> {2, code lo, code hi, 0, 0}, return 5 (report ID 2, interface 2)
 *   bit 15 set,   <= 0x3fff  -> {2, 0, 0, 0, 0}, return 5 (release)
 *   0x4000 + k (bit 15 = release) -> {0x5a, key, 0, 0, 0, 0}, return 6. key = table below for press,
 *                               0 for release, k >= 0x2d or no table value.
 * A stored entry of 0xffff reads back as -1 (lh), does not match 0xffff and is taken as release k = 0x3fff.
 * Switch at 0x463c: 45 signed halfword offsets from 0x463c, index k. Press values:
 *   0 0x88, 1 none, 2 0x6c, 3 none, 4 0xc5, 5 0xc4, 6 0x10, 7 0x20, 8 0x35, 9 0x6b, 10 0x99, 11 0x8a,
 *   12 0x9e, 13 0xaa, 14 0xab, 15 0x5b, 16 0x7a, 17 0x94, 18 0x82, 19 0x8a, 20 0xb5, 21 0x38, 22 0x7c,
 *   23 0xa9, 24 0xa8, 25 0xb2, 26 0xb3, 27 0x4b, 28 0x6a, 29 0x37, 30-38 0xa0-0xa8, 39 0x95, 40 0x91,
 *   41 0x90, 42 0x93, 43 0x3e, 44 0xec.
 * Report 0x5a is in the interface 2 descriptor (0x5bf4); what each value means is not known. DONE */
static const u8 key5a_code[45];                                 /* the values above; 0 = none */
int type2_report(u8 id, u8 *buf)
{
	int c = keycode_pop();                                      /* 0x4500 */
	if (c == 0xffff)
		return 0;
	int release;
	u32 code;
	if ((s16)c >= 0) {
		code = c;
		if (!(code > 0x3fff)) {
			memset(buf, 0, 5);
			buf[1] = code;
			buf[0] = 2;
			buf[2] = code >> 8;
			return 5;
		}
		release = 0;
	} else {
		code = c & 0x7fff;
		if (!(code > 0x3fff)) {
			memset(buf, 0, 5);
			buf[0] = 2;
			return 5;
		}
		release = 1;
	}
	memset(buf, 0, 6);
	code -= 0x4000;
	buf[0] = 0x5a;
	if (code < 0x2d && !release && key5a_code[code])
		buf[1] = key5a_code[code];
	return 6;
}

/* 0x484c GET_REPORT dispatch by interface (caller 0x54e8). intf (r3): 1-5 -> 0x4462 (unsigned
 * intf - 1 < 5), 0 -> 0x6f4e (all four arguments passed through), others -> 0.
 * wlen is the host wLength from the setup packet. DONE */
int get_report_by_interface(u8 id, u16 wlen, u8 *buf, u32 intf)
{
	if (intf - 1 < 5)
		return if2_get_report(id, wlen, buf);                   /* 0x4462 */
	if (intf == 0)
		return sub_6f4e(id, wlen, buf, intf);                   /* 0x6f4e, see 13-ev0-usb-2 */
	return 0;
}

/* ---------------------------------------------------------------- USB controller low level */

/* 0x4a3c read a receive FIFO into buf, at most max bytes on the first pass. sel == 1 uses the FIFO at
 * 0xf02f80/82/83, any other value the EP0 FIFO 0xf02f60/62/63 (data / count high / count low, names unknown).
 * After each byte the count register must equal the bytes still expected from the first count (cnt0);
 * any mismatch, or bytes left after max, starts a re-read of cnt0 bytes from buf[0], up to 3 rounds.
 * The re-read ignores max (cnt0 bytes may be written). In a re-read a count of 0 or above cnt0 makes it
 * read and discard one byte (to sp+7) without counting down, so a count register stuck in that range
 * keeps the loop running. Returns the bytes stored in the last pass. DONE */
u8 usb_fifo_read(u8 *buf, u32 max, int sel)
{
	u32 data = (sel == 1) ? 0xf02f80 : 0xf02f60;
	u32 cnt_hi = data + 2, cnt_lo = data + 3;
	u8 cnt0 = REG8(cnt_lo);
	int bad = 0;
	u8 n = 0;
	u8 *p = buf;
	while (n != max && (REG8(cnt_hi) || REG8(cnt_lo))) {
		*p++ = REG8(data);
		n++;
		if ((u8)(buf + cnt0 - p) != REG8(cnt_lo))
			bad = 1;
	}
	u8 tries = 3;
	for (;;) {
		if (!bad && REG8(cnt_lo) == 0)
			return n;
		bad = 0;
		u8 left = cnt0;
		n = 0;
		do {
			u8 c = REG8(cnt_lo);
			if (cnt0 < c || c == 0) {
				volatile u8 discard = REG8(data);
			} else {
				buf[n] = REG8(data);
				left--;
				n++;
				if (left != REG8(cnt_lo))
					bad = 1;
			}
		} while (left != 0);
		if (--tries == 0)
			return n;
	}
}

/* 0x4b1c endpoint halt bit: bit 3 of REG8(0xf02f40 + 4*ep). The address is formed as (ep + 0x3c0bd0) << 2.
 * Caller 0x4f98 passes the direction bit in r1, unused. DONE */
int ep_halt_get(u32 ep)
{
	return (REG8(0xf02f40 + 4 * ep) >> 3) & 1;
}

/* 0x4b30 set (on != 0) or clear bit 3 of REG8(0xf02f40 + 4*ep). r1 (direction) unused. DONE */
void ep_halt_set(u32 ep, int dir, int on)
{
	u8 c = REG8(0xf02f40 + 4 * ep);
	REG8(0xf02f40 + 4 * ep) = on ? (c | 8) : (c & 0xf7);
}

/* 0x4b50 reset endpoint control registers and IN data toggles (callers 0x51d8 and 0x524e). DONE */
void usb_endpoints_reset(void)
{
	REG8(0xf02f40) = 1;                                         /* EP0 */
	REG8(0xf02f44) = 0x21; g803c2 = 0;
	REG8(0xf02f48) = 0x21; g803c3 = 0;
	REG8(0xf02f4c) = 0x21; g803c4 = 0;
	REG8(0xf02f68) = 3;                                         /* OUT endpoint (re-arm value 3 in 0x5708) */
	REG8(0xf02f6c) = 0x21; g803c6 = 0;
	REG8(0xf02fa8) = 0x21; g803cb = 0;
	REG8(0xf02fac) = 0x21; g803cc = 0;
}

/* 0x4b9a return 1 when the EP0 transaction type 0xf02f42 equals want. If flag != NULL it is cleared,
 * and set to 1 when the type is 0 (SETUP) and not the wanted one. DONE */
int ep0_type_is(u8 want, u8 *flag)
{
	u8 t = REG8(0xf02f42);
	if (flag) *flag = 0;
	if (t == want)
		return 1;
	if (t == 0 && flag)
		*flag = 1;
	return 0;
}

/* 0x4c96 IN data stage finished: u->b1 = 3, EP0 control = 3 (arm for the status stage, inference).
 * Returns 1. DONE */
int ep0_arm_status(void)
{
	struct usbctl *u = *(void **)(gp + 0x4b8);
	u->b1 = 3;
	REG8(0xf02f40) = 3;
	return 1;
}

/* 0x4caa send one EP0 IN chunk: u->b1 = 1, chunk = min(len, 64) stored in u->b14, copied to gp+0x5a0 and
 * written with toggle u->b15. Returns 1 for len 0 (nothing sent) or when ep0_write returned nonzero
 * (it always returns 1). DONE */
int ep0_send_chunk(const u8 *src, u32 len)
{
	struct usbctl *u = *(void **)(gp + 0x4b8);
	u->b1 = 1;
	if (len == 0)
		return 1;
	u8 n = (len < 0x40) ? len : 0x40;
	u->b14 = n;
	memcpy(gp + 0x5a0, src, n);
	return 0 < ep0_write(gp + 0x5a0, n, u->b15);                /* 0x4bf4, slt (unsigned) */
}

/* 0x4d04 start an EP0 OUT data stage of len bytes: u->b14 = min(len, 64) (0 when len == 0), u->b1 = 2,
 * and for len != 0 EP0 control = 1 then 3. r0 is not used. Returns 1. DONE */
int ep0_out_start(u32 unused, u32 len)
{
	struct usbctl *u = *(void **)(gp + 0x4b8);
	u->b14 = 0;
	u->b1 = 2;
	if (len) {
		u->b14 = (len < 0x40) ? len : 0x40;
		REG8(0xf02f40) = 1;
		REG8(0xf02f40) = 3;
	}
	return 1;
}

/* 0x4d36 SETUP status check (per_tick.c calls it setup_read): if any of bits 0-3 of EP0 status 0xf02f41 is
 * set, write 1 to 0xf02f64 (name unknown, flush inference) and return 0; otherwise return 1. DONE */
int setup_read(void)
{
	u8 s = REG8(0xf02f41);
	if (s & 0xf) {
		REG8(0xf02f64) = 1;
		return 0;
	}
	return 1;
}

/* 0x4d6c return 1 when bit 3 of EP0 status 0xf02f41 is clear. DONE */
int ep0_status_bit3_clear(void)
{
	return ~(REG8(0xf02f41) >> 3) & 1;
}

/* 0x4d7c EP0 IN data stage (per_tick.c: ep0_in_next). start != 0: new transfer (p8 = src, h12 = len,
 * toggle 1). start == 0 (called on IN completion): when bytes remain and 0xf02f41 bit 3 is clear, advance
 * by the last chunk and flip the toggle (b15 = (0 < b15 - 1), unsigned). Then send the next chunk, or with
 * nothing left: on an IN completion arm the status stage, otherwise u->b1 = 0.
 * Returns 0, or 0x100a3 when ep0_send_chunk returned 0 (0x100a4 path after 0x4c96 is unreachable,
 * 0x4c96 always returns 1). DONE */
int ep0_in_next(const u8 *src, u16 len, int start)
{
	struct usbctl *u = *(void **)(gp + 0x4b8);
	if (start) {
		u->p8 = src;
		u->h12 = len;
		u->b15 = 1;
	} else if (u->h12 != 0 && ep0_status_bit3_clear()) {        /* 0x4d6c */
		u->h12 -= u->b14;
		u->p8 += u->b14;
		u->b15 = (0 < (u32)(u->b15 - 1));
	}
	if (u->h12 != 0)
		return ep0_send_chunk(u->p8, u->h12) ? 0 : 0x100a3;     /* 0x4caa */
	if (ep0_type_is(1, NULL))                                    /* 0x4b9a */
		return ep0_arm_status() ? 0 : 0x100a4;                   /* 0x4c96 */
	u->b1 = 0;
	return 0;
}

/* ---------------------------------------------------------------- standard requests (setup packet p) */

/* 0x4dee SET_ADDRESS: u->b0 = wValue (low byte), zero-length status. Returns 0. DONE */
int req_set_address(const u8 *p)
{
	struct usbctl *u = *(void **)(gp + 0x4b8);
	u->b0 = le16(p + 2);
	ep0_send_zlp();                                             /* 0x4c30 */
	return 0;
}

/* 0x4e00 GET_DESCRIPTOR. type = wValue high byte, index = wValue low byte. Sends min(wLength, size)
 * (unsigned slt) through ep0_in_next(ptr, n, 1) and returns 0, or returns an error code.
 * The HID class descriptor (0x21) is chosen only by wIndex == 0 or not: interfaces 1-5 all get the
 * interface 1 copy (9 bytes). Descriptor contents are decoded in the file header. DONE */
int req_get_descriptor(const u8 *p)
{
	u16 wvalue = le16(p + 2);
	u8 type = wvalue >> 8, index = (u8)wvalue;
	const u8 *d;
	u32 size;
	switch (type) {
	case 1:                                                     /* DEVICE */
		d = (u8 *)0x601c; size = 0x12; break;
	case 2:                                                     /* CONFIGURATION */
		if (index != 0) return 0x10091;
		if (g82066 == 0) { d = (u8 *)0x5f74; size = 0xa6; }
		else             { d = (u8 *)0x5ee4; size = 0x8d; }
		break;
	case 3:                                                     /* STRING */
		if (index == 1)         { d = (u8 *)0x5eb4; size = 0x2c; }
		else if (index == 0)    { d = (u8 *)0x5ee0; size = 4; }
		else if (index == 2)    { d = (u8 *)0x5e98; size = 0x1a; }
		else if (index == 0xee) { d = (u8 *)0x5e64; size = 0x12; }
		else return 0x10092;
		break;
	case 4: case 5:                                             /* INTERFACE, ENDPOINT: empty reply */
		d = 0; size = 0; break;
	case 0x21:                                                  /* HID */
		if (le16(p + 4) == 0) d = g82066 ? (u8 *)0x5ef6 : (u8 *)0x5f86;
		else                  d = g82066 ? (u8 *)0x5f0f : (u8 *)0x5f9f;
		size = 9;
		break;
	case 0x22:                                                  /* HID report descriptor, by wIndex */
		switch (le16(p + 4)) {
		case 0: d = (g8205f == 1) ? (u8 *)0x5a5c : (u8 *)0x19cf8; size = 0x148; break;
		case 1: d = (u8 *)0x5da4; size = 0x30; break;
		case 2: d = (u8 *)0x5bf4; size = 0xbe; break;
		case 3: d = (u8 *)0x5dd4; size = 0x41; break;
		case 4: d = (u8 *)0x5ba4; size = 0x4d; break;
		case 5: g8201b = 1; d = (u8 *)0x5cb4; size = 0xf0; break;   /* gamepad interface requested */
		default: d = 0; size = 0; break;
		}
		break;
	case 0: return 0x10093;
	case 6: case 7: return 0x10092;
	default: return 0x10093;                                    /* 8-0x20 and > 0x22 */
	}
	u16 wlen = le16(p + 6);
	ep0_in_next(d, (wlen < size) ? wlen : size, 1);             /* 0x4d7c */
	return 0;
}

/* 0x4f68 GET_CONFIGURATION: one byte u->b17 from gp+0x5a0. Returns 0. DONE */
int req_get_configuration(void)
{
	struct usbctl *u = *(void **)(gp + 0x4b8);
	*(u8 *)(gp + 0x5a0) = u->b17;
	ep0_in_next(gp + 0x5a0, 1, 1);
	return 0;
}

/* 0x4f84 SET_CONFIGURATION: u->b17 = wValue low byte, zero-length status. Returns 0. DONE */
int req_set_configuration(const u8 *p)
{
	struct usbctl *u = *(void **)(gp + 0x4b8);
	u->b17 = le16(p + 2);
	ep0_send_zlp();
	return 0;
}

/* 0x4f98 GET_STATUS, recipient = bmRequestType & 0x1f (fexti33 #4). Two bytes {status, 0} from sp+4.
 * Endpoint checks use the whole control byte (lbi, nonzero test), unlike SET/CLEAR_FEATURE (bit 0). DONE */
int req_get_status(const u8 *p)
{
	struct usbctl *u = *(void **)(gp + 0x4b8);
	u8 st[2] = {0, 0};
	u16 windex = le16(p + 4);
	switch (p[0] & 0x1f) {
	case 0:                                                     /* device: self powered, remote wakeup */
		st[0] = (u->b21 ? 2 : 0) | 1;
		break;
	case 1:                                                     /* interface */
		st[0] = 0;
		break;
	case 2: {                                                   /* endpoint */
		if (windex == 0) { st[0] = u->b2; break; }
		u8 ep = windex & 0x7f;
		if (!(ep < 8)) return 0x10087;
		if (ep == 7)   return 0x10088;
		if (REG8(0xf02f40 + 4 * ep) == 0) return 0x10089;
		st[0] = ep_halt_get(ep);                                /* 0x4b1c */
		break;
	}
	default:
		return 0x1008a;
	}
	ep0_in_next(st, 2, 1);
	return 0;
}

/* 0x5026 SET_FEATURE (recipient not checked). wValue 1: u->b21 = 1 (remote wakeup).
 * wValue 0: halt EP0 (u->b2 = 1) or endpoint wIndex & 0x7f. Others 0x1008d. Returns 0 or an error. DONE */
int req_set_feature(const u8 *p)
{
	struct usbctl *u = *(void **)(gp + 0x4b8);
	u16 feature = le16(p + 2), windex = le16(p + 4);
	if (feature == 1) { u->b21 = 1; return 0; }
	if (feature != 0) return 0x1008d;
	if (windex == 0) { u->b2 = 1; return 0; }
	u8 ep = windex & 0x7f;
	if (!(ep < 8)) return 0x10087;
	if (ep == 7)   return 0x10088;
	if (!(REG8(0xf02f40 + 4 * ep) & 1)) return 0x10089;
	ep_halt_set(ep, (u8)(windex >> 7), 1);                      /* 0x4b30 */
	return 0;
}

/* 0x508c CLEAR_FEATURE. wValue 1: u->b21 = 0. wValue 0: u->b2 = 0 (wIndex 0) or clear the endpoint halt.
 * wValue 2 (TEST_MODE) 0x1008e, others 0x1008d. DONE */
int req_clear_feature(const u8 *p)
{
	struct usbctl *u = *(void **)(gp + 0x4b8);
	u16 windex = le16(p + 4), feature = le16(p + 2);
	if (feature == 1) { u->b21 = 0; return 0; }
	if (feature == 2) return 0x1008e;
	if (feature != 0) return 0x1008d;
	if (windex == 0) { u->b2 = 0; return 0; }
	u8 ep = windex & 0x7f;
	if (!(ep < 8)) return 0x10087;
	if (ep == 7)   return 0x10088;
	if (!(REG8(0xf02f40 + 4 * ep) & 1)) return 0x10089;
	ep_halt_set(ep, (u8)(windex >> 7), 0);
	return 0;
}

/* 0x50fe standard request dispatch on bRequest = p[1] (bRequest >= 10: 0x10086).
 * Switch at 0x511c: 10 signed byte offsets from 0x511c:
 *   0 0x514a GET_STATUS, 1 0x5152 CLEAR_FEATURE, 2 0x5178 error, 3 0x5142 SET_FEATURE, 4 0x5178 error,
 *   5 0x5126 SET_ADDRESS, 6 0x5134 GET_DESCRIPTOR, 7 0x5178 error (SET_DESCRIPTOR), 8 0x515e GET_CONFIGURATION,
 *   9 0x516a SET_CONFIGURATION.
 * GET_STATUS errors are dropped (returns 0). SET/CLEAR_FEATURE always send the zero-length status, also
 * after an error, and return 0. Requests 5, 6, 8, 9 return 0 without any reply while EP0 is halted
 * (u->b2 != 0). DONE */
int std_request(const u8 *p)
{
	struct usbctl *u = *(void **)(gp + 0x4b8);
	switch (p[1]) {
	case 0: req_get_status(p); return 0;                        /* 0x4f98 */
	case 1: req_clear_feature(p); ep0_send_zlp(); return 0;     /* 0x508c */
	case 3: req_set_feature(p); ep0_send_zlp(); return 0;       /* 0x5026 */
	case 5: if (u->b2) return 0; return req_set_address(p);     /* 0x4dee */
	case 6: if (u->b2) return 0; return req_get_descriptor(p);  /* 0x4e00 */
	case 8: if (u->b2) return 0; return req_get_configuration();/* 0x4f68 */
	case 9: if (u->b2) return 0; return req_set_configuration(p);/* 0x4f84 */
	default: return 0x10086;
	}
}

/* 0x5182 vendor request 0x7f (the Microsoft OS 1.0 vendor code in string 0xee) with bmRequestType 0xc1 and
 * wIndex 5 (extended properties): sends the descriptor at 0x5e18 (0x4c bytes, one property
 * "SelectiveSuspendEnabled"). Length sent = wLength (1 when wLength == 0); it is not limited to 0x4c,
 * so a longer wLength sends the bytes after the descriptor. Others: 0x10086. DONE */
int req_ms_os_ext_properties(const u8 *p)
{
	if (p[1] != 0x7f || le16(p + 4) != 5 || p[0] != 0xc1)
		return 0x10086;
	u16 n = le16(p + 6);
	if (n == 0) n = 1;
	ep0_in_next((u8 *)0x5e18, n, 1);
	return 0;
}

/* 0x51d8 bus reset handling, once per reset (u->b3). 0x51b0 (not in a batch) clears u->b1-b5, h18 (+0x12)
 * and +0x14, clears u->b21 when its argument is 0 (here 0), and sets g80404 = 1.
 * Returns 1 when it ran, 0 when u->b3 was already set. DONE */
int usb_reset_once(void)
{
	struct usbctl *u = *(void **)(gp + 0x4b8);
	if (u->b3 != 0)
		return 0;
	sub_51b0(0);
	REG8(0xf02f64) = 1;                                         /* names unknown (FIFO flush, inference) */
	REG8(0xf02f74) = 1;
	REG8(0xf02f84) = 1;
	REG8(0xf02f94) = 1;
	REG8(0xf02f54) = 0;                                         /* device address 0 */
	usb_endpoints_reset();                                      /* 0x4b50 */
	REG8(0xf02f52) = 0x18;                                      /* status, write-one-to-clear (12-small-events) */
	u->b3 = 1;
	return 1;
}
