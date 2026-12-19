/*
 * RC74XA controller MCU firmware v322 (FGA80101.RC74XA.322), bank A.
 * Event 6 callees, part 3 (batch 11): turbo, the 100 ms cycle helper, back button hold actions and the
 * light colour helpers. Conventions: decomp/CONVENTIONS.md.
 * Light buffers: 0x81300 / 0x81400 / 0x81500 = per-LED colour bytes (8 LEDs, index 0..7), sent by
 * 0x18b6e / 0x18bba into 0x81b00 (LEDs 0-3) and 0x81c00 (LEDs 4-7), 3 bytes per LED.
 */

/* 0x11f22 one turbo button (from 0x11f48 turbo_10ms). Mode entry *(gp+0x49c) + 4b: [0] rate A, [1] rate B,
 * [3] mode. Note: the rate goes in r0 and the button in r1, so the call is turbo_toggle(rate, b);
 * per_tick.c shows turbo_toggle(b) in its copy of this routine. DONE */
void turbo_one(int b, u32 held, u32 bit)
{
	if (!(held & bit))
		return;
	u8 *m = *(u8 **)(gp + 0x49c) + b * 4;
	u8 rate;
	if (m[3] == 1)
		rate = m[1];
	else if (m[3] == 0)
		rate = m[0];
	else
		return;
	if (rate)
		turbo_toggle(rate, b);                   /* 0x11edc */
}

/* 0x12d32 100 ms cycle step, called from 0x7182 with limit = g8205c; the caller increments the
 * count g8205b afterwards. Count 0: start the outputs for ids 0xb0 and 0xb2 (meaning of the ids unknown),
 * selected by g8201b and g82075. Count above limit: stop both and reset. The callees are in batch 10
 * (see 10-ev6-input-timers-2). DONE */
void cycle_100ms_step(u8 limit)
{
	if (g8205b == 0) {
		if (g8201b == 0) {
			sub_10d3e(0xb0, 0x60);
			sub_10d3e(0xb2, 0x60);
			return;
		}
		switch (g82075) {
		case 1: sub_10dac(0xb0, g82088, 5); break;
		case 2: sub_10dac(0xb2, 0x32, 5); break;
		case 3: sub_10dac(0xb0, 0x60, 5); sub_10dac(0xb2, 0x60, 5); break;
		}
		return;
	}
	if (g8205b < limit)                          /* unsigned */
		return;
	sub_efdc(0xb0, 0);
	g8206f = 1;
	g8206d = 0;
	sub_efdc(0xb2, 0);
	g82070 = 1;
	g8206e = 0;
	g8205b = 0;
	g8205a = 0;
}

/* 0x14bd8 back button hold action (from 0x14e7c after 500 ms hold), b = side 0 or 1 (0x14e7c passes r0 = 0
 * at 0x14ea2 and r0 = 1 at 0x14ec8). The type 4 branch compares b with 0x13, which can never match.
 * Entry = *(u32 *)(gp+0x490) + b * 18: [9] type, [0xb] action code (type 5),
 * [0xc] key count and [0xd..] key codes (type 4). Switch table 0x14c10, 40 halfword offsets for codes
 * 1..40 (code - 1 compared unsigned < 40). Callees 0x7xxx are in batch 09 (see 09-ev6-input-timers-1).
 * DONE */
