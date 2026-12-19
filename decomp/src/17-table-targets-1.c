/*
 * RC74XA controller MCU firmware v322 (FGA80101.RC74XA.322), bank A.
 * Hand decompilation, batch 17-table-targets-1: functions seeded from inventory/pointer-tables.txt and
 * inventory/seeds.txt (no direct callers), plus the callees that only they reach. Read from ana/keyA.bin
 * (objdump -m n1h_v3 over the inventory body ranges, most of these have no all/fn_<addr>.dis listing).
 * RAM: g8xxxx = byte at 0x8xxxx (gp = 0x80000). Peripherals 0xf01xxx / 0xf02xxx (IT83xx map).
 * Status per function: DONE = every instruction accounted for. Conventions: decomp/CONVENTIONS.md.
 *
 * Where the seeds come from (group order below):
 *   1. CPU vector dispatch table 0x2900 (17 words): 0x2a38-0x2a5e, and 0x2d00 / 0x3b72 behind index 1,
 *      which is the dispatcher of the interrupt table 0x3300 (table decoded in src/04-interrupts-1.c).
 *   2. Light table 0x1c89c (16 words, indexed by the per-LED mode nibble in 0x17726): 0x1705e, 0x17a30,
 *      0x17a80, 0x1648c, 0x17afc, 0x17076, 0x1648e, and their helpers.
 *   3. Key stub table 0x193c0 (31 words, called by 0xa3e4 = handler 7 of the key handler table 0x19bd0,
 *      the "USB request table 0x19bcc" of the inventory, see src/16-usb-requests-1.c): 0x7f50-0x7f90.
 *   4. Button table 0x1950c (20-byte entries, per_tick.c button_scan): entries 8 and 11 (0x195b4, 0x195f0
 *      in pointer-tables.txt) carry the release callback 0x13326, which calls 0x1305c.
 *   5. Not functions: seeds taken from data that is not a code pointer (0x12e0, 0x4e20, 0x9088, 0x9c40,
 *      0xdea8, 0xd106, 0xd30c, 0xd680, 0xd70a, 0xea4e, 0xeb82, 0xec82), plus 0x872a (callee of 0x9c3a).
 * None of the batch comes from the event table 0x19698 or the I2C command table 0x80f4.
 */

/* ================================================================ 1. vector table 0x2900 */

/*
 * Context (outside the inventory, read for this batch). The bank's last KiB (flash 0x1dc00) is mapped at
 * 0x0 (src/00-boot-1.c). Its word k is a pc-relative "j": vector 0 -> 0x2100 (reset), 1-6 -> 0x298e-0x2998
 * (self loops), 7 -> 0x299a (calls 0x2d22, not read, then iret), 8 -> 0x29aa (self loop), and 9 + n
 * (n = 0..16) -> 0x29ac + 8n, a stub "push r0; r0 = n; j 0x2948".
 * Inference: vectors 9.. are the NDS32 interrupt vectors (HW0, HW1, ...), so index 1 = HW1 carries every INTC
 * interrupt (it reads AIVCT).
 */

/* 0x2948 common interrupt vector entry (stub pushed r0 and set r0 = n). DONE */
void vector_entry(u32 n)
{
	/* smw.adm: push r15, fp, gp, lp, then r1-r10, then psw, ipc, ipsw */
	((void (**)(void))0x2900)[n]();             /* lw [0x2900 + n * 4], jral */
	/* lmw.bim: pop psw, ipc, ipsw (mtsr), r1-r10, r15/fp/gp/lp, r0; iret */
}

/* 0x2a38 vector table 0x2900 index 0 (vector 9): self loop "j8 0x2a38". DONE */
void vec_hang_0(void) { for (;;) ; }

/* 0x2a3a vector table 0x2900 index 1 (vector 10): interrupt controller. DONE */
void vec_intc(void)
{
	irq_dispatch();                              /* 0x2d00 */
}

/* 0x2a42 0x2a44 0x2a46 0x2a48 0x2a4a 0x2a4c 0x2a4e 0x2a50 0x2a52 0x2a54 0x2a56 0x2a58 0x2a5a 0x2a5c 0x2a5e
 * vector table 0x2900 indices 2-16 (vectors 11-25), in that order: each a single "j8 <own address>".
 * An enabled interrupt on any of these lines hangs the CPU (no watchdog runs, see BOOT-AND-EC.md). DONE */
void vec_hang_2(void) { for (;;) ; }            /* 0x2a42 ... 0x2a5e, same body */

