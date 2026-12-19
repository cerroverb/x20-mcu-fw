/*
 * RC74XA controller MCU firmware v322 (FGA80101.RC74XA.322), bank A.
 * Hand decompilation, batch 15-ev0-usb-4 (routines reached from the USB event path), read from
 * decomp/all/fn_<addr>.dis (stock image ana/keyA.bin).
 * RAM: g8xxxx = byte at 0x8xxxx (gp = 0x80000). Peripherals 0xf01xxx / 0xf02xxx (IT83xx map).
 * Status per function: DONE = every instruction accounted for. Conventions: decomp/CONVENTIONS.md.
 *
 * Callers named below come from "jal" sites in ana/keyA.dis. Most are inside the output report handler
 * 0xbde2 (0xbe1c-0xc854), so these routines apply settings sent by the host.
 * Devices 0xb0, 0xb2, 0xb4, 0xb6 on I2C channel 1 are taken to be haptic drivers (10-ev6-input-timers-2.c,
 * inference). Haptic calibration helpers 0xf472 etc. are in 14-ev0-usb-3.c.
 */

/* 0x102f2 turbo rates: for button b = 0..15 copy two bytes of src to entry b of *(gp+0x49c) ([0] rate A,
 * [1] rate B, per_tick.c), and src[32..33] to bytes 0x48-0x49 (entry 18). Caller 0xc5fe. DONE */
void turbo_rates_set(const u8 *src)
{
	u8 *m = *(u8 **)(gp + 0x49c);
	for (u8 i = 0; i != 0x22; i += 2, src += 2) {
		u8 *e = (i == 0x20) ? m + 0x48 : m + (i >> 1) * 4;
		e[0] = src[0];
		e[1] = src[1];
	}
}

/*
 * 0x1218c calibrate the four haptic drivers and save the results: clears the done flags g82007, g82008,
 * g82071, g82072, then haptic_calibrate (0xf472) (0xb0, 1, 1800, 1), (0xb2, 2, 1800, 1), (0xb4, 3, 900, 1),
 * (0xb6, 3, 900, 1). The 12 result bytes g82146, g82147, le16 0x82148, le16 0x8214a, g821bf, g821c0,
 * g821c1-g821c4 are gathered on the stack and flash_write(0x3c081, 14, sp) writes 14 bytes: sp+0xc and
 * sp+0xd are never written here, so flash 0x3c08d-0x3c08e receive stale stack bytes. Then reload
 * (0x12166). Caller 0xc16c. DONE
 */
void haptic_calibrate_all(void)
{
	u8 b[16];                                    /* frame, 12 bytes filled */
	g82007 = 0; g82008 = 0; g82071 = 0; g82072 = 0;
	haptic_calibrate(0xb0, 1, 0x708, 1);         /* 0xf472 */
	haptic_calibrate(0xb2, 2, 0x708, 1);
	b[0] = g82146;
	b[1] = g82147;
	b[2] = le16(&g82148); b[3] = le16(&g82148) >> 8;
	b[4] = le16(&g8214a); b[5] = le16(&g8214a) >> 8;
	haptic_calibrate(0xb4, 3, 0x384, 1);
	haptic_calibrate(0xb6, 3, 0x384, 1);
	b[6] = g821bf; b[7] = g821c0;
	b[8] = g821c1; b[9] = g821c2; b[10] = g821c3; b[11] = g821c4;
	flash_write(0x3c081, 0xe, b);                /* 0x62ec */
	load_82146_821bf();                          /* 0x12166 */
}

/* 0x122b4 when sum8(src, 0, n) == sum (0x1203e; the compare uses the full register value of sum):
 * memcpy(dst, src, n), *sum_out = sum, *flag = 1. Four callers 0xc4d6-0xc524. DONE */
void copy_if_sum8_matches(const u8 *src, u32 sum, u8 *dst, u8 *flag, u8 *sum_out, u32 n)
{
	if (sum != sum8(src, 0, n))
		return;
	memcpy(dst, src, n);                         /* 0x3b74 */
	*sum_out = sum;
	*flag = 1;
}

