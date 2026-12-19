/*
 * RC74XA controller MCU firmware v322 (FGA80101.RC74XA.322), bank A.
 * Hand decompilation, batch 22-unreferenced-5: functions with no static caller found by Ghidra, from the
 * all/fn_<addr>.dis listings. RAM: g8xxxx = byte at 0x8xxxx (gp = 0x80000). Peripherals 0xf01xxx / 0xf02xxx
 * (IT83xx map, ref/it83xx-registers.h). Status per function: DONE = every instruction accounted for.
 * Conventions: decomp/CONVENTIONS.md.
 *
 * How each function is reached. Checked for every address: 32-bit LE word and 16-bit value in ana/keyA.bin,
 * movi and sethi+addi/ori constants and jal/j/branch targets in all/*.dis, and fall-through from the code
 * before it. "Root" below means none of these found a reference. Gaps before 0x18064 (0x1801c), 0x1898a
 * (0x18916), 0x18a66 (0x18a3a, 0x18a5a) and 0x18eaa (0x18e9e) were disassembled (/tmp/b19/gap22_*.dis):
 * each ends in ret5, so nothing falls through into this batch. Every function that precedes one of the
 * roots ends in ret5 or pop25.
 *
 * Main finding: most of this batch is one unused LED-matrix library (inference: a leftover of an ITE
 * keyboard RGB template). It indexes 0xa8 (168) LEDs through a byte table whose pointer is le32(&g80480).
 * The only writer of g80480 is 0x18826 (a root), which stores 0x19688 there, and 0x19688 holds the string
 * "ITE Tech. Inc." (src/18-unreferenced-1.c 0x7efe has the same constant). Every reader of g80480 (0x16af8,
 * 0x16ec0, 0x17b88, 0x17c4e, 0x17d18) is a root or reached only from roots.
 *
 * Callee names: light_level 0x16e78, led_mode_is 0x1664e, led_out_copy 0x18b6e, led_out_scaled 0x18bba
 * (src/11-ev6-input-timers-3.c), breathe_curve 0x16cf4 (per_tick.c), memset 0x3b88 (src/03), effect
 * starters/ticks 0xd48e 0xd9f0 0xd9d4 (src/09), 0xde92 0xde76 0xe6b2 (src/10).
 */

/* ================================================================ LED matrix helpers (g80480 table) */

/* 0x16af8 true when LED index i has an entry in the table le32(&g80480): table[i] != 0xff (lb zero-extends,
 * "slt 0 < b - 255" is unsigned, so any b != 0xff gives 1). Called by 0x16c00, 0x16ec0, 0x171cc (all roots).
 * DONE */
int led_index_valid(u32 i)
{
	return (*(u8 **)&g80480)[i] != 0xff;
}

/* 0x16c00 group mask of the mode-7 LEDs and a random value for the selected LED. Root (the word 0x16c00 at
 * 0x110b3 is unaligned, inside switch table data at 0x110a0-0x110bf, coincidental).
 * r8 is reloaded by "sethi r8, #0x80" at 0x16c2a before the "addi rX, r8, #0xaa0 / #0xaa8 / #0xdb0", so those
 * are RAM 0x80aa0, 0x80aa8, 0x80db0 (not pc-relative). The local byte at sp+3 is 0 and never changed.
 * The groups are i >> 3 for i < 0xa8 (21 groups of 8); 21 is also the divisor below. DONE */
void led_group_mask_update(void)
{
	g80ab0 = 0;
	for (g80a02 = 0; g80a02 < 0xa8; g80a02++) {        /* unsigned, loop counter kept in RAM */
		u8 i = g80a02;
		g80ab1 = 0;
		g80a37 = i >> 3;
		g80a36 = i & 7;
		if (led_index_valid(i)) {                        /* 0x16af8 */
			if (led_mode_is(i, 7))                       /* 0x1664e */
				g80ab1 = 1 << g80a37;
			g80ab0 |= g80ab1;
		}
	}
	u8 sel = g80a03;
	g80ab1 = g80ab0;
	if (sel >= 0xa8 || !led_index_valid(sel))
		return;
	g80ab1 = (u8)(g80ab1 >> (sel >> 3));                 /* sra on a zero-extended byte */
	g80a37 = sel >> 3;
	if (!(g80ab1 & 1))
		return;
	(&g80aa0)[(u8)(sel >> 3)] = sel;
	(&g80aa8)[g80a37] = 1;
	if (g80ab7 == 1)
		(&g80db0)[g80a03] = rand31() % 21;               /* 0x18eaa, divsr remainder (rand31 >= 0) */
}