void back_button_hold_action(u8 b)
{
	u8 *e = *(u8 **)(gp + 0x490) + b * 18;

	if (e[9] == 5) {
		switch (e[0xb]) {
		case 1:  sub_79de(); sub_79fa(); break;
		case 2:  sub_78ac(); sub_78c8(); break;
		case 3:  sub_78d2(); sub_78ee(); break;
		case 4:  sub_7948(); sub_7964(); break;
		case 5:  sub_7866(); sub_7882(); break;
		case 6:  sub_77ce(0); sub_77ce(1); break;
		case 7:  sub_7812(0); sub_7812(1); break;
		case 8:  sub_7a14(0); sub_7a14(1); break;
		case 9:  sub_7a24(0); sub_7a24(1); break;
		case 10: sub_7680(0); sub_7680(1); break;
		case 11: sub_76a0(0); sub_7680(1); break;   /* 0x14ce4 falls into the second half of case 10 */
		case 12: sub_7690(0); sub_7690(1); break;
		case 13: sub_76b0(0); sub_76b0(1); break;
		case 14: sub_76d0(); sub_76ec(); break;
		case 15: sub_7746(0); sub_7746(1); break;
		case 16: sub_778a(0); sub_778a(1); break;
		case 17: sub_7714(); sub_771e(); break;
		case 18: sub_7736(0); sub_7736(1); break;
		case 19: sub_7660(0); sub_7660(1); break;
		case 21: sub_7918(0); sub_7918(1); break;
		case 22: sub_754a(); sub_7554(); break;
		case 23: sub_75b6(); sub_75c0(); break;
		case 25: sub_7592(); sub_759c(); break;
		case 26: sub_bb3e(9, 0);   sub_bb3e(9, 1);   break;
		case 27: sub_bb3e(0xa, 0); sub_bb3e(0xa, 1); break;
		case 28: sub_bb3e(0xb, 0); sub_bb3e(0xb, 1); break;
		case 29: sub_bb3e(0xc, 0); sub_bb3e(0xc, 1); break;
		case 30: sub_756e(); sub_7578(); break;
		case 31: sub_75fe(); sub_7608(); break;
		case 32: sub_7622(); sub_762c(); break;
		case 33: sub_7a84(); sub_7a8e(); break;
		case 34: sub_75da(); sub_75e4(); break;
		case 35: sub_bb3e(8, 0);   sub_bb3e(8, 1);   break;
		case 39: sub_7b0c(); sub_7b16(); break;
		case 40: sub_7b30(); sub_7b3a(); break;
		default: break;                          /* 20, 24, 36, 37, 38 and codes outside 1..40 */
		}
		return;
	}
	if (e[9] != 4)
		return;
	if (e[0xc] == 0) {
		if (b == 0x13) g82009 = 0;
		else           g8200a = 0;
		return;
	}
	/* key sequence: all keys with arg 0 in order, then all with arg 1 in reverse order.
	 * e[0xc] is re-read on every pass of the first loop; the counters are signed bytes (seb33). */
	s8 i;
	for (i = 0; i < (s32)e[0xc]; i++)
		sub_a6d8(e[0xd + i], 0);
	for (s8 j = e[0xc] - 1; j >= 0; j--)
		sub_a6d8(e[0xd + j], 1);
}

/* 0x1664e true when the low nibble of the per-LED byte g80d00[i] equals v (lb, the mask
 * keeps bits 0-3). 0x1821c writes 0x0f to 0x80d00-0x80d04. DONE */
int led_mode_is(u32 i, u32 v)
{
	return ((&g80d00)[i] & 0xf) == v;
}

/* 0x16ac6 fill the three 16-byte arrays 0x81a00, 0x81a10, 0x81a20 with a, b, c (memset 0x3b88). DONE */
void light_fill_81a(u8 a, u8 b, u8 c)
{
	memset(&g81a00, a, 16);                      /* 0x3b88 (dst, byte, len) */
	memset(&g81a10, b, 16);
	memset(&g81a20, c, 16);
}

/* 0x16b14 store a colour for slot sel. sel 6: raw bytes to 0x81016 (b), 0x81026 (a), 0x81006 (c) and
 * scaled by g80107 / 100 (signed division, divsr) to 0x81a16, 0x81a26, 0x81a06. sel 0xff: scaled by
 * g80a14 >> 8 to 0x81b1f (a), 0x81b0f (b), 0x81aff (c). Other sel: nothing. DONE */
void light_colour_slot(u8 sel, u32 a, u32 b, u32 c)
{
	if (sel == 6) {
		g81016 = b; g81026 = a; g81006 = c;
		u8 m = g80107;
		g81a26 = (s32)(a * m) / 100;
		g81a16 = (s32)(b * m) / 100;
		g81a06 = (s32)(m * c) / 100;
		return;
	}
	if (sel == 0xff) {
		u8 br = g80a14;
		g81aff = (c * br) >> 8;
		g81b0f = (b * br) >> 8;
		g81b1f = (a * br) >> 8;
	}
}