/* 0x122e2 memcpy(dst, src, n), then *b = 0 and *a = 0. Four callers 0xc566-0xc5b4. DONE */
void copy_and_clear2(const u8 *src, u8 *dst, u8 *a, u8 *b, u32 n)
{
	memcpy(dst, src, n);                         /* 0x3b74 */
	*b = 0;
	*a = 0;
}

/*
 * 0x1238a slopes of the 4-point response curve (per_tick.c curve 0x10740): pts = 4 x then 4 y bytes,
 * 5 s16 slopes to gp+0x408 + side * 10. All divisions divsr, no zero check:
 *   s0 = y0 * 10 / x0                              (stored without zeh)
 *   si = (u16)(yi - yi-1) * 10 / (u16)(xi - xi-1)  (i = 1..3, result zeh)
 *   s4 = (u16)(100 - y3) * 10 / (u16)(100 - x3)    (result zeh)
 * DONE
 */
void curve_slopes_compute(const u8 *pts, u8 side)
{
	s16 *s = (s16 *)(gp + 0x408) + side * 5;
	const u8 *x = pts, *y = pts + 4;
	s[0] = (y[0] * 10) / x[0];
	for (int i = 1; i < 4; i++)
		s[i] = (u16)(((u16)(y[i] - y[i - 1]) * 10) / (u16)(x[i] - x[i - 1]));
	s[4] = (u16)(((u16)(100 - y[3]) * 10) / (u16)(100 - x[3]));
}

/* 0x123f0 response curve points from host pairs src = {x0, y0, x1, y1, x2, y2, x3, y3}: sel 1 -> left
 * (*(gp+0x494) + 0, slopes side 0), sel 2 -> right (+8, side 1), other sel: nothing. Stores x[0..3] then
 * y[0..3] and recomputes the slopes (0x1238a). Caller 0xc656. DONE */
void curve_points_set(u8 sel, const u8 *src)
{
	u8 *p = *(u8 **)(gp + 0x494);
	int side;
	if (sel == 1)      side = 0;
	else if (sel == 2) { p += 8; side = 1; }
	else return;
	p[0] = src[0]; p[1] = src[2]; p[2] = src[4]; p[3] = src[6];
	p[4] = src[1]; p[5] = src[3]; p[6] = src[5]; p[7] = src[7];
	curve_slopes_compute(p, side);
}

/* 0x12a3e memcpy(0x80770, src, 0x13). Meaning of 0x80770 unknown. Caller 0xc666. DONE */
void set_80770(const u8 *src)
{
	memcpy(&g80770, src, 0x13);                  /* 0x3b74 */
}

/*
 * 0x12c2c host values for one stick into the gamepad report buffer (0x80550, report_init), and the send
 * flag g80519 = 1 in every case. pkt[3] selects the stick: 0 -> bytes 0x80551-0x80554, gated by
 * g82054 == 0 and g82055 == 0; nonzero -> 0x80555-0x80558, gated by g82056 == 0 and g82057 == 0 (the
 * gate flags are set by per_tick.c axis_hook). x = pkt[6], y = pkt[8] as s8:
 *   x < 0: hi = x - 0x80 (lo unchanged); x == 0: lo = 0, hi = 0x80; x > 0: hi = x ^ 0x80, lo = 0xff
 *   when hi == 0xff else 0.
 *   y < 0: hi = (u8)(0x7f - y), lo = 0xff when hi == 0xff else 0; y == 0: lo = 0, hi = 0x80;
 *   y > 0: hi = 0x7f - y (lo unchanged).
 * x writes (lo, hi) = bytes +1 / +2, y writes +3 / +4 of the block. Caller 0xc60e. DONE
 */
void stick_override(const u8 *pkt)
{
	g80519 = 1;
	u8 *b;
	if (pkt[3] == 0) {
		if (g82054 || g82055) return;
		b = &g80550;
	} else {
		if (g82056 || g82057) return;
		b = &g80554;
	}
	u8 x = pkt[6];
	if ((s8)x < 0)       b[2] = x - 0x80;
	else if (x == 0)     { b[1] = 0; b[2] = 0x80; }
	else                 { b[2] = x ^ 0x80; b[1] = (b[2] == 0xff) ? 0xff : 0; }
	u8 y = pkt[8];
	if ((s8)y < 0)       { b[4] = (u8)(0x7f - y); b[3] = (b[4] == 0xff) ? 0xff : 0; }
	else if (y == 0)     { b[3] = 0; b[4] = 0x80; }
	else                 b[4] = 0x7f - y;
}

