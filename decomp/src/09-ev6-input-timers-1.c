/*
 * RC74XA controller MCU firmware v322 (FGA80101.RC74XA.322), bank A.
 * Event 6 callees, part 1 (batch 09): event queue and its press / release wrappers, soft timer start and
 * stop, EC status reply queue, power transition steps, key byte queue, wake / sleep interrupt masks,
 * light effects 1 and 2. Conventions: decomp/CONVENTIONS.md.
 *
 * INTC registers: the header defines offsets from CHIP_EC_INTC_BASE but not the base. Names below take
 * the base as 0xf01100 (as per_tick.c does for 0xf01106): +0x02 ISR2, +0x06 IER2, +0x1c ISR6, +0x1d IER6,
 * +0x2c ISR10, +0x2d IER10, +0x34 ISR12, +0x35 IER12. IRQ number = group * 8 + bit.
 * Consumer usage names (0xb5 ... 0x192) are from the USB HID Usage Tables, Consumer page 0x0C.
 */

/* ---------------------------------------------------------------- event queue */

/* 0x44c4 queue_event: 8-entry u16 ring at gp+0x68c (0x8068c), write index gp+0x689, read index
 * gp+0x68a. flag != 0 sets bit 15 (the release wrappers below pass 1, the press wrappers 0).
 * Returns 0xfe when full (write index restored), 0xfa when queued. DONE */
u8 queue_event(u16 code, int flag)
{
	u8 old = g80689;
	u8 next = (u8)(old + 1);
	if (!(next < 8)) next = 0;
	g80689 = next;
	if (g8068a == g80689) {
		g80689 = old;
		return 0xfe;
	}
	if (flag)
		code |= 0x8000;
	((u16 *)&g8068c)[old] = code;
	return 0xfa;
}

/* One-argument forwarders to queue_event(code, flag). Each is push25, store / reload r0 as r1, movi, jal. DONE
 *   0x753a 0x401e   0x755e 0x4022   0x7582 0x4020   0x75a6 0x4024   0x75ca 0x4023   0x75ee 0x4021
 *   0x7612 0x401f   0x7660 0x4002   0x76c0 0x400a   0x7736 0x4009   0x7938 0x4015   0x79ce 0x4016
 *   0x7a14 0x4019   0x7a24 0x401a   0x7a74 0x4025   0x7abc 0x4028   0x7adc 0x4029   0x7afc 0x402a
 *   0x7b20 0x402b
 *   0x7680 0xb6 Scan Previous Track   0x7690 0xcd Play/Pause   0x76a0 0xb5 Scan Next Track
 *   0x76b0 0xb7 Stop   0x7856 0xe2 Mute   0x788c 0xea Volume Decrement   0x789c 0xe9 Volume Increment
 *   0x7918 0x192 AL Calculator
 * Codes with bit 14 set are the vendor event codes (0x4004-0x4007 also come from 0x7cf2 in per_tick.c). */
void ev_401e(int f) { queue_event(0x401e, f); }   /* 0x753a; same shape for every entry above */

/* Press (flag 0) and release (flag 1) pairs. Each is push25, movi55 r0, jal, pop25. DONE
 *   0x754a / 0x7554 -> 0x753a     0x756e / 0x7578 -> 0x755e     0x7592 / 0x759c -> 0x7582
 *   0x75b6 / 0x75c0 -> 0x75a6     0x75da / 0x75e4 -> 0x75ca     0x75fe / 0x7608 -> 0x75ee
 *   0x7622 / 0x762c -> 0x7612     0x7714 / 0x771e -> 0x7706     0x7a84 / 0x7a8e -> 0x7a74
 *   0x7b0c / 0x7b16 -> 0x7afc     0x7b30 / 0x7b3a -> 0x7b20
 *   release only: 0x76ec -> 0x76c0, 0x7882 -> 0x7856, 0x78c8 -> 0x788c, 0x78ee -> 0x789c,
 *                 0x7964 -> 0x7938, 0x79fa -> 0x79ce
 * 0x75da is queue_modifier_event in per_tick.c. */