/* Shared body of 0x16ec0 / 0x17c4e / 0x17d18 for one table entry t != 0x80, != 0xff: both bytes of the pair
 * 2t at 0x81300, 0x81400, 0x81500 get the low byte of light_level(c). The address is (t + 0x40980) << 1. */
static void led_pair_set(u8 t, u32 c0, u32 c1, u32 c2)
{
	u8 *p = (u8 *)0x81300 + 2 * t;
	light_level(c0); p[0x000] = (u8)le16(&g80a16); p[0x001] = (u8)le16(&g80a16);   /* 0x16e78 */
	light_level(c1); p[0x100] = (u8)le16(&g80a16); p[0x101] = (u8)le16(&g80a16);
	light_level(c2); p[0x200] = (u8)le16(&g80a16); p[0x201] = (u8)le16(&g80a16);
}

/* 0x16ec0 set every valid LED (index 0..0xa7, counter g80a08 in RAM) whose mode nibble equals mode to
 * (c0, c1, c2). Table entry 0x80: only when le16(&g80a20) != 0, into g81a04 / g81a14 / g81a24. 0xff: skip.
 * Other t: led_pair_set. The table byte is read before the validity test. Root. DONE */
void led_set_all_if_mode(u32 mode, u32 c0, u32 c1, u32 c2)
{
	for (g80a08 = 0; g80a08 < 0xa8; g80a08++) {
		u8 i = g80a08;
		u8 t = (*(u8 **)&g80480)[i];                     /* lb, zero-extended */
		if (!led_index_valid(i) || !led_mode_is(i, mode))
			continue;
		if (t == 0x80) {
			if (le16(&g80a20) == 0)
				continue;
			light_level(c0); u8 a = g80a16;
			light_level(c1); u8 b = g80a16;
			light_level(c2);
			g81a04 = a; g81a14 = b; g81a24 = g80a16;
		} else if (t != 0xff) {
			led_pair_set(t, c0, c1, c2);
		}
	}
}

/* 0x17d18 as 0x16ec0 for one LED index idx (no validity test). Root. DONE */
void led_set_one_if_mode(u32 mode, u32 idx, u32 c0, u32 c1, u32 c2)
{
	u8 t = (*(u8 **)&g80480)[idx];
	if (!led_mode_is(idx, mode))
		return;
	if (t == 0x80) {
		if (le16(&g80a20) == 0)
			return;
		light_level(c0); u8 a = g80a16;
		light_level(c1); u8 b = g80a16;
		light_level(c2);
		g81a04 = a; g81a14 = b; g81a24 = g80a16;
	} else if (t != 0xff) {
		led_pair_set(t, c0, c1, c2);
	}
}

/* 0x17c4e as 0x17d18 for the 8 LEDs idx = (u8)((u8)(row * 8) + k), k = 0..7. In the t == 0x80 branch the
 * registers holding c0, c1, c2 are overwritten with the scaled results (r8, r10, sp+0), so a second 0x80
 * entry in the same row scales the already scaled colour again; led_pair_set always uses the original
 * arguments (sp+4, sp+8, sp+0xc). Root. DONE */
void led_set_row_if_mode(u32 mode, u8 row, u32 c0, u32 c1, u32 c2)
{
	u32 s0 = c0, s1 = c1, s2 = c2;
	for (u32 k = 0; k != 8; k++) {
		u8 idx = (u8)((u8)(row * 8) + k);
		u8 t = (*(u8 **)&g80480)[idx];
		if (!led_mode_is(idx, mode))
			continue;
		if (t == 0x80) {
			if (le16(&g80a20) == 0)
				continue;
			light_level(s0); s0 = g80a16;
			light_level(s1); s1 = g80a16;
			light_level(s2); s2 = g80a16;
			g81a04 = s0; g81a14 = s1; g81a24 = (u8)s2;
		} else if (t != 0xff) {
			led_pair_set(t, c0, c1, c2);
		}
	}
}

