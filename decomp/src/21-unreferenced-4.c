/*
 * RC74XA controller MCU firmware v322 (FGA80101.RC74XA.322), bank A.
 * Hand decompilation, batch 21-unreferenced-4: inventory functions with no static caller found by Ghidra,
 * 0x14ef0-0x166ba. Read from decomp/all/fn_<addr>.dis (exact objdump -m n1h_v3 listings of ana/keyA.bin).
 * RAM: g8xxxx = byte at 0x8xxxx (gp = 0x80000). Peripherals 0xf01xxx / 0xf02xxx (IT83xx map).
 * Status per function: DONE = every instruction accounted for. Conventions: decomp/CONVENTIONS.md.
 *
 * How the reach was checked, for every address of the batch: the address as a 32-bit little-endian word
 * anywhere in ana/keyA.bin, its low 16 bits as an aligned halfword in the data area (>= 0x19000, outside every
 * inventory body), movi and sethi/addi/ori constants and jal/j/branch targets in all/*.dis and in a
 * disassembly of the whole image (so code in the gaps between inventory functions is covered too), and the
 * last instruction before it (fall-through). "No reference found" below means all of these came back empty.
 * No reach goes through a table: every caller found is a direct jal. Every gap before a batch function ends
 * in ret5 or pop25, so no batch function is entered by fall-through.
 *
 * Code in the gaps that is not in the inventory but is named below (read from the image for this batch,
 * not decompiled here; none of it has a reference either):
 *   0x14ed0  g8010c = 0, g8010d = arg (sets the mode of the hold-action group below).
 *   0x14ee0  return arg == 0 ? 0 : g80109 == 0.
 *   0x15052  g8010b = 1.
 *   0x15090  if g8010b == 1 and g8010a < 50: g8010a++, and if hold_counter_over_49() hold_long().
 *   0x155ce  return 0xf01601 + (arg >> 3) (GPIO data register of a pin number).
 *   0x156bc-0x157bb  code that uses the WUI table 0x1bc5c and g80795 / g80796.
 *   0x1585c  if gp byte 0x80798 < 10: entry = 0x1c25c + 2 * that byte, smb_write_verify(that byte, entry[1]).
 *   0x164c8  if arg == 1: sspi_status_set_20_02().
 *
 * Groups (by shared RAM / registers):
 *   1. Hold-action group g80108-g8010d (0x14ef0-0x15122), related to back_hold 0x14e7c of per_tick.c.
 *   2. Light command parsers (0x15144, 0x151c8), same command layout as light_settings_cmd 0x1555c.
 *   3. Wake-up input (WUI) set-up (0x155dc, 0x1565c), I2C register verify (0x1580c), reset (0x15d4a).
 *   4. I2C slave driver for SMB channels A and B (0x1608c-0x1646c).
 *   5. SSPI block 0xf02600 (0x157bc, 0x16490-0x165da) and a nibble copy (0x166ba).
 */

/* ================================================================ 1. hold-action group g80108-g8010d */

/*
 * RAM of this group: g80108 direction (1 or other), g80109 repeat count, g8010a hold counter, g8010b hold
 * started, g8010c "notify instead" flag, g8010d mode. per_tick.c back_hold 0x14e7c (SUMMARY) uses the same
 * mode byte 0x8010d with outputs 0x778a / 0x7746 / 0x7812 and notify codes 0xf2 / 0xf3. Inference: these are
 * the macro outputs of a back-button feature that this image does not call.
 */

/* 0x14ef0 run one repeat of the hold action. No reference found (gap 0x14ed0-0x14eef before it holds two
 * small unreferenced routines, the second ends in ret5). Callees named after src/09-ev6-input-timers-1.c:
 * 0x7746 / 0x778a / 0x77ce / 0x7812 are the four auto-repeat events 0x4006 / 0x4007 / 0x4004 / 0x4005,
 * 0x788c / 0x789c the consumer keys Volume Decrement / Volume Increment, 0x76d0 / 0x76ec press / release of
 * event 0x400a. DONE */
