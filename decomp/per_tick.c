/*
 * RC74XA controller MCU firmware v322 (FGA80101.RC74XA.322), bank A.
 * Hand decompilation of the per-tick input path, read from ana/keyA.dis (stock image).
 * RAM: g8xxxx = byte at 0x8xxxx (gp = 0x80000). Peripherals 0xf01xxx / 0xf02xxx (IT83xx map).
 * Status per function: DONE = every instruction accounted for, PARTIAL = callees not yet read.
 */

/* 0x9228 input part of event 6 (called from 0x9302). DONE (0xd052 SUMMARY) */
void ev6_input(void)
{
	sub_d052();                              /* not read yet */
	input_pass();                            /* 0x7054 */
	if (g8014b != g8014c || g80051 != g80050) {
		if (!(g80042 & 2))
			g80002 = 1;                      /* raise event 2 */
	}
	sub_8086();                              /* not read yet */
}

/* 0x7054 one input pass. DONE */
void input_pass(void)
{
	if (g82068 == 1 && g82066 == 0 && g82042 == 1) {
		stick_and_trigger_pass();            /* 0x12a64 */
		sub_12e1e();
		report_update();                     /* 0x1464a */
		sticks_as_buttons();                  /* 0x13da4 */
		sub_14276();
		sub_13a9a();
	}
	/* one-shot GPIO timer */
	if (g820c0 && --g820c0 == 0) {
		REG8(0xf01603) |= 0x80;
		sub_18906();
	}
	/* stick start-up countdown (300 ticks, armed by 0xe6ce from stick power-up 0x8e76) */
	u16 c = g820c7 | g820c8 << 8;
	if (c) {
		c--;
		g820c7 = c; g820c8 = c >> 8;
		if (c == 0) {
			spi_xfer(0x12, 0xff, 0);         /* 0x15ab0 */
			spi_wait();                      /* 0x15a46 */
			REG8(0xf0200b) = 0;
			spi_xfer(0, 0, 0);
			spi_wait();
			g82042 = 1;                      /* input passes start */
		}
	}
}

/* 0x12a64 sticks and triggers, once per input pass. DONE */
void stick_and_trigger_pass(void)
{
	struct polar { s16 angle; s16 length; } p;   /* sp+0x14 */
	s16 x = 0, y = 0;                            /* sp+0x10, sp+0x12 */

	/* left stick */
	stick_read_polar(&p, 0);                                     /* 0x104e2 */
	stick_shape(&p, (s16)(g821e5 | g821e6 << 8), &x, &y, 0);     /* 0x107aa */
	g821ed = (u8)(y + 0x8000); g821ee = (y + 0x8000) >> 8;
	g821ef = (u8)(x + 0x8000); g821f0 = (x + 0x8000) >> 8;
	g8051f = (x >> 8) ^ 0x80;                    /* upper bytes, offset binary */
	g8051d = (y >> 8) ^ 0x80;
	if (g8051d != g80522 || g8051f != g80515) {  /* upper byte differs from the last sent one */
		g80514 = g8051d;  g8051a = g8051f;       /* 0x12ae8, 0x12aec */
		usb_wake_on_input();                     /* 0xfe62 */
	}

	/* left trigger, ADC channel 2, ring 0x82740 */
	g80525 = trigger_read(ring_lt, ring_lt, &g820ea, &g820eb, &g820e8, &g820e9, g82011, g82012, 2);   /* 0x1095c */
	if (g80525 != g8051c)
		usb_wake_on_input();

	/* right trigger, ADC channel 3, ring 0x82760 */
	g80517 = trigger_read(ring_rt, ring_rt, &g820ee, &g820ef, &g820ec, &g820ed, g82013, g82014, 3);
	if (g80517 != g80510)
		usb_wake_on_input();

	/* right stick */
	stick_read_polar(&p, 1);
	stick_shape(&p, (s16)(g821e9 | g821ea << 8), &x, &y, 1);
	g821f1 = (u8)(y + 0x8000); g821f2 = (y + 0x8000) >> 8;
	g821f3 = (u8)(x + 0x8000); g821f4 = (x + 0x8000) >> 8;
	g8051b = (x >> 8) ^ 0x80;
	g80526 = (y >> 8) ^ 0x80;
	if (g80526 != g80512 || g8051b != g80511) {
		g80520 = g80526;  g80516 = g8051b;
		usb_wake_on_input();
	}

	/* four per-axis hooks (0x12a50) on the new upper bytes */
	axis_hook(g8051f, &g82054);
	axis_hook(g8051d, &g82055);
	axis_hook(g8051b, &g82056);
	axis_hook(g80526, &g82057);

	/* shared 16-entry ring index */
	g82000 = (g82000 + 1 < 16) ? g82000 + 1 : 0;
}

/* 0x104e2 one stick to polar form. side 0 = left (ADC 0/1, rings 0x82700/0x82720),
 * 1 = right (ADC 4/5, rings 0x82780/0x827a0). DONE */
void stick_read_polar(struct polar *out, int side)
{
	int ax = ring_sample(side ? ring_rx : ring_lx, side ? 4 : 0);   /* 0x10326, mean of 16 */
	int ay = ring_sample(side ? ring_ry : ring_ly, side ? 5 : 1);
	int cx = side ? be16(g820dc) : be16(g820d0);                     /* stored centre */
	int cy = side ? be16(g820e2) : be16(g820d6);
	u32 gxn = le32(side ? g821d9 : g821c9), gxp = le32(side ? g821d5 : g821c5);   /* gain per direction */
	u32 gyp = le32(side ? g821e1 : g821d1), gyn = le32(side ? g821dd : g821cd);   /* gyp used when cy < ay */
	int quad, dx, dy;

	if (cx < ax) { dx = (ax - cx) * gxn; quad = 1; }
	else         { dx = (cx - ax) * gxp; quad = 2; }
	if (cy < ay) { dy = (ay - cy) * gyp; quad = (quad == 1) ? 0 : 3; }   /* 0x1068c, gain 0x821d1 / 0x821e1 */
	else         { dy = (cy - ay) * gyn; quad = (quad == 1) ? 1 : 2; }   /* 0x10698, gain 0x821cd / 0x821dd */

	/* divide by 100, round half up */
	int fx = dx / 100 + (dx % 100 >= 0x33 ? 1 : 0);
	int fy = dy / 100 + (dy % 100 >= 0x33 ? 1 : 0);

	int angle = atan_deg(fy, fx);                                     /* 0x103be(r0 = fy, r1 = fx), table 0x1b178 */
	if (quad == 2) angle += 360;
	else if (quad == 3) angle = 720 - angle;
	else if (quad == 1) angle = 360 - angle;
	int len = isqrt(fy * fy + fx * fx);                               /* 0x104a2 */

	out->length = len; out->angle = angle;
	if (side == 0) { st16(&g821f9, angle); st16(&g821fd, len); }      /* debug copies */
	else           { st16(&g821fb, angle); st16(&g821ff, len); }
}

/* 0x10326 store one ADC sample in a 16-entry ring and return the ring mean. DONE */
int ring_sample(s16 *ring, s16 *ring_copy /* same pointer at every call */, int channel)
{
	ring[g82000] = adc_read(0) & ~0xf0 /* 0xff0f mask on the low byte */;   /* 0x15b4c */
	spi_wait();
	int sum = 0;
	for (int i = 0; i < 16; i++)
		sum += be16(ring_copy[i]);
	g8203f = (sum >> 12) & 0x0f;                 /* mean, high nibble */
	g82040 = sum >> 4;                           /* mean, low byte */
	if (g82041 == 1) {                           /* raw dump mode */
		g82101[channel * 2] = g8203f;
		g82102[channel * 2] = g82040;
	}
	return sum >> 4;
}

/* 0x15b4c read two bytes from the external ADC over the SPI master. DONE */
u16 adc_read(int unused_if_nonzero)
{
	REG8(0xf01603) &= ~0x20;                     /* chip select low (GPIO) */
	if (unused_if_nonzero)
		return;                                  /* r0 unchanged */
	REG8(0xf02602) |= 2;
	REG8(0xf02602) |= 4;
	REG8(0xf02603) |= 0x10;  while (REG8(0xf02603) & 4) ;   /* start, wait busy */
	u8 lo = REG8(0xf02600);
	REG8(0xf02603) |= 0x10;  while (REG8(0xf02603) & 4) ;
	u8 hi = REG8(0xf02600);
	return lo + (hi << 8);
}

/* 0x12a50 deflection flag: 1 when the offset-binary upper byte is outside 51..204. DONE */
void axis_hook(u8 v, u8 *flag)
{
	*flag = ((u8)(v - 51) < 154) ? 0 : 1;
}

/* 0xfe62
 * only acts while USB is suspended with remote wakeup armed (0xbaec). DONE */
void usb_wake_on_input(void)
{
	if (usb_suspended_wake_armed()) {        /* 0xbaec */
		g80adf = 1;
		queue_event(0x402c, 0);              /* 0x44c4 */
	}
}

/* 0x103be angle in half-degrees (0..719 = 0..359.5 deg) from (a = r0, b = r1). DONE
 * Cost: one signed division plus a linear table search (0x1039a) of up to 53 steps. */