/* 0x17b88 LED (row, col): idx = (u8)(row * 8 + col), t = table[idx]. When the mode nibble matches and
 * t < 0x80 (seb33 + bltz), p = (u8)(2t + 1) and g81300[p] / g81400[p] / g81500[p] = light_level(c0/c1/c2).
 * Root. DONE */
void led_set_odd_if_mode(u32 mode, u8 row, u8 col, u32 c0, u32 c1, u32 c2)
{
	u8 idx = (u8)(row * 8 + col);
	u8 t = (*(u8 **)&g80480)[idx];
	if (!led_mode_is(idx, mode) || (s8)t < 0)
		return;
	u8 p = (u8)(t * 2 + 1);
	light_level(c0); (&g81300)[p] = (u8)le16(&g80a16);
	light_level(c1); (&g81400)[p] = (u8)le16(&g80a16);
	light_level(c2); (&g81500)[p] = (u8)le16(&g80a16);
}

/* 0x18826 point le32(&g80480) and le32(&g804a8) to 0x19688 ("ITE Tech. Inc."). g80127 is read and compared
 * with 1, 2, 3, but every branch (other values jump to the case-1 code) stores the same constant. The only
 * writer of g80480 in the image. Root. DONE */
void led_table_select(void)
{
	(void)g80127;
	le32_store(&g80480, 0x19688);
	le32_store(&g804a8, 0x19688);
}

/* 0x171cc reset the selected LED (g80a03) when its mode nibble is 0: g80a33 = sel >> 3, g80a32 = sel & 7;
 * when sel < 0xa8, valid, (g80d00[sel] & 0xf) == 0 (lb, fexti33 #3) and (u8)(g81800[sel] - 1) < 0xfa
 * (unsigned): g81950[sel] = 0 and slot write (g80a33, g80a32, 0, 0, 0). Root. DONE */
void led_selected_clear(void)
{
	u8 sel = g80a03;
	if (sel >= 0xa8)
		return;
	g80a33 = sel >> 3;
	g80a32 = sel & 7;
	if (!led_index_valid(sel))
		return;
	if (((&g80d00)[sel] & 0xf) != 0)
		return;
	if ((u8)((&g81800)[sel] - 1) >= 0xfa)
		return;
	(&g81950)[sel] = 0;
	led_81a_slot_set(g80a33, g80a32, 0, 0, 0);           /* 0x1714a */
}

/* 0x1714a write colour (c0, c1, c2) into column slot of g81a00 / g81a10 / g81a20. slot 0: through
 * light_level. slots 1, 2, 3: raw bytes; slot 3 then runs 0x18caa. Other slots: nothing. Arg a unused
 * (r0 is overwritten). Called by 0x171cc (root). DONE */
void led_81a_slot_set(u8 a, u8 slot, u32 c0, u32 c1, u32 c2)
{
	if (slot == 0) {
		light_level(c0); g81a00 = (u8)le16(&g80a16);
		light_level(c1); g81a10 = (u8)le16(&g80a16);
		light_level(c2); g81a20 = (u8)le16(&g80a16);
	} else if (slot == 1) {
		g81a01 = c0; g81a11 = c1; g81a21 = c2;
	} else if (slot == 2) {
		g81a02 = c0; g81a12 = c1; g81a22 = c2;
	} else if (slot == 3) {
		g81a03 = c0; g81a13 = c1; g81a23 = c2;
		led_81a_cols03_out();                            /* 0x18caa */
	}
}

/* 0x18caa with lights on (g800e9 bit 1): g81a00/g81a10/g81a20 = light_level(g81000/g81010/g81020) and
 * g81a03/g81a13/g81a23 = light_level(g81003/g81013/g81023), then led_out_scaled when g80a1f == 1, else
 * led_out_copy. Called by 0x1714a (from root 0x171cc). DONE */
void led_81a_cols03_out(void)
{
	if (!(g800e9 & 2))
		return;
	light_level(g81000); g81a00 = (u8)le16(&g80a16);
	light_level(g81010); g81a10 = (u8)le16(&g80a16);
	light_level(g81020); g81a20 = (u8)le16(&g80a16);
	light_level(g81003); g81a03 = (u8)le16(&g80a16);
	light_level(g81013); g81a13 = (u8)le16(&g80a16);
	light_level(g81023); g81a23 = (u8)le16(&g80a16);
	if (g80a1f == 1)
		led_out_scaled();                                /* 0x18bba */
	else
		led_out_copy();                                  /* 0x18b6e */
}