/* ---------------------------------------------------------------- interrupt table 0x3300 dispatcher */

/* 0x2d00 interrupt dispatcher. AIVCT (0xf01110) = IRQ number + 0x10; the byte goes through a stack slot
 * (sp + 4) and is read back. Table 0x3300 decoded in src/04-interrupts-1.c. DONE */
void irq_dispatch(void)
{
	volatile u32 v = REG8(0xf01110);             /* AIVCT */
	((void (**)(void))0x3300)[v - 0x10]();
	irq_dispatch_tail();                         /* 0x3b72 */
}

/* 0x3b72 empty (ret5). DONE */
void irq_dispatch_tail(void) { }

/* ================================================================ 2. light table 0x1c89c */

/*
 * Dispatcher 0x17726 (per_tick.c, SUMMARY there), loop at 0x17892-0x178dc: for g80a01 = 0..7 it sets
 * g80a30 = i (LED), g80a31 = 0 (row) and t = g80d00[i] & 0xf (lb zero-extends, fexti33 #3). It calls
 * 0x1c89c[t] only for t in {0, 1, 2, 10, 14, 15}; after the loop it calls 0x176c4 (colour wave, src/11)
 * when the last t was 3. g80a24 (u32) is incremented after that, once per 0x17726 call.
 *   t   entry     use
 *   0   0x1705e   stored colour
 *   1   0x17a30   breathing
 *   2   0x17a80   hue colour g80a8d-g80a8f
 *   3   0x176c4   not called through the table
 *   4-9, 11-13    0x1648c (ret5), never called by 0x17726
 *   10  0x17afc   pulse (table 0x1cc90)
 *   14  0x17076   stored colour gated by stick direction
 *   15  0x1648e   ret5
 * Colour helpers named in src/11-ev6-input-timers-3.c: light_level 0x16e78, led_mode_is 0x1664e,
 * led_out_copy 0x18b6e, led_out_scaled 0x18bba; breathe_curve 0x16cf4 is in per_tick.c.
 */

/* 0x1648c light table 0x1c89c entries 4-9 and 11-13: ret5. DONE */
void light_type_none(void) { }

/* 0x1648e light table 0x1c89c entry 15: ret5. DONE */
void light_type15(void) { }

/* 0x1705e light table entry 0: stored colour. DONE */
void light_type0_stored(void)
{
	led_colour_apply(g80a40, g80a41, g80a42);    /* 0x16f9a */
}

/* 0x17076 light table entry 14: stick direction per side into g82205 (side 0) and g82206 (side 1), read by
 * light_level (0x16e78) as the row of table 0x1c8dc, then the stored colour. Inputs are the debug copies of
 * per_tick.c: angle g821f9 / g821fb, length g821fd / g821ff, inner dead zone g82201 / g82203 (all le16, used
 * as s16, signed compares and divsr). Angles are half degrees, so the sector is the nearest multiple of
 * 45 degrees, 0..7; 8 = inside the dead zone (inference from the angle unit). DONE */
void light_type14_stick_dir(void)
{
	s16 len, dz, ang, s;

	len = le16(&g821fd); dz = le16(&g82201);
	if (dz < len) {
		ang = le16(&g821f9);
		s = (s16)(ang / 45 + 1) / 2;
		g82205 = (s == 8) ? 0 : s;
	} else
		g82205 = 8;

	len = le16(&g821ff); dz = le16(&g82203);
	if (dz < len) {
		ang = le16(&g821fb);
		s = (s16)(ang / 45 + 1) / 2;
		g82206 = (s == 8) ? 0 : s;
	} else
		g82206 = 8;

	led_colour_apply(g80a40, g80a41, g80a42);    /* 0x16f9a */
}

/* 0x16f9a apply a colour to LED g80a30 (callers 0x1705e, 0x17076). Only when le16(&g80a20) & 0x4001.
 * LED 0..7: the arguments are ignored and the stored colour g81000/g81010/g81020[i] (lb, zero-extended) goes through
 * light_level into g81300/g81400/g81500[i]. LED 8..0xfe: the raw arguments go to 0x81300/0x81400/0x81500
 * + g80a31 * 32 + i. LED 0xff: nothing stored. Output only for LED 0..7. DONE */