/* 0x12fee when p[0] == 4 (copied through the stack byte sp+7): IT83XX_PWM_DCR6 (0xf01808) = 0xff when
 * p[1] == 1, else 0. Caller 0xc708. DONE */
void pwm_dcr6_set(const u8 *p)
{
	volatile u8 t = p[0];
	if (t != 4)
		return;
	REG8(0xf01808) = (p[1] == 1) ? 0xff : 0;    /* IT83XX_PWM_DCR6 */
}

/* 0x13014 macro table *(gp+0x490) (0x826c0, 18 bytes per entry, 11-ev6-input-timers-3.c): entry 1 bytes
 * 0-8 <- src[0..8], entry 0 bytes 0-8 <- src[9..17]. Caller 0xc682. DONE */
void macro_entries_first_half_set(const u8 *src)
{
	memcpy(&g826d2, src, 9);                     /* 0x3b74 */
	memcpy(&g826c0, src + 9, 9);
}

/* 0x13038 same for bytes 9-17: entry 1 (0x826db) <- src[0..8], entry 0 (0x826c9) <- src[9..17].
 * Caller 0xc6ea. DONE */
void macro_entries_second_half_set(const u8 *src)
{
	memcpy(&g826db, src, 9);
	memcpy(&g826c9, src + 9, 9);
}

/* 0x1338a *p = (u8)(*p + 20), limited to 100 (unsigned compare after the u8 wrap). Callers 0xbea6,
 * 0xbf20. DONE */
void add20_max100(u8 *p)
{
	u8 v = *p + 0x14;
	*p = (v < 0x65) ? v : 0x64;
}

/*
 * 0x133c2 code for a rumble level (unit unknown, compares unsigned) and kind (1 = 0xb0 side, 2 = 0xb2 side,
 * from the 0xbde2 call sites). Levels above 100 count as 100; level 0 gives 0x37 (kind 1), 0x5a (kind 2),
 * or is taken as 1 (other kinds).
 *   kind 1: 1-10 0x37; then by decade, repeating every 30: 11-20 0x2d, 21-30 0x32, 31-40 0x37, 41-50 0x2d,
 *           51-60 0x32, 61-70 0x37, 71-80 0x2d, 81-90 0x32, 91-100 0x37.
 *   kind 2: 1-10 0x5a; 11-20 0x46, 21-30 0x50, 31-40 0x5a, same 30-step repetition up to 100.
 *   other:  1-20 0x19, 21-40 0x28, 41-60 0x32, 61-80 0x3c, 81-100 0x46.
 * The kind 1 / 2 chains end in a return of level - 71 when no window matched, unreachable for 11..100.
 * Callers 0xbeb4, 0xbf30 (output report handler), 0x14528. DONE
 */
u8 haptic_level_code(u8 level, u8 kind)
{
	static const u8 k1[3] = { 0x2d, 0x32, 0x37 }, k2[3] = { 0x46, 0x50, 0x5a };
	if (level == 0) {
		if (kind == 1) return 0x37;
		if (kind == 2) return 0x5a;
		level = 1;
	} else if (level > 100) {
		level = 100;
	}
	if (kind == 1 || kind == 2) {
		if (level < 11) return (kind == 1) ? 0x37 : 0x5a;
		u8 w = ((level - 11) % 30) / 10;         /* window 11-20, 21-30, 31-40 and their +30 / +60 copies */
		return (kind == 1) ? k1[w] : k2[w];
	}
	if ((u32)(level - 1) < 20)  return 0x19;
	if ((u32)(level - 21) < 20) return 0x28;
	if ((u32)(level - 41) < 20) return 0x32;
	if ((u32)(level - 61) < 20) return 0x3c;
	return 0x46;
}

/* 0x134e0 band of a rumble level for kinds 1 and 2 (unsigned compares): 0-10 -> 1, 11-40 -> 2,
 * 41-70 -> 3, 71-100 -> 4, above 100 -> level - 71 (falls out of the chain with r0 modified).
 * Other kinds -> 1. Callers 0xbebe, 0xbf3a, 0x14532. DONE */