int atan_deg(int x, int y)
{
	if (x == 0) return (y >= 0) ? 180 : 540;
	if (y == 0) return (x > 0) ? 0 /* returns r1 = y = 0 */ : 360;
	if (x > 0 && y > 0) {
		if (y == x) return 90;
		if (y < x)  return atan_tab((y << 8) / x);
		return 180 - atan_tab((x << 8) / y);
	}
	if (x <= 0 && y > 0) {        /* x negated */
		x = -x;
		if (y < x) return 360 - atan_tab((y << 8) / x);
		return 180 + atan_tab((x << 8) / y);
	}
	if (x <= 0 && y <= 0) {
		x = -x; y = -y;
		if (y < x) return 360 + atan_tab((y << 8) / x);
		return 540 - atan_tab((x << 8) / y);
	}
	/* x > 0, y <= 0 */
	y = -y;
	if (y < x) return 540 - atan_tab((y << 8) / x);
	return 540 + atan_tab((x << 8) / y);
}

/* 0x1039a smallest index i with table[i] >= ratio. Table 0x1b178 = tan(i * 0.5 deg) * 256 for i = 0..89
 * (unsigned bytes, lb zero-extends). Starts at 0, or at 0x35 (tab 0x81) when ratio >= 128. DONE */
int atan_tab(u8 ratio)
{
	int i = ((s8)ratio < 0) ? 0x35 : 0;
	while (tab_1b178[i] < ratio)
		i++;
	return i;
}

/* 0x104a2 rounded integer square root of n, computed as sqrt(100 n) / 10. 32-bit signed arithmetic:
 * for n >= 10737419 (length >= 3277) res + 2 * bit passes 2^31 and the result is 0 (confirmed by emulation).
 * Cost: up to 16 loop rounds, each with two signed divisions (by 2 and by 4), plus one by 10. DONE */
int isqrt(int n)
{
	int v = n * 100;
	if (n < 2) return n;
	int bit = 1 << 30;
	while (v < bit) bit >>= 2;
	int res = 0;
	while (bit) {
		if (v >= res + bit) { v -= res + bit; res = (res + 2 * bit) / 2; }
		else res = res / 2;
		bit = bit / 4;
	}
	return res / 10 + (res % 10 >= 5);
}

/* 0x107aa deadzones, response curve, anti-deadzone, back to x/y. side 0 left, 1 right. DONE
 * Cost: about 9 signed divisions, 4 multiplies, 2 sine table reads, curve call. */
void stick_shape(struct polar *p, s16 range, s16 *out_x, s16 *out_y, int side)
{
	int inner = side ? g8200f : g8200d;          /* percent */
	int outer = side ? g82010 : g8200e;          /* percent */
	int dz_in  = ((inner * range) / 100 + 0x102) / 2;
	int dz_out = (((100 - outer) * range) / 100 + 0x102) / 2;
	st16(side ? &g82203 : &g82201, dz_in);       /* debug copy */
	int span = range - (dz_in + dz_out);
	int scale = (range << 4) / span;             /* r5 */

	if (p->length < dz_in) p->length = 0;
	else p->length -= dz_in;
	if (p->length > span - dz_out)               /* 0x10832, uses r2 = span - dz_out */
		p->length = span;

	int lim = span << 4;
	int t = scale * p->length;
	if (t > lim) t = lim;                        /* cmovn */
	int pct = (t * 100) / lim;
	int len = curve((u8)pct, side) * lim / 100;  /* 0x10740 */
	if (len > 0)
		len += len * le16(&g821f5) / 1000;       /* anti-deadzone, per mille, little-endian u16 */

	/* table 0x1b1d4 (s16, indexed 0..360); angle a in 0..719. divr is the unsigned divide,
	 * so the products are expected non-negative and the sign is applied afterwards. */
	u16 a = (u16)p->angle;
	int first, second;                           /* first -> *out_x (r1), second -> *out_y (r2) */
	if (a < 361) {
		second = (s32)(tab_1b1d4[a] * len) / span >> 4;               /* 0x108a2 */
		if ((s16)(a + 180) < 361) first = (s32)(tab_1b1d4[a + 180] * len) / span >> 4;   /* 0x108ce */
		else                      first = -((s32)(tab_1b1d4[a - 180] * len) / span) >> 4; /* 0x108bc */
	} else {
		second = -((s32)(tab_1b1d4[a - 360] * len) / span) >> 4;      /* 0x108d4 */
		if ((s16)(a + 180) < 721) first = -((s32)(tab_1b1d4[540 - a] * len) / span) >> 4; /* 0x10906 */
		else                      first = (s32)(tab_1b1d4[a - 540] * len) / span >> 4;    /* 0x108f4 */
	}
	int x = first, y = second;
	*out_x = clamp_s16(x);                       /* +-32767 with 0x7ffc/-32765 thresholds */
	*out_y = clamp_s16(y);
}

/* 0x10740 4-point response curve. Points (4 x-bytes then 4 y-bytes per side) at *(u32 *)gp+0x494 + side*8,
 * slopes at gp+0x408 (5 s16 per side). Values below the per-side floor (0x820f1 / 0x820f2) become 0. DONE */
u8 curve(u8 x, int side)
{
	u8 *pt = curve_points + side * 8;
	int seg = 0;
	while (seg < 4 && pt[seg] < x) seg++;        /* 0x1074e loop */
	int base_y = 0;
	if (seg) { x -= pt[seg - 1]; base_y = pt[seg - 1 + 4]; }
	int y = (slopes[side * 5 + seg] * x) / 10 + base_y;
	return ((side ? g820f2 : g820f1) < (u8)y) ? (u8)y : 0;
}

/* 0x1095c one trigger: ADC sample into the 16-ring, mean, then a position 0x80 (released) .. 0 (fully pressed);
 * 0x1464a reports (0x80 - v) * 8, clamped to 0x3ff.
 * Arguments as called from 0x12a64 for the left trigger (right in brackets):
 * ring 0x82740 (0x82760), cal bytes 0x820e8..0x820eb (0x820ec..0x820ef), deadzone_end = 0x82011 (0x82013),
 * deadzone_start = 0x82012 (0x82014), channel 2 (3); direction flag 0x821f7 (0x821f8). DONE */
u8 trigger_read(s16 *ring, s16 *ring_copy, u8 *cal_a_hi, u8 *cal_a_lo, u8 *cal_b_hi, u8 *cal_b_lo,
		u8 dz_end, u8 dz_start, int channel)
{
	ring[g82000] = adc_read(0) & ~0xf0;
	spi_wait();
	int sum = 0;
	for (int i = 0; i < 16; i++) sum += be16(ring_copy[i]);
	g82040 = sum >> 4; g8203f = (sum >> 12) & 0x0f;
	if (g82041 == 1) { g82101[channel * 2] = g8203f; g82102[channel * 2] = g82040; }
	int mean = (g8203f << 8) + g82040;
	if (*cal_b_hi == 0) return *cal_a_hi;                 /* not calibrated: r0 still holds the byte read at 0x10998 */
	int A = (*cal_a_hi << 8) + *cal_a_lo;                 /* fully pressed end */
	int B = (*cal_b_hi << 8) + *cal_b_lo;                 /* released end */
	int keep = 100 - dz_start;                            /* dz_start: deadzone at the pressed end */
	u8 dir = (channel == 2) ? g821f7 : (channel == 3) ? g821f8 : 1;
	int v;
	if (dir == 0) {                                       /* values fall when pressed */
		int span = A - B;
		int start = A - (keep * span / 100 + 20);
		if (!(mean < start)) return 0;
		int edge = span * dz_end / 100 + 40;
		if (!(B + edge < mean)) return 0x80;
		int range = (start - edge) - B;
		if (range < 0x80) range = 0x80;
		v = (start - mean) / (range >> 7);
	} else {                                              /* values rise when pressed */
		int span = B - A;
		int off = keep * span / 100 + 20;
		int start = A + off;
		if (!(start < mean)) return 0;
		int edge = span * dz_end / 100 + 40;
		if (!(mean < B - edge)) return 0x80;
		int range = (B - edge - off) - A;
		if (range < 0x80) range = 0x80;
		v = (mean - start) / (range >> 7);
	}
	return (v > 0x80) ? 0x80 : v;
}

/* 0x12e1e two more ADC reads per pass (channels after the sticks and triggers in the ADC sequence).
 * Results at gp+0x500 and gp+0x50a, state 1 (< 0x800) or 3 (>= 0x800) at 0x8205e / 0x8205d. DONE */
void aux_analog_pass(void)
{
	u16 v = adc_read(0) & 0xff0f;
	g82019 = v; g8201a = v >> 8;
	spi_wait();
	v = (g82019 << 8) + g8201a;              /* byte swap */
	gp16(0x500) = v;
	g8205e = (v < 0x800) ? 1 : 3;

	v = adc_read(0) & 0xff0f;
	g82019 = v; g8201a = v >> 8;
	spi_wait();
	v = (g82019 << 8) + g8201a;
	gp16(0x50a) = v;
	g8205d = (v < 0x800) ? 1 : 3;
}

/* 0x13a9a clear status bits in 0x82a08 when an axis sits at 0x80 (trigger released, stick upper byte at centre 0x80). DONE */
void axis_full_scale_flags(void)
{
	if (g80525 == 0x80) g82a08 &= ~1;                        /* left trigger released */
	if (g80517 == 0x80) g82a08 &= ~2;                        /* right trigger released */
	if (g80514 == 0x80 && g8051a == 0x80) g82a08 &= ~4;      /* left stick centred */
	if (g80520 == 0x80 && g80516 == 0x80) g82a08 &= ~8;      /* right stick centred */
}

/* 0x14276 digital triggers (button ids 16 and 17, pressed below 0x40 = more than half way) and trigger press actions DONE (0x7acc / 0x7aec SUMMARY)
 * profile pointer gp+0x48c switched by 0x14260(n) around each trigger. */