void hold_action_repeat(void)
{
	if (g80109 == 0)
		return;
	if (g8010c == 1 || g8010d == 2) {
		notify_queue_put(g80108 == 1 ? 0xf3 : 0xf2);             /* 0xbb58 */
	} else switch (g8010d) {
	case 1:
		break;
	case 3:
		if (g80108 == 1) {
			ev_4007_repeat(0);                                   /* 0x778a */
			if (g80109 == 1) ev_4007_repeat(1);
		} else {
			ev_4006_repeat(0);                                   /* 0x7746 */
			if (g80109 == 1) ev_4006_repeat(1);
		}
		break;
	case 4:
		if (g80108 == 1) {
			ev_4005_repeat(0);                                   /* 0x7812 */
			if (g80109 == 1) ev_4005_repeat(1);
		} else {
			ev_4004_repeat(0);                                   /* 0x77ce */
			if (g80109 == 1) ev_4004_repeat(1);
		}
		break;
	case 5:
		if (g80108 == 0) {
			key_ring_put(5, 0);                                  /* 0xbb3e; second arg is g80108 (= 0) */
			key_ring_put(5, 1);
		} else {
			key_ring_put(6, 0);
			key_ring_put(6, 1);
		}
		break;
	case 6:
		ev_400a_press();                                         /* 0x76d0 */
		if (g80109 == 1) ev_400a_release();                      /* 0x76ec */
		break;
	default:                                                     /* 0 and 7..255 */
		if (g80108 == 1) {
			ev_volume_up(0);                                     /* 0x789c */
			if (g80109 == 1) ev_volume_up(1);
		} else {
			ev_volume_down(0);                                   /* 0x788c */
			if (g80109 == 1) ev_volume_down(1);
		}
		break;
	}
	g80109--;
}

/* 0x1500e build a 5-byte report for mode 1 (g8010d == 1, g8010c == 0) while repeats remain: out[0] = 10,
 * out[4] = 0xff when g80108 == 0, else 1 (the value of g8010d). Returns the length 5, or 0 when nothing is
 * built. Inference: a mouse-wheel style report, one step per repeat. No reference found (fall-through from
 * 0x14ef0 is impossible, it ends in pop25). DONE */
u8 hold_action_report(u8 *out)
{
	if (g8010d != 1 || g8010c != 0 || g80109 == 0)
		return 0;
	g80109--;
	memset(out, 0, 5);                                           /* 0x3b88; the 0 is g8010c */
	out[0] = 10;
	out[4] = (g80108 == 0) ? 0xff : 1;
	return 5;
}

/* 0x1505e return g8010a > 49 (unsigned). Callers 0x15122 and 0x15090 (gap code, no reference). Gap before:
 * 0x15052 (g8010b = 1, ends in ret5). DONE */
int hold_counter_over_49(void)
{
	return 0x31 < g8010a;
}

/* 0x15070 g8010a = 0, g8010b = 0. Callers 0x15080 and 0x150be. DONE */
void hold_reset(void)
{
	g8010a = 0;
	g8010b = 0;
}

/* 0x15080 long hold: reset, then queue notify code 0xf0. Callers 0x15122 and 0x15090 (no reference). DONE */
void hold_long(void)
{
	hold_reset();                                                /* 0x15070 */
	notify_queue_put(0xf0);                                      /* 0xbb58 */
}

/* 0x150be short hold: reset, then the action of mode g8010d. Caller 0x15122. Gap before: 0x15090 (ends in
 * ret5). 0x7866 / 0x7882 press / release Mute, 0x79de / 0x79fa press / release event 0x4016
 * (src/09-ev6-input-timers-1.c). DONE */
void hold_short(void)
{
	hold_reset();                                                /* 0x15070 */
	if (g8010c == 1) {
		notify_queue_put(0xf1);
		return;
	}
	switch (g8010d) {
	case 0: ev_mute_press(); ev_mute_release(); break;           /* 0x7866, 0x7882 */
	case 2: ev_4016_press(); ev_4016_release(); break;           /* 0x79de, 0x79fa */
	case 5: key_byte_mode(0x5a, 0); key_byte_mode(0x5a, 1); break;   /* 0xa3f4 */
	case 6: notify_queue_put(0xf1); break;                       /* 0xbb58 */
	default: break;                                              /* 1, 3, 4, 7..255 */
	}
}

/* 0x15122 hold released: long action when the counter passed 49, else the short one if a hold was started.
 * No reference found. DONE */
void hold_release(void)
{
	if (hold_counter_over_49() == 1)                             /* 0x1505e */
		hold_long();                                             /* 0x15080 */
	else if (g8010b == 1)
		hold_short();                                            /* 0x150be */
}

/* ================================================================ 2. light command parsers */

/* 0x15144 light command, sel = p[0]. Always first: le16(&g80a20) = 0, g80129 = g8012b = g8012d = g8012f = 0.
 *   sel 3: g80a0f = 2.   sel 0x50: g80a0f = 1.   sel 5: g80a0f = 0.
 *   sel 1: p[4] == 0: memset(0x80f00, 0, 0xd0); p[4] == 1: led_stage_entry(p + 5) and
 *          settings_apply_record(p + 5); p[4] == 2: g80a00 = g80a06.
 * Other sel: nothing more. No reference found. DONE */
