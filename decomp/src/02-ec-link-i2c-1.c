/*
 * RC74XA controller MCU firmware v322 (FGA80101.RC74XA.322), bank A.
 * Hand decompilation, batch 02-ec-link-i2c-1, read from decomp/all/fn_<addr>.dis (stock image).
 * RAM: g8xxxx = byte at 0x8xxxx (gp = 0x80000). Peripherals 0xf01xxx / 0xf02xxx (IT83xx map).
 * Status per function: DONE = every instruction accounted for.
 */

/* ---------------------------------------------------------------- USB EP0 and the loader entry */

/* 0x4bf4 write len bytes to EP0 and arm it. Control register 0xf02f40 (EP0, see usb_service in per_tick.c).
 * r3 = (0 < len) is loaded before the call, but ep_fifo_write (0x4aea) never reads r3. DONE */
int ep0_write(u8 *buf, u8 len, int toggle)
{
	ep_fifo_write(buf, len, 0);                  /* 0x4aea, endpoint table entry 0 */
	u8 c = REG8(0xf02f40);
	if (toggle) c |= 5;
	else        c = (c & ~4) | 1;
	REG8(0xf02f40) = c;
	REG8(0xf02f40) |= 0x22;
	return 1;
}

/* 0x4c30 zero-length EP0 IN packet with toggle set, and control state u->b1 = 4.
 * usb_service (per_tick.c) treats b1 == 4 as the SET_ADDRESS status stage (writes u->b0 to 0xf02f54
 * on the next IN completion). 8 callers. DONE */
int ep0_send_zlp(void)
{
	u8 zero = 0;                                 /* sp+4 */
	struct usbctl *u = *(void **)(gp + 0x4b8);
	u->b1 = 4;
	ep0_write(&zero, 0, 1);
	return 1;
}

/* 0x4c4e leave the application for the loader. Callers (0x3c22 USB update, 0x8272 EC command 15,
 * 0xc0ca USB update) first write 0xf01100 = 0x10 and 0xf01c08 = 0 (slave address off), then call
 * 0x1663c and 0x188f6; 0x4c4e itself does not call those two.
 * Does not return. DONE (purpose of the 0xe000 branch unexplained, see note) */
void enter_loader(void)
{
	irq_set(0);                                  /* 0x913a: GIE off, int_mask = 0 */
	ep0_send_zlp();                              /* 0x4c30 */
	delay_call(5);                               /* 0xa3dc */
	REG8(0xf02f50) = 8;                          /* USB controller register, name unknown */
	delay_call(1000);
	REG8(0xf020ff) = 0x99;                       /* GCTRL + 0xff, not in the header */
	if ((REG8(0xf01080) & 5) == 5)               /* register not in the header */
		goto *0xe000;                            /* "j 0xe000" */
	goto *0x1e000;                               /* ITE loader (BOOT-AND-EC.md) */
}
/* Note: 0xe000 is not a function entry in this image. It lies inside function 0xdee2
 * (body 0xdee2-0xe2e3); the instruction there is "mul33 $r3, $r0" in the middle of an arithmetic
 * sequence. Why the code would jump there when bits 0 and 2 of 0xf01080 are set is not explained
 * by anything read here. */

/* ---------------------------------------------------------------- interrupts and delays */

/* 0x913a set global interrupts. on != 0: int_mask = 0x40010002, GIE on. on == 0: GIE off, int_mask = 0.
 * Each mtsr / setgie is followed by dsb. Returns the previous GIE (PSW bit 0). DONE */
int irq_set(int on)
{
	int old = mfsr(PSW) & 1;
	if (!on) {
		setgie_d();
		mtsr(INT_MASK, 0);
	} else {
		mtsr(INT_MASK, 0x40010002);
		setgie_e();
	}
	return old;
}

/* 0x9194 int_mask = 0 (GIE unchanged), dsb. DONE */
void int_mask_clear(void)
{
	mtsr(INT_MASK, 0);
}

/* 0xa3ae busy delay: n units of 70 writes of 0 to 0xf0200b (GCTRL_WNCKR). Unit unknown
 * (it depends on how long one WNCKR write stalls). n is a 32-bit count. DONE */
void delay(u32 n)
{
	for (; n; n--)
		for (int i = 0x46; i; i--)
			REG8(0xf0200b) = 0;
}

/* 0xa3c8 delay with the interrupt mask cleared, then restore int_mask = 0x40010002 (0x9170). DONE */
void delay_masked(u32 n)
{
	int_mask_clear();                            /* 0x9194 */
	delay(n);                                    /* 0xa3ae */
	int_mask_restore();                          /* 0x9170 */
}

