/*
 * RC74XA controller MCU firmware v322 (FGA80101.RC74XA.322), bank A.
 * Hand decompilation, batch 14-ev0-usb-3 (routines reached from the USB event path), read from
 * decomp/all/fn_<addr>.dis (stock image ana/keyA.bin).
 * RAM: g8xxxx = byte at 0x8xxxx (gp = 0x80000). Peripherals 0xf01xxx / 0xf02xxx (IT83xx map).
 * Status per function: DONE = every instruction accounted for. Conventions: decomp/CONVENTIONS.md.
 *
 * Callers named below come from "jal" sites in ana/keyA.dis. 0xbde2 is the output report handler
 * (per_tick.c, 10-ev6-input-timers-2.c), 0x548c the OUT report dispatch, 0x4950 the IN report builder.
 *
 * Firmware update over vendor reports 0xc1 / 0xc2 (per_tick.c 0x548c and 0x4950; names are inference):
 *   16-byte state at 0x80760 (cleared by sub_8f30(&g80760, 0, 16)):
 *     g80760 flags: bit0 0xc2 reply pending, bit1 0xc1 reply pending, bit3 new bank verified (read by
 *            maybe_switch_bank 0xd052), bit4 set from control flags bit 6, bit5 image complete,
 *            bit6 write session open, bit7 update accepted.
 *     g80761 sequence byte, g80762 detail, g80763 status (0xc2 reply), le32(&g80768) next write offset,
 *     le16(&g8076c) sequence, g8076e result code (0xc1 reply).
 *   Write result codes: 0 ok, 2 past the end limit, 4 verify mismatch after programming, 5 bank checksum
 *   failed, 6 signature mismatch, 8 image already complete, 9 offset not the expected one, 0xa update not
 *   accepted, 0xb no session open.
 *   Flash 0x3fc00 slot table (00-boot-1.c): 0x3fc18 = slot in use, 0x3fc19 = 0xe8 in the 2026-12-18 dump.
 *   Here 0x3fc19 << 10 is the write limit and also places the signature check (0xcfc6).
 *
 * USB DC control 0xf02f50 bits from 01-boot-2.c (Zephyr it82xx2 map): bit0 enable, bit3 direct control,
 * bit4 / bit5 full speed polarity / rate, bit6 connect. Bit1 is not listed there: name unknown.
 */

/* ---------------------------------------------------------------- vendor reply queue (report 0x5d) */

/* 0xbb58 put one code into the 10-entry ring 0x803e6 (write index g803e1), mark the queue non-empty
 * (g803e0 = 1), and when the USB is suspended with remote wakeup armed queue event 0x402c.
 * 8 callers (0x7a4c, 0x7e9e, 0xa884, 0xbbd2, 0x14f1a, 0x1508a, 0x150d4, 0x155c8). DONE */
void notify_queue_put(u8 code)
{
	u8 w = g803e1;
	g803e0 = 1;
	(&g803e6)[w] = code;
	w = g803e1 + 1;
	g803e1 = (w < 10) ? w : 0;
	if (usb_suspended_wake_armed())              /* 0xbaec */
		queue_event(0x402c, 0);                  /* 0x44c4 */
}

/* 0xba50 take one code from the ring (read index g803e2) and build the 32-byte vendor reply in dst.
 * Caller 0x4950 (type 2 IN report). Codes (compares are unsigned):
 *   1          g806dc = 1; dst = {0x5d, 31 bytes from 0x806dc}
 *   2, 0xb3-0xb8  dst[0..4] = {g806a4, 0xec, code, 0, 0} (g806a4 = first byte of the last output report)
 *   0xb9       dst[0..4] = {0x5d, 0xbf, 1, g80148, 0}
 *   others     dst untouched
 * Clears g803e0 when the ring is empty afterwards. Always returns 0x20. DONE */
int notify_report_build(u8 *dst)
{
	u8 code = (&g803e6)[g803e2];
	u8 r = g803e2 + 1;
	g803e2 = (r < 10) ? r : 0;
	if (code == 1) {
		g806dc = 1;
		dst[0] = 0x5d;
		memcpy(dst + 1, &g806dc, 0x1f);          /* 0x3b74 */
	} else if (code == 2 || (code >= 0xb3 && code < 0xb9)) {
		dst[2] = code;
		dst[0] = g806a4;
		dst[1] = 0xec;
		dst[3] = 0;
		dst[4] = 0;
	} else if (code == 0xb9) {
		dst[0] = 0x5d; dst[1] = 0xbf; dst[2] = 1; dst[3] = g80148; dst[4] = 0;
	}
	if (g803e2 == g803e1)
		g803e0 = 0;
	return 0x20;
}

/* ---------------------------------------------------------------- USB connection */