void light_cmd_15144(const u8 *p)
{
	u8 sel = p[0];                                               /* kept at sp + 7 */
	st16(&g80a20, 0);
	g80129 = 0; g8012b = 0; g8012d = 0; g8012f = 0;
	switch (sel) {
	case 3:    g80a0f = 2; break;
	case 0x50: g80a0f = 1; break;
	case 5:    g80a0f = 0; break;
	case 1:
		if (p[4] == 0) {
			memset((u8 *)0x80f00, 0, 0xd0);                      /* 0x3b88 */
		} else if (p[4] == 1) {
			led_stage_entry(p + 5);                              /* 0xafe2 */
			settings_apply_record(p + 5);                        /* 0xb01c */
		} else if (p[4] == 2) {
			g80a00 = g80a06;
		}
		break;
	}
}

/* 0x151c8 light command, sel = p[0]. No reference found. DONE
 * p[6] and p[7] are loaded at entry into r1 / r2 and never used (both overwritten).
 *   sel 3: g80a10 = 2.   sel 0x50: g80a10 = 1.   sel 5: g80a10 = 0.
 *   sel 1: g80a43 = p[3], g80a44 = p[2], g80a45 = p[1], g80a00 = 0.
 *   sel 2: p[4] == 0: clear the light buffers, g80107 = 100.
 *          p[4] == 1: chunk p[5] (0..3) of an 8-row grid at 0x81000, row stride 0x3f (21 LEDs x 3 bytes):
 *                     column-major intensities p[6..] times the colour p[1..3], low byte stored.
 *          p[4] == 2: g80a00 = 9.
 *   sel 0x10: p[4] == 0: clear the second colour set, g80107 = 100, le16(&g80a20) = 0, trace(0xa8).
 *             p[4] == 1: p[5] 5, 8, 11 -> light_colour_slot(0xff, p[1], p[2], p[3]); p[5] 10 -> slot 6;
 *                        p[5] 12 -> sub_18b1e(0) (batch 22).
 * Other sel and other sub-codes: nothing. */
void light_cmd_151c8(const u8 *p)
{
	u8 sel = p[0];
	u8 c0 = p[1], c1 = p[2], c2 = p[3], sub = p[5];
	switch (sel) {
	case 3:    g80a10 = 2; return;
	case 0x50: g80a10 = 1; return;
	case 5:    g80a10 = 0; return;
	case 1:
		g80a43 = c2;
		g80a44 = p[2];
		g80a45 = p[1];
		g80a00 = 0;
		return;
	case 2:
		if (p[4] == 0) {
			memset((u8 *)0x80f00, 0, 0xa8);                      /* 0x3b88 for every clear */
			memset((u8 *)0x80800, 0, 0xa8);
			memset((u8 *)0x81300, 0, 0x100);
			memset((u8 *)0x81400, 0, 0x100);
			memset((u8 *)0x81500, 0, 0x100);
			memset(&g81a20, 0, 16);
			memset(&g81a10, 0, 16);
			memset(&g81a00, 0, 16);
			g80107 = 100;
		} else if (p[4] == 1) {
			if (sub >= 4)                                        /* unsigned */
				return;
			/* bytes of p consumed: 48 per chunk, 24 for chunk 3 ((u8)(-48 * sub - 88) = 168 - 48 * sub) */
			u32 n = ((sub + 1) * 48 < 0xa9) ? 48 : (u8)(-48 * sub - 88);   /* signed compare */
			u8 base = (u8)(sub * 18);                            /* 6 columns of 3 bytes per chunk */
			const u8 *q = p + 6;
			u8 i = 0, j = 0;
			do {
				u8 *d = (u8 *)0x81000 + base + j;
				for (int row = 0; row < 8; row++) {             /* unrolled in the code */
					u8 v = q[i + row];                           /* re-read before each multiply */
					d[row * 0x3f + 0] = (u8)(v * c0);
					d[row * 0x3f + 1] = (u8)(v * c1);
					d[row * 0x3f + 2] = (u8)(v * c2);
				}
				i = (u8)(i + 8);
				j = (u8)(j + 3);
			} while (i < n);                                     /* unsigned */
		} else if (p[4] == 2) {
			g80a00 = 9;
		}
		return;
	case 0x10:
		if (p[4] == 0) {
			memset(&g81a20, 0, 16);                              /* length is sel (0x10) */
			memset(&g81a10, 0, 16);
			memset(&g81a00, 0, 16);
			g80107 = 100;
			st16(&g80a20, 0);
			trace(0xa8);                                         /* 0x6050 */
			memset(&g81b00, 0, 16);
			memset(&g81c00, 0, 16);
		} else if (p[4] == 1) {
			if (sub == 5 || sub == 8 || sub == 11)
				light_colour_slot(0xff, c0, c1, c2);             /* 0x16b14 */
			else if (sub == 10)
				light_colour_slot(6, c0, c1, c2);
			else if (sub == 12)
				sub_18b1e(0);                                    /* see 22-unreferenced-5 */
		}
		return;
	}
}

/* ================================================================ 3. wake-up inputs, I2C verify, reset */