void ev_401e_press(void)   { ev_401e(0); }        /* 0x754a */
void ev_401e_release(void) { ev_401e(1); }        /* 0x7554 */

/* Press wrappers that check the EC status line first: when g80111 == 1 they raise event 8 instead
 * (r1 = 1 is stored, as in button_press). DONE
 *   0x76d0 -> 0x76c0(0)   0x7866 -> 0x7856(0)   0x78ac -> 0x788c(0)   0x78d2 -> 0x789c(0)
 *   0x7948 -> 0x7938(0)   0x79de -> 0x79ce(0) */
void ev_400a_press(void)                          /* 0x76d0 */
{
	if (g80111 == 1) {
		g80008 = 1;
		return;
	}
	ev_400a(0);                                  /* 0x76c0 */
}

/* 0x7636 Xbox button down: bit 10 of the button word gp+0x506, then usb_wake_on_input. DONE */
void xbox_press(void)
{
	gp16(0x506) |= 0x400;
	usb_wake_on_input();                         /* 0xfe62 */
}

/* 0x764a Xbox button up. DONE */
void xbox_release(void)
{
	gp16(0x506) &= ~0x400;
	usb_wake_on_input();                         /* 0xfe62 */
}

/* 0x7706 key 2 into the key ring through 0xbb3e (flag 0 down, 1 up). DONE */
void key2(int f) { key_ring_put(2, f); }        /* 0xbb3e */

/* 0x7746 / 0x778a / 0x77ce / 0x7812 event with auto-repeat timer. Queue the event, then:
 * flag 0 sets bit "set" of g80380, clears bit "other", starts soft timer t with period 70 and offset 500
 * (first expiry after 570 calls of soft_timers_tick, then every 70); flag != 0 clears bit "set" and stops t.
 * The releasing path does not touch bit "other". DONE
 *            code    timer  set   other
 *   0x7746   0x4006  3      0x08  0x10
 *   0x778a   0x4007  4      0x10  0x08
 *   0x77ce   0x4004  1      0x02  0x04
 *   0x7812   0x4005  2      0x04  0x02 */
void ev_4006_repeat(int f)                       /* 0x7746, the other three differ only in the constants */
{
	queue_event(0x4006, f);
	if (f == 0) {
		g80380 = (g80380 & ~0x10) | 0x08;
		soft_timer_start(3, 70, 500);            /* 0x8050 */
	} else {
		g80380 &= ~0x08;
		soft_timer_stop(3);                      /* 0x801c */
	}
}

/* ---------------------------------------------------------------- soft timers (see soft_timers_tick 0x8086) */

/* 0x801c stop soft timer i: count (0x80390), period (0x803a0), offset (0x803b0) = 0, clear bit i of g803c0. DONE */
void soft_timer_stop(int i)
{
	g80390[i] = 0;
	g803a0[i] = 0;
	g803b0[i] = 0;
	g803c0 &= ~(1 << i);
}

/* 0x8050 start soft timer i: count 0, period, offset, clear bit i of g803c0. DONE */
void soft_timer_start(int i, u16 period, u16 offset)
{
	g80390[i] = 0;
	g803a0[i] = period;
	g803b0[i] = offset;
	g803c0 &= ~(1 << i);
}

/* ---------------------------------------------------------------- EC status reply and power transitions */

/* 0x843e status_reply: queue a status byte for the EC. Ring 0x8015a[4], write index 0x8015e (wraps at 4),
 * count 0x80160 (read side 0x8015f in 02-ec-link-i2c-1.c). flag != 0 sets g80043 = 1 even when full. DONE */
void status_reply(u8 code, int flag)
{
	if (flag)
		g80043 = 1;
	if (g80160 < 4) {
		g8015a[g8015e] = code;
		u8 n = (u8)(g8015e + 1);
		g8015e = (n < 4) ? n : 0;
		g80160++;
	}
}