/* 0x16b9e returns 0 unless sel == 0xff. For sel 0xff it returns one bit of g800e4 picked by
 * g80a2c: bit 0 set -> bit 0, else bit 1 set -> bit 6, else bit 2 set -> bit 4, none of bits 0-2 -> bit 2.
 * (The "bit 2 clear" exit at 0x16bf8 is unreachable: with bits 0-1 clear and bits 0-2 nonzero, bit 2 is set.)
 * DONE */
int light_enable_bit(u8 sel)
{
	u8 f = g80a2c;
	if (sel != 0xff)
		return 0;
	if (!(f & 7))  return (g800e4 >> 2) & 1;
	if (f & 1)     return g800e4 & 1;
	if (f & 2)     return (g800e4 >> 6) & 1;
	return (g800e4 >> 4) & 1;
}

/* 0x16d34 / 0x16d42 / 0x16d50 / 0x16d5e / 0x16e5c / 0x16e6a save and restore one byte for the three
 * effect channels (callers 0x17726, modes 1 and 2). DONE */
void fx0_save(void)    { g80a4e = g80a4d; }  /* 0x16d34 */
void fx0_restore(void) { g80a4d = g80a4e; }  /* 0x16d42 */
void fx1_save(void)    { g80a5d = g80a5c; }  /* 0x16d50 */
void fx1_restore(void) { g80a5c = g80a5d; }  /* 0x16d5e */
void fx2_save(void)    { g80ae4 = g80ae3; }  /* 0x16e5c */
void fx2_restore(void) { g80ae3 = g80ae4; }  /* 0x16e6a */

/* 0x16d6c HSV to RGB, integer form. In: h = g8079c, s = g8079d, v = g8079e. Out: g807a0, g807a1, g807a2.
 * region = h / 43 (unsigned), rem6 = (u8)((h - region * 43) * 6). Switch table 0x16dd4 (byte offsets
 * 06 10 1e 2c 36 for regions 0..4); region >= 5 (unsigned) takes the default. DONE */
void hsv_to_rgb(void)
{
	u8 h = g8079c, s = g8079d, v = g8079e;
	u32 region = h / 43;
	u8 rem6 = (u8)((h - region * 43) * 6);
	u32 p = ((u16)((0xff - s) * v)) >> 8;
	u32 q = ((u16)((0xff - ((s * rem6) >> 8)) * v)) >> 8;
	u32 t = ((u16)((0xff - (((u16)(s * (0xff - rem6))) >> 8)) * v)) >> 8;

	switch (region) {
	case 0:  g807a0 = v; g807a1 = t; g807a2 = p; break;
	case 1:  g807a0 = q; g807a1 = v; g807a2 = p; break;
	case 2:  g807a0 = p; g807a1 = v; g807a2 = t; break;
	case 3:  g807a0 = p; g807a1 = q; g807a2 = v; break;
	case 4:  g807a0 = t; g807a1 = p; g807a2 = v; break;
	default: g807a0 = v; g807a1 = p; g807a2 = q; break;
	}
}

/* 0x16e26 hue h to the effect colour 0x80a8d-0x80a8f, scaled by the global brightness g80a14. DONE */
void hue_to_fx_colour(u8 h)
{
	g8079c = h;
	hsv_to_rgb();                                /* 0x16d6c */
	u8 br = g80a14;
	g80a8f = (s32)(g807a2 * br) >> 8;
	g80a8e = (s32)(g807a1 * br) >> 8;
	g80a8d = (s32)(g807a0 * br) >> 8;
}

/* 0x16e78 scale one colour byte by the global brightness into le16(&g80a16). When bit 14 of le16(&g80a20)
 * is set, scale again by a byte from table 0x1c8dc[g80a30 + 8 * k], k = g82205 when g80a30 < 4 else g82206.
 * The table byte is loaded with lb (zero-extended). 0x00, 0xff and 0x80 are the only values in its first
 * 64 bytes, so the factor is 0, 255/256 or 1/2. The product is taken mod 0x10000 (zeh) before >> 8. DONE */
void light_level(u32 x)
{
	u32 r = (x * g80a14) >> 8;
	le16_store(&g80a16, r);
	if (!(le16(&g80a20) & 0x4000))
		return;
	u8 k = (g80a30 < 4) ? g82205 : g82206;
	u8 f = ((u8 *)0x1c8dc)[g80a30 + k * 8];
	r = ((u16)(r * f)) >> 8;
	le16_store(&g80a16, r);
}