/*
 * Table 0x1bc5c: 64 entries of 24 bytes {u8 bit, pad[3], u32 IER, u32 IPOLR, u32 ISR, u32 WUEMR, u32 WUESR}.
 * Entry n: bit n & 7; INTC registers IER4/IPOLR4/ISR4 (0xf01115/0xf01117/0xf01114) for n 0-7, then
 * 0xf01119/0xf0111b/0xf01118 for 8-15 and so on; WUC registers WUEMR1/WUESR1 (0xf01b00/0xf01b04) for 0-7,
 * 0xf01b01/0xf01b05 for 8-15, ... 0xf01b1c/0xf01b1d for 56-63. Names from ref/it83xx-registers.h with the
 * INTC base 0xf01100 used in src/05-init-1.c. So n is a WUI (wake-up input) number.
 */

/* 0x155dc configure wake-up input n: WUEMR bit = edge (1 sets, else clears), clear its WUESR status, IPOLR bit
 * = pol (1 sets, else clears), set the ISR bit (write 1 to clear) and the IER bit. Caller 0x1565c (twice).
 * Gap before: 0x155ce (ends in ret5). DONE */
void wui_config(u8 n, u32 edge, u32 pol)
{
	const struct { u8 bit, pad[3]; u8 *ier, *ipolr, *isr, *wuemr, *wuesr; } *e =
		(void *)(0x1bc5c + n * 24);                              /* maddr32, recomputed three times */
	u8 m = 1 << e->bit;
	if (edge == 1) *e->wuemr |= edge << e->bit;                  /* = m */
	else           *e->wuemr &= ~m;
	*e->wuesr |= m;
	if (pol == 1)  *e->ipolr |= m;
	else           *e->ipolr &= ~m;
	*e->isr |= m;
	*e->ier |= m;
}

/* 0x1565c set up three pins a, b, c (pin number = port * 8 + bit): stores their GPIO data register addresses
 * 0xf01601 + pin / 8 (GPDR, GPIO_A = 0xf01601 in the header) and bit numbers, then makes a and b wake-up
 * inputs (edge 1, polarity 0). No reference found. The gap code 0x156bc-0x157bb reads g80795 / g80796 with
 * the same table. Inference: two interrupt inputs plus one more pin; the WUI number is taken equal to the pin
 * number by this code. DONE */
void pins_abc_init(u8 a, u8 b, u8 c)
{
	g80795 = b;
	le32_store(&g80790, 0xf01601 + (a >> 3));                    /* gp + 0x788 + 8 */
	le32_store(&g8078c, 0xf01601 + (b >> 3));
	le32_store(&g80788, 0xf01601 + (c >> 3));
	g80794 = c;
	g80785 = b & 7;
	g80786 = a & 7;
	g80784 = c & 7;
	g80796 = a;
	wui_config(a, 1, 0);                                         /* 0x155dc */
	wui_config(b, 1, 0);
}

/* 0x1580c I2C register write with read-back, channel g80163, address g80164, register reg:
 * reg >= 10 returns 1 at once. Else smb_xfer_88(ch, addr, reg, &val) and smb_xfer_08(ch, addr, reg, &back)
 * (both results ignored); reg >= 7 returns 1, else returns back == val. Caller 0x1585c (gap code, no
 * reference; it takes val from the pair table 0x1c25c). Inference: 0x88 sends val and 0x08 reads it back,
 * which is the opposite of the read-direction inference for bit 7 in src/18-unreferenced-1.c. DONE */
int smb_write_verify(u8 reg, u32 val)
{
	u8 back = 0, v = val;                                        /* sp + 6, sp + 7 */
	if (reg >= 10)                                               /* unsigned */
		return 1;
	smb_xfer_88(g80163, g80164, reg, &v);                        /* 0x7fb4 */
	smb_xfer_08(g80163, g80164, reg, &back);                     /* 0x7f94 */
	if (reg >= 7)
		return 1;
	return back == val;                                          /* (back ^ val) < 1 */
}

/* 0x15d4a delay, then watchdog reset with the same writes as loader_reset (src/01-boot-2.c): ETWCFG |= 0x20,
 * EWDKEYR = 0 (wrong key). Returns after the writes (pop25), unlike loader_reset. No reference found. Gap
 * before: 0x15c68-0x15d49 (ends in ret5). DONE */
void delay_then_watchdog_reset(u32 n)
{
	delay_call(n);                                               /* 0xa3dc */
	REG8(0xf01f01) |= 0x20;                                      /* IT83XX_ETWD_ETWCFG */
	REG8(0xf01f07) = 0;                                          /* IT83XX_ETWD_EWDKEYR */
}

/* ================================================================ 4. I2C slave driver, channels A and B */