/* Steps of power_transition 0x864a (per_tick.c). lights(n) = 0x1819e(n), not read here. sub_6afc, sub_6afe,
 * sub_879c and sub_87a0 are empty (02-ec-link-i2c-1.c). */

/* 0x8558 transition 0x05 (0 -> 5). DONE */
void pt_0_to_5(void)  { status_d0(0xd0, 0); lights(2); g80a07 = 0; }            /* 0x8b5e */

/* 0x8576 transition 0x03 (0 -> 3). DONE */
void pt_0_to_3(void)  { lights(3); sub_6afc(); sub_879c(); sub_87a0(); g80a07 = 0; key_queue_reset(); }   /* 0x9872 */

/* 0x859a transition 0xc3 (0 -> 0xc3). DONE */
void pt_0_to_c3(void) { lights(3); sub_6afc(); light_flag_to_80115(); sub_879c(); sub_87a0(); g80a07 = 0; key_queue_reset(); }   /* 0x187f2 */

/* 0x85c2 transition 0x04 (0 -> 0xd3). DONE */
void pt_0_to_d3(void) { g80111 = 1; lights(3); }

/* 0x85d6 transition 0x50 (5 -> 0). DONE */
void pt_5_to_0(void)  { lights(1); stick_power_up(); }                            /* 0x8e76 */

/* 0x85f2 transition 0x30 (3 -> 0). DONE */
void pt_3_to_0(void)  { sub_6afe(); lights(4); }

/* 0x8600 transition 0x3c (0xc3 -> 0). DONE */
void pt_c3_to_0(void) { sub_6afe(); light_flag_from_80115(); lights(4); stick_power_up(); }   /* 0x18810, 0x8e76 */

/* 0x8622 transition 0x35 and 0x863c transition 0x45: identical bodies. DONE */
void pt_3_to_5(void)  { status_d0(0xd0, 0); }
void pt_d3_to_5(void) { status_d0(0xd0, 0); }

/* 0x8630 transition 0x40 (0xd3 -> 0). DONE */
void pt_d3_to_0(void) { lights(4); }

/* ---------------------------------------------------------------- copy, key byte queue */

/* 0x8f18 copy len bytes from src to dst, forward, byte by byte (the loop compares (u16)(p - dst) < len). DONE */
void mem_copy(u8 *dst, const u8 *src, u16 len)
{
	for (u8 *p = dst; (u16)(p - dst) < len; p++)
		*p = src[p - dst];
}

/* 0x9626 put one byte into the 64-byte ring 0x80200 read by the type 3 (keyboard) report path
 * (event 2 is raised when 0x80051 != 0x80050). Write index 0x80051, read index 0x80050.
 * On overflow the write index is set back to g80052 and that slot cleared; returns 0, else 1.
 * What g80052 holds is not read here. DONE */
u8 key_byte_put(u8 b)
{
	g80200[g80051] = b;
	g80051++;
	if (!(g80051 < 0x40))
		g80051 = 0;
	if (g80050 != g80051)
		return 1;
	g80051 = g80052;
	g80200[g80051] = 0;
	return 0;
}

/* 0x984a clear g80040 bit 4 and the bytes 0x8004b, 0x8018d, 0x8018e, 0x80120, 0x80121. DONE */
void key_state_clear(void)
{
	g80040 &= ~0x10;
	g8004b = 0;
	g8018d = 0; g8018e = 0;
	g80120 = 0; g80121 = 0;
}

/* 0x9872 reset the key byte queue: clear 0x8006d-0x8007f and the ring 0x80200-0x8023f, both indices,
 * bit 2 of g80054 and g8004a, then key_state_clear. DONE */
void key_queue_reset(void)
{
	memset(&g8006d, 0, 0x80080 - 0x8006d);
	memset(&g80200, 0, 0x40);
	g80050 = 0;
	g80051 = 0;
	g80054 &= ~4;
	g8004a = 0;
	key_state_clear();                           /* 0x984a */
}

/* 0x98be returns 1. DONE */
int sub_98be(void) { return 1; }