/* 0x18df8 same code as 0x18caa (the bytes differ only in the pc-relative jal offsets). Called by 0x17b2a
 * (from 0xdee2, batch 20). DONE */
void led_81a_cols03_out_2(void) { led_81a_cols03_out(); }

/* 0x17b2a set column col of g81a00 / g81a10 / g81a20 to light_level(c0/c1/c2) when the mode nibble of
 * (u8)(row * 8 + col) equals mode, then 0x18df8. Unlike led_set_81a_if_mode (0x17bf4) the row does not
 * offset the address and nothing is output when the mode differs. Called by 0xdee2 (batch 20). DONE */
void led_81a_col_set_if_mode(u32 mode, u8 row, u8 col, u32 c0, u32 c1, u32 c2)
{
	if (!led_mode_is((u8)(col + row * 8), mode))
		return;
	light_level(c0); (&g81a00)[col] = (u8)le16(&g80a16);
	light_level(c1); (&g81a10)[col] = (u8)le16(&g80a16);
	light_level(c2); (&g81a20)[col] = (u8)le16(&g80a16);
	led_81a_cols03_out_2();                              /* 0x18df8 */
}

/* 0x18b1e idx = (u8)(x + col + row * 8), b = g80a14 (global brightness): g81a20[idx] = (c0 * b) >> 8,
 * g81a10[idx] = (c1 * b) >> 8 (srai, signed shifts), g81a00[idx] = (c2 * b) >> 8 (srli); then
 * led_out_put3(row, (u8)(col * 3), (u8)c1', (u8)c0', (u8)c2') with the scaled values. Called by 0x151c8
 * (batch 21, root). DONE */
void led_81a_set_scaled(u32 x, u8 row, u32 col, s32 c0, s32 c1, u32 c2)
{
	u8 b = g80a14;
	u8 idx = (u8)(x + col + row * 8);
	s32 s0 = (c0 * b) >> 8;
	s32 s1 = (c1 * b) >> 8;
	u32 s2 = (c2 * b) >> 8;
	(&g81a20)[idx] = s0;
	(&g81a10)[idx] = s1;
	(&g81a00)[idx] = s2;
	led_out_put3(row, (u8)(col * 3), (u8)s1, (u8)s0, s2);   /* 0x18ad8 */
}

/* 0x18ad8 store one output triplet: bank 0 -> 0x81b00 + off, bank 1 -> 0x81c00 + off, other banks nothing.
 * p[0] = c, p[1] = b, p[2] = a. Called by 0x18b1e. DONE */
void led_out_put3(u32 bank, u32 off, u8 a, u8 b, u8 c)
{
	u8 *p;
	if (bank == 0)
		p = &g81b00;
	else if (bank == 1)
		p = &g81c00;
	else
		return;
	p += off;
	p[0] = c; p[1] = b; p[2] = a;
}

/* ================================================================ effect colours and sequencers */

/* 0x17dc2 breathing effect colour: f = breathe_curve(step); colour set g80a46/47/48 when g80a50 == 0, else
 * g80a49/4a/4b. For each colour k: v = (u16)(colour_k * f), stored to g80a18 / g80a1a / g80a1c, then
 * light_level(v >> 8) into g80a8c / g80a8b / g80a8a. Root. DONE */
void breathe_fx_colour(u8 step)
{
	u8 f = breathe_curve(step);                         /* 0x16cf4 */
	const u8 *c = (g80a50 == 0) ? &g80a46 : &g80a49;
	u16 v;
	v = c[0] * f; le16_store(&g80a18, v); light_level(v >> 8); g80a8c = (u8)le16(&g80a16);
	v = c[1] * f; le16_store(&g80a1a, v); light_level(v >> 8); g80a8b = (u8)le16(&g80a16);
	v = c[2] * f; le16_store(&g80a1c, v); light_level(v >> 8); g80a8a = (u8)le16(&g80a16);
}