void trigger_buttons(void)
{
	select_profile(1);                                       /* 0x14260 */
	trigger_button_edge(g80525, &g82028, /* map byte */ 0x43, 0x161, 0x16c, 0x10);
	*(u32 *)(gp + 0x48c) = 0x82500;                          /* via fp alias */
	select_profile(2);
	trigger_button_edge(g80517, &g82029, 0x47, 0x177, 0x182, 0x11);
	*(u32 *)(gp + 0x48c) = 0x82500;

	/* left trigger press action: any press (v < 0x80) starts it, full release (0x80) ends it */
	if (!g82058) {
		if ((s8)g80525 >= 0 && g80780 == 1) { trigger_action_on(); g82058 = 1; }   /* 0x7acc, r7 = 1 */
	} else if (g80525 == 0x80 && g80780 == 1) { trigger_action_off(); g82058 = 0; } /* 0x7aec */
	/* right trigger */
	if (!g82059) {
		if ((s8)g80517 >= 0 && g80781 == 1) { trigger_action_on(); g82059 = 1; }
	} else if (g80517 == 0x80 && g80781 == 1) { trigger_action_off(); g82059 = 0; }
}

/* body shared by both triggers in 0x14276: press below 0x40 (more than half pressed), release at 0x40 and above.
 * The output check is unsigned (slti45): codes 13 and 14 (the analog trigger fields, handled in 0x1464a)
 * send no press / release, every other code does. The latch byte changes even when nothing is sent
 * (modes above 1). DONE */
static void trigger_button_edge(u8 v, u8 *state, int mode_off, int out_a, int out_b, int id)
{
	u8 mode = profile_b[mode_off];                           /* *(gp+0x49c) */
	int act = 0;
	if (mode == 0)      act = (u8)(profile_a[out_a] - 0xd) >= 2;
	else if (mode == 1) act = (u8)(profile_a[out_b] - 0xd) >= 2;
	if (!*state) {
		if (v < 0x40) { if (act) button_press(id); *state = 1; }        /* 0x11636 */
	} else if (v >= 0x40) {
		if (act) button_release(id); *state = 0;                         /* 0x11ddc */
	}
}

/* 0x14260 / 0x13b0c switch the active profile pointer (gp+0x48c, gp+0x498) to the
 * alternate block 0x82860 / 0x82a09 when bit n of 0x82a08 is set. DONE */
void select_profile(u8 n)      { if (g82a08 & n) *(u32 *)(gp + 0x48c) = 0x82860; }
void select_stick_map(u8 n)    { if (g82a08 & n) *(u32 *)(gp + 0x498) = 0x82a09; }

/* 0x1464a copy changed values into the 16-byte report at 0x80550 and set gp+0x519 (send flag).
 * DONE */
void report_update(void)
{
	/* left trigger: 10-bit (0x80 - v) * 8, clamped 0x3ff, to report bytes 9-10 or 11-12 by output code 0xd/0xe */
	if (g80525 != g8051c) {
		select_profile(1);
		u8 code = profile_b[0x43] ? profile_a[0x16c] : profile_a[0x161];
		u16 t = min((0x80 - g80525) << 3, 0x3ff);
		if (code == 0xd)      { gp16(0x508) = t; g80559 = t; g8055a = (t >> 8) & 3; g80519 = 1; }
		else if (code == 0xe) { gp16(0x502) = t; g8055b = t; g8055c = (t >> 8) & 3; g80519 = 1; }
		g8051c = g80525;
	}
	*(u32 *)(gp + 0x48c) = 0x82500;
	if (g80525 == 0x80)
		profile_b[0x43] = (g8200b || g82017) ? 1 : 0;
	/* right trigger, 0x146fe-0x147a8 */
	if (g80517 != g80510) {
		select_profile(2);
		u8 code = profile_b[0x47] ? profile_a[0x182] : profile_a[0x177];
		u16 t = min((0x80 - g80517) << 3, 0x3ff);
		if (code == 0xd)      { gp16(0x508) = t; g80559 = t; g8055a = (t >> 8) & 3; g80519 = 1; }
		else if (code == 0xe) { gp16(0x502) = t; g8055b = t; g8055c = (t >> 8) & 3; g80519 = 1; }
		g80510 = g80517;
	}
	*(u32 *)(gp + 0x48c) = 0x82500;
	if (g80517 == 0x80)
		profile_b[0x47] = (g8200b || g82017) ? 1 : 0;

	/* digital trigger overrides, 0x147ac-0x14844: state 0x82062 / 0x82063, previous 0x82076 / 0x82077.
	 * On (1): report trigger field = 0x3ff (0xff, 3); off: 0. Send flag only when the field changes. */
	if (g82062 != g82076) {
		if (g82062 == 1) { if (!(g80559 == 0xff && g8055a == 3)) { g80559 = 0xff; g8055a = 3; g80519 = 1; } }
		else             { if (g80559 || g8055a)                  { g80559 = 0;    g8055a = 0; g80519 = 1; } }
		g82076 = g82062;
	}
	if (g82063 != g82077) {
		if (g82063 == 1) { if (!(g8055b == 0xff && g8055c == 3)) { g8055b = 0xff; g8055c = 3; g80519 = 1; } }
		else             { if (g8055b || g8055c)                  { g8055b = 0;    g8055c = 0; g80519 = 1; } }
		g82077 = g82063;
	}

	/* left stick: send when the upper bytes differ from the last sent ones */
	if (g8051a != g80515 || g80514 != g80522) {
		select_stick_map(4);
		stick_to_report((*(u8 **)(gp + 0x498))[1], 0);       /* 0x1457a */
		g80515 = g8051a; g80522 = g80514;
		*(u32 *)(gp + 0x498) = 0x826a2;
	}
	/* right stick */
	if (g80516 != g80511 || g80520 != g80512) {
		select_stick_map(8);
		stick_to_report((*(u8 **)(gp + 0x498))[0x10], 1);
		g80511 = g80516; g80512 = g80520;
		*(u32 *)(gp + 0x498) = 0x826a2;
	}
	/* buttons */
	if (gp16(0x506) != gp16(0x504)) {
		g8055d = gp16(0x506); gp16(0x504) = gp16(0x506);
		gp16(0x50c) = gp16(0x506) >> 8; g8055e = gp16(0x506) >> 8;
		g80519 = 1;
	}
	/* d-pad: direction code 1..10 at gp+0x51e mapped through a jump table to the hat value */
	if (g8051e != g80513) {
		static const u8 hat[10] = { 1, 5, 0, 7, 8, 6, 0, 3, 2, 4 };   /* jump table 0x14908, codes 1..10 */
		g80523 = (g8051e - 1 < 10) ? hat[g8051e - 1] : 0;
		g80513 = g8051e;
		g8055f = g80523 & 0x0f;
		g80519 = 1;
	}
}

/* 0x1457a one stick into the report. Y is inverted (~), then X and Y go to report bytes
 * 0x80551-0x80554 (map target 0xf) or 0x80555-0x80558 (map target 0x10). Sets the send flag. DONE */
void stick_to_report(u8 target, int side)
{
	u16 *y = side ? &g821f1 : &g821ed, *x = side ? &g821f3 : &g821ef;
	*y = ~*y;
	if (target == 0xf)       { st16(&g80551, *x); st16(&g80553, *y); }
	else if (target == 0x10) { st16(&g80555, *x); st16(&g80557, *y); }
	g80519 = 1;
}

/* 0x13da4 sticks as buttons. Right stick first (0x13dae-0x13fac), then the left stick (0x13fb6-0x141b0),
 * each only when its calibration bytes are nonzero (right 0x820dc/0x820e2, left 0x820d0/0x820d6) and
 * its map (*(gp+0x498) + 0xf for the right stick, + 0 for the left; selected by 0x13b0c(8) / (4))
 * is not type 1 (stick to stick) and its byte +0xa is not 6 (mouse).
 * Four directions per stick on the offset-binary upper bytes (right gp+0x516 X, gp+0x520 Y;
 * left gp+0x51a X, gp+0x514 Y), direction slot = map byte +8 (X low), +9 (X high), +6 (Y high), +7 (Y low):
 *   press when the value goes below 0x60 (low) or above 0xa0 (high), release when it is back inside
 *   0x60..0x80 / 0x80..0xa0 (|v - 0x80| <= 0x20). Latch bytes 0x82022-0x82027.
 *   Output code 0x25 sets / clears bit 10 (Xbox) of gp+0x506 and the send flag; any other code is a
 *   press 0xfe80(map, slot index) / release 0x10080(map, slot index). Finally *(gp+0x498) = 0x826a2.
 * DONE (0xfe80 / 0x10080 SUMMARY: they apply the slot's output like press_direct / release_direct) */
void sticks_as_buttons(void);

/* 0xd052 runs only when bit 3 of gp+0x760 is set and bits 0-1 are clear: rewrites the
 * 28-byte slot table at 0x3fc00 in flash with the selector byte toggled (bank switch after
 * an update), then optionally restarts through 0x4c30 / 0xa3dc and USB re-attach.
 * Not on the per-tick cost path in normal use (flag clear). SUMMARY: flash helpers 0x8f18 (copy from flash), 0x100 (erase), 0x238 (program) */
void maybe_switch_bank(void);

/* 0x8086 eight software timers, every event 6. For i in 0..7 with period[i] = u16 at 0x803a0 + 2i nonzero:
 * count[i] (u16 at 0x80390 + 2i) += 1; when count >= period[i] + offset[i] (offset u16 at 0x803b0 + 2i,
 * signed compare) set bit i of 0x803c0 and reload count with offset[i]. DONE */