/* 0x17230 set LED slot 0..3 (arg slot) to colour (c0, c1, c2) through light_level: 0x81300 + slot = c0,
 * 0x81400 + slot = c1, 0x81500 + slot = c2. Other slots: nothing. Arg row (r0) unused. DONE */
void led_set_slot(u8 row, u8 slot, u8 c0, u8 c1, u8 c2)
{
	if (slot > 3)
		return;
	light_level(c0); (&g81300)[slot] = (u8)le16(&g80a16);
	light_level(c1); (&g81400)[slot] = (u8)le16(&g80a16);
	light_level(c2); (&g81500)[slot] = (u8)le16(&g80a16);
}

/* 0x17316 for slot 0 also write the colour to 0x813ff, 0x814ff, 0x815ff (index 0xff of each buffer);
 * then, when light_enable_bit(0xff), pass everything on to 0x18d2c. DONE */
void led_set_slot_ext(u8 row, u8 slot, u8 c0, u8 c1, u8 c2)
{
	if (slot == 0) {
		light_level(c0); g813ff = (u8)le16(&g80a16);
		light_level(c1); g814ff = (u8)le16(&g80a16);
		light_level(c2); g815ff = (u8)le16(&g80a16);
	}
	if (light_enable_bit(0xff))                  /* 0x16b9e */
		led_set_and_send(row, slot, c0, c1, c2); /* 0x18d2c */
}

/* 0x17370 colour wave step for LEDs whose mode nibble is 3 (led_mode_is(i, 3)). Colour table 0x1c924:
 * 3 bytes per entry, index phase * 32 + g80a12 (phase 0..7, step g80a12 0..31). g80a13 = phase base,
 * g80a60 = pattern. Loop variables are kept in RAM: g80a35 (row) and g80a34 (column); the row loop only
 * runs for row 0 (it exits as soon as g80a35 != 0). g80a02 = row * 8 + column is the LED index; g80a61
 * holds the phase. Unsigned compares unless marked. DONE */
static const u8 *wave_colour(u32 idx) { return (const u8 *)0x1c924 + idx * 3; }