/* 0x17e62 pulse effect colour: f = table 0x1cc90[step] (lb, the pulse curve of src/17 0x17aa8); for
 * g80ae0 / g80ae1 / g80ae2: v = colour * f (no zeh, at most 255 * 255), low 16 bits to g80a18 / g80a1a /
 * g80a1c, light_level(v >> 8) into g80ac5 / g80ac4 / g80ac3. Root. DONE */
void pulse_fx_colour(u8 step)
{
	u32 f = ((u8 *)0x1cc90)[step];
	u32 v;
	v = f * g80ae0; le16_store(&g80a18, v); light_level(v >> 8); g80ac5 = (u8)le16(&g80a16);
	v = f * g80ae1; le16_store(&g80a1a, v); light_level(v >> 8); g80ac4 = (u8)le16(&g80a16);
	v = f * g80ae2; le16_store(&g80a1c, v); light_level(v >> 8); g80ac3 = (u8)le16(&g80a16);
}

/* 0x16a16 effect request handler on g80a0e. Requests 0 and 1 set g80a2c = 1 / 2, and the same call clears
 * g80a2c again (== 1 -> 0, == 2 -> 0), so only effect 4 ever ticks here. Root. DONE */
void effect_request_80a0e(void)
{
	if (g80a0e == 0) { g80a0e = 0xff; g80a2c = 1; }
	if (g80a0e == 1) { g80a0e = 0xff; g80a2c = 2; }
	if (g80a0e == 2) {
		le16_store(&g80a20, 0);
		g80a0e = 0xff;
		effect_request2_start();                        /* 0xde92 */
	}
	if (g80a0e == 3) {
		g80a0e = 0xff;
		g80a2c = 0;
		le32_store(&g80a28, 0);
		g80a9e = 2;
	}
	if (g80a2c == 1) g80a2c = 0;
	if (g80a2c == 2) g80a2c = 0;
	if (g80a2c == 4)
		effect4_tick();                                  /* 0xe6b2 */
	le32_store(&g80a28, le32(&g80a28) + 1);
}

/* 0x17f8e effect request handler on g80a10 with the full starter set, then the effect ticks selected by the
 * bits of g80a2c, 0x17ebe, and the step counter. Root. DONE */
void effect_request_80a10(void)
{
	if (g80a10 == 0) effect_request0_start();           /* 0xd48e */
	if (g80a10 == 1) effect_request1_start();           /* 0xd9f0 */
	if (g80a10 == 2) effect_request2_start();           /* 0xde92 */
	if (g80a10 == 3) {
		le16_store(&g80a20, 0);
		g80a10 = 0xff;
		g80a00 = 0xff;
		REG8(0xf01808) = 0xff;                           /* same register as effect_request0_start */
		g80a2c = 8;
	}
	if (g80a2c & 1) effect1_tick();                      /* 0xd9d4 */
	if (g80a2c & 2) effect2_tick();                      /* 0xde76 */
	if (g80a2c & 4) effect4_tick();                      /* 0xe6b2 */
	sub_17ebe();                                         /* per_tick.c comment block 0x17ebe */
	le32_store(&g80a28, le32(&g80a28) + 1);
}

/* 0x18064 push (code, extra) into a 0xa8-entry ring: codes at g80b00[], extras at g80ba8[], head le16 g80ace,
 * tail le16 g80ad0, count le16 g80ad2. When g80acc == 1 the slot at the tail also gets rand31() % 21 in
 * g80c50[tail]. Full (count >= 0xa8, unsigned): drop the head entry (code 0xff, extra 0), advance the head,
 * store only the code. Not full: count++, store both, and set g80ad9 = 1 when the new tail equals the head.
 * Indices advance with divsr % 0xa8. Root (the code before it, 0x1801c, is the ring reset and ends in ret5).
 * DONE */