void soft_timers_tick(void)
{
	for (int i = 0; i < 8; i++) {
		u16 period = g803a0[i];
		if (!period) continue;
		u16 c = ++g80390[i];
		if ((s32)c >= (s32)(g803b0[i] + period)) {
			g803c0 |= 1 << i;
			g80390[i] = g803b0[i];
		}
	}
}

/* 0x15a46 end an SPI transfer: clear status, wait for done (bit 1 of 0xf02603), release chip select. DONE */
void spi_wait(void)
{
	REG8(0xf02603) = 0x20;
	while (!(REG8(0xf02603) & 2))
		REG8(0xf0200b) = 0;
	REG8(0xf02603) = 2;
	REG8(0xf01603) |= 0x20;                  /* chip select high */
}

/* 0x15ab0 write two bytes to the ADC (command, data) unless skip. DONE */
void spi_xfer(u8 cmd, u8 data, int skip)
{
	REG8(0xf01603) &= ~0x20;
	if (skip) return;
	REG8(0xf02600) = cmd;
	REG8(0xf02602) |= 2;  REG8(0xf02602) &= ~4;
	REG8(0xf02603) |= 0x10;  while (REG8(0xf02603) & 4) ;
	REG8(0xf02600) = data;
	REG8(0xf02603) |= 0x10;  while (REG8(0xf02603) & 4) ;
}

/* 0x3894 1 ms tick interrupt (timer set up at 0xa300). DONE (0x73c8 returns 0, 0x9226 and 0x3b66 are empty)
 * Cost every tick: 17 hardware divisions (divr) of the 32-bit tick counter. */
void tick_isr(void)
{
	REG8(0xf01134) = 1;                      /* acknowledge */
	g800cf = 1; g80001 = 1; g80006 = 1;      /* raise events 1 (report scheduler) and 6 (input) */
	if (g8052a && --g8052a == 0) { g8052c = 0xff; g8052b = 0xff; }
	g800f0++;                                /* free running counter */
	if (sub_73c8() == 1) goto out;           /* never: 0x73c8 returns 0 */
	u32 t = ++g801a0;                        /* tick count */
	if (t % 5 == 0)      g80044++;           /* button scan request, dispatched as event 5 */
	if (t % 10 == 0)     g801a8++;
	if (t % 10 == 5)   { sub_9226() /* empty */; g801ac++; }
	if (t % 30 == 0)     g801e0++;
	if (t % 50 == 0)     g801b0++;
	if (t % 50 == 16)    g801b4++;
	if (t % 50 == 32)    g801b8++;
	if (t % 100 == 0)    g801bc++;
	if (t % 100 == 33)   g801c0++;
	if (t % 100 == 66)   g801c4++;
	if (t % 500 == 0)    g801c8++;
	if (t % 500 == 160)  g801cc++;
	if (t % 500 == 320)  g801d0++;
	if (t % 1000 == 0)   g801d4++;
	if (t % 1000 == 330) g801d8++;
	if (t % 1000 == 660) g801dc++;
	if (t % 60000 == 0)  { g801a4++; g801a0 = 0; }   /* minute count, tick counter restarts */
out:
	sub_3b66();
}

/* ---------------------------------------------------------------- main loop and events */

/* 0x248c main loop. DONE (callees 0x60a0, 0x3b70, 0x9170 not read) */
void main_loop(void)
{
	for (;;) {
		if (g8037f >> 7) sub_60a0();             /* 0x60dc */
		if (sub_73cc() != 0xff) continue;        /* always 0xff */
		event_dispatch();                        /* 0x9562 */
		idle_hook();                             /* 0x9188 -> 0x3b70, 0x9170 */
		if (events_pending()) continue;          /* 0x9536 */
	}
}

/* 0x9536 any of the 32 event bytes 0x80000-0x8001f set (checked as 8 words). DONE
 * (The last word is tested with an unsigned slt 0 < w7, which is the same as w7 != 0.) */
int events_pending(void);

/* 0x9562 run event handlers until none is pending. Lowest index first, and the scan
 * restarts at 0 after every handler, so event 1 (USB report) always runs before event 6 (input). DONE */
void event_dispatch(void)
{
	while (events_pending()) {
		for (int i = 0; i < 32; i++) {
			if (g80000[i]) {
				g80000[i] = 0;
				event_handler[i]();              /* table 0x19698 */
				break;                           /* restart at 0 */
			}
		}
	}
	if (g80043) {
		sub_ae5e();
		if (g80160 < 2) g80043 = 0;
	}
}

/* event table 0x19698: 0 0xd3c6, 1 0x95c4 (report scheduler / USB), 2 0x9222 (empty),
 * 3 0xa298, 4 empty, 5 0x881e (button scan), 6 0x9302 (input pass and soft timers),
 * 7 empty, 8 0x8704 (I2C from the EC), 9-11 empty, 12-31 empty stubs 0x73a0-0x73c6. */

/* 0x95c4 event 1. DONE */
void ev1_report(void)
{
	if (sub_73d2() == 0xff)                      /* always */
		usb_tick();                              /* 0x18ffc */
}

/* 0x18ffc USB part of event 1, only when the tick interrupt set 0x800cf. DONE */
void usb_tick(void)
{
	if (g800cf) {
		g800cf = 0;
		sub_18f92();
		g800df = 1;
		usb_send_pass();                         /* 0x59fc */
		g800df = 0;
		g800da++;
	}
}

/* 0x9302 event 6: optional mode hooks, the input pass, then the soft timer work the
 * tick interrupt flagged. DONE */
void ev6(void)
{
	if (g8203b == 1) {
		if (g8203c == 1) { if (!g8203e) sub_14ac0(); }
		else if (g8203c == 0 && g8203e == 1) sub_14b02();
	}
	ev6_input();                                 /* 0x9228 */
	g80042 = (g80042 + 1 < 10) ? g80042 + 1 : 0;
	if (sub_73c8() == 1) goto tail;              /* 0x94ac */
	if (g80044)  { g80044 = 0;  button_scan_request(); }   /* 0x9266, raises event 5 */
	if (g801a8)  { g801a8 = 0;  sub_9284(); }               /* 10 ms */
	if (g801ac)  { g801ac = 0;  sub_92f6(); }               /* 10 ms, phase 5 */
	if (g801e0)  { g801e0 = 0;  sub_7140(); }               /* 30 ms */
	if (g801b0)  { g801b0 = 0;  sub_7142(); }               /* 50 ms */
	if (g801b4)  { g801b4 = 0;  sub_717e(); }               /* 50 ms phase 16: empty */
	if (g801b8)  { g801b8 = 0;  sub_7180(); }               /* 50 ms phase 32: empty */
	if (g801bc)  { g801bc = 0;  every_100ms(); }            /* 0x7182 */
	if (g801c0)  { g801c0 = 0;  standby_sleep_100ms(); }    /* 0x7236, phase 33 */
	if (g801c4)  { g801c4 = 0;  sub_72d4(); }               /* empty */
	if (g801c8)  { g801c8 = 0;  sub_72d6(); }               /* 500 ms: empty */
	if (g801cc)  { g801cc = 0;  sub_72d8(); }               /* empty */
	if (g801d0)  { g801d0 = 0;  sub_72da(); }               /* empty */
	if (g801d4)  { g801d4 = 0;  every_1s(); }               /* 0x72dc */
	if (g801d8)  { g801d8 = 0;  sub_739a(); }               /* empty */
	if (g801dc)  { g801dc = 0;  sub_739c(); }               /* empty */
	if (g801a4)  { g801a4 = 0;  sub_739e(); }               /* 1 min: empty */
tail:
	return;
}

/* 0x7182 every 100 ms: LED blink on GPIO 0xf01808 while 0x82069 == 1 (toggles 0x8206b), mode 2
 * stops and restores 0x8206a; then further state from 0x82035 (0x71bc onward). SUMMARY */
void every_100ms(void);

/* 0x7236 every 100 ms (phase 33): low power entry, only in power state 0xc3 (standby) with USB
 * suspended (gp+0x59c), no pending event 3, 0x80140 == 1, 0x82043 == 0 and 0x82207 == 0:
 * 0xa35a, 0x7410, 0x73d8, clock register 0xf01e20 = 0xc0, 0xac4a, 0xf01e20 = 0x80, 0xf01e40 = 3,
 * 13 nops, then 0x73f4, 0x742e, 0xa384 on wake. Never runs in S0. SUMMARY */
void standby_sleep_100ms(void);

/* 0x72dc every 1 s: save 0x82449 to flash 0x3c0b9 when 0x8244a is set (0x62ec), 0x12dd6,
 * a 60 s counter 0x820af (sets 0x820b0) during effect 4 when 0x80140 == 1, and the idle timer:
 * 0x820a1 (u16) counts up each second toward the limit 0x820a5 (S0, 0x80140 == 0) or 0x820a3
 * (otherwise); at the limit it is cleared and 0x8203c = 1 (idle action, inference: auto light-off). SUMMARY */
void every_1s(void);

/* ---------------------------------------------------------------- USB */

/* Correction to earlier notes: event 1 (0x18ffc -> 0x18f92) does not send reports.
 * 0x18f92 masks interrupt enable bit 6 of 0xf01106 (USB), runs suspend/idle tracking
 * (0xbb9a or 0xbd98, bus idle count up to 5000 at *(gp+0x4b8)+0x12), the report scheduler 0x3dfe
 * and the remote wakeup check 0xbaec, then unmasks. 0x59fc is the USB start-up state machine
 * (0x800d6 states 0-4). Reports are sent from event 0. */

