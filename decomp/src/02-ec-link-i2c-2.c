/*
 * RC74XA controller MCU firmware v322 (FGA80101.RC74XA.322), bank A.
 * Hand decompilation, batch 02-ec-link-i2c-2, read from decomp/all/fn_<addr>.dis (stock image).
 * RAM: g8xxxx = byte at 0x8xxxx (gp = 0x80000). Peripherals 0xf01xxx / 0xf02xxx (IT83xx map).
 * Status per function: DONE = every instruction accounted for.
 */

/* ---------------------------------------------------------------- EC write commands */

/* 0x80d0 EC write command dispatcher, one call per data byte d (i2c_command_parser 0xad1a, state 3,
 * write direction). Command = g80101. Switch: index g80101 - 1 (unsigned < 0x18), halfword offsets
 * at 0x80f4 added to 0x80f4 (table 0x80f4-0x8123). Commands 0, 3, 9-12, 18, 19, 22, 23 and > 24
 * go to 0x8402 (return). 0x83fe is the shared tail trace2_put(code) of commands 7, 16 and 24.
 * Inventory RAM 0x82000 and periph 0xf01000 are sethi bases only. DONE */
void ec_command(u8 d)
{
	switch (g80101) {
	case 1:                                          /* 0x8124 requested power state */
		g8010e = d;
		if (d == 0) g8202f = 0;
		if (g8201c == 0 && g8010e == 0)
			latch_8205a(3, 0x60, 3);                 /* 0x133a0 */
		if (g8010e == 5) g8201b = 0;
		return;
	case 2:                                          /* 0x8166 */
		if (d == 1) sub_6afe();                      /* empty */
		else if (d == 0) { sub_6afc(); sub_879c(); sub_87a0(); }   /* all empty */
		else return;
		g80113 = d;
		return;
	case 4:                                          /* 0x8186 */
		if (d == 1 || d == 0) g80114 = d;
		return;
	case 5:                                          /* 0x8194 */
		g80140 = d;
		if (d == 0)
			latch_8205a(1, 0x60, 3);                 /* 0x133a0 */
		g820a1 = 0;
		g820a2 = 0;
		return;
	case 6:                                          /* 0x81b8 */
		g80127 = d;
		return;
	case 7:                                          /* 0x81be */
		if (d != 0) {                                /* 0x81fc */
			trace(0xae);                             /* 0x6050 */
			trace2_put(0xa6);                        /* 0x6030 */
			g8010e = 0;
			return;
		}
		g820b0 = 0;
		g820af = 0;
		g8010e = 0xc3;                               /* movi -61 */
		trace2_put(0xa5);
		trace(0xad);
		if (g80140 != 1) return;
		stick_power_down();                          /* 0x8ebc */
		trace2_put(0xa1);                            /* 0x83fe */
		return;
	case 8:                                          /* 0x8214 */
		if (d != 0) status_d0(0xd0, 0);              /* 0x8b5e: 0xf01d29 bit 7 off, g80104 = 0 */
		return;
	case 13:                                         /* 0x8224 built-in map set: 4 if d & 0xc0, else 1 */
		load_builtin_maps(((s8)d < 0 || (d & 0x40)) ? 4 : 1);   /* 0xfcc6, bmski33 #6 = bit 6 */
		return;
	case 14:                                         /* 0x8238 low pulse on GPB7, d ignored */
		REG8(0xf01602) &= 0x7f;                      /* IT83XX_GPIO_GPDRB, fexti33 #6 */
		delay_masked(5);                             /* 0xa3c8 */
		REG8(0xf01602) |= 0x80;
		return;
	case 15:                                         /* 0x825a to the loader, d ignored */
		REG8(0xf01100) = 0x10;                       /* ISR0 bit 4, acknowledge */
		REG8(0xf01c08) = 0;                          /* slave address off */
		sspi_regs_1663c();                           /* 0x1663c */
		spi_regs_188f6();                            /* 0x188f6 */
		enter_loader();                              /* 0x4c4e, does not return */
		return;                                      /* pop25 at 0x8276, unreached */
	case 16:                                         /* 0x8278 input off (0) / on (1) */
		if (d == 0) {
			if (g82089) { g8209f = g82089; g820a0 = 0; g82089 = 0; }   /* zeh33 of a byte: no-op */
			if (g80140 == 1) { g82037 = 1; g82034 = 1; }
			if (g82068) {
				g82033 = g80a15;
				set_80a15(0);                        /* 0x87a2: g80a15 = 0 */
				trace(0xb3);
				g82068 = 0;
				pwm_duty_save_off();                 /* 0x14aa4 */
			}
			trace2_put(0xa2);                        /* 0x83fe */
		} else if (d == 1) {                         /* 0x82e8 */
			u16 v = le16(&g8209f);
			if (v) { g82089 = (u8)v; g8208a = 0; g8209f = 0; g820a0 = 0; }
			if (g82034 == 1) { g82034 = 0; g82037 = 0; }
			if (g82068 == 0) {
				g8201c = 0;
				g80a15 = g82033;
				g82068 = 1;
				pwm_duty_restore();                  /* 0x14ae8 */
				trace(0xb4);
			}
			trace2_put(0xa3);                        /* 0x83fe */
		}
		return;
	case 17:                                         /* 0x8358 */
		if (d != 1) return;
		g8010e = 0;
		g8201c = 1;
		trace2_put(0xa4);
		trace(0xaf);
		return;
	case 20:                                         /* 0x837c */
		if (d != 1) return;
		g82034 = 0;
		REG8(0xf01603) &= 0x7f;                      /* IT83XX_GPIO_GPDRC bit 7 */
		g8202f = 1;
		return;
	case 21:                                         /* 0x839e */
		if (d == 1) {
			if (g82069 == 1) return;
			u8 duty = REG8(0xf01808);                /* IT83XX_PWM_DCR6, read before the stores */
			g82069 = 1;
			g8206a = duty;
		} else if (d == 0)                           /* 0x83c0 */
			g82069 = 2;
		return;
	case 24:                                         /* 0x83ce */
		if (d == 1)      { g82207 = 1; trace(0xb0); trace2_put(0xa7); }
		else if (d == 0) { g82207 = 0; trace(0xb1); trace2_put(0xa8); }   /* 0x83e8 */
		return;
	default:                                         /* 0x8402 */
		return;
	}
}