void led_colour_apply(u8 c0, u8 c1, u8 c2)
{
	if (!(le16(&g80a20) & 0x4001))
		return;
	u8 i = g80a30;
	if (i < 8) {
		light_level((&g81000)[i]); (&g81300)[g80a30] = (u8)le16(&g80a16);
		light_level((&g81010)[g80a30]); (&g81400)[g80a30] = (u8)le16(&g80a16);
		light_level((&g81020)[g80a30]); (&g81500)[g80a30] = (u8)le16(&g80a16);
	} else if (i != 0xff) {
		(&g81300)[g80a31 * 32 + i] = c0;
		(&g81400)[g80a31 * 32 + g80a30] = c1;
		(&g81500)[g80a31 * 32 + g80a30] = c2;
	}
	if (g80a30 < 8)
		led_apply_stored();                      /* 0x18c28 */
}

/* 0x18c28 LED g80a30 again from the stored colour g81000/g81010/g81020 through light_level into
 * g81300/g81400/g81500, then output. Only with lights on (g800e9 bit 1, bmski33 #1). DONE */
void led_apply_stored(void)
{
	if (!(g800e9 & 2))
		return;
	light_level((&g81000)[g80a30]); (&g81300)[g80a30] = (u8)le16(&g80a16);
	light_level((&g81010)[g80a30]); (&g81400)[g80a30] = (u8)le16(&g80a16);
	light_level((&g81020)[g80a30]); (&g81500)[g80a30] = (u8)le16(&g80a16);
	if (g80a1f == 1)
		led_out_scaled();                        /* 0x18bba */
	else
		led_out_copy();                          /* 0x18b6e */
}

/* 0x17a30 light table entry 1: breathing. Every g80a58-th call of 0x17726 (divr remainder of le32(&g80a24),
 * unsigned; g80a58 == 0 not checked) while the step g80a4d < 0xbc. The step is not advanced here. DONE */
void light_type1_breathe(void)
{
	if (le32(&g80a24) % g80a58 != 0)
		return;
	if (g80a4d < 0xbc)
		breathe_led_step(g80a31, g80a30, g80a4d);   /* 0x1799e */
}

/* 0x1799e breathing colour for LED col: curve = breathe_curve(step) (0x16cf4), each colour byte (lb, zero-extended)
 * times curve. g80a50 == 0 uses colour set g81000/g81010/g81020, else g81030/g81040/g81050. Products are
 * stored as u16 in g80a18/g80a1a/g80a1c and passed on as (u16) >> 8. LED col >= 8: nothing after the curve
 * call. DONE */
void breathe_led_step(u8 row, u8 col, u8 step)
{
	u32 k = breathe_curve(step);                 /* 0x16cf4 */
	if (col >= 8)
		return;
	u8 i = g80a30;                               /* the colour index is g80a30, not col */
	if (g80a50 == 0) {
		st16(&g80a18, (&g81000)[i] * k);
		st16(&g80a1a, (&g81010)[i] * k);
		st16(&g80a1c, k * (&g81020)[i]);
	} else {
		st16(&g80a18, (&g81030)[i] * k);
		st16(&g80a1a, (&g81040)[i] * k);
		st16(&g80a1c, k * (&g81050)[i]);
	}
	led_set_if_mode(1, row, col, le16(&g80a18) >> 8, le16(&g80a1a) >> 8, le16(&g80a1c) >> 8);   /* 0x178f6 */
}

/* 0x178f6 set LED (row, col) to (c0, c1, c2) when its mode nibble equals mode (led_mode_is(row * 8 + col,
 * mode), index as u8). col 0..7: light_level into g81300/g81400/g81500[col]. col 0xff: into g813ff, g814ff,
 * g815ff. Any other col: no store. Then led_set_and_send2 with all six arguments. DONE */
void led_set_if_mode(u8 mode, u8 row, u8 col, u32 c0, u32 c1, u32 c2)
{
	if (!led_mode_is((u8)(row * 8 + col), mode))    /* 0x1664e */
		return;
	if (col < 8) {
		light_level(c0); (&g81300)[col] = (u8)le16(&g80a16);
		light_level(c1); (&g81400)[col] = (u8)le16(&g80a16);
		light_level(c2); (&g81500)[col] = (u8)le16(&g80a16);
	} else if (col == 0xff) {
		light_level(c0); g813ff = (u8)le16(&g80a16);
		light_level(c1); g814ff = (u8)le16(&g80a16);
		light_level(c2); g815ff = (u8)le16(&g80a16);
	}
	led_set_and_send2(mode, row, col, c0, c1, c2);  /* 0x18d8e */
}