/* 0xd3c6 event 0 (raised by the USB interrupt) and 0x3dca (same body, called from 0x59fc state 4). DONE */
void ev0_usb(void)
{
	REG8(0xf01106) &= ~0x40;                     /* mask USB interrupt */
	usb_service();                               /* 0x59e0 -> 0x58ec */
	REG8(0xf01106) |= 0x40;
}

/* 0x58ec USB service. DONE (EP0 request handlers SUMMARY) */
void usb_service(void)
{
	struct usbctl *u = *(void **)(gp + 0x4b8);
	if (usb_suspended_wake_armed()) {            /* 0xbaec */
		if (g80663) sub_bc4e();
		return;
	}
	if (REG8(0xf02f52) & 4) { usb_bus_reset(); return; }   /* 0x521e */
	u->b3 = 0;
	REG8(0xf02f53) = 5;
	if (u->b1 == 0)                              /* no control transfer in progress */
		usb_fill_in_endpoints();                 /* 0x5708 */
	if (REG8(0xf02f40) & 2) return;              /* EP0 busy */
	/* EP0: transaction type 0xf02f42 (stored at u->b5), 0xf02f41 bit 5 = stall seen (clear u->b4/b1, re-arm) */
	u8 type = REG8(0xf02f42);
	u->b5 = type;
	if (REG8(0xf02f41) & 0x20) { u->b4 = 0; u->b1 = 0; REG8(0xf02f40) = 1; return; }
	if (type == 0) {                                          /* SETUP */
		if (REG8(0xf02f62) || REG8(0xf02f63)) {
			u->b1 = 0;
			if (setup_read()) setup_dispatch(0);              /* 0x4d36 -> 0x569e: standard and HID class requests */
			else REG8(0xf02f40) = 1;                          /* stall */
		}
	} else if (type == 1) {                                   /* IN data / status */
		if (u->b1 == 4) { if (u->b0) { REG8(0xf02f54) = u->b0; u->b0 = 0; } return; }   /* SET_ADDRESS */
		if (u->b1 & ~2) ep0_in_next(u->p8, u->h12);           /* 0x4d7c */
	} else if (type == 2) {                                   /* OUT data */
		if (u->b1 == 3) goto arm;
		if (u->b1 == 0) return;
		if (u->b1 == 1) { u->b1 = 0; return; }           /* r2 = stall bit, 0 here */
		ep0_out_next(u->p8, u->h12);                          /* 0x5538 */
	}
arm:
	if (u->b4 == 2) REG8(0xf02f40) = 0xb;
}

/* 0x5708 offer a report on every free IN endpoint. DONE (EP0x68 OUT block 0x57e2-0x5846 summarised)
 * Endpoint status/control pairs: 0xf02f44/45 type 3 (EP index 1), 0xf02f48/49 type 1 (2),
 * 0xf02f4c/4d type 2 (3), 0xf02fa8/a9 type 4 (6), 0xf02fac/ad type 5 gamepad (7).
 * Buffer gp+0x5a0; toggle/count bytes 0x803c2, 0x803c3, 0x803c4, 0x803cb, 0x803cc. */
void usb_fill_in_endpoints(void)
{
	static const struct { u16 st; u8 type, ep; u8 *cnt; } eps[] = {
		{0xf02f44, 3, 1, &g803c2}, {0xf02f48, 1, 2, &g803c3}, {0xf02f4c, 2, 3, &g803c4},
		/* OUT endpoint 0xf02f68: copy received bytes (FIFO 0xf02f88, count 0xf02f8a/8b) to gp+0x5a0 and
		 * pass to 0x548c(0x5d, buf, 2), then re-arm (write 3) */
		{0xf02fa8, 4, 6, &g803cb}, {0xf02fac, 5, 7, &g803cc},
	};
	for (each ep in eps) {
		if (REG8(ep.st) & 2) continue;                 /* busy */
		if (!(REG8(ep.st + 1) & 0x50)) continue;       /* not ready for data */
		int len = report_for(0, gp + 0x5a0, ep.type);  /* 0x4950 */
		if (!len) continue;
		ep_write(gp + 0x5a0, len, *ep.cnt, ep.ep);     /* 0x4bc0 */
		*ep.cnt = (*ep.cnt != 1);                      /* data toggle: slt 0 < cnt - 1 */
	}
}

/* 0x4950 build the report for an endpoint type into buf, return its length (0 = nothing to send).
 * Returns 0 at once while gamepad processing is off (0x82068 == 0). DONE (gamepad builder DONE, others SUMMARY)
 * Type 5 gamepad: scheduler check 0x4866(5, 1), then builder 0xf850 (16 bytes from 0x80550,
 *   only when the send flag gp+0x519 is set).
 * Type 1: 0x4866(1, 1) then 0x13b22. Type 2: 0xba50 or 0x45e8 (by 0x803e0). Type 3: optional 0xb73e,
 * then 0x4528. Type 4: vendor replies 0xc1 / 0xc2 from queues 0xd208/0xd212/0xd220 and 0xd346/0xd34e/0xd35c. */
int report_for(u8 id, u8 *buf, int type);

/* 0x4bc0 write len bytes to endpoint ep (0x4aea) and set its control register
 * (table 0x19bf0, 16 bytes per endpoint): bits 1-2 = 6 when toggle set, else 2. DONE */
int ep_write(u8 *buf, u8 len, u8 toggle, int ep);

/* ---------------------------------------------------------------- soft timers run from event 6 */

/* 0x9266 every 5 ticks. DONE */
void every_5ms(void)
{
	if ((g80040 >> 4) & 1) sub_9812();
	every_5ms_buttons();                         /* 0x7104 */
	sub_7eaa();
}

/* 0x7104 raise event 5 (button scan 0x881e) and run two 5 ms jobs. DONE */
void every_5ms_buttons(void)
{
	g80005 = 1;                                  /* event 5 */
	sub_185ee();
	if (!g80a2c) sub_149ba();
}

/* 0x9284 every 10 ticks. DONE (0x7cf2 SUMMARY) */
void every_10ms(void)
{
	if (le32(&g82a03) == 0 && g82a08 == 0) g82a07 = 1;
	sub_12ef2();
	if (g800f4) g800f4--;                        /* USB suspend grace (set to 300 by 0xbb9a) */
	if (g800f8) g800f8--;
	if (g800f6) g800f6--;
	sub_7cf2();
	sub_711e();
}

/* 0x92f6 every 10 ticks at phase 5. DONE */
void every_10ms_phase5(void) { sub_87ca(); sub_7138(); }

/* 0x7140 every 30 ticks: empty. DONE */
void every_30ms(void) { }

/* 0x7142 every 50 ticks. DONE (0x63ba, 0x14e7c SUMMARY) */
void every_50ms(void)
{
	if (g8012f) {
		g8012f = 0;
		sub_63ba();
		g80a0d = g80a0c;
		g80a00 = g80a06;
		sub_6050(0xac);
		sub_6050(g80a00);
	}
	back_button_hold_counter();                  /* 0x14e7c */
}

/* 0x6050 append one byte to a 64-byte trace ring (0x81b80, index 0x81bbf, wraps at 63). DONE
 * 36 call sites log state codes such as 0xa7 (light effect), 0xac, 0xb3. Cheap, no I/O. */
void trace(u8 code)
{
	u8 i = g81bbf;
	g81bbf = (i < 0x3f) ? i + 1 : 0;
	g81b80[i] = code;
}

/* 0x6070 second trace ring (0x80300, index 0x8037e, wraps at 0x7d), only when 0x8037f bit 0. DONE */
void trace2(u8 code);

/* 0x7eaa every 5 ms: when 0x800bd bit 6 is set, count 0x80149 up to 20. DONE */
void count_up_149(void)
{
	if ((g800bd >> 6) & 1) g80149 = (g80149 < 0x14) ? g80149 + 1 : 0x14;
	else                   g80149 = 0;    /* r0 = 0 from the bit test */
}

/* 0x9812 every 5 ms when 0x80040 bit 4: if GPIO 0xf01d33 bit 2 is set and any of the
 * (0x80181 + 15) bytes at 0x8006d is nonzero, raise event 7 (empty handler). DONE */
void sub_9812(void);

/* 0x711e every 10 ms: if !0x800ef sub_1698c(); sub_86de(); sub_6f7e(). DONE (callees SUMMARY, power transitions DONE below) */
/* 0x7138 every 10 ms phase 5: sub_11f48(). DONE */

/* 0x185ee every 5 ms light effects, only when 0x827c2 == 1 or 0x82060 == 1:
 * for effect mode 0x80a00 in {0, 1, 2, 3, 10, 14}: trace(0xa7), trace(mode), effect_step(mode) (0x18278);
 * then sub_17726() and, unless 0x80a2c bit 2, sub_17ebe(). DONE (callees SUMMARY) */
void lights_5ms(void);

/* ---------------------------------------------------------------- buttons */

/* 0x881e event 5, every 5 ms: scan all buttons. Runs only when 0x80113 and 0x82043 are nonzero. DONE
 * Table 0x1950c, 20-byte entries: +0 u32 GPIO data register, +4 mask, +5 press count (4),
 * +6 release count (10), +7 active level, +8 press callback, +0xc release callback, +0x10 button id.
 * Three groups of 8 entries (pressed bits in 0x82143, 0x82144, 0x82145; the third group starts at
 * table entry 16 via r7 + 0x140), press counters 0x82130 + n, release counters 0x82199 + n,
 * button bit word u32 at 0x82084. Group 2 calls the press callback before setting the bit word, groups 1 and 3 after. */