/* 0xa3f4 key byte with mode: 2 = nothing (sub_98be is always 1), 1 = 0xf0 first, other = byte only.
 * Inference: 0xf0 is the PS/2 scan code set 2 break prefix. DONE */
void key_byte_mode(u8 b, u8 mode)
{
	if (sub_98be() != 0 && mode == 2)
		return;
	if (mode == 1)
		key_byte_put(0xf0);
	key_byte_put(b);
}

/* 0xa6d8 key code to key bytes. Codes 0x01-0x7f (and 0) go to key_byte_mode directly. Codes with bit 7
 * set index the 2-byte table 0x190d8[code & 0x7f] = {arg, handler}; handler indexes the word table
 * 0x19bd0 = {0xa3f4, 0xa952, 0xa418, 0xa4d2, 0xab22, 0xa51e, 0xabd8, 0xa3e4}; the call is handler(arg, mode).
 * Handlers used by the first 0x70 entries: 0, 1, 4, 5, 6, 7. DONE */
void key_code_out(u8 code, u8 mode)
{
	if (code == 0 || (s8)code >= 0) {
		key_byte_mode(code, mode);               /* 0xa3f4 */
		return;
	}
	const u8 *e = (const u8 *)0x190d8 + (code & 0x7f) * 2;
	void (*h)(u8, u8) = ((void (**)(u8, u8))0x19bd0)[e[1]];
	h(e[0], mode);
}

/* ---------------------------------------------------------------- sleep / wake interrupt masks */

/* 0x73d8 before standby: WUC 0xf01b02 (WUEMR3) |= 3, INTC 0xf0111d (IER6) |= 3 (IRQ 48, 49). DONE */
void wake_irq_6_on(void)
{
	REG8(0xf01b02) |= 3;
	REG8(0xf0111d) |= 3;
}

/* 0x73f4 after wake: IER6 &= ~3, 0xf01b06 (WUESR3) = 3, 0xf0111c (ISR6) = 3. DONE */
void wake_irq_6_off(void)
{
	REG8(0xf0111d) &= ~3;
	REG8(0xf01b06) = 3;
	REG8(0xf0111c) = 3;
}

/* 0x7410 before standby: IER10 0xf0112d |= 4, then |= 8 (IRQ 82, 83). DONE */
void wake_irq_10_on(void)
{
	REG8(0xf0112d) |= 4;
	REG8(0xf0112d) |= 8;
}

/* 0x742e after wake: per bit, mask in IER10 and write the bit to WUC 0xf01b15 (name not in the header),
 * then ISR10 0xf0112c = 0x0c. DONE */
void wake_irq_10_off(void)
{
	REG8(0xf0112d) &= ~4;
	REG8(0xf01b15) = 4;
	REG8(0xf0112d) &= ~8;
	REG8(0xf01b15) = 8;
	REG8(0xf0112c) = 0x0c;
}

/* 0xa35a before standby: mask IRQ 96 (IER12 0xf01135 bit 0) and clear its status (ISR12 0xf01134 = 1),
 * mask IRQ 20 (IER2 0xf01106 bit 4, PS2_0 in the header) and clear it (ISR2 0xf01102 = 0x10). DONE */
void irq_96_20_off(void)
{
	REG8(0xf01135) &= ~1;
	REG8(0xf01134) = 1;
	REG8(0xf01106) &= ~0x10;
	REG8(0xf01102) = 0x10;
}

/* 0xa384 after wake: clear and unmask IRQ 96 and IRQ 20. DONE */
void irq_96_20_on(void)
{
	REG8(0xf01134) = 1;
	REG8(0xf01135) |= 1;
	REG8(0xf01102) = 0x10;
	REG8(0xf01106) |= 0x10;
}

/* 0xac4a enter deep doze: ECPM PLLCTRL 0xf01e03 = 3 (EC_PLL_DEEP_DOZE), read back, "standby wake_grant",
 * return. The listing file stops at 0xac58; the ret5 at 0xac5c was read with objdump. DONE */