/*
 * Per-channel state, all le32 in RAM (gp-relative, so not in the inventory RAM lists):
 *   channel A (status 0xf01c0b, data 0xf01c09): rx index 0x804d8, tx buffer 0x804dc, write-done callback
 *     0x804e0, tx index 0x804e4, read-done callback 0x804e8, rx buffer 0x804ec, stop callback 0x804f0.
 *   channel B (status 0xf01c1c, data 0xf01c1a): tx index 0x804c8, rx buffer 0x804cc, rx index 0x804d0,
 *     write-done callback 0x804d4, tx buffer 0x804f4, stop callback 0x804f8, read-done callback 0x804fc.
 * Status bits as tested, with the SLSTA names of ref/it83xx-registers.h: 0x02 SDS (byte), 0x08 RCS (master
 * reads), 0x04 STS (stop), 0x20 SPDS, 0x10 (no name). The register addresses are the ones 0x0cf4 and
 * slave_reset of src/00-boot-1.c and per_tick.c use for the EC link slave (0xf01c08 address, 0xf01c0b status).
 * Every function of this group has no reference outside it, and nothing stores the callbacks except
 * 0x160a4 / 0x160b6, which are themselves unreferenced. Inference: a generic slave driver that this image
 * does not use (the EC link uses its own polling loop).
 */

/* 0x1608c channel A: rx index = tx index = 0. Caller 0x1633e. Gap before: 0x15d68-0x1608b (ends in pop25).
 * DONE */
void i2c_slave_a_reset_idx(void) { le32_store(&g804d8, 0); le32_store(&g804e4, 0); }

/* 0x16098 channel B: rx index = tx index = 0 (0x804d0, 0x804c8). Caller 0x163e4. DONE */
void i2c_slave_b_reset_idx(void) { le32_store(&g804d0, 0); le32_store(&g804c8, 0); }

/* 0x160a4 channel A: store rx buffer, tx buffer and the three callbacks. No reference found. DONE */
void i2c_slave_a_attach(u8 *rx, u8 *tx, void (*wr_done)(), void (*rd_done)(), void (*stop)())
{
	le32_store(&g804ec, rx); le32_store(&g804dc, tx); le32_store(&g804e0, wr_done);
	le32_store(&g804e8, rd_done); le32_store(&g804f0, stop);
}

/* 0x160b6 channel B: same as 0x160a4. No reference found. DONE */
void i2c_slave_b_attach(u8 *rx, u8 *tx, void (*wr_done)(), void (*rd_done)(), void (*stop)())
{
	le32_store(&g804cc, rx); le32_store(&g804f4, tx); le32_store(&g804d4, wr_done);
	le32_store(&g804fc, rd_done); le32_store(&g804f8, stop);
}

/* 0x1633e channel A service; mode selects the SPDS callback. The status register is read again for each test.
 * The callbacks are entered with jral5 r0, so each receives its own address in r0. Caller 0x163c6. DONE */
void i2c_slave_a_service(u32 mode)
{
	if (REG8(0xf01c0b) & 0x02) {
		if (REG8(0xf01c0b) & 0x08) {                             /* master reads: send tx[tx index] */
			REG8(0xf01c09) = tx_a[le32(&g804e4)];                /* lb, zero-extended */
			REG8(0xf01c0b) = 2;
			REG8(0xf01c09) = 0;
			le32_store(&g804e4, le32(&g804e4) + 1);
		} else {                                                 /* master writes: store into rx */
			rx_a[le32(&g804d8)] = REG8(0xf01c09);
			REG8(0xf01c0b) = 2;
			(void)REG8(0xf01c09);                                /* read, value discarded */
			le32_store(&g804d8, le32(&g804d8) + 1);
		}
		return;
	}
	if (REG8(0xf01c0b) & 0x20) {
		REG8(0xf01c0b) = 0x20;
		(mode == 1 ? rd_done_a : wr_done_a)();                   /* 0x804e8 / 0x804e0 */
	} else if (REG8(0xf01c0b) & 0x04) {
		REG8(0xf01c0b) = 4;
		stop_a();                                                /* 0x804f0 */
	} else {
		return;
	}
	i2c_slave_a_reset_idx();                                     /* 0x1608c */
}

/* 0x163c6 channel A interrupt entry: ISR0 = 0x10 (acknowledge IRQ 4), then i2c_slave_a_service(status bit 4
 * set ? 1 : 0). No reference found; not in the interrupt table 0x3300 (src/04-interrupts-1.c). DONE */
void i2c_slave_a_irq(void)
{
	REG8(0xf01100) = 0x10;
	i2c_slave_a_service((REG8(0xf01c0b) & 0x10) ? 1 : 0);        /* 0x1633e */
}