/* 0x18d8e same as led_set_and_send (0x18d2c, src/11) with an extra row argument: with lights on (g800e9
 * bit 1) and col < 8, colour through light_level into g81300/g81400/g81500[col]; then output (still only with
 * lights on). Args mode and row unused. DONE */
void led_set_and_send2(u8 mode, u8 row, u8 col, u32 c0, u32 c1, u32 c2)
{
	if (!(g800e9 & 2))
		return;
	if (col < 8) {
		light_level(c0); (&g81300)[col] = (u8)le16(&g80a16);
		light_level(c1); (&g81400)[col] = (u8)le16(&g80a16);
		light_level(c2); (&g81500)[col] = (u8)le16(&g80a16);
	}
	if (g80a1f == 1)
		led_out_scaled();                        /* 0x18bba */
	else
		led_out_copy();                          /* 0x18b6e */
}

/* 0x17a80 light table entry 2: every g80a5a-th call of 0x17726 (divr remainder, unsigned), hue colour.
 * g80a5c is loaded into r2 but 0x17a5e does not read it. DONE */
void light_type2_hue(void)
{
	if (le32(&g80a24) % g80a5a != 0)
		return;
	hue_led_set(g80a31, g80a30, g80a5c);         /* 0x17a5e */
}

/* 0x17a5e LED (row, col) to the effect colour of hue_to_fx_colour (0x16e26): c0 = g80a8f, c1 = g80a8e,
 * c2 = g80a8d, mode 2. Arg unused. DONE */
void hue_led_set(u8 row, u8 col, u8 unused)
{
	led_set_if_mode(2, row, col, g80a8f, g80a8e, g80a8d);   /* 0x178f6 */
}

/* 0x17afc light table entry 10: pulse. Every g80ae6-th call of 0x17726 (divr remainder, unsigned) while the
 * step g80ae3 < 0x32. The step is not advanced here. DONE */
void light_type10_pulse(void)
{
	if (le32(&g80a24) % g80ae6 != 0)
		return;
	if (g80ae3 < 0x32)
		pulse_led_step(g80a31, g80a30, g80ae3);  /* 0x17aa8 */
}

/* 0x17aa8 pulse colour for LED col: f = table 0x1cc90[step] (lb, zero-extended; the table falls 0xff, 0xfa,
 * ... 0x06, 0x00), times the stored colour g81000/g81010/g81020[col] (lb, zero-extended). c0 via g80a18
 * (u16), c1 via zeh33, c2 from the 32-bit product (stored to g80a1c, not reloaded); all products are at most
 * 255 * 255, so the three forms give the same result. Mode 10. DONE */
void pulse_led_step(u8 row, u8 col, u8 step)
{
	u32 f = ((u8 *)0x1cc90)[step];
	u32 p0 = (&g81000)[col] * f;
	st16(&g80a18, p0);
	u32 p1 = (&g81010)[col] * f;
	st16(&g80a1a, p1);
	u32 p2 = f * (&g81020)[col];
	st16(&g80a1c, p2);
	led_set_if_mode(10, row, col, le16(&g80a18) >> 8, (u16)p1 >> 8, p2 >> 8);   /* 0x178f6 */
}

/* 0x17bf4 (callers 0xd4d2, 0xda2c, 0xdee2) set LED (row, col) in the second colour set when its mode nibble
 * equals mode: light_level(c0/c1/c2) into 0x81a00/0x81a10/0x81a20 + row * 32 + col. Output in every case.
 * DONE */
void led_set_81a_if_mode(u8 mode, u8 row, u8 col, u32 c0, u32 c1, u32 c2)
{
	if (led_mode_is((u8)(row * 8 + col), mode)) {   /* 0x1664e */
		u8 *p = &g81a00 + row * 32 + col;
		light_level(c0); p[0x00] = (u8)le16(&g80a16);
		light_level(c1); p[0x10] = (u8)le16(&g80a16);
		light_level(c2); p[0x20] = (u8)le16(&g80a16);
	}
	led_output();                                /* 0x18e7a */
}

/* 0x18e7a LED output with lights on (g800e9 bit 1): led_out_scaled when g80a1f == 1, else led_out_copy. DONE */
void led_output(void)
{
	if (!(g800e9 & 2))
		return;
	if (g80a1f == 1)
		led_out_scaled();                        /* 0x18bba */
	else
		led_out_copy();                          /* 0x18b6e */
}

/* ================================================================ 3. key stub table 0x193c0 */