u32 haptic_level_band(u8 level, u8 kind)
{
	if ((u32)(kind - 1) >= 2 || level < 11) return 1;
	if ((u32)(level - 11) < 30) return 2;
	if ((u32)(level - 41) < 30) return 3;
	if ((u32)(level - 71) < 30) return 4;
	return level - 71;
}

/*
 * 0x13514 register dump of two devices on channel 1 into RAM: for dev_a, registers 0x00-0x44 one at a
 * time, then 0x49, 0x4c, 0x4e, 0x4f, 0x51, 0x52, 0x53, 0x55, 0x57, 0x5a, 0x64, 0x77, each into
 * 0x82200 + reg; the same list for dev_b into 0x82300 + reg. Each read is RD(dev, reg, 1) with the result
 * in place of g80530 (smb_write_read(1, dev, 1, &g804ac, 1, 0x82x00 + reg, 0)); results not checked
 * (2 loops, 26 calls). Callers 0xc832, 0xc844. DONE
 */
void haptic_regs_dump(u8 dev_a, u8 dev_b)
{
	static const u8 extra[12] = { 0x49, 0x4c, 0x4e, 0x4f, 0x51, 0x52, 0x53, 0x55, 0x57, 0x5a, 0x64, 0x77 };
	for (u8 *p = &g82200; p != &g82245; p++) {
		g804ac = (u8)(u32)p;
		smb_write_read(1, dev_a, 1, &g804ac, 1, p, 0);   /* 0xcd7c */
	}
	for (int i = 0; i < 12; i++) {
		g804ac = extra[i];
		smb_write_read(1, dev_a, 1, &g804ac, 1, &g82200 + extra[i], 0);
	}
	for (u8 *p = &g82300; p != &g82345; p++) {
		g804ac = (u8)(u32)p;
		smb_write_read(1, dev_b, 1, &g804ac, 1, p, 0);
	}
	for (int i = 0; i < 12; i++) {
		g804ac = extra[i];
		smb_write_read(1, dev_b, 1, &g804ac, 1, &g82300 + extra[i], 0);
	}
}

/*
 * 0x13b22 mouse report (interface 1, report ID 0x0a, 5 bytes; caller 0x4992 in report_for). Returns 5
 * when a report is to be sent, else 0. step(v) for the axis values (released 0x80, unsigned compares):
 *   pos(v): 0x91-0xb0 1, 0xb1-0xc0 2, 0xc1-0xd0 3, 0xd1-0xe0 4, >= 0xe1 5
 *   neg(v): 0x50-0x6f 0xff, 0x40-0x4f 0xfe, 0x30-0x3f 0xfd, 0x20-0x2f 0xfc, < 0x20 0xfb
 *   low(v): 0x50-0x6f 1, 0x40-0x4f 2, 0x30-0x3f 3, 0x20-0x2f 4, < 0x20 5  (used for the Y axes)
 * Right stick (when its map, after select_stick_map(8), has byte 0x19 == 6 and g820dc, g820e2 nonzero):
 *   dx_r = g80516 >= 0x91 ? pos : g80516 < 0x70 ? neg : 0
 *   dy_r_pos = g80520 < 0x70 ? low : 0;  r6 = g80520 >= 0x91 ? (0xff..0xfb as pos steps 1..5 negated) : 0
 * Left stick (map pointer reset to 0x826a2, select_stick_map(4), byte 0x0a == 6, g820d0 and g820d6 nonzero):
 *   dx_l from g8051a like dx_r; r6 is overwritten from g80514: < 0x70 -> low, >= 0x91 -> 0xff..0xfb,
 *   0x70-0x90 -> r6 kept from the right stick.
 * DONE
 */
