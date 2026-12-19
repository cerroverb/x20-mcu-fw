/*
 * RC74XA controller MCU firmware v322 (FGA80101.RC74XA.322), bank A.
 * Hand decompilation, batch 20-unreferenced-3: functions without callers in the Ghidra inventory, plus the
 * callees that only they reach. Listings: decomp/all/fn_<addr>.dis.
 * RAM: g8xxxx = byte at 0x8xxxx (gp = 0x80000). Peripherals 0xf01xxx / 0xf02xxx (IT83xx map).
 * Status per function: DONE = every instruction accounted for. Conventions: decomp/CONVENTIONS.md.
 *
 * How each one is reached. Checked for every address: the 32-bit little-endian word and (below 0x10000)
 * the 16-bit value anywhere in ana/keyA.bin, movi and sethi/ori/addi constants and jal/j/branch targets
 * in all/*.dis, and fall-through from the function before it.
 *   Roots, no reference of any kind found: 0xdee2, 0x10e26, 0x12872, 0x12a2a, 0x141b2. Each is
 *   preceded by a function that ends in pop25 or ret5, so none is a fall-through.
 *   Reached only from those roots: 0x12872 -> 0x125d2 -> 0x124ea, 0x12532, 0x12576 -> 0x12448,
 *   0x12872 -> 0x10ade, 0x141b2 -> 0x13848.
 * So the whole batch is unreachable by any static path found here. Inference: dead code (an older
 * light effect step, an older 3-point axis read with a response curve, and helpers).
 *
 * divr / divsr with Rt == Rs: the quotient is used (same reading as src/10-ev6-input-timers-2.c).
 * Several routines return a callee-saved register or a stack slot that they never set on one path; that
 * value is the caller's, written "callers_r6" / "uninit" below.
 */

/* ================================================================ light effect step */

/*
 * 0xdee2 light effect step with step counter g80a13 (idx, step). Root: no reference found.
 * It follows the effect request 2 starter 0xde92 (whose pop25 ends at 0xdee0), the same layout as
 * 0xd4d2 after 0xd48e and 0xda2c after 0xd9f0 (batch 19). Inference: an unused effect step routine.
 *
 * The "j 0xe000" in 0x4c4e (src/02-ec-link-i2c-1.c) is no entry point: 0xe000 is an instruction
 * boundary (after the 4-byte "movi r10, #0xff" at 0xdffc) in the middle of the case 0xe/0x14 loop
 * below, "mul33 r3, r0" with r0 = 0xc0 and r3 = g80a9d not yet set up on that path. There is no
 * push25 or ret between 0xdee2 and 0xe2e2 other than the function's own, so 0xdee2 is one function.
 * Why 0x4c4e jumps there is still not explained.
 *
 * curve_19eb8 = byte table 0x19eb8 (72-entry curve 0..127, src/10-ev6-input-timers-2.c). The loops
 * here index it with i = 0..0xa7, past its 72 entries into the data that follows (read as found).
 * led_set_81a_if_mode = 0x17bf4 (src/17). sub_17b2a: see 22-unreferenced-5. DONE
 */