/* 0xa3dc delay(n) wrapper (push25 frame only). 9 callers. DONE */
void delay_call(u32 n)
{
	delay(n);                                    /* 0xa3ae */
}

/* ---------------------------------------------------------------- EC link replies and status */

/* 0x6030 append one byte to the second trace ring 0x80300 (126 bytes, indices 0..0x7d, index 0x8037e).
 * Unconditional (0x6070 trace2 is the variant gated by 0x8037f bit 0). Called from the EC command
 * handlers 0x81d8, 0x8208, 0x836e, 0x83fe, from 0xbc34 and six times from 0x54a2-0x54c0. DONE */
void trace2_put(u8 code)
{
	u8 i = g8037e;
	u8 next = i + 1;
	if (next == 0x7e) next = 0;
	g8037e = next;
	g80300[i] = code;
}

/* 0x8406 pop the next status byte for EC read command 0 (only caller: i2c_reply 0xaca0, which then
 * sets 0xf01603 bit 4). Ring 0x8015a[4], read index 0x8015f (wraps at 4), count 0x80160
 * (filled by status_reply 0x843e). The byte is returned even when the count is already 0.
 * When the count reaches 0, g80043 = 0. DONE */
u8 status_reply_pop(void)
{
	u8 b = g8015a[g8015f];
	u8 i = g8015f + 1;
	if (i >= 4) i = 0;
	g8015f = i;
	if (g80160) {
		if (--g80160 == 0)
			g80043 = 0;
	}
	return b;
}

/* 0x8b5e status 0xd0 line. Acts only for code 0xd0.
 * g80104 is what EC read command 1 returns, inverted: i2c_reply 0xaca0 answers (g80104 == 0).
 * fexti33 $r0, #6 keeps bits 0..6. DONE */
void status_d0(u8 code, u8 on)
{
	if (code != 0xd0) return;
	if (on == 1) {
		REG8(0xf01d29) |= 0x80;
		REG8(0xf01d33) = 1;                      /* attention line in ev8_ec_attention (per_tick.c, inference there) */
	} else if (on == 0) {
		REG8(0xf01d29) &= 0x7f;
	} else
		return;
	g80104 = on;
}

/* 0xaedc number of nonzero bytes among the 20 bytes at p (not a strlen: it does not stop at 0).
 * i2c_reply 0xaca0 uses it with p = 0x2010 for EC read command 2, whose first reply byte is this count
 * and byte i the ROM byte 0x2010 + i - 1. 0x2010 holds "FGA80101.RC74XA.322\0" (19 nonzero bytes).
 * Also called from 0x3ee4. DONE */
u8 count_nonzero_20(const u8 *p)
{
	u8 n = 0;
	for (const u8 *e = p + 20; p != e; p++)
		if (*p) n++;
	return n;
}

/* 0x9c5a reset pulse for I2C channel ch: table 0x199e0, 0x2c bytes per channel, word 0 = register
 * pointer (0xf01c01 for channel 0, 0xf01c12 for 1, 0xf01c2a for 2). Bit 1 set, then cleared.
 * Called at 0xae50 after timeout_expired 0xa2da returns 1. DONE */
void i2c_channel_reset_pulse(int ch)
{
	volatile u8 *r = *(volatile u8 **)(0x199e0 + ch * 0x2c);
	*r |= 2;
	*r &= ~2;
}

/* 0x87a2 g80a15 from a level code: 1 -> 0x80, 2 -> 0xaa, 3 -> 0xff, any other -> 0.
 * Called from EC command 16 (0x82c2), 0xb3ba, 0x102d6 and the mode switch 0x14ac0 / 0x14b02. DONE */
void set_80a15(u8 level)
{
	u8 v;
	if (level == 2)      v = 0xaa;
	else if (level == 3) v = 0xff;
	else if (level == 1) v = 0x80;
	else                 v = 0;
	g80a15 = v;
}

/* 0x133a0 one-shot latch, only when g8205a == 0. Called from EC command 1 (0x8146) and 0x81a2. DONE */
void latch_8205a(u8 a, u8 b, u8 c)
{
	if (g8205a) return;
	g8205a = 1;
	g8205b = 0;
	g8205c = a;
	g82075 = c;
	g82088 = b;
}

/* 0xfcc6 load built-in map set n (1..4) into the active maps. Any other n: return.
 * Switch: index n - 1, byte table at 0xfcec (04 44 84 c4, unsigned "lb", added to 0xfcec):
 * n=1 -> 0xfcf0, 2 -> 0xfd30, 3 -> 0xfd70, 4 -> 0xfdb0 (case bodies lie outside the inventory body).
 * Each case: sub_fbfc() (not in this batch; it saves 0x82500 / 0x826a2 to 0x82860 / 0x82a09 when
 * 0x82a07 == 1, from its first lines), memcpy 0x1a2 bytes to the button map 0x82500, 0x1e bytes to the
 * stick map 0x826a2, 36 bytes (lmw/smw of 4 + 4 words, then 1 word) to 0x826c0, then g8200c = n.
 * Called from EC command 13 (0x8232) and 0xc378. DONE */