int mouse_report(u8 *out)
{
	u8 dx_r = 0, dy_pos = 0, dy = 0, dx_l = 0;   /* r10, r7, r6, r1 */
	memset(out, 0, 5);                           /* 0x3b88 */
	if (g82018) {                                /* r8 */
		g80521 = 0; g80518 = 0; g8202c = 0; g8202d = 0;
		out[0] = 0x0a;
		g82018 = 0;
		return 5;
	}
	select_stick_map(8);                         /* 0x13b0c */
	u8 *m = *(u8 **)(gp + 0x498);
	if (m[0x19] == 6 && g820dc && g820e2) {
		u8 v = g80516;
		if (v >= 0x91)      dx_r = v < 0xb1 ? 1 : v < 0xc1 ? 2 : v < 0xd1 ? 3 : v < 0xe1 ? 4 : 5;
		else if (v >= 0x70) dx_r = 0;
		else                dx_r = v >= 0x50 ? 0xff : v >= 0x40 ? 0xfe : v >= 0x30 ? 0xfd : v >= 0x20 ? 0xfc : 0xfb;
		v = g80520;
		if (v < 0x70) {
			dy_pos = v >= 0x50 ? 1 : v >= 0x40 ? 2 : v >= 0x30 ? 3 : v >= 0x20 ? 4 : 5;
			dy = 0;
		} else {
			dy_pos = 0;
			if (v < 0x91) dy = 0;
			else dy = v < 0xb1 ? 0xff : v < 0xc1 ? 0xfe : v < 0xd1 ? 0xfd : v < 0xe1 ? 0xfc : 0xfb;
		}
	}
	*(u32 *)(gp + 0x498) = 0x826a2;
	select_stick_map(4);
	m = *(u8 **)(gp + 0x498);
	if (m[0x0a] == 6 && g820d0 && g820d6) {
		u8 v = g8051a;
		if (v >= 0x91)      dx_l = v < 0xb1 ? 1 : v < 0xc1 ? 2 : v < 0xd1 ? 3 : v < 0xe1 ? 4 : 5;
		else if (v >= 0x70) dx_l = 0;
		else                dx_l = v >= 0x50 ? 0xff : v >= 0x40 ? 0xfe : v >= 0x30 ? 0xfd : v >= 0x20 ? 0xfc : 0xfb;
		v = g80514;
		if (v < 0x70)       dy = v >= 0x50 ? 1 : v >= 0x40 ? 2 : v >= 0x30 ? 3 : v >= 0x20 ? 4 : 5;
		else if (v >= 0x91) dy = v < 0xb1 ? 0xff : v < 0xc1 ? 0xfe : v < 0xd1 ? 0xfd : v < 0xe1 ? 0xfc : 0xfb;
	}
	u8 x = dx_l + dx_r, y = dy + dy_pos;
	*(u32 *)(gp + 0x498) = 0x826a2;
	out[2] = x;
	out[3] = y;
	if (x || y)
		g82002 = 1;
	if (g82002 != 1)
		return 0;
	out[0] = 0x0a;
	out[1] = g80521;                             /* buttons (inference) */
	out[4] = g80518;                             /* wheel (inference) */
	g82002 = 0;
	return 5;
}

/* 0x1440a host I2C write on channel 1: smb_write(1, p[0] = address, p[1] = length, p + 2). No address
 * or length filtering here. Caller 0xc854 (output report handler). DONE */
int i2c1_host_write(const u8 *p)
{
	return smb_write(1, p[0], p[1], p + 2);      /* 0xcba8 */
}

/* 0x14420 host I2C read on channel 1: smb_write_read(1, p[0] = address, 1, p + 2 = register,
 * p[1] = count, p + 3, 0); the data overwrite p from byte 3. Caller 0x41ee (feature_get_report). DONE */
int i2c1_host_read(u8 *p)
{
	return smb_write_read(1, p[0], 1, p + 2, p[1], p + 3, 0);   /* 0xcd7c */
}

/*
 * 0x1443c two u16 settings (init 0x3c each in app_init, unit unknown) from selectors a and b:
 * le16(&g820a3) from a, le16(&g820a5) from b. Switch tables at 0x14458 and 0x144c4 (signed byte offsets,
 * index n - 1, both 08 0c 4x 10 1a 26 30 3a):
 *   1 -> 10, 2 -> 30, 3 -> 60 (default target), 4 -> 300, 5 -> 600, 6 -> 1800, 7 -> 3600, 8 -> 0,
 *   any other value -> 60.
 * Caller 0xc696. DONE
 */
void set_820a3_820a5(u8 a, u8 b)
{
	static const u16 val[8] = { 10, 30, 60, 300, 600, 1800, 3600, 0 };
	st16(&g820a3, ((u32)(a - 1) < 8) ? val[a - 1] : 60);
	st16(&g820a5, ((u32)(b - 1) < 8) ? val[b - 1] : 60);
}