/* 0xc8a4 detach from the bus and drop the USB state. Caller 0x102bc. DONE */
void usb_disconnect_state(void)
{
	irq_off();                                   /* 0x91a0 */
	REG8(0xf02f50) = 8;                          /* DC control: direct control, connect off */
	g800d6 = 3;
	g80428 = 0;
	g82032 = 0;
	g80000 = 0;                                  /* event 0 flag */
	REG8(0xf01106) &= 0xbf;                      /* IER2 bit 6 off */
	REG8(0xf01102) = 0x40;                       /* ISR2 bit 6, acknowledge */
	irq_on();                                    /* 0x9180 */
}

/* 0xc8ec return 1 when u->h18 (u16 at usbctl + 0x12, see 12-ev0-usb-1.c) is nonzero (slt, unsigned). DONE */
int usb_h18_nonzero(void)
{
	struct usbctl *u = *(void **)(gp + 0x4b8);
	return 0 < u->h18;
}

/* 0x102bc called from the output report handler (0xc458). Only when u->h18 == 0: save the brightness,
 * set it to 0, g82035 = 0x1e, detach (0xc8a4), g82037 = 0, trace 0xa3. DONE */
void usb_disconnect_and_dim(void)
{
	if (usb_h18_nonzero())                       /* 0xc8ec */
		return;
	g82033 = g80a15;
	set_80a15(0);                                /* 0x87a2 (r0 still 0 from 0xc8ec) */
	g82035 = 0x1e;
	usb_disconnect_state();                      /* 0xc8a4 */
	g82037 = 0;
	trace(0xa3);                                 /* 0x6050 */
}

/* 0xd400 drive the bus for a remote wakeup (inference: caller 0xbca0 lies in the resume path 0xbc4e).
 * DC control 0x4a = connect + direct control + bit 1 (name unknown) for delay(2), then back to 0x71.
 * Counts the calls in le16(&g801f6). smw/lmw of lp only. DONE */
void usb_resume_signal(void)
{
	irq_off();                                   /* 0x91a0 */
	REG8(0xf02f50) = 0x4a;
	delay(2);                                    /* 0xa3ae, unit unknown */
	REG8(0xf02f50) = 0x71;                       /* connect, full speed rate and polarity, enable */
	irq_on();                                    /* 0x9180 */
	st16(&g801f6, le16(&g801f6) + 1);
}

/* ---------------------------------------------------------------- firmware update (reports 0xc1 / 0xc2) */

/* 0xcf42 set the 0xc2 reply: g80761 = seq, g80763 = status, g80762 = detail, flags bit 0. DONE */
void fwup_status_set(u8 seq, u8 status, u8 detail)
{
	g80761 = seq;
	g80763 = status;
	g80762 = detail;
	g80760 |= 1;
}

/* 0xcf56 set the 0xc1 reply: le16(&g8076c) = seq, g8076e = code, flags bit 1. DONE */
void fwup_write_ack_set(u16 seq, u8 code)
{
	st16(&g8076c, seq);
	g8076e = code;
	g80760 |= 2;
}

/* 0xcf6a program len bytes of data at update offset off (flash address off + 0x2000) and read them back.
 * Returns 2 when off + len > flash[0x3fc19] << 10 (unsigned; 0x3a000 with the dumped value 0xe8),
 * 4 on the first mismatch, 0 when all bytes match. The sector is erased first when the address is
 * 1 KiB aligned. The compare loop counter is (u8)(p - data). DONE */
int fwup_flash_chunk(u32 len, u32 off, const u8 *data)
{
	if ((u32)(*(const u8 *)0x3fc19 << 10) < len + off)
		return 2;
	u8 *dst = (u8 *)(off + 0x2000);
	irq_off();                                   /* 0x91a0 */
	if (((u32)dst & 0x3ff) == 0)
		flash_sector_erase((u32)dst);            /* 0x100 */
	flash_program_words((u32)dst, len, data);    /* 0x238 */
	irq_on();                                    /* 0x9180 */
	const u8 *s = data;
	while ((u8)(s - data) < len) {               /* slt, unsigned */
		if (*dst++ != *s++)
			return 4;
	}
	return 0;
}

/*
 * 0xcfc6 check the bank that is not running (slot (flash[0x3fc18] + 1) & 1 of the table at 0x3fc00, 12 bytes
 * per slot {start, end, header}). Its 16-byte e-flash signature is expected at
 * header + 0x80 + (((s32)(flash[0x3fc19] - 8) / 2) - 1) * 1024 (divsr), which with 0xe8 is the last KiB of
 * the bank + 0x80, the page that appears at 0x0-0x3ff at run time (00-boot-1.c). It is compared with the
 * running copy at 0x80-0x8f; byte 7 is skipped (00-boot-1.c notes b5 here against b4 in chrome-ec).
 * Then bank_checksum_ok(start, end, header) (0x800, called through jral). Returns 6 on a signature mismatch,
 * 5 when the checksum fails, else sets flags bit 3 and returns 0. DONE
 */