void button_scan(void)
{
	if (!g80113 || !g82043) return;
	for (int n = 0; n < 19 /* 8 + 8 + 3 used */; n++) {
		const struct btn *b = &btn_table[n];
		u8 *pressed = &g82143[n / 8]; u8 bit = 1 << (n % 8);
		int active = ((*b->reg & b->mask) != 0) == b->active_level;
		if (active) {
			if (*pressed & bit) continue;
			if (press_cnt[n] < b->press_count) { press_cnt[n]++; continue; }
			*pressed |= bit;
			g82084 |= 1u << b->id;
			b->press_cb(b->id);
			if (usb_suspended_wake_armed()) { g80adf = 1; release_cnt[n] = 0; }
			else release_cnt[n] = b->release_count;   /* release taken on the first inactive scan */
		} else {
			if (*pressed & bit) {
				if (release_cnt[n] < b->release_count) { release_cnt[n]++; }
				else {
					*pressed &= ~bit;
					g82084 &= ~(1u << b->id);
					b->release_cb(b->id);
					if (usb_suspended_wake_armed()) g80adf = 1;
				}
			}
			press_cnt[n] = 0;
		}
	}
}

/* ---------------------------------------------------------------- small helpers, all DONE */

/* 0x3b66, 0x3b70, 0x9226, 0x9222, 0x73a0-0x73c6: empty. 0x73c8 returns 0. 0x73cc and 0x73d2 return 0xff. */

/* 0x9170 idle hook part 2: interrupt mask register = 0x40010002 (mtsr $int_mask), dsb.
 * The main loop never sleeps: no standby instruction anywhere on this path. */

/* 0x60a0 clear the second trace ring (0x80300, 126 bytes), index 0x8037e = 0, clear bit 7 of 0x8037f (fexti33 #6 = andi 0x7f). */

/* 0xf850 gamepad report builder (type 5). Returns 0 (nothing to send) unless the send flag gp+0x519
 * is set; then clears it, if 0x8203c == 1 clears 0x820a1/0x820a2 and 0x8203c, copies 16 bytes
 * from 0x80550 to buf (0x3b74 memcpy) and returns 16. This flag is what keeps the endpoint silent
 * at rest. (The linear listing ana/keyA.dis decodes this function misaligned from 0xf852; the exact
 * disassembly in fnx/fn_0f850.dis starts with the flag test.) DONE */
int gamepad_report(u8 id, u8 *buf)
{
	if (!g80519) return 0;
	g80519 = 0;
	if (g8203c == 1) { g820a1 = 0; g820a2 = 0; g8203c = 0; }
	memcpy(buf, &g80550, 16);
	return 16;
}

/* 0x4aea copy len bytes to an endpoint FIFO, byte by byte. Endpoint table 0x19bf0 (16 bytes each:
 * +8 pointer to a "start" register written 1 first, +0xc pointer to the FIFO data register). */
void ep_fifo_write(u8 *buf, u8 len, int ep)
{
	*ept[ep].start = 1;
	for (u8 *p = buf; (u8)(p - buf) < len; p++)
		*ept[ep].fifo = *p;
}

/* event 3, 0xa298: EC I2C slave interrupt. Unless 0xf01c0b bit 4 is set, run the command parser
 * 0xad1a; then clear event 3 and re-enable interrupt source 0xf01104 bit 4. */
void ev3_i2c(void)
{
	if (!(REG8(0xf01c0b) & 0x10)) i2c_command_parser();    /* 0xad1a */
	g80003 = 0;
	REG8(0xf01104) |= 0x10;
}

/* event 8, 0x8704: sub_843e(0xd0, 1) (status reply 0xd0 to the EC), set GPIO 0xf01d33 = 1
 * (attention line, inference), 0x80111 = 0, sub_97fa(). */
void ev8_ec_attention(void);

/* 0x14ac0 / 0x14b02 mode switch on / off (0x8203e = 1 / 0): sub_3da8 -> 0x8203d, sub_87a2,
 * sub_14aa4 / sub_14ae8, trace(0xa1 / 0xa2). */

/* 0x86de every 10 ms: sub_8484(); when the requested power state 0x8010e differs from the
 * current 0x8010f run the transition 0x84b0 then 0x864a and copy it over. */
void power_state_tick(void)
{
	sub_8484();
	if (g8010e != g8010f) { sub_84b0(); sub_864a(); g8010f = g8010e; }
}

/* 0x4866 scheduler check for report type t. DONE
 * t 2: send when the vendor queue (head gp+0x689, tail gp+0x68a) is not empty, clears gp+0x42e, returns 1.
 * t 3: send when 0x8202a == 1 or 0x80050 != 0x80051, clears gp+0x42f, returns 1.
 * others: period = gp16(0x434 + 2t) (HID idle in ticks, type 1 = 4, type 3 = 125,
 * SET_IDLE 0x44b4 stores idle * 4). Period 0: clear due[t], return 0 (build, the builder decides).
 * Otherwise return 1 and clear due[t] when the scheduler 0x3dfe marked it due, else -1 (skip). */
int sched_check(int t, int unused);

/* 0x3dfe report scheduler, from event 1 every tick once USB is configured (gp+0x428 == 1). DONE
 * For each type 0..5: count[t] (gp+0x440, u32) += 1; when period[t] != 0 and count >= period:
 * count = 0, due[t] (gp+0x42c) = 1. */
void report_scheduler(void)
{
	if (g80428 != 1) return;
	for (int t = 0; t < 6; t++) {
		cnt[t]++;
		if (period[t] && (s32)cnt[t] >= period[t]) { cnt[t] = 0; due[t] = 1; }
	}
}

/* 0xae5e clear GPIO 0xf01603 bit 4. 0xae70 would set the USB report periods (all 1), endpoints and 0xf01e20/21/40,
 * but it has no static caller, no word pointer anywhere in the image, and main 0x2400 does not call it. Dead code.
 * The live report periods are set elsewhere; do not treat 0xae70 as the start-up initialiser. DONE */

/* 0x548c OUT report dispatch: type 2 output report -> rumble/command handler 0xbde2 (traces the
 * first 5 bytes with 0x6030 when gamepad processing is off); type 4 vendor 0xc1 -> 0xd12c, 0xc2 -> 0xd246. DONE */

/* 0x12ef2 every 10 ms: four 30 ms one-shot timers. For each pair (armed flag, counter, done flag,
 * code): (0x8206f, 0x82073, 0x82064, 0xb0), (0x82070, 0x82074, 0x82065, 0xb2),
 * (0x8207c, 0x8207e, 0x82078, 0xb4), (0x8207d, 0x8207f, 0x82079, 0xb6):
 * when armed and the counter has reached 3, send code via 0x10eaa, set done = 1, disarm, counter 0;
 * else counter++. DONE */
void oneshots_10ms(void)
{
	static const struct { u8 *armed, *cnt, *done; u8 code; } t[4] = {
		{ &g8206f, &g82073, &g82064, 0xb0 }, { &g82070, &g82074, &g82065, 0xb2 },
		{ &g8207c, &g8207e, &g82078, 0xb4 }, { &g8207d, &g8207f, &g82079, 0xb6 },
	};
	for (int i = 0; i < 4; i++) {
		if (*t[i].armed != 1) continue;
		if (*t[i].cnt == 3) { sub_10eaa(t[i].code); *t[i].done = 1; *t[i].armed = 0; *t[i].cnt = 0; }
		else (*t[i].cnt)++;
	}
}

/* 0x149ba every 5 ms (when 0x80a2c == 0): light brightness PWM, only when 0x800e9 bit 4.
 * Output register 0xf01839 (PWM duty). Mode 0x820a9: 0 = steady (duty = 0x820a8);
 * 1 = breathing: every 0x820aa-th call (0x80a24 % ...) step 0x820ac through 0..0xbb, duty = curve 0x16cf4 * level / 255;
 * 10 = pulse: every other call step 0x820ae through 0..0x31, duty = table 0x1cc90[step] * level / 255.
 * Cost: up to one hardware division plus one signed division per call. DONE */
void lights_pwm_5ms(void);

/* Status SUMMARY below = purpose, conditions and every hardware/RAM side effect listed, not every branch. */

/* 0x63ba every 50 ms when 0x8012f is set (settings changed): save settings to flash.
 * 0x800ef = 1 (blocks 0x711e jobs), 0x80a14 = 0x8012e, disable interrupts (0x91a0), clear the
 * 1 KiB buffer 0x80b00, read 1 KiB from flash 0x3d000 (0x626a), keep 512 bytes at 0x80f00,
 * 0x6386, clear 0x81800 (768 bytes), 0x624e, then 0xb01c for the record at 0x80f00 or for each
 * nonempty 16-byte record 0x80f10-0x80fc0, 0x80a06 = 0x80f11, clear 0x80b00, enable interrupts (0x9180),
 * 0x800ef = 0. Runs with interrupts off: the tick and USB wait meanwhile. SUMMARY */
void settings_save(void);

/* 0x4528 type 3 report (keyboard / N-KEY interface): keycode queue 0x95d4 into 0x4214, then either
 * an 8-byte report from gp+0x6dd (boot protocol, gp+0x404 == 0) or a 33-byte report (id, modifier,
 * 0, 30 key bytes from gp+0x73f). Sends when keys changed (gp+0x69c) or any key byte is nonzero. SUMMARY */
int keyboard_report(u8 id, u8 *buf);