void load_builtin_maps(u8 n)
{
	static const u32 src[4][3] = {
		/* 0x82500    0x826a2    0x826c0 */
		{ 0x1b54c, 0x1b6f0, 0x1b528 },   /* n = 1 */
		{ 0x1ba98, 0x1bc3c, 0x1b528 },   /* n = 2 */
		{ 0x1b8d4, 0x1ba78, 0x1b528 },   /* n = 3 */
		{ 0x1b710, 0x1b8b4, 0x1b4a8 },   /* n = 4 */
	};
	if ((u32)(n - 1) >= 4) return;
	sub_fbfc();
	memcpy((u8 *)0x82500, (u8 *)src[n - 1][0], 0x1a2);   /* 0x3b74 */
	memcpy((u8 *)0x826a2, (u8 *)src[n - 1][1], 0x1e);
	memcpy((u8 *)0x826c0, (u8 *)src[n - 1][2], 36);
	g8200c = n;
}

/* ---------------------------------------------------------------- stick power and peripherals */

/* 0x8ebc power the sticks down, only when g82043 == 1 (two callers, one is power_off_request 0x8484). GPIO names from ref/it83xx-registers.h; GPCR value 0x80 = GPCR_PORT_PIN_MODE_INPUT. DONE */
void stick_power_down(void)
{
	if (g82043 != 1) return;
	REG8(0xf01607) &= ~2;                        /* GPDRG bit 1 */
	sspi_regs_1663c();                           /* 0x1663c */
	spi_regs_188f6();                            /* 0x188f6 */
	REG8(0xf01626) = 0x80;                       /* GPCRC6 input */
	REG8(0xf0164a) = 0x80;                       /* GPCRH2 input */
	gpio_set_inputs_159ce();                     /* 0x159ce (r0 = 0 passed, not read) */
	REG8(0xf01603) &= 0x7f;                      /* GPDRC bit 7 */
	g82042 = 0;                                  /* input passes stop */
	g8206c = 0;
	g82004 = 0;
	g82043 = 0;
	g820c0 = 0;                                  /* one-shot GPIO timer of input_pass */
	g820c1 = 0;
}

/* 0x159ce GPCRC5, GPCRG0, GPCRG7, GPCRG5, GPCRG6 = 0x80 (input), in that order. DONE */
void gpio_set_inputs_159ce(void)
{
	REG8(0xf01625) = 0x80;
	REG8(0xf01640) = 0x80;
	REG8(0xf01647) = 0x80;
	REG8(0xf01645) = 0x80;
	REG8(0xf01646) = 0x80;
}

/* 0x1663c SSPI block (0xf02600, the stick SPI of per_tick.c): 0xf0260b = 2, 0xf02617 = 1.
 * Both offsets are not in the header; effect unknown. BOOT-AND-EC.md calls this "quiesce". DONE */
void sspi_regs_1663c(void)
{
	REG8(0xf0260b) = 2;
	REG8(0xf02617) = 1;
}

/* 0x188f6 0xf03a10 = 2, 0xf03a00 = 2 (IT83XX_SPI_BASE block; +0 is SPISGCR in the header, +0x10 not
 * listed). BOOT-AND-EC.md calls this "detach USB"; nothing read here confirms that. DONE */
void spi_regs_188f6(void)
{
	REG8(0xf03a10) = 2;
	REG8(0xf03a00) = 2;
}

/* 0x14aa4 save the PWM duty and switch it off: g820a7 = g820a8, g820a8 = 0, 0xf01839 = 0
 * (PWM duty, see lights_pwm_5ms in per_tick.c). Called by the mode switch on (0x14ac0). DONE */
void pwm_duty_save_off(void)
{
	g820a7 = g820a8;
	g820a8 = 0;
	REG8(0xf01839) = 0;
}

/* 0x14ae8 restore it: 0xf01839 = g820a7, g820a8 = g820a7. Called by the mode switch off (0x14b02). DONE */
void pwm_duty_restore(void)
{
	REG8(0xf01839) = g820a7;
	g820a8 = g820a7;
}

/* ---------------------------------------------------------------- empty routines */

/* 0x6afc, 0x6afe, 0x879c, 0x87a0: ret5 only (called from the power transitions 0x864a). DONE */
void sub_6afc(void) {}
void sub_6afe(void) {}
void sub_879c(void) {}
void sub_87a0(void) {}