/* 0x7f50 0x7f52 0x7f54 0x7f56 0x7f58 0x7f5a 0x7f5c 0x7f5e 0x7f60 0x7f62 0x7f64 0x7f66 0x7f68 0x7f6a 0x7f6c
 * 0x7f6e 0x7f70 0x7f76 0x7f78 0x7f7a 0x7f7c 0x7f7e 0x7f80 0x7f82 0x7f84 0x7f86 0x7f88 0x7f8a 0x7f8c 0x7f8e
 * 0x7f90: table 0x193c0 indices 0-30 in that order (index i = 0x7f50 + 2i for i <= 16, 0x7f76 + 2(i - 17)
 * after; 0x7f72 and 0x7f74 are also ret5 but not in the table). Each is a single ret5. Called by
 * key_stub_call (0xa3e4, src/16) for key codes 0xd0-0xee, so these codes send nothing. DONE */
void key_stub(u8 mode) { }

/* ================================================================ 4. button table 0x1950c */

/*
 * Entries 8 (0x195ac) and 11 (0x195e8): register 0xf01602, masks 0x08 and 0x04, press count 4, release
 * count 10, active level 0, press callback 0xfad8 (button_event_hook, src/12-small-events.c, sets g82009 /
 * g8200a = 1), release callback 0x13326, button ids 0x13 and 0x14. g82009 / g8200a are hold counters for
 * the two buttons (src/11 back_button_hold_action clears them).
 * *(gp + 0x490) = 0x826c0 (src/05), 18-byte entries; this code uses entry 0 for button 0x13 and entry 1 for
 * button 0x14: [0] type, [1] key code (type 2), [2] action code (type 5), [3] key count and [4..] key codes
 * (type 4). The hold action 0x14bd8 reads [9], [0xb], [0xc], [0xd..] of the same entries: its only caller
 * 0x14e7c passes r0 = 0 (counter g82009, 0x14ea2) or 1 (g8200a, 0x14ec8), so its argument is also the side
 * 0/1, not the button id that src/11 names (entry = base + side * 18 there too). 0x13326 reading [0xc] of
 * entry 0 for button 0x13 is therefore consistent. Both 0x14bd8 and 0x1305c compare the side with 0x13 in
 * their type 4 empty-list branch, which can never match (inference: a leftover from button ids).
 */

/* 0x13326 release callback for buttons 0x13 and 0x14. Only with gamepad processing on (g82068 == 1).
 * Short hold (counter < 10): short-press action (0x1305c) for side 0 (button 0x13) or 1 (any other code).
 * Long hold, button 0x13: release (mode 1) the hold key sequence of entry 0 in reverse order (counter is a
 * signed byte, seb33), then g82009 = 0. Long hold, other code: only g8200a = 0. DONE */
void back_button_release(u8 code)
{
	if (g82068 != 1)
		return;
	if (code == 0x13) {
		if (g82009 < 10) { back_button_short_action(0); return; }   /* 0x1305c */
		u8 *e = *(u8 **)(gp + 0x490);
		for (s8 j = (s8)(e[0xc] - 1); j >= 0; j = (s8)(j - 1))
			key_code_out((*(u8 **)(gp + 0x490))[0xd + j], 1);       /* 0xa6d8 */
		g82009 = 0;
		return;
	}
	if (g8200a < 10) { back_button_short_action(1); return; }   /* r0 still holds g82068 == 1 */
	g8200a = 0;
}

/* 0x1305c short-press action of side s (0 or 1), entry e = *(gp + 0x490) + s * 18. g8200c == 4 forces
 * type 2. Type 2: tap e[1] (press then release). Type 5: action e[2], switch table 0x130bc (40 halfword
 * offsets, code - 1 < 40 unsigned), same cases as back_button_hold_action in src/11 (case 11 also enters the
 * second half of case 10). Type 4: all keys e[4..] with mode 0 in order, then mode 1 in reverse (s8
 * counters, e[3] re-read each pass of the first loop). Exit: s == 0 -> g82009 = 0, else g8200a = 0; but type 4
 * with e[3] == 0 compares s with 0x13 (as the hold code does with button ids), so it always clears g8200a.
 * DONE */