void light_effect_step_dee2(u8 idx, u32 step)
{
	u32 i, k;
	g80a13 = step;
	int guard = (g800e4 & 0x20) && g80113 && g80140 != 1;          /* bmski33 #5 */

	switch (step) {                                                /* compares unsigned */
	case 0x0d: case 0x13:
		if (!guard) break;
		for (i = 0; i != 0xa8; i++)
			if (curve_19eb8[i]) {                                  /* lb, zero-extended */
				g80a35 = (u8)i >> 3; g80a34 = i & 7;               /* fexti33 #2 */
				led_set_81a_if_mode(2, (u8)i >> 3, i & 7, g80a9d, g80a9c, g80a9b);
			}
		break;
	case 0x0e: case 0x14:
		if (!guard) break;
		for (i = 0; i != 0xa8; i++)
			if (curve_19eb8[i]) {
				g80a35 = (u8)i >> 3; g80a34 = i & 7;
				led_set_81a_if_mode(2, (u8)i >> 3, i & 7, (u8)(g80a9d * 0xc0 / 0xff),
						    (u8)(g80a9c * 0xc0 / 0xff), (u8)(g80a9b * 0xc0 / 0xff));   /* divsr */
			}
		break;
	case 0x0f: case 0x15:
	case 0x10: case 0x16:                                          /* 0xe02e and 0xe0a8 are identical code */
		if (!guard) break;
		for (i = 0; i != 0xa8; i++)
			if (curve_19eb8[i]) {
				g80a35 = (u8)i >> 3; g80a34 = i & 7;
				led_set_81a_if_mode(2, (u8)i >> 3, i & 7, (u8)((g80a9d << 7) / 0xff),
						    (u8)((g80a9c << 7) / 0xff), (u8)((g80a9b << 7) / 0xff));   /* divsr */
			}
		break;
	case 0x11: case 0x17:
		if (!guard) break;
		for (i = 0; i != 0xa8; i++)
			if (curve_19eb8[i]) {
				g80a35 = (u8)i >> 3; g80a34 = i & 7;
				led_set_81a_if_mode(2, (u8)i >> 3, i & 7, 0, 0, 0);
			}
		break;
	default:
		if (step == 0x12 || (step >= 0x18 && step < 0x4a)) {
			if (!guard || step < 0x28) break;                      /* slti, unsigned */
			for (i = 0; i != 0xa8; i = (u8)(i + 1)) {
				g80a35 = i >> 3; g80a34 = i & 7;
				u8 t = curve_19eb8[i];                             /* lbi.bi over r10 */
				if (!((s32)t < (s32)g80a13 - 39)) continue;
				g80a2d = 10;
				for (k = 0; k < g80a2d; k = (u8)(k + 1)) {         /* g80a2d re-read each pass, unsigned */
					s32 d = (s32)g80a13 - 40 - t;
					if (!(d < (s32)g80a2d))
						sub_17b2a(2, g80a35, g80a34, 0, 0, 0);
					else if (d == (s32)k) {
						u8 c = curve_19eb8[k];
						sub_17b2a(2, g80a35, g80a34, (u8)(g80a9d * c / 0xff),
							  (u8)(g80a9c * c / 0xff), (u8)(c * g80a9b / 0xff));
					}
				}
			}
		}
		/* steps 0..0x0c and >= 0x4a: nothing here */
		break;
	}

	/* 0xe252, every step */
	if ((g800e4 & 0x10) && g80140 == 0) {                          /* bmski33 #4 */
		u8 t = curve_19eb8[g80a13];
		light_colour_slot(g80a13, (u8)(g80a9b * t / 0xff), (u8)(g80a9c * t / 0xff),
				  (u8)(t * g80a9d / 0xff));                        /* 0x16b14, only sel 6 / 0xff act */
	}
	u8 s = g80a13;
	REG8(0xf01808) = curve_19eb8[s];                               /* IT83XX_PWM_DCR6 */
	if (s < 0x49) {
		g80a13 = s + 1;
	} else {
		g80a13 = 0;
		g80a9e = 5;                                                /* step divider (src/10) */
		g80a10 = 2;
	}
	((u8 *)0x81f10)[idx] = g80a13;
}

/* ================================================================ rumble */

/*
 * 0x10e26 set both haptic drivers 0xb0 / 0xb2 from two levels (a, b). Root: no reference found.
 * g82015 / g82016 = rumble scale (set_rumble_scale 0xfbb8, init 0x64). haptic_set07 0xefdc and
 * haptic_cmd_10dac 0x10dac: src/10-ev6-input-timers-2.c. DONE
 */
void rumble_set_both(u32 a, u32 b)
{
	if (a == 0 && b == 0) {
		haptic_set07(0xb0, b);
		g8206f = 1; g82073 = b;
		haptic_set07(0xb2, b);
		g82070 = 1; g82074 = b;
		return;
	}
	u32 m = (a < b) ? b : a;                                       /* slt45, unsigned */
	g82005 = (u8)(g82015 * m / 100);                               /* divsr */
	g82006 = (u8)(m * g82016 / 100);
	haptic_cmd_10dac(0xb0, g82005, 5);
	haptic_cmd_10dac(0xb2, g82006, 5);
}