void colour_wave_step(void)
{
	u8 n, c, ph;
	const u8 *p;

	if (g80a60 == 1) {
		for (g80a35 = 0; g80a35 == 0; g80a35++)
			for (g80a34 = 0; (c = g80a34) < 8; g80a34++) {
				g80a02 = (u8)(g80a35 * 8 + c);
				if (led_mode_is(g80a02, 3)) {
					ph = (u8)(g80a13 + c - 1);
					if (ph >= 8) ph &= 7;
					g80a61 = ph;
					p = wave_colour(g80a61 * 32 + g80a12);
					led_set_slot(g80a35, g80a34, p[0], p[1], p[2]);       /* 0x17230 */
				}
				c = g80a34;                      /* re-read after the call */
				g80a02 = (u8)(g80a35 * 8 + c);
				if (led_mode_is(g80a02, 3)) {
					ph = (u8)(g80a13 + c - 1);
					if (ph >= 8) ph &= 7;
					g80a61 = ph;
					p = wave_colour(g80a61 * 32 + g80a12);
					led_set_slot_ext(g80a35, g80a34, p[0], p[1], p[2]);   /* 0x17316 */
				}
			}
		return;
	}
	if (g80a60 == 0) {
		for (g80a35 = 0; g80a35 == 0; g80a35++)
			for (g80a34 = 0; (c = g80a34) < 8; g80a34++) {
				for (int pass = 0; pass < 2; pass++) {   /* the code has the body twice, see below */
					c = g80a34;
					g80a02 = (u8)(g80a35 * 8 + c);
					if (!led_mode_is(g80a02, 3))
						continue;
					if (c == g80a13 - 1)                          /* 32-bit compare */
						g80a61 = 0;
					n = g80a13;
					if ((s32)g80a34 < (s32)(n - 1))
						g80a61 = g80a34 + 9 - n;
					n = g80a13;
					if (!((s32)g80a34 < (s32)n))
						g80a61 = g80a34 + 1 - n;
					p = wave_colour((u16)((7 - g80a61) * 32 + g80a12));
					if (pass == 0)
						led_set_slot(g80a35, g80a34, p[0], p[1], p[2]);       /* 0x174f6 */
					else
						led_set_slot_ext(g80a35, g80a34, p[0], p[1], p[2]);   /* 0x17578 */
				}
			}
		return;
	}
	/* other patterns: the row variable g80a35 (always 0 here) replaces the column in the phase
	 * computation, so every LED of the row gets the same table entry. Loop order is swapped:
	 * r7 = &g80a35, r9 = &g80a34. Only led_set_slot is called. */
	g80a35 = 0;
	if (g80a60 == 3) {
		for (; g80a35 == 0; g80a35++)
			for (g80a34 = 0; g80a34 < 8; g80a34++) {
				u8 row = g80a35;
				g80a02 = (u8)(row * 8 + g80a34);
				if (!led_mode_is(g80a02, 3))
					continue;
				if (row == g80a13 - 1)
					g80a61 = 0;
				n = g80a13;
				if ((s32)g80a35 < (s32)(n - 1))
					g80a61 = g80a35 + 9 - n;
				n = g80a13;
				if (!((s32)g80a35 < (s32)n))
					g80a61 = g80a35 + 1 - n;
				p = wave_colour((u16)((7 - g80a61) * 32 + g80a12));
				led_set_slot(g80a35, g80a34, p[0], p[1], p[2]);
			}
		return;
	}
	for (; g80a35 == 0; g80a35++)
		for (g80a34 = 0; g80a34 < 8; g80a34++) {
			u8 row = g80a35;
			g80a02 = (u8)(row * 8 + g80a34);
			if (!led_mode_is(g80a02, 3))
				continue;
			ph = (u8)(g80a13 + row - 1);
			if (ph >= 8) ph &= 7;
			g80a61 = ph;
			p = wave_colour(g80a61 * 32 + g80a12);
			led_set_slot(g80a35, g80a34, p[0], p[1], p[2]);
		}
}

/* 0x176c4 colour wave timing (from 0x17726). Runs when le32(&g80a24) % g80a62 == 0 (divr, unsigned;
 * the g80a62 == 0 case is not checked in this routine) and g80a63 != 0. g80a63 1..8 becomes the phase
 * base g80a13; above 8 the base restarts at 1 with step g80a12 = 0. After each wave step the step
 * g80a12 counts up; every 32 steps it wraps to 0 and the base g80a13 advances. g80a63 keeps the base. DONE */
void colour_wave_tick(void)
{
	if (le32(&g80a24) % g80a62 != 0)
		return;
	u8 base = g80a63;
	if (base == 0)
		return;
	if (base < 9) {
		g80a13 = base;
	} else {
		g80a13 = 1;
		g80a12 = 0;
	}
	colour_wave_step();                          /* 0x17370 */
	g80a12 = (u8)(g80a12 + 1);
	if ((g80a12 & 0x1f) == 0) {
		g80a12 = 0;
		g80a13++;
	}
	g80a63 = g80a13;
}

/* 0x1821c (arg 0 only, else return at once): default per-LED mode bytes and LED output clear.
 * g800e4 bit 3 clear -> le32(&g80d00) = 0x0f0f0f0f; bit 2 clear -> g80d04 = 0x0f;
 * lights off (g800e9 bit 1 clear) -> clear 12 bytes at 0x81b00 and 0x81c00. DONE */
void light_defaults(u8 arg)
{
	if (arg)
		return;
	if (!(g800e4 & 8))
		le32_store(&g80d00, 0x0f0f0f0f);
	if (!(g800e4 & 4))
		g80d04 = 0x0f;
	if (!(g800e9 & 2)) {
		memset(&g81b00, 0, 12);                  /* 0x3b88 */
		memset(&g81c00, 0, 12);
	}
}

/* 0x186f0: empty (called from 0xe36a). DONE */
void light_nop(void) { }

/* 0x187f2 copy g80a07 into bit 1 of g80115. DONE */
void light_flag_to_80115(void)
{
	if (g80a07) g80115 |= 2;
	else        g80115 &= ~2;
}