void back_button_short_action(u8 s)
{
	u32 off = s * 18;
	u8 *e = *(u8 **)(gp + 0x490) + off;
	u8 type;

	if (g8200c == 4 || (type = e[0]) == 2) {
		key_code_out(e[1], 0);                                      /* 0xa6d8 */
		key_code_out((*(u8 **)(gp + 0x490) + off)[1], 1);
		goto done;
	}
	if (type == 5) {
		switch (e[2]) {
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
		case 11: sub_76a0(0); sub_7680(1); break;   /* 0x13190 joins case 10 at 0x13196 */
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
		goto done;
	}
	if (type != 4)
		goto done;
	if (e[3] == 0) {
		if (s == 0x13) g82009 = 0;
		else           g8200a = 0;
		return;
	}
	s8 i, j;
	u8 n;
	for (i = 0; i < (s32)(n = (*(u8 **)(gp + 0x490) + off)[3]); i++)
		key_code_out((*(u8 **)(gp + 0x490) + off)[4 + i], 0);
	for (j = (s8)(n - 1); j >= 0; j = (s8)(j - 1))
		key_code_out((*(u8 **)(gp + 0x490) + off)[4 + j], 1);
done:
	if (s == 0) g82009 = 0;
	else        g8200a = 0;
}

/* ================================================================ 5. not functions */

/* 0x12e0 not a function. DONE */
/*
 * Seed from "table 0x19bac" (0x12e0, 0x59e0). 0x19bac-0x19bb3 are the bytes e0 12 00 00 e0 59 00 00, read
 * byte- and halfword-wise by 0xa418 (lhi/lbi, src/16) as key byte strings, not pointers. Bytes 0x12e0-0x1301
 * in the image are 0xff (erased).
 */

/* 0x4e20 0x9c40 0x9088 0xdea8 not functions. DONE */
/*
 * Seeds from "tables" 0x19038-0x190c8. The data is 8 records of 5 u32 at 0x19034 (read by 0x6ea8, movi
 * #0x19034): {k, a, b, 1000, k} with (a, b) = (20000, 40000), (20000, 20000), (36000, 20000), (36000, 40000),
 * (244000, 57000), (244000, 37000), (260000, 37000), (260000, 57000) for k = 0..7 (unit unknown). The values
 * 20000 = 0x4e20, 40000 = 0x9c40, 37000 = 0x9088, 57000 = 0xdea8 happen to be code addresses:
 *   0x4e20  inside 0x4e00 (GET_DESCRIPTOR, src/12-ev0-usb-1.c), after "movpi45 r1, #0x12" at 0x4e1e.
 *   0x9088  last three instructions of 0x8fe0 (g8011c = r1, g80021 = r1, ret5), reached by fall-through.
 *   0x9c40  inside 0x9c3a (smb_init_table tail, src/05-init-1.c), after "sethi r0, #0xf01".
 *   0xdea8  inside 0xde92 (effect request 2 starter, src/10-ev6-input-timers-2.c), after "jal 0x18afa".
 */

/* 0xd106 0xd30c 0xd680 0xd70a 0xea4e 0xeb82 0xec82 not functions. DONE */
/*
 * Seeds from "tables" 0x19310, 0x1934c, 0x1935c. 0x19308-0x193af are 4-byte data items, each pointed to by
 * one of the 42 {u32 0x20 or 0x30, u32 pointer} pairs at 0x191b8-0x19307 (movi #0x191b8 at 0xa7ec); words
 * such as 0xe85d and 0xe75b are odd, so the area is no code table. The even ones land mid-function:
 *   0xd106  inside 0xd0d8 (after "movi r1, #-80" at 0xd102)
 *   0xd30c  inside 0xd246 (after "lbi333 r1, [r6]" at 0xd30a)
 *   0xd680  inside 0xd4d2 (loop at 0xd666-0xd68c, after "sub45 r0, r9")
 *   0xd70a  inside 0xd4d2 (after "lbi r1, [r0 + #0xa13]" at 0xd706)
 *   0xea4e  inside 0xe970 (src/06-init-2.c, after "movi55 r10, #0")
 *   0xeb82  inside 0xe970 (after "lwi37.sp r1, [+#0xc]")
 *   0xec82  inside 0xec66 (src/10-ev6-input-timers-2.c, after "jal 0xcba8")
 * Their code belongs to the blocks of those functions.
 */

/* 0x872a (callee of 0x9c3a) end of the SMBus set-up: reply 0xd2 to the EC, then g8202e = 1. Already named
 * smb_init_done in src/05-init-1.c. DONE */
void smb_init_done(void)
{
	sub_843e(0xd2, 1);                           /* ec_reply in src/05 */
	g8202e = 1;
}