void fx_ring_push(u8 code, u8 extra)
{
	if (le16(&g80ad2) >= 0xa8) {
		(&g80b00)[le16(&g80ace)] = 0xff;
		(&g80ba8)[le16(&g80ace)] = 0;
		le16_store(&g80ace, (le16(&g80ace) + 1) % 0xa8);
		if (g80acc == 1)
			(&g80c50)[le16(&g80ad0)] = rand31() % 21;    /* 0x18eaa */
		(&g80b00)[le16(&g80ad0)] = code;
		le16_store(&g80ad0, (le16(&g80ad0) + 1) % 0xa8);
		return;
	}
	le16_store(&g80ad2, le16(&g80ad2) + 1);
	if (g80acc == 1)
		(&g80c50)[le16(&g80ad0)] = rand31() % 21;
	(&g80b00)[le16(&g80ad0)] = code;
	(&g80ba8)[le16(&g80ad0)] = extra;
	u16 t = (le16(&g80ad0) + 1) % 0xa8;
	le16_store(&g80ad0, t);
	if (t == le16(&g80ace))                              /* bnes38 against r5 = head */
		g80ad9 = 1;
}

/* 0x18eaa pseudo-random number: 64-bit seed le32(&g80420) (low) / le32(&g80424) (high);
 * seed = seed * 0x5851f42d4c957f2d + 1 (multiply 0x18eec, carry by slt); returns the high word with bit 31
 * cleared ((hi << 1) >> 1). The multiplier is the one of musl rand(), which returns seed >> 33 instead
 * (inference from the constant). The gap code 0x18e9e sets the seed (low = arg, high = 0). Called by 0x16c00
 * and 0x18064 (both roots); per_tick.c lists it as the output of 0x17ebe, but fn_17ebe.dis has no such call.
 * DONE */
u32 rand31(void)
{
	u64 s = ((u64)le32(&g80424) << 32 | le32(&g80420)) * 0x5851f42d4c957f2dULL + 1;
	le32_store(&g80420, (u32)s);
	le32_store(&g80424, (u32)(s >> 32));
	return (u32)(s >> 32) & 0x7fffffff;
}

/* 0x18eec 64 x 64 -> 64 bit multiply (r1:r0) * (r3:r2) -> r1:r0, by 16-bit partial products with slt
 * carries (__muldi3 form). Called by 0x18eaa. DONE */
u64 mul64(u64 a, u64 b)
{
	return a * b;
}

/* ================================================================ SSPI command sequences */
/* sspi_send = 0x16548 (batch 21, src/21-unreferenced-4.c): REG8(0xf02602) = 2, REG8(0xf02600) = byte,
 * REG8(0xf0260c) = flag, then 0x164d6(0) (waits on 0xf02603 bit 2), returns 1. What the attached device is
 * is not known from this code. */

/* 0x186f2 send (0, 0x7f) then (0, 0xff). Called by 0x18752 (root) and 0x18796 (from 0x157bc, root). DONE */
void sspi_seq_head(void)
{
	sspi_send(0, 0x7f);
	sspi_send(0, 0xff);
}

/* 0x1870a 16 groups of six sends: five (0, 0), then (0, 1), except the last group which ends with (0, 7).
 * Called by 0x18752 and 0x18796. DONE */
void sspi_seq_tail(void)
{
	for (u8 n = 0; n != 0x10; n++) {
		sspi_send(0, 0); sspi_send(0, 0); sspi_send(0, 0); sspi_send(0, 0); sspi_send(0, 0);
		sspi_send(0, n == 0xf ? 7 : 1);
	}
}

/* 0x18752 fixed frame: head, (2, 0), (0xb0, 0), (0x22, 0), (0xb0, 0), (2, 7), (0xb0, 0xff), tail. Root.
 * DONE */
void sspi_frame_fixed(void)
{
	sspi_seq_head();                                     /* 0x186f2 */
	sspi_send(2, 0);
	sspi_send(0xb0, 0);
	sspi_send(0x22, 0);
	sspi_send(0xb0, 0);
	sspi_send(2, 7);
	sspi_send(0xb0, 0xff);
	sspi_seq_tail();                                     /* 0x1870a */
}

/* 0x18796 frame from six arguments: head, (a & 3, 0), (b & 0xf0, 0), (c & 3, 0), (d & 0xf0, 0),
 * (e & 3, 7), (f & 0xf0, 0xff), tail. Called by 0x157bc (batch 21, root) three times. DONE */
void sspi_frame(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f)
{
	sspi_seq_head();
	sspi_send(a & 3, 0);
	sspi_send(b & 0xf0, 0);
	sspi_send(c & 3, 0);
	sspi_send(d & 0xf0, 0);
	sspi_send(e & 3, 7);
	sspi_send(f & 0xf0, 0xff);
	sspi_seq_tail();
}