/* ---------------------------------------------------------------- interrupt mask and transfer timeout */

/* 0x9180 irq_on: push25 frame around int_mask_restore 0x9170 (int_mask = 0x40010002, dsb).
 * PSW.GIE is not touched. 13 callers. DONE */
void irq_on(void)
{
	int_mask_restore();                              /* 0x9170 */
}

/* 0x91a0 irq_off: int_mask_clear 0x9194 (int_mask = 0, dsb), then four nop. GIE not touched. DONE */
void irq_off(void)
{
	int_mask_clear();                                /* 0x9194 */
	/* 4 x nop */
}

/* 0xa2c0 load the transfer poll budget: le32 g8017c = n * 34 (mul33, 32-bit word store). DONE */
void timeout_start(u32 n)
{
	*(u32 *)0x8017c = n * 0x22;
}

/* 0xa2ce le32 g8017c = 0. DONE */
void timeout_stop(void)
{
	*(u32 *)0x8017c = 0;
}

/* 0xa2da one poll step of the budget: returns 1 when it is already 0, else decrements it, stalls with
 * two writes of 0 to 0xf0200b (GCTRL_WNCKR, see delay 0xa3ae) and returns 0. This is the
 * timeout_expired() of i2c_command_parser in per_tick.c. It does not reset anything: the reset on
 * expiry is i2c_channel_reset_pulse(0) 0x9c5a, called by 0xad1a at 0xae50. DONE */
int timeout_expired(void)
{
	u32 n = *(u32 *)0x8017c;
	if (n == 0) return 1;
	*(u32 *)0x8017c = n - 1;
	REG8(0xf0200b) = 0;
	REG8(0xf0200b) = 0;
	return 0;
}

/* ---------------------------------------------------------------- trace ring 2 */

/* 0x60dc main loop (0x248c): clear trace ring 2 when g8037f bit 7 is set. The push25 frame is only
 * built on the call path. DONE */
void trace2_clear_if_requested(void)
{
	if (g8037f >> 7)
		trace2_clear();                              /* 0x60a0 */
}

/* 0x60a0 (callee, listed in per_tick.c, read here for 0x60dc): g8037e = 0, then while g8037e < 0x7e
 * { g80300[g8037e] = 0; g8037e++; }, g8037e = 0, g8037f &= 0x7f (fexti33 #6 keeps bits 0..6, so it
 * clears the request bit 7; per_tick.c line 901 says "keep only bit 6", which is wrong). DONE */
void trace2_clear(void)
{
	for (g8037e = 0; g8037e < 0x7e; g8037e++)
		g80300[g8037e] = 0;
	g8037e = 0;
	g8037f &= 0x7f;
}