int fwup_verify_other_bank(void)
{
	u32 slot = (*(const u8 *)0x3fc18 + 1) & 1;
	const u32 *t = (const u32 *)(0x3fc00 + slot * 12);
	u32 hdr = t[2];
	const u8 *sig = (const u8 *)(hdr + 0x80 + ((((s32)*(const u8 *)0x3fc19 - 8) / 2 - 1) << 10));
	u32 i = 0;
	while (i != 16) {
		if (sig[i] == ((const u8 *)0x80)[i]) { i++; continue; }
		if (i != 7)
			return 6;
		i = 8;
	}
	if (!bank_checksum_ok((u8 *)t[0], (u8 *)t[1], (u8 *)hdr))   /* 0x800 */
		return 5;
	g80760 |= 8;
	return 0;
}

/* 0xd0d8 0xc1 GET_REPORT body (caller 0x449a in if2_get_report): 0x3c bytes, zero except
 * [0] 1, [3] 2, [4] 2, [5] 2, [7] 3, [8] 0xb0, [9] 1, [0xa] 0x10, [0xb] 0x89 ([3] and [8] are written
 * through masks on the cleared buffer: (0 & 0xf0) | 2, (0 & 0x0c) | 0xb0). Returns 0x3c. Meaning of the
 * bytes unknown. DONE */
int fwup_info_report(u8 *out)
{
	sub_8f30(out, 0, 0x3c);                      /* fill, see 13-ev0-usb-2 */
	out[3] = (out[3] & 0xf0) | 2;
	out[7] = 3;
	out[5] = 2;
	out[4] = 2;
	out[8] = (out[8] & 0x0c) | 0xb0;
	out[0] = 1;
	out[9] = 1;
	out[0xa] = 0x10;
	out[0xb] = 0x89;
	out[6] = 0;
	return 0x3c;
}

/*
 * 0xd12c 0xc1 output report: one write chunk (callers 0x5452, 0x54d6). pkt[0] flags (bit 7 opens the
 * session and resets the offset to 0, bit 6 = last chunk), pkt[1] length, pkt[2..3] sequence (LE),
 * pkt[4..7] offset (LE), data from pkt + 8. Every path ends in fwup_write_ack_set(seq, code).
 * The running bank is protected: with slot 1 in use only offsets <= 0x1bfff are programmed, with slot 0
 * only offsets > 0x1dfff (unsigned); with any other slot byte nothing is programmed. A chunk aimed at the
 * protected range is not programmed but still advances the offset and is acknowledged with 0. DONE
 */
void fwup_write_chunk(const u8 *pkt)
{
	u32 off = le32(pkt + 4);
	u16 seq = pkt[2] | pkt[3] << 8;
	int r;
	if (g80760 & 0x20) { fwup_write_ack_set(seq, 8); return; }
	if ((s8)pkt[0] < 0) {
		g80760 |= 0x40;
		st32(&g80768, 0);
	} else if (!(g80760 & 0x40)) {
		fwup_write_ack_set(seq, 0xb); return;
	}
	if ((s8)g80760 >= 0) { fwup_write_ack_set(seq, 0xa); return; }
	if (off != le32(&g80768)) { fwup_write_ack_set(seq, 9); return; }
	u8 slot = *(const u8 *)0x3fc18;
	if ((slot == 1 && off <= 0x1bfff) || (slot == 0 && off > 0x1dfff)) {
		r = fwup_flash_chunk(pkt[1], off, pkt + 8);   /* 0xcf6a */
		if (r) { fwup_write_ack_set(seq, r); return; }
	}
	st32(&g80768, le32(&g80768) + pkt[1]);
	if (pkt[0] & 0x40) {
		r = fwup_verify_other_bank();            /* 0xcfc6 */
		if (r) { fwup_write_ack_set(seq, r); return; }
		g80760 |= 0x20;
	}
	fwup_write_ack_set(seq, 0);                  /* 0xcf56 */
}

/* 0xd208 return flags bit 1 (0xc1 reply pending). Caller 0x49fe. DONE */
int fwup_write_ack_pending(void) { return (g80760 >> 1) & 1; }

/* 0xd212 clear flags bit 1. Caller 0x4a04. DONE */
void fwup_write_ack_clear(void) { g80760 &= 0xfd; }

/* 0xd220 0xc1 IN reply body: 16 bytes, [0..1] = sequence (g8076c, g8076d), [4] = result code. Returns 16.
 * Caller 0x4a12. DONE */