/* ================================================================ 3-point axis read with a response curve */

/*
 * Common to 0x124ea .. 0x125d2: curve_points = *(u32 *)(gp + 0x494), 4 x-bytes then 4 y-bytes per side
 * (same table as curve() 0x10740 in per_tick.c), side * 8. mode 1 = the side above the centre, mode 2
 * = below it (from the caller 0x12872). Points are read with lbi / lb (zero-extended).
 */

/* 0x124ea x positions of the 4 curve points. Called only by 0x125d2. DONE */
void curve_x_points(u16 *out, u32 base, u32 span, u32 side, u32 mode)
{
	const u8 *pt = curve_points + side * 8;
	for (int i = 0; i != 4; i++)                                   /* any mode other than 1 divides by -100 */
		out[i] = pt[i] * span / (mode == 1 ? 100 : -100) + base;   /* divsr, sh */
}

/* 0x12532 y values of the 4 curve points, centred on 0x80. Called only by 0x125d2. DONE */
void curve_y_points(u16 *out, u32 side, u32 mode)
{
	const u8 *pt = curve_points + side * 8 + 4;
	for (int i = 0; i != 4; i++)                                   /* loop ends at curve_points + side * 8 + 8 */
		out[i] = (pt[i] << 7) / (mode == 1 ? 100 : -100) + 0x80;   /* divsr, shi.bi */
}

/*
 * 0x12448 one y value after the floor rule: x, y = this point, xp, yp = previous point (yp already
 * adjusted), floor = g820f1 / g820f2 from 0x125d2. Called only by 0x12576. DONE
 */
u32 curve_point_floor(u32 x, u32 y, u32 xp, u32 yp, u32 floor, u32 mode)
{
	s16 a, b;
	s32 t = floor * (100 - x);                                     /* mul33 r4, r6 */
	if (mode == 1) {
		a = (s16)(yp + (100 - xp) * floor / 100);
		if (!(a < 0x100)) a = 0xff;                                /* sltsi, signed */
		b = (s16)(y + t / 100);
		if (!(b < 0x100)) b = 0xff;
		if (a < b) return y;                                       /* slts45 */
		return (u16)(a + t / -100);
	}
	if (mode == 2) {
		a = (s16)(yp + (100 - xp) * floor / -100);
		if (a < 0) a = 0;
		b = (s16)(y + t / -100);
		if (b < 0) b = 0;
		if (b < a) return y;
		return (u16)(a + t / 100);
	}
	return y;
}

/* 0x12576 apply curve_point_floor to the 4 y values in place. Called only by 0x125d2. DONE */
void curve_points_floor(u16 *ys, u32 side, u32 floor, u32 mode)
{
	const u8 *pt = curve_points + side * 8;
	ys[0] = curve_point_floor(pt[0], ys[0], 0, 0x80, floor, mode);
	ys[1] = curve_point_floor(pt[1], ys[1], pt[0], ys[0], floor, mode);
	ys[2] = curve_point_floor(pt[2], ys[2], pt[1], ys[1], floor, mode);
	ys[3] = curve_point_floor(pt[3], ys[3], pt[2], ys[2], floor, mode);
}

/*
 * 0x125d2 piecewise-linear map of v through the 4 curve points between lo and hi. Called only by 0x12872
 * (mode 1 at 0x129b8, mode 2 at 0x129e8). Positions compare unsigned (slt45, values u16), results are s16
 * and clamp signed. Each segment step q = (u16)dx / (u16)dy (divr), 0 divisors and 0 steps become 1, then
 * (v - x) / q signed (divsr). Mode 1 uses cmovz with mode (= 1) for the 0 divisor. DONE
 */