/* 0x6f7e every 10 ms: RGB light colours. Skipped while 0x827c2, 0x82060, 0x8010e or 0x80a2c is set.
 * When 0x800e9 bit 1 (lights on) and gp+0x528: for each LED i < gp16(0x578), colour bytes at
 * 0x82840 + 4i (B, G, R, brightness) scaled twice by /255 (LED brightness, global 0x80a14) into
 * 0x81300 / 0x81400 / 0x81500, then sent by 0x18b6e. Lights off: clear 12 bytes at 0x81b00 and 0x81c00.
 * Cost with lights on: 6 signed divisions per LED every 10 ms. SUMMARY (0x18b6e not read) */
void lights_colour_10ms(void);

/* 0x11f48 every 10 ms phase 5 (via 0x7138): turbo. For button bits 0-15 and 18 of the held-button
 * word *(gp + 0x84 of fp, the button bit word 0x82084): when held, look up the button's mode entry
 * (gp+0x49c, 4 bytes per button: [0] rate A, [1] rate B, [3] mode); mode 1 uses rate B, mode 0 rate A;
 * a nonzero rate calls the turbo toggle 0x11edc(rate, button). DONE */
void turbo_10ms(void)
{
	static const u32 bits[] = { 1,2,4,8,0x10,0x20,0x40,0x80,0x100,0x200,0x400,0x800,0x1000,0x2000,0x4000,0x8000 };
	for (int b = 0; b < 16; b++) turbo_one(b, held_word, bits[b]);   /* 0x11f22 */
	turbo_one(0x12, held_word, 0x40000);
}
void turbo_one(int b, u32 held, u32 bit)
{
	if (!(held & bit)) return;
	u8 *m = *(u8 **)(gp + 0x49c) + b * 4;
	u8 rate = (m[3] == 1) ? m[1] : (m[3] == 0) ? m[0] : 0;
	if (rate) turbo_toggle(b);
}

/* 0x1698c every 10 ms (unless 0x800ef): light effect state machine. Effect request 0x80a0f
 * (0 -> 0xd48e, 1 -> 0xd9f0, 2 -> 0xde92, 3 -> stop: 0x80a9e = 2, 0x80a0f = 0xff, clear 0x80a28,
 * 0x80a14, 0x80a2c, GPIO 0xf01808 = 0xff), running effect 0x80a2c (1 -> 0xd9d4, 2 -> 0xde76,
 * 4 -> 0xe6b2), step counter 0x80a28 += 1; second request byte 0x80a0e handled the same way. SUMMARY */
void light_effect_10ms(void);

/* 0x7cf2 every 10 ms: USB suspend / resume bookkeeping on 0x80380 and the soft timer flags 0x803c0
 * (from 0x8086): calls 0xbb3e(1), 0x801c(5), 0x8050(5), and queues vendor events 0x4004-0x4007
 * (0x44c4) for soft timers 0-3 when they expire while 0x80380 is set. SUMMARY */
void usb_timers_10ms(void);

/* 0x87ca every 10 ms phase 5: global brightness ramp. Moves 0x80a14 toward the target 0x80a15 in
 * steps of 6 (snapping when within 6 or past the 0..0xfa range), copies the result to 0x8012e. DONE */
void brightness_ramp_10ms(void)
{
	u8 cur = g80a14, tgt = g80a15;
	if (cur < tgt)      { cur += 6; if (!(cur < tgt) || cur < 6) cur = tgt; }
	else if (tgt < cur) { cur -= 6; if (!(tgt < cur) || cur >= 0xfa) cur = tgt; }
	else cur = tgt;
	g80a14 = cur; g8012e = cur;
}

/* 0x17726 every 5 ms (from 0x185ee): light effect timing for three effect channels (0x80a4f,
 * 0x80a5e, 0x80ae5; modes 1/2 call 0x16d34/0x16d42, 0x16d50/0x16d5e, 0x16e5c/0x16e6a) with a
 * step divider (hardware division by 0x80a58 / 0x80a5a) and colour update 0x16e26. SUMMARY */
/* 0x17ebe light PWM output: for each of 12 LED channels, load the brightness source (0x81a00, 0x81a10,
 * 0x81a20, 0x81a01, ... the three groups interleaved), scale it through 0x16e78, and write the result
 * (0x80a16) to its PWM duty register 0xf01802..0xf01838. Not a sequencer, no division, no recursion.
 * The effect-request handler with the starter set is the unreferenced 0x17f8e (src/22). DONE */
/* 0x18278 light effect step for mode 0x80a00 (0, 1, 2, 3, 10, 14): colour tables, 0x1668c,
 * 0x16ac6, 0x1821c, 0x18afa. No divisions. SUMMARY */

/* 0x14e7c every 50 ms, only while gamepad processing is on (0x82068 == 1): back button hold
 * timing. Counts hold time of the two back buttons (0x8200a, 0x82009, set by button_event_hook 0xfad8) in 50 ms
 * steps, at 10 steps (500 ms) runs the hold action 0x14bd8; mode byte 0x8010d (1-4) selects
 * macro outputs 0x778a / 0x7746 / 0x7812, 0xbb58(0xf2 / 0xf3) for remote wakeup reports. SUMMARY */

/* Report builders reached from event 0 when their endpoint is free:
 * 0x13b22 type 1 (mouse, period 4 ticks): clears 5 bytes, then, when the right stick is mapped to
 *   the mouse (map byte 0x19 == 6 and calibration present), converts gp+0x516 / gp+0x520 into a step
 *   size by thresholds (0x20, 0x30, 0x40, 0x50, 0x70 / 0x91, 0xb1, 0xc1, 0xd1, 0xe1). No divisions. SUMMARY
 * 0x45e8 / 0xba50 type 2 (vendor reply queue, sent only when the queue is not empty). SUMMARY
 * 0x4528 type 3 (keyboard, period 125 ticks), see above. SUMMARY
 * 0xb73e type 3 pre-step when 0x803d0 == 1 (0x7b8a, 0xa3f4, 0xa6d8, 0xa952). SUMMARY */

/* 0xbc4e USB resume while suspended with wakeup armed (0x80663): 0x48fc, 0x51b0, 0x6476,
 * 0xa2c0/0xa2ce/0xa2da, 0xd400. 0x521e USB bus reset: 0xf02f52 = 4, 0x51d8, 0xd380. SUMMARY */

/* ---------------------------------------------------------------- button press and release */

/* 0x11636 button press callback (table +8 for most buttons). Per-button mode byte at
 * *(gp+0x49c) + 4b + 3: 0 direct, 1 alternate (combo / macro set), 2 choose by the modifier
 * flags 0x8200b / 0x82017 and latch the choice (not for the digital triggers 16 and 17). DONE */
void button_press(int b)
{
	if (g82068 != 1 || g82066) return;
	if (g80111 == 1) { g80008 = 1; goto tail; }          /* raise event 8 instead */
	u8 *m = *(u8 **)(gp + 0x49c) + b * 4;
	if (m[3] == 2) {
		if (!g8200b && !g82017) { if ((u8)(b - 16) >= 2) m[3] = 0; press_direct(b); }   /* 0x10ef4 */
		else                    { if ((u8)(b - 16) >= 2) m[3] = 1; press_alt(b); }      /* 0x1128c */
	} else if (m[3] == 1) press_alt(b);
	else if (m[3] == 0) press_direct(b);
tail:
	if ((u8)(b - 16) >= 2 && (s8)gp8(0x770 + b) == 1) trigger_action_on();             /* 0x7acc */
}

/* 0x11ddc button release callback. DONE */
void button_release(int b)
{
	if (g82068 != 1 || g82066) return;
	u32 bit = 1u << b;
	if (le32(&g82a03) & bit) *(u32 *)(gp + 0x48c) = 0x82860;     /* alternate profile while latched */
	u8 *m = *(u8 **)(gp + 0x49c) + b * 4;
	if (m[3] == 1) release_alt(b);                                /* 0x116be */
	else if (m[3] == 0) release_direct(b);                        /* 0x11a54 */
	if ((u8)(b - 16) >= 2) {
		if (!(g82084 & bit)) { m[2] = 0; m[3] = 2; }          /* back to "choose" once fully released */
		if ((s8)gp8(0x770 + b) == 1) trigger_action_off();    /* 0x7aec */
	}
	if (le32(&g82a03) & bit) {
		st32(&g82a03, le32(&g82a03) & ~bit);
		*(u32 *)(gp + 0x48c) = 0x82500;
	}
}

/* 0x11ec0 release every button 0-17 except 14 and 15. DONE */
void release_all(void) { for (int b = 0; b < 18; b++) if ((u8)(b - 14) >= 2) button_release(b); }

/* 0x10ef4 direct press. Profile entry *(gp+0x48c) + 22b: [0] type, then type-specific bytes. DONE
 * (type 5 helpers and keyboard 0xa6d8 SUMMARY) */