int fwup_write_ack_report(u8 *out)
{
	sub_8f30(out, 0, 0x10);                      /* fill, see 13-ev0-usb-2 */
	out[0] = g8076c;
	out[1] = g8076d;
	out[4] = g8076e;
	return 0x10;
}

/*
 * 0xd246 0xc2 output report: update control (callers 0x545e, 0x54e2). pkt[0] sub-command, pkt[1] flags,
 * pkt[2] command, pkt[3] sequence, pkt[4..7] version (LE), pkt[0xe..0xf] u16 (LE) that must be 5.
 *   command < 0xe0 (unsigned): start request.
 *     flags bit 6 -> flags bit 4. Image already complete -> status (2, 2).
 *     u16 != 5 -> status (2, 1) and flags bit 7 cleared.
 *     flags bit 7 clear: accepted when version > 0x3000202 (unsigned); bit 7 set: accepted when
 *     version != 0x3000202. Rejected -> status (2, 0), flags bit 7 cleared. Accepted -> save_power_state(1),
 *     status (1, 0xff), flags bit 7 set. 0x3000202 is taken to be the running version (inference).
 *   command 0xff: sub-command 0 clears the 16-byte state, 2 clears flags bit 7; then status (1, 0xff).
 *   command 0xfe: status (1, 0xff).  commands 0xe0-0xfd: status (0xff, 0xff).
 * DONE
 */
void fwup_control(const u8 *pkt)
{
	u8 cmd = pkt[2];
	if (cmd < 0xe0) {
		if (pkt[1] & 0x40)
			g80760 |= 0x10;
		if (g80760 & 0x20) { fwup_status_set(pkt[3], 2, 2); return; }
		if ((pkt[0xf] << 8 | pkt[0xe]) != 5) {
			fwup_status_set(pkt[3], 2, 1);
			g80760 &= 0x7f;
			return;
		}
		u32 ver = le32(pkt + 4);
		int ok = (pkt[1] & 0x80) ? (ver != 0x3000202) : (ver > 0x3000202);
		if (!ok) {
			fwup_status_set(pkt[3], 2, 0);
			g80760 &= 0x7f;
			return;
		}
		save_power_state(1);                     /* 0x12fae */
		fwup_status_set(pkt[3], 1, 0xff);
		g80760 |= 0x80;
		return;
	}
	if (cmd == 0xff) {
		if (pkt[0] == 0)
			sub_8f30(&g80760, 0, 0x10);          /* r1 = pkt[0] = 0 */
		else if (pkt[0] == 2)
			g80760 &= 0x7f;
		fwup_status_set(pkt[3], 1, 0xff);
	} else if (cmd == 0xfe) {
		fwup_status_set(pkt[3], 1, 0xff);
	} else {
		fwup_status_set(pkt[3], 0xff, 0xff);
	}
}

/* 0xd346 return flags bit 0 (0xc2 reply pending). Caller 0x4a18. DONE */
int fwup_status_pending(void) { return g80760 & 1; }

/* 0xd34e clear flags bit 0. Caller 0x4a1e. DONE */
void fwup_status_clear(void) { g80760 &= 0xfe; }

/* 0xd35c 0xc2 IN reply body: 16 bytes, [3] sequence g80761, [0xc] status g80763, [8] detail g80762.
 * Returns 16. Caller 0x4a2c. DONE */
int fwup_status_report(u8 *out)
{
	sub_8f30(out, 0, 0x10);                      /* fill, see 13-ev0-usb-2 */
	out[3] = g80761;
	out[0xc] = g80763;
	out[8] = g80762;
	return 0x10;
}

/* 0xd380 when the image is complete (flags bit 5): delay 1, detach (DC control 8), delay 100, then the
 * watchdog reset sequence of loader_reset (01-boot-2.c): ETWCFG |= 0x20 (key match), EWDKEYR = 0 (wrong
 * key). Returns afterwards (no loop here). Caller 0x523a (0x521e). Delay unit unknown. DONE */
void fwup_done_reset(void)
{
	if (!(g80760 & 0x20))
		return;
	delay_call(1);                               /* 0xa3dc */
	REG8(0xf02f50) = 8;                          /* DC control: connect off */
	delay_call(100);
	REG8(0xf01f01) |= 0x20;                      /* IT83XX_ETWD_ETWCFG */
	REG8(0xf01f07) = 0;                          /* IT83XX_ETWD_EWDKEYR */
}

/* ---------------------------------------------------------------- haptic driver calibration (I2C channel 1) */
/* Devices 0xb0, 0xb2, 0xb4, 0xb6 are taken to be haptic drivers (10-ev6-input-timers-2.c, inference).
 * Transfer notation as in 06-init-2.c (RD / WR use g804ac and g80530). */