void deep_doze(void)
{
	REG8(0xf01e03) = 3;
	(void)REG8(0xf01e03);
	__standby_wake_grant();
}

/* ---------------------------------------------------------------- USB */

/* 0xbb02 put a key into the 10-entry ring 0x803d6 (write index 0x803d1, wraps at 10) and set g803d0 = 1
 * (0xb73e then converts it, per_tick.c). While USB is suspended with remote wakeup armed, also queue
 * event 0x402c. DONE */
void key_ring_byte(u8 k)
{
	g803d0 = 1;
	g803d6[g803d1] = k;
	u8 n = (u8)(g803d1 + 1);
	g803d1 = (n < 10) ? n : 0;
	if (usb_suspended_wake_armed())              /* 0xbaec */
		queue_event(0x402c, 0);
}

/* 0xbb3e key into the ring: mode 0 -> k & 0x7f, mode 1 -> k | 0x80, other -> 0. DONE */
void key_ring_put(u8 k, int mode)
{
	if (mode == 0)      k &= 0x7f;
	else if (mode == 1) k |= 0x80;
	else                k = 0;
	key_ring_byte(k);
}

/* 0xbdbc USB restart: interrupts off, 0xf02f52-block register 0xf02f50 = 8 (name not in the header),
 * delay(10), USB start-up state 0x800d6 = 0, interrupts on. DONE */
void usb_restart(void)
{
	irq_off();                                   /* 0x91a0 */
	REG8(0xf02f50) = 8;
	delay(10);                                   /* 0xa3ae */
	g800d6 = 0;
	irq_on();                                    /* 0x9180 */
}

/* ---------------------------------------------------------------- lights */

/* 0x3da8 brightness target g80a15 as a level: 0x80 -> 1, 0xaa -> 2, 0xff -> 3, other -> 0. DONE */
u8 brightness_level(void)
{
	u8 b = g80a15;
	if (b == 0xaa) return 2;
	if (b == 0xff) return 3;
	return (u32)(b - 128) < 1;
}

/* 0xd48e effect request 0 starter: lights off, GPIO 0xf01808 = 0xff, effect 1 every 5th step. DONE */
void effect_request0_start(void)
{
	light_fill_81a(0, 0, 0);                     /* 0x16ac6 */
	led_out_fill(0, 0, 0);                       /* 0x18afa */
	g80a0f = 0xff;
	REG8(0xf01808) = 0xff;
	le32_store(&g80a28, 0);
	g80a14 = 0xff;
	g80a15 = 0xff;
	g80a9e = 5;
	g80a2c = 1;
}

/* 0xd9f0 effect request 1 starter: as 0xd48e without the GPIO write, running effect 2. DONE */
void effect_request1_start(void)
{
	light_fill_81a(0, 0, 0);
	led_out_fill(0, 0, 0);
	g80a0f = 0xff;
	le32_store(&g80a28, 0);
	g80a14 = 0xff;
	g80a15 = 0xff;
	g80a9e = 5;
	g80a2c = 2;
}

/* 0xd9d4 effect 1 tick: every g80a9e-th step of the effect counter. DONE */
void effect1_tick(void)
{
	if (le32(&g80a28) % g80a9e == 0)             /* divr, unsigned */
		effect1_step();
}

/* 0xd742 effect 1 step: fade in over 30 steps, end after 99.
 * Tables (lb, zero-extended): 0x19e60 = 0, 8, 16 ... 232, 255 (index 0..30), 0x19e80 = 255, 232, 224 ... 8, 0.
 * LEDs 0-3 read 0x19e80[(g80129 - 1) * 4 + i] for g80129 = 1..99, index up to 395: past index 31 this reads
 * 0x19ea0, the 0x19eb8 curve and the bytes after it (not identified). DONE */