/* 0x18810 copy bit 1 of g80115 into g80a07 (0 or 1). DONE */
void light_flag_from_80115(void)
{
	g80a07 = (g80115 >> 1) & 1;
}

/* 0x18906 called by input_pass when the one-shot timer g820c0 expires (after 0xf01603 bit 7 is set).
 * Writes 1 to two registers of the SPI block at 0xf03a00 (IT83XX_SPI_BASE): 0xf03a10 (no name in the
 * header) and 0xf03a00 IT83XX_SPI_SPISGCR (bit 0 = SPISCEN). DONE */
void spi_block_enable(void)
{
	REG8(0xf03a10) = 1;
	REG8(0xf03a00) = 1;                          /* IT83XX_SPI_SPISGCR = SPISCEN */
}

/* 0x18afa set all 8 LED output triplets to (a, b, c): 0x81b00-0x81b0b and 0x81c00-0x81c0b. DONE */
void led_out_fill(u8 a, u8 b, u8 c)
{
	for (int i = 0; i < 12; i += 3) {
		(&g81b00)[i] = a; (&g81b00)[i + 1] = b; (&g81b00)[i + 2] = c;
		(&g81c00)[i] = a; (&g81c00)[i + 1] = b; (&g81c00)[i + 2] = c;
	}
}

/* 0x18b6e copy the 8 LED colours unscaled into the output triplets: LED i < 4 to 0x81b00 + 3i,
 * LED 4..7 to 0x81c00 + 3(i - 4) (address (u8)(0x81b00 + 3i - 12) + 0x81c00). Order g81300[i], g81400[i],
 * g81500[i]. (The inventory's 0x81cf7-0x81cf9 come from the -12 offset, not real targets.) DONE */
void led_out_copy(void)
{
	for (u32 i = 0; i < 8; i++) {
		u8 *o = (i < 4) ? &g81b00 + 3 * i : &g81c00 + (u8)(3 * i - 12);
		o[0] = (&g81300)[i];
		o[1] = (&g81400)[i];
		o[2] = (&g81500)[i];
	}
}

/* 0x18bba scaled copy for the g80a1f == 1 path of 0x18d2c: colours 0x81007 + i, 0x81017 + i,
 * 0x81027 + i times g80a14 / 255 (signed division) into the output triplets. LEDs 0-3 go to
 * 0x81b00 + 3i, LEDs 4-7 to 0x81c00 + (u8)(3i - 9) = 0x81c03, 0x81c06, 0x81c09, 0x81c0c. This is one
 * triplet further than 0x18b6e (offset -9 at 0x18c14 versus -12 at 0x18ba4), so 0x81c00-0x81c02 are not
 * written and 0x81c0c-0x81c0e are, beyond the 12 bytes cleared by 0x1821c / 0x18afa. Taken as read from
 * the listing; the effect on the LEDs is not verified. DONE */
void led_out_scaled(void)
{
	u8 br = g80a14;
	for (u32 i = 0; i < 8; i++) {
		u8 c0 = (s32)((&g81007)[i] * br) / 255;
		u8 c1 = (s32)((&g81017)[i] * br) / 255;
		u8 c2 = (s32)((&g81027)[i] * br) / 255;
		u8 *o = (i < 4) ? &g81b00 + 3 * i : &g81c00 + (u8)(3 * i - 9);
		o[0] = c0;
		o[1] = c1;
		o[2] = c2;
	}
}

/* 0x18d2c with lights on (g800e9 bit 1): LED idx = colour (c0, c1, c2) through light_level into
 * 0x81300 / 0x81400 / 0x81500, then output by 0x18bba when g80a1f == 1, else 0x18b6e.
 * Arg r0 unused. DONE */
void led_set_and_send(u8 unused, u8 idx, u8 c0, u8 c1, u8 c2)
{
	if (!(g800e9 & 2))
		return;
	light_level(c0); (&g81300)[idx] = (u8)le16(&g80a16);
	light_level(c1); (&g81400)[idx] = (u8)le16(&g80a16);
	light_level(c2); (&g81500)[idx] = (u8)le16(&g80a16);
	if (g80a1f == 1)
		led_out_scaled();                        /* 0x18bba */
	else
		led_out_copy();                          /* 0x18b6e */
}