/* 0xf05a read n bytes of register reg of dev into buf: smb_write_read(1, dev, 1, &reg, (u16)n, buf, 0).
 * reg is kept at sp+0x17. Returns the transfer result. DONE */
int bus1_read_reg(u8 dev, u8 reg, u8 *buf, u32 n)
{
	u8 r = reg;
	return smb_write_read(1, dev, 1, &r, (u16)n, buf, 0);   /* 0xcd7c */
}

/*
 * 0xf07c read register 0x27 (2 bytes, big endian) of dev into x (sp+4, cleared first; the result of the
 * read is not checked). x == 0 stores a default, else le32(&g80484) = 3840000 / x (divr, unsigned) and
 * that quotient is stored. Units unknown.
 *   0xb0: le16 0x82148     0xb2: le16 0x8214a     (default 0x514 = 1300)
 *   0xb4: g821c1 / g821c2  0xb6: g821c3 / g821c4  (default 0xa4 / 6 = 1700)
 * The 0xb4 / 0xb6 stores write the low byte of the quotient and bits 8-15 (zeh33, then >> 8).
 * No meaningful return value (r0 holds 0x82000 or a byte of x). DONE
 */
void haptic_read_period(u8 dev)
{
	u8 x[2] = {0, 0};
	bus1_read_reg(dev, 0x27, x, 2);              /* 0xf05a */
	u32 v = x[0] << 8 | x[1];
	if (v == 0) {
		if (dev == 0xb0)      st16(&g82148, 0x514);
		else if (dev == 0xb2) st16(&g8214a, 0x514);
		else if (dev == 0xb4) { g821c1 = 0xa4; g821c2 = 6; }
		else if (dev == 0xb6) { g821c3 = 0xa4; g821c4 = 6; }
		return;
	}
	v = 3840000 / v;
	st32(&g80484, v);
	if (dev == 0xb0)      st16(&g82148, v);
	else if (dev == 0xb2) st16(&g8214a, v);
	else if (dev == 0xb4) { g821c1 = (u16)v; g821c2 = (u16)v >> 8; }
	else if (dev == 0xb6) { g821c3 = (u16)v; g821c4 = (u16)v >> 8; }
}

/* 0xf134 return 1 when le32(&g80484) lies outside the window for the device kind (unsigned compares):
 * kind 1 or 2 -> 1210..1390, any other kind -> 1590..1810 (the same windows as 0x10b44). DONE */
int haptic_period_out_of_range(u8 kind)
{
	u32 lo, hi;
	if ((u32)(kind - 1) < 2) { hi = 0x56e; lo = 0x4ba; }
	else                     { hi = 0x712; lo = 0x636; }
	u32 p = le32(&g80484);
	if (p < lo) return 1;
	return hi < p;
}

/*
 * 0xf15e compute the trim byte for register 0x5a bits 0-5 from the measured value p = le32(&g80484):
 * d = p - 1300 (kind 1, 2) or p - 1700 (other kinds); q = (100000 * d) / (24 * p) (divsr, signed);
 * t = q / 10 rounded to nearest (remainder >= 5 rounds up, remainder <= -5 rounds down), negative t is
 * stored as t + 0x40 (6-bit two's complement), t == 0 stays 0. Stored (seb33) to g82146 (0xb0),
 * g82147 (0xb2), g821bf (0xb4), g821c0 (0xb6); bus1_dev_set_5a (0xf3e4) writes these to register 0x5a.
 * DONE
 */
void haptic_trim_from_period(u8 dev, u8 kind)
{
	s32 p = le32(&g80484);
	s32 d = ((u32)(kind - 1) < 2) ? p - 1300 : p - 1700;
	s32 q = (100000 * d) / (p * 24);
	s32 t;
	if (q >= 0) {
		t = q / 10;
		if (q % 10 >= 5) t += 1;                 /* +0x21 - 0x20 versus +0x20 - 0x20 */
	} else {
		t = q / 10;
		if (q % 10 < -4) t = t - 1 + 0x40;       /* +0x1f + 0x20 */
		else if (t != 0) t += 0x40;              /* +0x20 + 0x20 */
		/* t == 0: +0x20 - 0x20 = 0 */
	}
	s8 b = (s8)t;
	if (dev == 0xb0)      g82146 = b;
	else if (dev == 0xb2) g82147 = b;
	else if (dev == 0xb4) g821bf = b;
	else if (dev == 0xb6) g821c0 = b;
}

/* 0xf1f4 WR(dev, 0x09, 0x02) (result ignored), then up to 40 times RD(dev, 0x3f, 1): stop as soon as
 * g80530 & 0x0f == 0 (returns 0); between tries delay_call(2). After 40 busy reads set and clear bit 6 of
 * register 0x44 (bus1_update_bits keep 0xffffffbf, value 0x40 then 0) and return that result.
 * Callers 0xf26a, 0xf472. DONE */