void effect1_step(void)
{
	int i;
	g80129++;
	if ((g800e9 & 1) && g8201c == 0) {
		u8 t = tab_19e60[g80129 < 31 ? g80129 : 30];
		for (i = 0; i < 8; i++) {                /* unrolled, 0xd778-0xd8d0, divsr */
			g81300[i] = gp8(0x560 + 3 * i) * t / 255;
			g81400[i] = gp8(0x561 + 3 * i) * t / 255;
			g81500[i] = gp8(0x562 + 3 * i) * t / 255;
		}
		led_out_copy();                          /* 0x18b6e */
	}
	if (g80129 < 100) {
		for (i = 0; i < 4; i++) {                /* r9 = 0xfff7eb00 turns the 0x81500 pointer into i */
			const u8 *t = &tab_19e80[(g80129 - 1) * 4 + i];
			g81500[i] = g80a9b * *t / 255;
			g81400[i] = g80a9c * *t / 255;
			g81300[i] = g80a9d * *t / 255;
		}
	} else {
		g8012f = 1;                              /* settings changed: saved by 0x63ba */
		g80129 = 0;
		g80a2c = 0;
		g8012e = 0xff;
		g8201c = 0;
	}
	if (!(g800e4 & 2))
		for (i = 0; i < 4; i++) g81300[i] = g81400[i] = g81500[i] = 0;
	sub_17ebe();                                 /* 0x17ebe light PWM output (12 channels) */
}

/* 0xdb88 side light colour for effect 2 (same shape as 0xe30e in batch 10). t = 0x19ea0[g8012b]. DONE */
void effect2_side_colour(void)
{
	if (g80140 == 1 || !(g800e4 & 0x40)) {
		light_colour_slot(0xff, 0, 0, 0);        /* 0x16b14 */
		return;
	}
	u8 t = tab_19ea0[g8012b];
	light_colour_slot(0xff, (u8)(g80a9b * t / 255), (u8)(g80a9c * t / 255), (u8)(g80a9d * t / 255));   /* divsr */
}

/* 0xdbe4 effect 2 step (started by request 1): fade out over 30 steps, then request power-off.
 * LEDs 0-3 read 0x19ea0[(g8012b - 1) * 4 + i], index 0..119: past index 23 this is the 0x19eb8 curve and
 * the bytes after it. The 8-LED fade uses 0x19e80 (255 down to 0). g80112 = 1 is the power-off request
 * that power_off_request (0x8484) acts on in state 5 (status 0xd1 to the EC, sticks powered down). DONE */
void effect2_step(void)
{
	int i;
	u8 n = (u8)(g8012b + 1);
	if (n < 31) {
		g8012b = n;
		for (i = 0; i < 4; i++) {
			const u8 *t = &tab_19ea0[(g8012b - 1) * 4 + i];
			g81500[i] = g80a9b * *t / 255;
			g81400[i] = g80a9c * *t / 255;
			g81300[i] = g80a9d * *t / 255;
		}
		if (g800e9 & 8) {
			u8 t = tab_19e80[g8012b < 31 ? g8012b : 30];
			for (i = 0; i < 8; i++) {            /* unrolled, 0xdca0-0xddf8, divsr */
				g81300[i] = gp8(0x560 + 3 * i) * t / 255;
				g81400[i] = gp8(0x561 + 3 * i) * t / 255;
				g81500[i] = gp8(0x562 + 3 * i) * t / 255;
			}
			led_out_copy();                      /* 0x18b6e */
		}
	} else {
		g80112 = 1;
		g8012b = 0;
		REG8(0xf01808) = 0;
		REG8(0xf01839) = 0;
		led_out_fill(0, 0, 0);                   /* 0x18afa */
		g80a2c = 0xff;
	}
	effect2_side_colour();                       /* 0xdb88 */
	if ((s8)g800e4 >= 0)                         /* lbsi: bit 7 clear */
		for (i = 0; i < 4; i++) g81300[i] = g81400[i] = g81500[i] = 0;
	sub_17ebe();
}

/* ---------------------------------------------------------------- empty */

/* 0x717e, 0x7180, 0x72d4, 0x72d6, 0x72d8, 0x72da, 0x739a, 0x739c, 0x739e: ret5 only (soft timer jobs in ev6). DONE */