void press_direct(int b)
{
	u8 *e = *(u8 **)(gp + 0x48c) + b * 22;
	switch (e[0]) {
	case 1:                                       /* gamepad output, code e[1] (table 0x10f24) */
		switch (e[1]) {
		case 1:  gp16(0x506) |= 0x001; break;     /* A */
		case 2:  gp16(0x506) |= 0x002; break;     /* B */
		case 3:  gp16(0x506) |= 0x004; break;     /* X */
		case 4:  gp16(0x506) |= 0x008; break;     /* Y */
		case 5:  gp16(0x506) |= 0x010; break;     /* LB */
		case 6:  gp16(0x506) |= 0x020; break;     /* RB */
		case 7:  gp16(0x506) |= 0x100; break;     /* L3 */
		case 8:  gp16(0x506) |= 0x200; break;     /* R3 */
		case 9:  g8051e |= 1; break;              /* d-pad bits, mapped to the hat in 0x1464a */
		case 10: g8051e |= 2; break;
		case 11: g8051e |= 4; break;
		case 12: g8051e |= 8; break;
		case 13: g82062 = 1; break;               /* digital LT */
		case 14: g82063 = 1; break;               /* digital RT */
		case 17: gp16(0x506) |= 0x040; break;     /* View */
		case 18: gp16(0x506) |= 0x080; break;     /* Menu */
		case 19: gp16(0x506) |= 0x400; break;     /* Xbox */
		default: break;                           /* 15, 16: stick targets, nothing here */
		}
		usb_wake_on_input();                      /* 0x1125e -> 0xfe62 */
		break;
	case 2:                                       /* modifier or keyboard key, e[2] */
		if (e[2] == 0x8e)      { g8200b = 1; queue_modifier_event(); }   /* 0x75da */
		else if (e[2] == 0x8f) { g82017 = 1; queue_modifier_event(); }
		else keyboard_key(e[2], 0);                                     /* 0xa6d8 */
		break;
	case 5:                                       /* special function e[3], 40 entries (table 0x11060):
		 * helpers 0x78ac, 0x78d2, 0x7948, 0x7866, 0x77ce, 0x7812, 0x7a14, 0x7a24, 0x7680, 0x76a0, 0x7690,
		 * 0x76b0, 0x76d0, 0x7746, 0x778a, 0x7714, 0x7736, 0x7660, 0x7918, 0x754a, 0x75b6, 0x7592, 0xbb3e(8..12),
		 * 0x756e, 0x75fe, 0x7622, 0x7a84, 0x75da, 0x7636, 0x7b0c, 0x7b30; codes 20, 24, 36, 37: nothing */
		special_function(e[3]);
		break;
	case 3:                                       /* mouse button e[4]: 1 -> left, 2 -> right, 3 -> middle
		                                             (gp+0x521 bits 1, 2, 4), 4 / 5 -> wheel +1 / -1 (gp+0x518) */
		mouse_button(e[4]);
		g82002 = 1;                               /* raise event 2 (empty handler) */
		usb_wake_on_input();
		break;
	case 4:                                       /* key sequence: e[5] keys from e[6..] via 0xa6d8 */
		for (int i = 0; i < e[5]; i++) keyboard_key(e[6 + i], 0);
		break;
	}
}

/* 0x1128c press_alt: press_direct on the second mapping of the entry (bytes 11-21: type at +0xb,
 * gamepad code at +0xc). The 19 gamepad cases (table 0x112c0) set exactly the same bits as
 * press_direct (checked case by case). DONE for type 1, other types SUMMARY (same shape as above).
 * 0x11a54 release_direct (table 0x11a84) and 0x116be release_alt (table 0x116f0): the same 19 cases
 * clearing the bits instead (masks ~0x001 ... ~0x400, d-pad 0xfe/0xfd/0xfb/0xf7, 0x82062 / 0x82063 = 0),
 * codes 15 and 16 only run usb_wake_on_input. DONE for type 1, other types SUMMARY.
 * Note: release_direct reads the primary mapping, release_alt the second one, so a button pressed
 * through one mapping is released through the same one only while its mode byte (m[3]) is unchanged. */

/* 0x11edc turbo toggle: phase = ++m[2] % (rate * 5) (one hardware division); phase 0 -> press,
 * phase 3 -> release; m[2] wraps through 0xff % (rate * 5). Runs every 10 ms per held turbo button. DONE */
void turbo_toggle(u8 rate, int b)
{
	u8 *m = *(u8 **)(gp + 0x49c) + b * 4;
	u8 period = rate * 5;
	u8 phase = ++m[2] % period;
	if (phase == 0) button_press(b);
	else if (phase == 3) button_release(b);
	if (m[2] == 0xff) m[2] = 0xff % period;
}

/* 0x16cf4 breathing curve for step 0..0xbb: rising 0..63 (4 x step), plateau 64..93 (255),
 * falling 94..157 (0x277 - 4 x step), then 0; returns 255 - value. DONE */
u8 breathe_curve(u8 step)
{
	u16 v;
	if (step < 0x40) v = step * 4;
	else if ((u8)(step - 0x40) < 0x1e) v = 0xff;
	else if ((u8)(step - 0x5e) < 0x40) v = (u16)(0x277 - step * 4);
	else v = 0;                                   /* via the (step + 0x62) < 0x1e test */
	return (u8)(0xff - v);
}

/* ---------------------------------------------------------------- EC link (I2C slave) */

/* 0xad1a I2C slave service from event 3. Status register 0xf01c0b (pointer at 0x19b70),
 * data register 0xf01c09 (pointer at 0x19b68), interrupts off for the whole transfer. DONE (0xaca0 SUMMARY)
 * Frame: header 0xa0 (write) or 0xa1 (read), command, length, data[length].
 * State 0x80100: 0 wait header, 1 command -> 0x80101, 2 length -> 0x80102 (0 becomes 1), 3 data. */
void i2c_command_parser(void)
{
	irq_off();                                       /* 0x91a0 */
	g80100 = 0;
	REG8(0xf01c0b) = 0x24;
	timeout_start(0x1a);                             /* 0xa2c0: 0x8017c = 0x1a * 34 polls */
	int is_read = 0;
	for (;;) {
		if (timeout_expired()) { slave_reset(0); break; }          /* 0xa2da -> 0x9c5a */
		u8 st;
		do {
			if (timeout_expired()) goto store;                     /* r8 keeps the last status */
			st = REG8(0xf01c0b);
		} while (!(st & 0x26));
		if (st & 0x24) REG8(0xf01c5e) &= ~1;
	store:
		REG8(0xf01c0b) = st;                         /* acknowledge */
		if (st & 4) { g80100 = 0xff; break; }        /* stop condition */
		if (st & 2) {                                /* byte received / requested */
			u8 d = 0;
			if (st & 8) is_read = 1;                 /* master reads; d keeps the previous byte */
			else { (void)REG8(0xf01c09); d = REG8(0xf01c09); }   /* the data register is read twice */
			switch (g80100) {
			case 0: if (d == 0xa0 || d == 0xa1) g80100 = 1; break;
			case 1: g80101 = d; g80100 = 2; break;
			case 2: g80102 = d ? d : 1; g80103 = 0; g80100 = 3; break;
			case 3:
				if (g80103 < g80102) {
					if (is_read) i2c_reply((u8 *)0x19b68);   /* 0xaca0, reply byte for command 0x80101 */
					else ec_command(d);                      /* 0x80d0, table 0x80f4 */
					g80103++;
				} else g80100 = 0xff;
				break;
			}
		}
		if (!(st & 0x20)) continue;                  /* keep going until the end of the transfer */
		g80100 = 0;
		break;
	}
	timeout_stop();                                  /* 0xa2ce */
	irq_on();                                        /* 0x9180 */
}

/* ---------------------------------------------------------------- power states (EC command 1) */

/* 0x8484 every 10 ms: in state 5 with a pending power-off request (0x80112 == 1) clear it, queue
 * status 0xd1 for the EC (0x843e: 4-entry reply queue 0x8015a, count 0x80160) and power the sticks
 * down (0x8ebc). DONE */
void power_off_request(void)
{
	if (g8010e == 5 && g80112 == 1) { g80112 = 0; status_reply(0xd1); stick_power_down(); }
}

/* 0x84b0 transition code 0x80110 from the old state 0x8010f to the requested state 0x8010e. DONE
 * old 0:    5 -> 0x05, 3 -> 0x03, 0xd3 -> 0x04, 0xc3 -> 0xc3
 * old 5:    0 -> 0x50, 3 -> 0x53, 0xd3 -> 0x54
 * old 3:    0 -> 0x30, 5 -> 0x35, 0xd3 -> 0x34
 * old 0xd3: 0 -> 0x40, 5 -> 0x45, 3 -> 0x43
 * old 0xc3: 0 -> 0x3c          (any other pair leaves 0x80110 unchanged) */
void power_transition_code(void);

/* 0x864a run the transition. lights(n) = 0x1819e(n), status = 0x8b5e(0xd0, 0). DONE (callees SUMMARY) */
void power_transition(void)
{
	switch (g80110) {
	case 0x05: status(0xd0); lights(2); g80a07 = 0; break;                          /* 0x8558 */
	case 0x03: lights(3); sub_6afc(); sub_879c(); sub_87a0(); g80a07 = 0; sub_9872(); break;   /* 0x8576 */
	case 0xc3: lights(3); sub_6afc(); sub_187f2(); sub_879c(); sub_87a0(); g80a07 = 0; sub_9872(); break; /* 0x859a */
	case 0x04: g80111 = 1; lights(3); break;                                        /* 0x85c2 */
	case 0x50: lights(1); stick_power_up(); break;                                  /* 0x85d6 -> 0x8e76 */
	case 0x3c: sub_6afe(); sub_18810(); lights(4); stick_power_up(); break;         /* 0x8600 */
	case 0x30: sub_6afe(); lights(4); break;                                        /* 0x85f2: no stick power-up */
	case 0x40: lights(4); break;                                                    /* 0x8630: no stick power-up */
	case 0x35: case 0x45: status(0xd0); break;                                      /* 0x8622, 0x863c */
	case 0x53: case 0x54: case 0x34: g80111 = 1; break;                             /* 0x86b8 */
	default: break;                                                                 /* 0x43 and others */
	}
}
/* Consequence: the sticks are powered up (and the 300-tick input start-up countdown armed) only on
 * 5 -> 0 and 0xc3 -> 0. */