int haptic_wait_idle(u8 dev)
{
	g804ac = 9; g804ad = 2;
	smb_write(1, dev, 2, &g804ac);               /* 0xcba8 */
	for (int n = 40; n != 0; ) {
		g804ac = 0x3f;
		smb_write_read(1, dev, 1, &g804ac, 1, &g80530, 0);   /* 0xcd7c */
		if ((g80530 & 0x0f) == 0)
			return 0;
		n--;
		delay_call(2);                           /* 0xa3dc */
	}
	bus1_update_bits(dev, 0x44, 0xffffffbf, 0x40);   /* 0xeff6 */
	return bus1_update_bits(dev, 0x44, 0xffffffbf, 0);
}

/*
 * 0xf26a one calibration run on dev. val sets register 0x1e = (val * 1809) / 61000 (divsr), replaced by
 * 0x7f when that byte is negative as s8. kind 1 / 2 writes 0x99 to register 0x1a, other kinds 0x6e.
 * Waits up to 200 x delay_call(10) for register 0x3f bits 0-3 to read 0, then reads the result with
 * 0xf07c. Restores register 0x18 bit 3 = 0 and register 0x8 bit 2 to its value before the run.
 * The fourth argument is only passed on to 0xf07c in r1, which ignores it. Returns 0 when the device
 * finished, 1 on timeout. Write results are not checked. DONE
 */
int haptic_calibrate_run(u8 dev, u8 kind, s32 val, u32 unused)
{
	u8 b[3];                                     /* sp+0xc */
	memset(b, 0, 3);                             /* 0x3b88 */
	haptic_wait_idle(dev);                       /* 0xf1f4 */
	bus1_update_bits(dev, 0x08, 0xfffffffc, 2);  /* 0xeff6: bits 0-1 = 2 */
	bus1_update_bits(dev, 0x18, 0xfffffff7, 8);  /* bit 3 set */
	bus1_update_bits(dev, 0x1d, 0xffffff7f, 0x80);
	bus1_read_reg(dev, 0x08, b, 1);              /* 0xf05a */
	u8 saved_bit2 = b[0] & 4;                    /* bmski33 #2 */
	bus1_update_bits(dev, 0x08, 0xfffffffb, 4);
	bus1_update_bits(dev, 0x1d, 0xffffff80, 0x7f);
	b[0] = 0x1e;
	s32 v = (val * 0x711) / 0xee48;
	b[1] = (u8)v;
	if ((s8)v < 0) b[1] = 0x7f;
	smb_write(1, dev, 2, b);                     /* 0xcba8: reg 0x1e */
	b[0] = 0x1f; b[1] = 4; b[2] = 0x24;
	smb_write(1, dev, 3, b);
	b[0] = 0x22; b[1] = 0x0f;
	smb_write(1, dev, 2, b);
	b[0] = 0x1a; b[1] = ((u8)(kind - 1) < 2) ? 0x99 : 0x6e;
	smb_write(1, dev, 2, b);
	b[0] = 9; b[1] = 1;
	smb_write(1, dev, 2, b);
	delay_call(20);                              /* 0xa3dc */
	int n = 200, done = 0, r;
	do {
		bus1_read_reg(dev, 0x3f, b, 1);
		if ((b[0] & 0x0f) == 0) { n = 0; done = 1; }
		else n--;
		delay_call(10);
	} while (n);
	if (done) { haptic_read_period(dev); r = 0; }   /* 0xf07c (r1 = unused) */
	else r = 1;
	bus1_update_bits(dev, 0x18, 0xfffffff7, 0);
	bus1_update_bits(dev, 0x08, 0xfffffffb, saved_bit2);
	return r;
}

/*
 * 0xf472 calibrate one device (4 calls from 0x1218c). For 0xb0 / 0xb2 ((dev & 0xfd) == 0xb0) first
 * RD(dev, 0x43, 1) and WR(dev, 0x43, g80530 | 0x80). Then WR(dev, 0x5a, 0) and 0xf26a.
 * When the run finished: if the measured value is out of range (0xf134) return at once (register 0x43
 * keeps bit 7), else compute the trim (0xf15e). Then, finished or not, when the stored value of this
 * device is in range (same windows and stores as 0x10b44), write register 0x5a (0xf3e4).
 * Finally 0xf1f4, RD(dev, 0x43, 1), WR(dev, 0x43, g80530 & 0x7f). Results unchecked; the return value
 * is not used by 0x1218c. DONE
 */