static s16 seg_up(u32 v, u16 x0, u16 x1, u16 y0, u16 y1)
{
	u16 d = y1 - y0; if (!d) d = 1;
	u32 q = (u16)(x1 - x0) / d; if (!q) q = 1;
	s16 r = (s16)((s32)(v - x0) / (s32)q + y0);
	if ((s16)y1 < r) return (s16)y1;
	if (r < (s16)y0) return (s16)y0;
	return r;
}
static s16 seg_down(u32 v, u16 x0, u16 x1, u16 y0, u16 y1)  /* x0 > x1, y0 > y1 */
{
	u16 d = y0 - y1; if (!d) d = 1;
	u32 q = (u16)(x0 - x1) / d; if (!q) q = 1;
	s16 r = (s16)(y0 - (s32)(x0 - v) / (s32)q);
	if (r < (s16)y1) return (s16)y1;
	if ((s16)y0 < r) return (s16)y0;
	return r;
}
u32 curve_interpolate(u32 v, u32 lo, u32 hi, u32 span, u32 side, u32 mode)
{
	u16 xs[4], ys[4];                                              /* sp+8, sp+0x10 */
	u32 floor;                                                     /* sp+0 */
	if (side == 0) floor = g820f1;
	else if (side == 1) floor = g820f2;
	/* other side: floor = uninit (stack slot not written) */
	s16 r;

	if (mode == 1) {
		curve_x_points(xs, lo, span, side, mode);
		curve_y_points(ys, side, mode);
		curve_points_floor(ys, side, floor, mode);
		if (xs[3] < v) {
			u16 d = 0xff - ys[3]; if (!d) d = mode;
			u32 q = (u16)(hi - xs[3]) / d; if (!q) q = 1;
			r = (s16)((s32)(v - xs[3]) / (s32)q + ys[3]);
			if (!(r < 0x100)) return 0xff;
			return (r < (s16)ys[3]) ? (s16)ys[3] : r;
		}
		if (xs[2] < v) return seg_up(v, xs[2], xs[3], ys[2], ys[3]);
		if (xs[1] < v) return seg_up(v, xs[1], xs[2], ys[1], ys[2]);
		if (xs[0] < v) return seg_up(v, xs[0], xs[1], ys[0], ys[1]);
		if (lo < v) {
			u16 d = ys[0] - 0x80; if (!d) d = mode;
			u32 q = (u16)(xs[0] - lo) / d; if (!q) q = 1;
			r = (s16)((s32)(v - lo) / (s32)q + 0x80);
			if ((s16)ys[0] < r) return (s16)ys[0];
			if (r < 0x80) return 0x80;
			return r;
		}
		return callers_r6;
	}
	if (mode == 2) {
		curve_x_points(xs, hi, span, side, mode);                  /* xs descending from hi */
		curve_y_points(ys, side, mode);
		curve_points_floor(ys, side, floor, mode);
		if (v < xs[3]) {
			u32 d0 = (u16)(xs[3] - lo);
			if (ys[3] == 0) ys[3] = 1;                             /* written back to sp+0x16 */
			u32 q = d0 / ys[3]; if (!q) q = 1;
			r = (s16)(ys[3] - (s32)(xs[3] - v) / (s32)q);
			if (r < 0) return 0;
			return ((s16)ys[3] < r) ? (s16)ys[3] : r;
		}
		if (v < xs[2]) return seg_down(v, xs[2], xs[3], ys[2], ys[3]);
		if (v < xs[1]) return seg_down(v, xs[1], xs[2], ys[1], ys[2]);
		if (v < xs[0]) return seg_down(v, xs[0], xs[1], ys[0], ys[1]);
		if (v < hi) {
			u16 d = 0x80 - ys[0]; if (!d) d = 1;
			u32 q = (u16)(hi - xs[0]) / d; if (!q) q = 1;
			r = (s16)(0x80 - (s32)(hi - v) / (s32)q);
			if (r < (s16)ys[0]) return (s16)ys[0];
			if (r < 0x81) return r;
			return 0x80;
		}
		return callers_r6;
	}
	return callers_r6;
}

/*
 * 0x10ade add (mode 1) or subtract (mode 2) an offset that fades from amount to 0 across the span:
 * p = (u8)((v - lo) * 100 / span) (mode 2: (lo - v)), t = (u8)(amount + p * amount / -100).
 * Called only by 0x12872 (mode 1). Another mode returns callers_r6 (r6 not set). DONE
 */