/* 0x163e4 channel B service, same as 0x1633e with the channel B registers and state. Caller 0x1646c. DONE */
void i2c_slave_b_service(u32 mode)
{
	if (REG8(0xf01c1c) & 0x02) {
		if (REG8(0xf01c1c) & 0x08) {
			REG8(0xf01c1a) = tx_b[le32(&g804c8)];                /* tx buffer 0x804f4, lb zero-extended */
			REG8(0xf01c1c) = 2;
			REG8(0xf01c1a) = 0;
			le32_store(&g804c8, le32(&g804c8) + 1);
		} else {
			rx_b[le32(&g804d0)] = REG8(0xf01c1a);                /* rx buffer 0x804cc */
			REG8(0xf01c1c) = 2;
			(void)REG8(0xf01c1a);
			le32_store(&g804d0, le32(&g804d0) + 1);
		}
		return;
	}
	if (REG8(0xf01c1c) & 0x20) {
		REG8(0xf01c1c) = 0x20;
		(mode == 1 ? rd_done_b : wr_done_b)();                   /* 0x804fc / 0x804d4 */
	} else if (REG8(0xf01c1c) & 0x04) {
		REG8(0xf01c1c) = 4;
		stop_b();                                                /* 0x804f8 */
	} else {
		return;
	}
	i2c_slave_b_reset_idx();                                     /* 0x16098 */
}

/* 0x1646c channel B interrupt entry: ISR0 = 0x20 (acknowledge IRQ 5), then i2c_slave_b_service(bit 4 of
 * 0xf01c1c). No reference found. The IRQ 5 entry in use is 0x3ae6 (src/04-interrupts-1.c). DONE */
void i2c_slave_b_irq(void)
{
	REG8(0xf01100) = 0x20;
	i2c_slave_b_service((REG8(0xf01c1c) & 0x10) ? 1 : 0);        /* 0x163e4 */
}

/* 0x160c8 / 0x16154 / 0x161fc / 0x16240 / 0x162b4: per-channel slave set-up, reached only from 0x16284 and
 * 0x162f8 (both with no reference). Register roles follow the channel layout in src/05-init-1.c (status
 * 0xf01c00 / 0xf01c11 / 0xf01c29, ctl 0xf01c01 / 0xf01c12 / 0xf01c2a, ctl2 0xf01c10 / 0xf01c21 / 0xf01c32);
 * the other registers are not in the header (roles unknown). */

/* 0x161fc channel A slave enable, address addr, optional second address addr2 (written as addr2 ^ 0x80).
 * Callers 0x16284, 0x162f8. DONE */
void i2c_slave_a_enable(u8 addr, u32 addr2)
{
	REG8(0xf01c10) |= 0x20;                                      /* ctl2; SLVEN in HOCTL2 of the header */
	REG8(0xf01c0c) = 0x0f;
	REG8(0xf01c08) = addr;                                       /* slave address, as in 0x0cf4 */
	if (addr2 != 0)
		REG8(0xf01c3f) = addr2 ^ 0x80;
	REG8(0xf01c01) = 2;
	REG8(0xf01c01) = 0;
	REG8(0xf01c00) = 0xff;
	REG8(0xf01c0b) = 0xff;
	REG8(0xf01c40) = 3;
}

/* 0x16240 channel B slave enable, same shape: 0xf01c21 |= 0x20, 0xf01c1d = 0x0f, 0xf01c19 = addr,
 * addr2 != 0: 0xf01c44 = addr2 ^ 0x80, 0xf01c12 = 2 then 0, 0xf01c11 = 0xff, 0xf01c1c = 0xff, 0xf01c41 = 3.
 * Callers 0x16284, 0x162f8. DONE */
void i2c_slave_b_enable(u8 addr, u32 addr2);

/* 0x162b4 channel C slave enable, same shape: 0xf01c32 |= 0x20, 0xf01c53 = 0x0f, 0xf01c5a = addr,
 * addr2 != 0: 0xf01c54 = addr2 ^ 0x80, 0xf01c2a = 2 then 0, 0xf01c29 = 0xff, 0xf01c52 = 0xff, 0xf01c42 = 3.
 * Caller 0x162f8. DONE */
void i2c_slave_c_enable(u8 addr, u32 addr2);

/* 0x16154 channel ch (0..2) pin / mode select sel (0..2, else nothing) and interrupt enable.
 * Caller 0x162f8. DONE */
void i2c_slave_select(u32 ch, u32 sel)
{
	if (sel >= 3)                                                /* unsigned; tested inside each branch */
		return;
	if (ch == 0) {
		REG8(0xf01c60) &= 0xfc;  REG8(0xf01c60) |= sel + 1;
		REG8(0xf01100) = 0x10;  REG8(0xf01104) |= 0x10;          /* ISR0 / IER0 bit 4 */
	} else if (ch == 1) {
		REG8(0xf01c60) &= 0xcf;  REG8(0xf01c60) |= (sel + 1) << 4;
		REG8(0xf01100) = 0x20;  REG8(0xf01104) |= 0x20;          /* bit 5 */
	} else if (ch == 2) {
		REG8(0xf01c61) &= 0xfc;  REG8(0xf01c61) |= sel + 1;
		REG8(0xf01100) = 0x40;  REG8(0xf01104) |= 0x40;          /* bit 6 */
	}
}