void haptic_calibrate(u8 dev, u8 kind, s32 val, u32 unused)
{
	if ((dev & 0xfd) == 0xb0) {
		g804ac = 0x43;
		smb_write_read(1, dev, 1, &g804ac, 1, &g80530, 0);   /* 0xcd7c */
		g804ad = g80530 | 0x80;
		smb_write(1, dev, 2, &g804ac);           /* 0xcba8, g804ac still 0x43 */
	}
	g804ac = 0x5a; g804ad = 0;
	smb_write(1, dev, 2, &g804ac);
	if (haptic_calibrate_run(dev, kind, val, unused) == 0) {   /* 0xf26a */
		if (haptic_period_out_of_range(kind))    /* 0xf134 */
			return;
		haptic_trim_from_period(dev, kind);      /* 0xf15e */
	}
	int in_range = 0;
	if (dev == 0xb0)      in_range = (u32)(le16(&g82148) - 1210) < 0xb5;
	else if (dev == 0xb2) in_range = (u32)(le16(&g8214a) - 1210) < 0xb5;
	else if (dev == 0xb4) in_range = (u32)((g821c2 << 8 | g821c1) - 1590) < 0xdd;
	else if (dev == 0xb6) in_range = (u32)((g821c4 << 8 | g821c3) - 1590) < 0xdd;
	if (in_range)
		bus1_dev_set_5a(dev);                    /* 0xf3e4 */
	haptic_wait_idle(dev);                       /* 0xf1f4 */
	g804ac = 0x43;
	smb_write_read(1, dev, 1, &g804ac, 1, &g80530, 0);
	g804ad = g80530 & 0x7f;                      /* fexti33 #6 */
	smb_write(1, dev, 2, &g804ac);
}

/* ---------------------------------------------------------------- settings written by host reports */

/* 0xf8d0 GCTRL + 0x47 = 0 (not in the header, name unknown), then copy 32 bytes of the calibration set
 * chosen by g82449 to 0x82100: 0 -> flash 0x3c060, 1 -> flash 0x3c090, other values copy nothing
 * (lmw/smw of 4 words, twice). Caller 0x3ff6 (feature_get_report 0x3f2c). DONE */
void load_cal_set_82100(void)
{
	REG8(0xf02047) = 0;
	if (g82449 == 0)      memcpy(&g82100, (u8 *)0x3c060, 32);   /* inline lmw/smw, no call */
	else if (g82449 == 1) memcpy(&g82100, (u8 *)0x3c090, 32);
}

/*
 * 0xf910 set the 8 LED output triplets directly from 24 bytes of src, scaled by the brightness:
 * out = src * g80a15 / 255 (divsr). Byte order per LED is reversed: LED i (0-3) -> 0x81b00 + 3i,
 * LED 4-7 -> 0x81c00 + 3(i - 4), with out[0] = src[3i + 2], out[1] = src[3i + 1], out[2] = src[3i].
 * First: g827c2 = 1, g82060 = 1, g80a00 = 0xff (effect mode byte, see every_50ms), le16(&g80a20) = 0.
 * Callers 0xc14c, 0xc3e4, 0xc3fe (output report handler). DONE
 */
void led_set_direct(const u8 *src)
{
	g827c2 = 1;
	g82060 = 1;
	g80a00 = 0xff;
	st16(&g80a20, 0);
	for (int i = 0; i < 8; i++) {
		u8 *o = (i < 4) ? &g81b00 + 3 * i : &g81c00 + 3 * (i - 4);
		o[0] = (src[3 * i + 2] * g80a15) / 0xff;
		o[1] = (src[3 * i + 1] * g80a15) / 0xff;
		o[2] = (src[3 * i + 0] * g80a15) / 0xff;
	}
}

/* 0xfb0c stick deadzones (percent, per_tick.c stick_shape): g8200d = p[0], g8200f = p[2],
 * g8200e = min(p[1], 0x5e), g82010 = min(p[3], 0x5e) (unsigned). Caller 0xc3a2. DONE */
void set_stick_deadzones(const u8 *p)
{
	g8200d = p[0];
	g8200f = p[2];
	g8200e = (p[1] < 0x5e) ? p[1] : 0x5e;
	g82010 = (p[3] < 0x5e) ? p[3] : 0x5e;
}

/*
 * 0xfb3e trigger deadzones (left g82011 / g82012, right g82013 / g82014, used by trigger_read 0x1095c),
 * chosen by p[4]:
 *   1: g82013 = p[2], g82011 = p[2], g82013 = p[3], g82012 = p[3]
 *   2: g82013 = p[0], g82011 = p[0], g82013 = p[1], g82012 = p[1]
 *   other: g82011 = p[0], g82012 = p[1], g82013 = p[2], g82014 = p[3]
 * Modes 1 and 2 write g82013 twice and never g82014, as the code stands. Then each end must be at least
 * 5 above its start (signed difference): g82012 = g82011 + 5 when g82012 - g82011 < 5, same for 13 / 14.
 * Caller 0xc3b0. DONE
 */