s16 axis_offset_fade(u32 v, u32 lo, u32 span, u32 amount, u32 base, u32 mode)
{
	s16 r;
	if (mode == 1) {
		u8 p = (v - lo) * 100 / span;                              /* divsr */
		u8 t = amount + p * amount / -100;
		r = (s16)(base + t);
		if (!(r < 0x100)) r = 0xff;                                /* sltsi */
		return r;
	}
	if (mode == 2) {
		u8 p = (lo - v) * 100 / span;
		u8 t = amount + p * amount / -100;
		r = (s16)(base - t);
		if (r < 0) r = 0;
		return r;
	}
	return callers_r6;
}

/*
 * 0x12872 one analog axis from a 3-point calibration (low L, centre C, high X), 0 .. 0x80 (centre) .. 0xff.
 * Root: no reference found. Same ADC ring and mean as trigger_read 0x1095c (per_tick.c), then the
 * response curve 0x125d2 on each side of the centre. Inference: an older or unused stick axis read
 * (the per-tick stick path is 0x104e2 / 0x107aa). Arguments: r0-r5, then stack args at sp+0x28..0x40
 * (after push25 r10, #8). Units of the 0..100 arguments unknown (they act as percentages). DONE
 */
u8 axis_read_3point(s16 *ring, const u8 *ring_copy, const u8 *l_hi, const u8 *l_lo, const u8 *x_hi,
		    const u8 *x_lo, const u8 *c_hi, const u8 *c_lo, u8 centre_dz, u8 end_dz, u8 amount,
		    u8 channel, u8 side)
{
	ring[g82000] = adc_read(0) & 0xff0f;                           /* 0x15b4c, and with -241 */
	spi_wait();                                                    /* 0x15a46 */
	u32 sum = 0;
	for (int i = 0; i != 16; i++)
		sum += (ring_copy[i * 2] << 8) + ring_copy[i * 2 + 1];     /* lb / lbi333, both zero-extended */
	g8203f = (sum >> 12) & 0xf;
	g82040 = sum >> 4;
	if (g82041 == 1) {
		((u8 *)0x82101)[channel * 2] = g8203f;
		((u8 *)0x82102)[channel * 2] = g82040;
	}
	if (*c_hi == 0)
		return g8203f;                                             /* 0x12a28, returned without zeb */

	u16 mean = (g8203f << 8) + g82040;
	u16 X = (*x_hi << 8) + *x_lo;
	u16 L = (*l_hi << 8) + *l_lo;
	s32 full = X - L;
	s32 dz = (100 - end_dz) * full / 200;                          /* divsr */
	if (!((s32)(L + (u16)dz) < (s32)mean)) return 0;               /* slts45 */
	if (!((s32)mean < (s32)(X - (u16)dz))) return 0xff;
	u16 C = (*c_hi << 8) + *c_lo;
	u16 h = (centre_dz * full / 100 + 0x204) / 2;                  /* divsr twice */

	if (!((s32)mean < (s32)(C - h))) {
		if (!((s32)(h + C) < (s32)mean)) return 0x80;              /* inside the centre zone */
		u16 lo = C + h, hi = X - (u16)dz, span = hi - lo;
		u32 r = curve_interpolate(mean, lo, hi, span, side, 1);
		return (u8)axis_offset_fade(mean, lo, span, amount, r, 1);
	}
	u16 lo = L + (u16)dz, hi = C - h, span = hi - lo;
	u32 r = curve_interpolate(mean, lo, hi, span, side, 2);
	/* inline fade like axis_offset_fade mode 2, but the factor is full (X - L) where 0x10ade uses 100
	 * (r6 still holds X - L here). Read as written. */
	u8 p = full * (s32)(hi - mean) / span;                         /* divsr by the u16 span */
	u8 t = p * amount / -100 + amount;
	s16 out = (s16)(r - t);
	if (out < 0) out = 0;
	return (u8)out;
}

/* ================================================================ small handlers */