/* 0x160c8 channel ch (0..2, else nothing) extra set-up from v and m (roles unknown). Caller 0x162f8. DONE
 *   ch 0: 0xf01c5e |= 1, 0xf01c80 = v >> 4, 0xf01c77 |= m,      0xf01c6f |= 0x10
 *   ch 1: 0xf01c62 |= 1, 0xf01c82 = v >> 4, 0xf01c77 |= m << 4, 0xf01c6f |= 0x20
 *   ch 2: 0xf01c64 |= 1, 0xf01c84 = v >> 4, 0xf01c87 |= m,      0xf01c6f |= 0x40
 * (v >> 4 is a logical shift of the full register, stored as a byte.) */
void i2c_slave_extra(u32 ch, u32 v, u32 m);

/* 0x16284 enable slaves A and B: if a < 3: i2c_slave_a_enable(addr_a, addr2_a); if b < 3:
 * i2c_slave_b_enable(addr_b, addr2_b); then 0xf01c26 = 0x19 (also written by smb_init_table 0x9c24). The third
 * argument (r2) is unused; addr2_b is the first stack argument (sp + 0x20 after push25, lbi). No reference
 * found. DONE */
void i2c_slaves_ab_enable(u32 a, u32 b, u32 unused, u8 addr_a, u32 addr2_a, u8 addr_b, u8 addr2_b)
{
	if (a < 3) i2c_slave_a_enable(addr_a, addr2_a);              /* 0x161fc */
	if (b < 3) i2c_slave_b_enable(addr_b, addr2_b);              /* 0x16240 */
	REG8(0xf01c26) = 0x19;
}

/* 0x162f8 set up channel ch as a slave: enable with address addr and no second address (ch 0 passes r1 = ch =
 * 0, ch 1 / 2 pass 0), then i2c_slave_select(ch, sel) and i2c_slave_extra(ch, v, m). ch >= 3 still calls the
 * last two, which then do nothing. No reference found. DONE */
void i2c_slave_setup(u32 ch, u32 sel, u8 addr, u32 v, u32 m)
{
	if (ch == 0)      i2c_slave_a_enable(addr, ch);              /* 0x161fc */
	else if (ch == 1) i2c_slave_b_enable(addr, 0);               /* 0x16240 */
	else if (ch == 2) i2c_slave_c_enable(addr, 0);               /* 0x162b4 */
	i2c_slave_select(ch, sel);                                   /* 0x16154 */
	i2c_slave_extra(ch, v, m);                                   /* 0x160c8 */
}

/* ================================================================ 5. SSPI block 0xf02600, nibble copy */

/*
 * SSPI registers (ref/it83xx-registers.h): 0xf02600 SPIDATA, 0xf02601 SPICTRL1, 0xf02602 SPICTRL2,
 * 0xf02603 SPISTS. Offsets 0x05-0x2e are not in the header (roles unknown). per_tick.c uses this block for
 * the external ADC (adc_read 0x15b4c, spi_xfer 0x15ab0, spi_wait 0x15a46), with start = SPISTS |= 0x10 and
 * busy = SPISTS bit 2.
 */

/* 0x16490 SPISTS |= 0x20, then SPISTS |= 0x02. Callers 0x1650c, 0x16566, 0x164c8 (gap code, no reference).
 * DONE */
void sspi_status_set_20_02(void)
{
	REG8(0xf02603) |= 0x20;
	REG8(0xf02603) |= 0x02;
}

/* 0x164ae GRC23 0xf016e8 = 3, SPICTRL1 = 0x1d, 0xf02605 = 0xc2. Callers 0x157bc, 0x165b6. DONE */
void sspi_ctrl_init(void)
{
	REG8(0xf016e8) = 3;                                          /* IT83XX_GPIO_GRC23 */
	REG8(0xf02601) = 0x1d;
	REG8(0xf02605) = 0xc2;
}

/* 0x164d6 start a byte: SPISTS |= (x & 0xf) ? 0x08 : 0x10; unless bit 7 of x is set, wait while SPISTS bit 2.
 * Callers 0x1650c, 0x16548. Gap before: 0x164c8 (ends in ret5). DONE */
void sspi_start(u8 x)
{
	REG8(0xf02603) |= (x & 0xf) ? 0x08 : 0x10;
	if ((s8)x >= 0)
		while (REG8(0xf02603) & 4)
			;
}

/* 0x1650c read n bytes into 0x81055..: 0xf0260c = 0; per byte SPICTRL2 = 6, sspi_start(0), store SPIDATA;
 * then sspi_status_set_20_02(). No reference found. DONE */