void set_trigger_deadzones(const u8 *p)
{
	if (p[4] == 1) {
		g82013 = p[2]; g82011 = p[2];
		g82013 = p[3]; g82012 = p[3];
	} else if (p[4] == 2) {
		g82013 = p[0]; g82011 = p[0];
		g82013 = p[1]; g82012 = p[1];
	} else {
		g82011 = p[0]; g82012 = p[1]; g82013 = p[2]; g82014 = p[3];
	}
	if ((s32)(g82012 - g82011) < 5) g82012 = g82011 + 5;
	if ((s32)(g82014 - g82013) < 5) g82014 = g82013 + 5;
}

/* 0xfbb8 g82015 = p[0], g82016 = p[1] (init 0x64 each; 0xbde2 passes them to 0x14516 as the rumble
 * scale for 0xb0 / 0xb2, percent by the /100 there, inference). Caller 0xc3be. DONE */
void set_rumble_scale(const u8 *p) { g82015 = p[0]; g82016 = p[1]; }

/* 0xfbca g82080 = p[0], g82081 = p[1] (init 0x64 each, meaning unknown). Caller 0xc674. DONE */
void set_82080_82081(const u8 *p) { g82080 = p[0]; g82081 = p[1]; }

/* 0xfbdc fill a 26-byte stack buffer with sub_b4dc (batch 13; its first lines read flash 0x3d000) and copy
 * it to dst. Caller 0x4120 (feature_get_report). DONE */
void read_b4dc_block(u8 *dst)
{
	u8 tmp[0x1a];                                /* sp+8 */
	sub_b4dc(tmp);
	memcpy(dst, tmp, 0x1a);                      /* 0x3b74 */
}

/*
 * 0xfbfc before a map change, when g82a07 == 1: keep the current button map (0x82500, 0x1a2 bytes) and
 * stick map (0x826a2, 0x1e bytes) in the alternate blocks 0x82860 / 0x82a09, clear bits 19-20 of
 * le32(&g82084) (pressed-button bits, per_tick.c) and store the result also in g82a03-g82a06, then set the
 * bits of g82a08 for inputs held right now (released value 0x80): 1 left trigger g80525, 2 right trigger
 * g80517, 4 left stick g80514 / g8051a, 8 right stick g80520 / g80516. g82a07 = 0.
 * per_tick.c clears those g82a08 bits on release and select_profile / select_stick_map use the alternate
 * blocks while a bit is set. Callers 0xfcc6 (load_builtin_maps), 0xfdf6, 0xfe42. DONE
 */
void map_snapshot_for_held_inputs(void)
{
	if (g82a07 != 1)
		return;
	memcpy(&g82860, &g82500, 0x1a2);             /* 0x3b74 */
	memcpy(&g82a09, &g826a2, 0x1e);
	u32 v = le32(&g82084) & 0xffe7ffff;
	st32(&g82084, v);
	g82a03 = v; g82a04 = v >> 8; g82a05 = v >> 16; g82a06 = v >> 24;
	if (g80525 != 0x80) g82a08 |= 1;
	if (g80517 != 0x80) g82a08 |= 2;
	if (g80514 != 0x80 || g8051a != 0x80) g82a08 |= 4;
	if (g80520 != 0x80 || g80516 != 0x80) g82a08 |= 8;
	g82a07 = 0;
}

/* 0xfdf6 one chunk of the button map from p (chunk index p[0], data from p + 2). Chunk 1 first snapshots
 * the maps (0xfbfc). Chunk 10 -> 0x8268c, 0x16 bytes; any other index n -> 0x82500 + (n - 1) * 0x2c,
 * 0x2c bytes (chunks 1-9 plus 10 cover the 0x1a2-byte map; the index is not range checked, so 0 or > 10
 * write outside it). Then g8200c = 5 (custom map); chunk 9 also sets g82198 = 1. Caller 0xc386. DONE */
void button_map_chunk_set(const u8 *p)
{
	if (p[0] == 1)
		map_snapshot_for_held_inputs();          /* 0xfbfc */
	if (p[0] == 0xa)
		memcpy(&g8268c, p + 2, 0x16);
	else
		memcpy(&g82500 + (p[0] - 1) * 0x2c, p + 2, 0x2c);
	g8200c = 5;
	if (p[0] == 9)
		g82198 = 1;
}

/* 0xfe42 snapshot (0xfbfc), stick map 0x826a2 <- 0x1e bytes from p + 1, g8200c = 5. Caller 0xc394. DONE */
void stick_map_set(const u8 *p)
{
	map_snapshot_for_held_inputs();
	memcpy(&g826a2, p + 1, 0x1e);
	g8200c = 5;
}