/*
 * 0x12a2a op 0: trigger_action_on 0x7acc, op 1: trigger_action_off 0x7aec, else nothing. The first
 * argument is not used. Root: no reference found. DONE
 */
void trigger_action_by_op(u32 unused, u32 op)
{
	if (op == 0) trigger_action_on();
	else if (op == 1) trigger_action_off();
}

/*
 * 0x13848 per-axis "moved away from centre" latch. n 0 / 1 = axis pair A (flags g8208c / g8208b,
 * values g8208f / g8208d, last w at g82097 / g82099), n 4 / 5 = pair B (flags g82092 / g82091, values
 * g82095 / g82093, last w at g8209b / g8209d). Moved = v outside centre +- 0x102 (signed). Returns the
 * latched value of that axis while either flag of the pair is set, else 0x1388. Other n: returns n.
 * Called only by 0x141b2. push25 / pop25 only on the n == 0 path. DONE
 */
u32 axis_move_latch(u32 n, u32 v, u32 centre, u32 w)
{
	int moved = ((s32)(centre + 0x102) < (s32)v) || ((s32)v < (s32)(centre - 0x102));
	switch (n) {
	case 0:
		st16(&g82097, w);
		if (g8208c == 1) { if (!moved) g8208c = 0; }
		else if (moved) {
			if (g8208c == 0 && g8208b == 0) { st16(&g8208f, v); st16(&g8208d, le16(&g82099)); }
			g8208c = 1;
		}
		return (g8208c || g8208b) ? le16(&g8208f) : 0x1388;
	case 1:
		st16(&g82099, w);
		if (g8208b == 1) { if (!moved) g8208b = 0; }
		else if (moved) {
			if (g8208c == 0 && g8208b == 0) { st16(&g8208d, v); st16(&g8208f, le16(&g82097)); }
			g8208b = 1;
		}
		return (g8208c || g8208b) ? le16(&g8208d) : 0x1388;
	case 4:
		st16(&g8209b, w);
		if (g82092 == 1) { if (!moved) g82092 = 0; }
		else if (moved) {
			if (g82092 == 0 && g82091 == 0) { st16(&g82095, v); st16(&g82093, le16(&g8209d)); }
			g82092 = 1;
		}
		return (g82092 || g82091) ? le16(&g82095) : 0x1388;
	case 5:
		st16(&g8209d, w);
		if (g82091 == 1) { if (!moved) g82091 = 0; }
		else if (moved) {
			if (g82092 == 0 && g82091 == 0) { st16(&g82093, v); st16(&g82095, le16(&g8209b)); }
			g82091 = 1;
		}
		return (g82092 || g82091) ? le16(&g82093) : 0x1388;
	}
	return n;
}

/*
 * 0x141b2 axis move latch through the stick map. n 0 / 1: select_stick_map(4) (0x13b0c, left map);
 * n 4 / 5: select_stick_map(8) (right map). When g820f1 (n 4 / 5: g820f2) is nonzero or the map byte
 * +0xa (n 4 / 5: +0x19) is 6 (mouse, per_tick.c 0x13da4): *p += 0x102 and the result is centre;
 * else the result is axis_move_latch(n, v, centre, w). Then *(gp + 0x498) = 0x826a2 again.
 * Other n: returns the uninit stack slot sp+0. Root: no reference found. DONE
 */
u32 stick_axis_move_check(u32 n, u32 v, u32 centre, u32 w, u16 *p)
{
	u32 r;
	u8 **map = (u8 **)(gp + 0x498);                                /* fp */
	if (n < 2) {
		select_stick_map(4);
		if (g820f1 != 0 || (*map)[0xa] == 6) { *p += 0x102; r = centre; }
		else r = axis_move_latch(n, v, centre, w);
		*map = (u8 *)0x826a2;
	} else if (n - 4 < 2) {
		select_stick_map(8);
		if (g820f2 != 0 || (*map)[0x19] == 6) { *p += 0x102; r = centre; }
		else r = axis_move_latch(n, v, centre, w);
		*map = (u8 *)0x826a2;
	} else {
		r = uninit;
	}
	return r;
}