void sspi_read_81055(u32 n)
{
	REG8(0xf0260c) = 0;
	for (u8 *p = &g81055; p != &g81055 + n; p++) {
		REG8(0xf02602) = 6;
		sspi_start(0);                                           /* 0x164d6 */
		*p = REG8(0xf02600);
	}
	sspi_status_set_20_02();                                     /* 0x16490 */
}

/* 0x16548 send one byte: SPICTRL2 = 2, SPIDATA = b, 0xf0260c = c, sspi_start(0); returns 1.
 * Callers 0x186f2, 0x1870a, 0x18752 (batch 22). DONE */
int sspi_send(u8 b, u8 c)
{
	REG8(0xf02602) = 2;
	REG8(0xf02600) = b;
	REG8(0xf0260c) = c;
	sspi_start(0);                                               /* 0x164d6 */
	return 1;
}

/* 0x16566 SSPI set-up; the argument is ignored; returns 1. Caller 0x165c8. DONE */
int sspi_setup_16566(void)
{
	REG8(0xf02602) = 2;
	REG8(0xf02606) = 0x1f;
	REG8(0xf02607) = 8;
	REG8(0xf02609) = 0x13;
	REG8(0xf02608) = 0;
	REG8(0xf0260a) = 2;
	REG8(0xf02622) = 0x0b;
	REG8(0xf02623) = 0xff;
	REG8(0xf0262e) |= 0x13;
	REG8(0xf0260b) = 0x31;
	sspi_status_set_20_02();                                     /* 0x16490 */
	return 1;
}

/* 0x165b6 sspi_ctrl_init(), then GRC23 = 5. Caller 0x648a (frame-only wrapper, src/18-unreferenced-1.c,
 * no reference found). DONE */
void sspi_ctrl_init_grc5(void)
{
	sspi_ctrl_init();                                            /* 0x164ae */
	REG8(0xf016e8) = 5;
}

/* 0x165c8 interrupts off, sspi_setup_16566(0), interrupts on. Caller 0x157bc. DONE */
void sspi_setup_locked(void)
{
	irq_off();                                                   /* 0x91a0 */
	sspi_setup_16566();                                          /* r0 = 0 passed, unused */
	irq_on();                                                    /* 0x9180 */
}

/* 0x165da with interrupts off: SSPI registers 0x10-0x18 and 0x25-0x2d set, g81019 = 0xf02618. Caller 0x157bc.
 * DONE */
void sspi_regs_165da(void)
{
	irq_off();                                                   /* 0x91a0 */
	REG8(0xf02612) = 0;
	REG8(0xf02613) = 0x60;
	REG8(0xf02614) = 0x60;
	REG8(0xf02610) = 0xdf;
	REG8(0xf02611) = 0x1f;
	REG8(0xf02615) = 0;
	REG8(0xf02616) = 0x1c;
	REG8(0xf02625) = 0;
	REG8(0xf02626) = 0;
	REG8(0xf02627) = 0;
	REG8(0xf02628) = 0;
	REG8(0xf0262d) = 2;
	REG8(0xf02617) = 4;
	g81019 = REG8(0xf02618);
	irq_on();                                                    /* 0x9180 */
}

/* 0x157bc SSPI start-up with a 6-byte parameter block p: sspi_regs_1663c(), sspi_ctrl_init(), three times
 * sub_18796(p[0], p[1], p[2], p[3], p[4], p[5]) (batch 22; p re-read each time), GRC23 = 5,
 * sspi_regs_165da(), sspi_setup_locked(). No reference found. Gap before: 0x156bc-0x157bb (ends in ret5).
 * DONE */
void sspi_startup(const u8 *p)
{
	sspi_regs_1663c();                                           /* 0x1663c, src/02-ec-link-i2c-1.c */
	sspi_ctrl_init();                                            /* 0x164ae */
	for (int k = 0; k < 3; k++)                                  /* three separate calls in the code */
		sub_18796(p[0], p[1], p[2], p[3], p[4], p[5]);
	REG8(0xf016e8) = 5;                                          /* IT83XX_GPIO_GRC23 */
	sspi_regs_165da();                                           /* 0x165da */
	sspi_setup_locked();                                         /* 0x165c8 */
}

/* 0x166ba copy 0xa8 bytes 0x80f00 -> 0x80d00 (memcpy 0x3b74, its return value used as the base), then for
 * each byte, with the loop index kept in g80a02 (read back each pass): b = (b & 0xf0) | (b >> 4), i.e. the low
 * nibble becomes a copy of the high nibble. g80a02 is left at 0xa8. No reference found (0x1668c before it ends
 * in ret5). DONE */
void led_copy_high_nibble(void)
{
	u8 *d = memcpy((u8 *)0x80d00, (u8 *)0x80f00, 0xa8);          /* 0x3b74 */
	for (g80a02 = 0; g80a02 < 0xa8; g80a02++) {                  /* unsigned */
		u8 b = d[g80a02];
		d[g80a02] = (b & 0xf0) | (b >> 4);
	}
}