/*
 * 0x14516 one rumble motor from an output report (callers 0xbe1c dev 0xb0 kind 1, 0xbe6a dev 0xb2 kind 2;
 * mode = g82061, level = report byte 4 / 5, scale = g82015 / g82016):
 *   amp(v) = (scale * ((v << 7) / 100)) / 100 (divsr), stored as g82005 = (u8)amp.
 *   mode 1: amp(haptic_level_code(level, kind)), second argument haptic_level_band(level, kind).
 *   other modes: amp(level), second argument 5. Then haptic_cmd_10dac(dev, amp, second argument).
 * DONE
 */
void rumble_motor(u8 mode, u8 level, u8 kind, u8 scale, u8 dev)
{
	u8 amp;
	if (mode == 1) {
		u8 code = haptic_level_code(level, kind);      /* 0x133c2 */
		u32 band = haptic_level_band(level, kind);     /* 0x134e0 */
		amp = (scale * ((code << 7) / 100)) / 100;
		g82005 = amp;
		haptic_cmd_10dac(dev, amp, band);              /* 0x10dac */
	} else {
		amp = (scale * ((level << 7) / 100)) / 100;
		g82005 = amp;
		haptic_cmd_10dac(dev, amp, 5);
	}
}

/* 0x1495e g820a8 = {0, 0x55, 0xaa, 0xff}[n] for n < 4 (byte table 0x14974: 04 08 0e 14), unchanged
 * otherwise; then g820a7 = g820a8 (PWM duty pair, 02-ec-link-i2c-1.c). Caller 0xc6a6. DONE */
void set_820a8_level(u8 n)
{
	static const u8 duty[4] = { 0, 0x55, 0xaa, 0xff };
	if (n < 4)
		g820a8 = duty[n];
	g820a7 = g820a8;
}

/* 0x14998 g820a9 = a, trace 0xa0 and a (0x6050), g820aa = b. Caller 0xc6ba. DONE */
void set_820a9_820aa(u8 a, u8 b)
{
	g820a9 = a;
	trace(0xa0);
	trace(a);
	g820aa = b;
}

/*
 * 0x1555c light settings command, code = p[1]; each handled code is then queued for the 0x5d reply
 * (notify_queue_put 0xbb58):
 *   0xb3: sub_afe2(p + 2) (batch 13), settings_apply_record(p + 2) (0xb01c).
 *   0xb4: only when p[2] == 0: g800e5 = 0, sub_60f2() (batch 12), settings_save() (0x63ba),
 *         g80a0c = 0, g80a0d = 0, g80a00 = g80a06.
 *   0xb5: g80a1f = 0, g80a07 = 0 always; only when p[2] == 0: g80a0d = 0, g80a00 = g80a06.
 *   p[2] != 0 for 0xb4 / 0xb5 and any other code: return without queueing.
 * Caller 0xc0d4. DONE
 */
void light_settings_cmd(const u8 *p)
{
	u8 code = p[1];
	if (code == 0xb4) {
		if (p[2] != 0) return;
		g800e5 = 0;
		sub_60f2();
		settings_save();                         /* 0x63ba */
		g80a0c = 0;
		g80a0d = 0;
		g80a00 = g80a06;
	} else if (code == 0xb5) {
		g80a1f = 0;
		g80a07 = 0;
		if (p[2] != 0) return;
		g80a0d = 0;
		g80a00 = g80a06;
	} else if (code == 0xb3) {
		sub_afe2(p + 2);
		settings_apply_record(p + 2);            /* 0xb01c */
	} else {
		return;
	}
	notify_queue_put(code);                      /* 0xbb58 */
}

/* 0x158d2 index i (0..15) of the first i with mask == 1 << i (full-register compare), else 0.
 * Caller 0xb370. DONE */
u16 bit_index16(u32 mask)
{
	for (u32 i = 0; i != 16; i++)
		if (mask == 1u << i)
			return (u16)i;
	return 0;
}

/* 0x18ee0 strlen: bytes before the first 0 (lbsi.bi, so the test is on the signed byte, same result).
 * Caller 0x3cdc. DONE */
u32 strlen(const char *s)
{
	const char *start = s + 1;
	while (*s++ != 0)
		;
	return s - start;
}