/* ================================================================ byte port at 0xf02700 */
/* The header names 0xf02700 IT83XX_UART0_BASE, but the code uses +1 as a status register (bit 0 receive,
 * bit 1 transmit, cleared by writing 0 to the bit) and +4 as the data register, which does not match the
 * 16550 offsets (+1 IER, +4 MCR). Register roles below are from this code only. */

/* 0x189ba port init: GPCRC5 = GPCRC4 = 0 (0xf01625, 0xf01624), REG8(0xf02701) = 0x52, 0xf02706 |= 0x20,
 * 0xf02705 |= 0x80, 0xf02708 |= 4, REG8(0xf02702) = 0xf4, REG8(0xf02707) = 0x40, IER12 (0xf01135) |= 8
 * (IRQ 99, IT83XX_IRQ_WKO94 in the header), then 0x1898a. Root. DONE */
void port_f027_init(void)
{
	REG8(0xf01625) = 0;                                  /* GPCRC5 */
	REG8(0xf01624) = 0;                                  /* GPCRC4 */
	REG8(0xf02701) = 0x52;
	REG8(0xf02706) |= 0x20;
	REG8(0xf02705) |= 0x80;
	REG8(0xf02708) |= 4;
	REG8(0xf02702) = 0xf4;
	REG8(0xf02707) = 0x40;
	REG8(0xf01135) |= 8;                                 /* IT83XX_INTC_IER12 */
	port_f027_buf_clear();                               /* 0x1898a */
}

/* 0x1898a clear the port state at 0x81ae0: g81ae0..g81ae3 = 0, memset(0x81ae4, 0, 10) (transmit bytes),
 * memset(0x81aee, 0, 16) (receive bytes). Called by 0x189ba (root). DONE */
void port_f027_buf_clear(void)
{
	g81ae0 = 0; g81ae1 = 0; g81ae2 = 0; g81ae3 = 0;
	memset(&g81ae4, 0, 10);                              /* 0x3b88 */
	memset(&g81aee, 0, 16);
}

/* 0x18a1a send one byte: wait for 0xf02701 bit 1, clear it, REG8(0xf02704) = b. No timeout. Called by
 * 0x18a86 (root). DONE */
void port_f027_put(u8 b)
{
	while (!(REG8(0xf02701) & 2))
		;
	REG8(0xf02701) &= 0xfd;
	REG8(0xf02704) = b;
}

/* 0x18a66 receive one byte: wait for 0xf02701 bit 0, clear it, return REG8(0xf02704). No timeout. Called by
 * 0x18a86 (root). DONE */
u8 port_f027_get(void)
{
	while (!(REG8(0xf02701) & 1))
		;
	REG8(0xf02701) &= 0xfe;
	return REG8(0xf02704);
}

/* 0x18a86 port service: g81ae0 == 0: send g81ae4[0 .. g81ae1 - 1] (u8 counter, unsigned compare).
 * g81ae0 == 1: g81aee[g81ae3] = get(), g81ae3 + 1 wraps to 0 when not below g81ae2 (unsigned). Always ends
 * with g80009 = 0. Root. DONE */
void port_f027_service(void)
{
	if (g81ae0 == 0) {
		for (u8 i = 0; i < g81ae1; i++)
			port_f027_put((&g81ae4)[i]);                 /* 0x18a1a */
	} else if (g81ae0 == 1) {
		(&g81aee)[g81ae3] = port_f027_get();             /* 0x18a66 */
		u8 n = g81ae3 + 1;
		g81ae3 = (n < g81ae2) ? n : 0;
	}
	g80009 = 0;
}

/* ================================================================ flash */

/* 0x1de38 flash bytes of the runtime routine 0x238 flash_program_words (src/00-boot-1.c): flash 0x1dc00-
 * 0x1dfff appears at 0x0-0x3ff, so 0x1de38 is that code (0x238 is zero in the file, fn_00238.dis is empty;
 * the 0x1de38 listing, 0x1de38-0x1df77, push25 r10 to pop25 r10, is the one decoded there). Reached as 0x238
 * by jal from 0x60f2, 0x6176, 0x62ba, 0xcf6a, 0xd052. Not repeated here. DONE */
