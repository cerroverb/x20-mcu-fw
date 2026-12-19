/*
 * RC74XA controller MCU firmware v322 (FGA80101.RC74XA.322), bank A.
 * Hand decompilation, batch 05-init-1: start-up init 0x685e / 0x6758 and the routines they call
 * (flash save helpers, stick gains, GPIO and I2C-master tables, I2C-master transfers, stick power-up).
 * Read from decomp/all/fn_<addr>.dis (stock image ana/keyA.bin).
 * RAM: g8xxxx = byte at 0x8xxxx (gp = 0x80000). be16(&gA) = gA << 8 | gA+1. le16 / le32 = little endian.
 * Peripherals 0xf01xxx / 0xf02xxx / 0xf03xxx with names from ref/it83xx-registers.h where the header has them.
 * Status per function: DONE = every instruction accounted for.
 *
 * Notes valid for the whole file
 * - INTC registers are written at 0xf01100 + n, the same base per_tick.c uses (0xf01104 IER0, 0xf01106 IER2).
 *   The header leaves CHIP_EC_INTC_BASE undefined; the names ISR0/IER0/ISR2/IER2/IELMR2 below assume that base.
 * - Flash 0x3c000-0x3ffff (settings sector) is read directly by address. ana/keyA.bin is 128 KiB, so the values
 *   stored there are not in the image: No data available for the stored defaults themselves.
 * - 0x100 and 0x238 (called by the flash write) are zero bytes in ana/keyA.bin. Their behaviour is not readable
 *   here. Erase / program below are inferences from the arguments (sector address; address, 0x400, buffer).
 * - I2C master ("SMB" below, the bus notes in BOOT-AND-EC.md call it SMBus): three channels described by two
 *   flash tables. ref/it83xx-registers.h puts the SMBus channel registers at 0xf01c40 + ch * 0x40, which does not
 *   match the addresses used here, so no header names are used for 0xf01c00-0xf01c61. Field roles are named
 *   after their use in this code only.
 *     tA(ch) = (u32 *)(0x199e0 + ch * 0x2c), 11 words:
 *       ch0: f01c01 f01c03 f01c02 f01c00 f01c04 f01c05 f01c06 f01104 f01100 0x10 f01c07
 *       ch1: f01c12 f01c14 f01c13 f01c11 f01c15 f01c16 f01c17 f01104 f01100 0x20 f01c18
 *       ch2: f01c2a f01c2c f01c2b f01c29 f01c2d f01c2e f01c2f f01104 f01100 0x40 f01c30
 *       used here: [0] ctl (0x5c starts a transfer), [1] target address, [3] status, [6] data byte.
 *     tB(ch) = (u32 *)(0x19980 + ch * 32): [0] status (same register as tA[3]), [1] ctl2, [2] pinctl,
 *       [3] clock pin GPCR, [4] data pin GPCR, [5] pin data register, byte [6] pin mask, [7] retry counter pointer.
 *       ch0: f01c00 f01c10 f01c0a GPCRC0 GPCRC1 GPDRC mask 0x03 retry 0x80189
 *       ch1: f01c11 f01c21 f01c1b GPCRC2 GPCRC3 GPDRC mask 0x0c retry 0x8018a
 *       ch2: f01c29 f01c32 f01c31 GPCRC6 GPCRC7 GPDRC mask 0xc0 retry 0x8018b
 *   Status bits as the code tests them: 0x7c error (0x18 of them force a bus reset), 0x80 byte done,
 *   0x02 transfer finished.
 */

/* ---------------------------------------------------------------- flash save helpers */

/* 0x628a read the 1 KiB flash sector at addr into the buffer 0x80b00. The caller passes 0x80b00 and 0x400 in
 * r1 / r2, but this routine ignores them and uses the fixed buffer and size. DONE */
void flash_read_sector(u32 addr)
{
	REG8(0xf02047) = 0;                      /* 0x12ea2; GCTRL + 0x47, not in the header */
	g800ef = 1;                              /* blocks the 10 ms jobs (0x711e) */
	irq_off();                               /* 0x91a0 */
	flash_copy(addr, 0x80b00, 0x400);        /* 0x626a: byte copy with three nops per byte */
	irq_on();                                /* 0x9180 */
	g800ef = 0;
}

/* 0x62ba erase the sector at addr and program it from 0x80b00. DONE (0x100 / 0x238 not in the image) */
void flash_write_sector(u32 addr)
{
	g800ef = 1;
	irq_off();                               /* 0x91a0 */
	sub_100(addr);                           /* erase (inference) */
	sub_238(addr, 0x400, 0x80b00);           /* program (inference) */
	irq_on();                                /* 0x9180 */
	g800ef = 0;
}

/* 0x62ec write len bytes from src to flash addr by read-modify-write of its 1 KiB sector.
 * Only the part that fits in the first sector is written (len is clipped to the sector end). DONE */
void flash_write(u32 addr, u32 len, const u8 *src)
{
	u32 base = addr & ~0x3ff;
	u32 n = base + 0x400 - addr;             /* bytes up to the sector end */
	if (len < n)                             /* unsigned */
		n = len;
	memset(0x80b00, 0, 0x400);               /* 0x3b88 */
	flash_read_sector(base);                 /* 0x628a */
	memcpy(0x80b00 + (addr - base), src, n); /* 0x3b74 */
	flash_write_sector(base);                /* 0x62ba */
}

/* ---------------------------------------------------------------- stick calibration gains */

/* 0x64b2 stick gains from the calibration block 0x820d0 (big-endian 16-bit values).
 * Per axis three values: centre, low end, high end. Left X d0/d2/d4, left Y d6/d8/da,
 * right X dc/de/e0, right Y e2/e4/e6 (low / high names follow the defaults 0x047a / 0x0bd6 around 0x0800
 * written by 0x1205a). Results are le32. Divisions are signed (divsr); a zero distance is not checked. DONE */
void stick_gains_from_cal(void)
{
	/* left stick */
	s16 lx_hi = (s16)abs(be16(&g820d4) - be16(&g820d0));
	s16 lx_lo = (s16)abs(be16(&g820d0) - be16(&g820d2));
	s16 ly_hi = (s16)abs(be16(&g820da) - be16(&g820d6));
	s16 ly_lo = (s16)abs(be16(&g820d6) - be16(&g820d8));
	s16 m = (lx_hi < lx_lo) ? lx_lo : lx_hi;     /* signed compares */
	if (m < 0) m = 0;
	if (m < ly_hi) m = ly_hi;
	if (m < ly_lo) m = ly_lo;
	st32(&g821e5, m);                            /* largest distance, left (read as s16 by 0x12a64) */
	s32 k = m * 100;
	st32(&g821c5, k / lx_lo);                    /* gain toward the low end, X */
	st32(&g821c9, k / lx_hi);                    /* toward the high end, X */
	st32(&g821cd, k / ly_lo);                    /* low end, Y */
	st32(&g821d1, k / ly_hi);                    /* high end, Y */

	/* right stick */
	s16 rx_hi = (s16)abs(be16(&g820e0) - be16(&g820dc));
	s16 rx_lo = (s16)abs(be16(&g820dc) - be16(&g820de));
	s16 ry_hi = (s16)abs(be16(&g820e6) - be16(&g820e2));
	s16 ry_lo = (s16)abs(be16(&g820e2) - be16(&g820e4));
	m = (rx_hi < rx_lo) ? rx_lo : rx_hi;
	if (m < 0) m = 0;
	if (m < ry_hi) m = ry_hi;
	if (m < ry_lo) m = ry_lo;
	st32(&g821e9, m);
	k = m * 100;
	st32(&g821d5, k / rx_lo);
	st32(&g821d9, k / rx_hi);
	st32(&g821dd, k / ry_lo);
	st32(&g821e1, k / ry_hi);

	g821f5 = 0x34; g821f6 = 0;                   /* le16 0x0034 */
}

/* ---------------------------------------------------------------- start-up */

/* 0x6758 power state and flag defaults. DONE */
void power_state_init(void)
{
	load_saved_power_state();                    /* 0x12fde: le16 g821ac = flash 0x3c0c0 (g821ad = 0x3c0c1) */
	g82042 = 0;                                  /* input passes off until the ADC start-up countdown ends */
	if (g821ac == 1) {                           /* a power state was saved (0x12fae(1)) */
		g8010e = g821ad; g8010f = g821ad;        /* requested and current power state */
		REG8(0xf01808) = 0xff;                   /* IT83XX_PWM_DCR6 */
		save_power_state(2);                     /* 0x12fae: flash 0x3c0c0 = {2, 0}, consumes the record */
		stick_power_up();                        /* 0x8e76 */
	} else {
		g8010e = 5; g8010f = 5;
	}
	g82068 = 1;  g80104 = 1;  g80161 = 0;  g8012f = 0;  g827c2 = 1;  g80164 = 0x42;
	g8017b = 0xff; g80ae9 = 0xff; g800e4 = 0xff;
	g800e3 = 1;  g80113 = 1;  g80114 = 1;  g80163 = 1;
	g80a1f = 0;  g80140 = 0;  g80115 = 0;  g8016a = 0;  g8016b = 0;  g80ae7 = 0;  g80ae8 = 0;
	g800e9 = 0x1f;
	g8012e = 0;  g80a0c = 0;  g80a0d = 0;  g80a07 = 0;
	g82a07 = 1;

	/* p = word at 0x80400 (gp+0x400), not written in this batch. Bytes are sign-extended (lbsi) before
	 * the OR, so a byte >= 0x80 sets all bits above it. */
	const u8 *p = *(u8 **)0x80400;
	st32(&g820c2, ((s32)(s8)p[0x17] << 24) | ((s32)(s8)p[0x16] << 16)
	            | (s32)(s8)p[0x11] | ((s32)(s8)p[0x12] << 8));
}

/* 0x685e application init (no callers in the inventory: entered from the start-up code). DONE */
void app_init(void)
{
	gpio_init_table();                           /* 0x8744 */
	smb_init_table();                            /* 0x9c24 */
	power_state_init();                          /* 0x6758 */
	clear_803d0_803e0();                         /* 0xb71e */

	REG8(0xf016e6) = 0xff;                       /* IT83XX_GPIO_GRC21 */
	g80a14 = 0; g80129 = 0; g8012b = 0; g8012d = 0; g80112 = 0;
	/* PWM */
	REG8(0xf01801) = 0xff;                       /* IT83XX_PWM_CTR */
	REG8(0xf0180b) = 1;                          /* IT83XX_PWM_PCFSR */
	REG8(0xf01800) = 0;                          /* IT83XX_PWM_C0CPRS */
	REG8(0xf01841) = 0xff;                       /* IT83XX_PWM_CTR1 */
	REG8(0xf01842) = 0xff;                       /* IT83XX_PWM_CTR2 */
	REG8(0xf01843) = 0xff;                       /* IT83XX_PWM_CTR3 */
	REG8(0xf0180c) = 0;                          /* IT83XX_PWM_PCSSGL */
	REG8(0xf0180d) = 0;                          /* IT83XX_PWM_PCSSGH */
	REG8(0xf0183c) = 0;                          /* PWM + 0x3c, not in the header */
	REG8(0xf0183d) = 0;                          /* PWM + 0x3d, not in the header */
	REG8(0xf01840) = 4;                          /* IT83XX_PWM_CLK6MSEL */
	REG8(0xf0180b) = 3;                          /* IT83XX_PWM_PCFSR */
	REG8(0xf01823) = 2;                          /* IT83XX_PWM_ZTIER */

	for (g80a01 = 0; g80a01 < 0xa8; g80a01++)    /* unsigned, counter kept in RAM */
		g81e60[g80a01] = 1;

	spi_block_init();                            /* 0x18868 (07-init-3) */
	init_records_827c3();                       /* 0x6ea8 */

	/* profile and mapping defaults from flash */
	*(u32 *)(gp + 0x48c) = 0x82500;
	*(u32 *)(gp + 0x490) = 0x826c0;
	*(u32 *)(gp + 0x498) = 0x826a2;
	*(u32 *)(gp + 0x49c) = 0x8214c;
	*(u32 *)(gp + 0x494) = 0x82044;
	memcpy(0x82500, 0x1b54c, 0x1a2);             /* 0x3b74 */
	memcpy(0x826a2, 0x1b6f0, 0x1e);
	memcpy(0x826c0, 0x1b528, 0x24);
	memcpy(0x8214c, 0x1b4dc, 0x4c);
	memcpy(0x82044, 0x1b4cc, 0x10);              /* response curve points: 14 28 3c 50 x4 (linear) */
	g8200c = 1;

	report_init();                               /* 0x12ed6: 0x80550 <- 16 bytes of 0x1b168 */
	load_820fb();                                /* 0x12370: g820fb <- flash 0x3c086 */
	load_82400();                                /* 0x12012: 0x82400-0x8241f <- flash 0x3c060 */
	load_82420();                                /* 0x122fa: 0x82420-0x82449 <- flash 0x3c090 (g82449 <- 0x3c0b9) */
	load_stick_cal();                            /* 0xf88c: 0x820d0-0x820f0 <- set 0 or 1 chosen by g82449 */
	load_82146_821bf();                          /* 0x12166 */
	load_8205f();                                /* 0x1494e */
	load_820a8();                                /* 0x14a8e */
	load_trigger_dir();                          /* 0x14bc2: g821f7, g821f8 <- flash 0x3c0c2, 0x3c0c3 */
	copy_cal_to_82450();                         /* 0x12332 */
	if (stick_cal_invalid() == 1)                /* 0x12284: checksum or blank */
		stick_cal_defaults();                    /* 0x1205a: also writes flash 0x3c060 */
	stick_gains_from_cal();                      /* 0x64b2 */

	g8200e = 0x5e; g82010 = 0x5e;
	g82011 = 6;    g82012 = 0x5e;                /* left trigger deadzones (per_tick.c 0x1095c) */
	g82013 = 6;    g82014 = 0x5e;                /* right trigger */
	g82015 = 0x64; g82016 = 0x64;
	st16(&g820a5, 0x3c); st16(&g820a3, 0x3c);
	g82080 = 0x64; g82081 = 0x64;

	bus1_devices_init_step();                    /* 0x12dd6: devices 0xb0-0xb6 on I2C channel 1 */
	REG8(0xf01c08) = 0x71;                       /* I2C slave address for the EC link (BOOT-AND-EC.md); header name IT83XX_SMB_SLVISELR */
	REG8(0xf01839) = 0xff;                       /* PWM + 0x39, not in the header */
	g820a8 = 0xff;                               /* overwrites the first byte loaded by 0x14a8e */
	g820a7 = 0xff;
	g82061 = 1;
	led_colours_init();                          /* 0x14b24 */

	/* fill the six 16-entry ADC rings with the stored centres. The rings are summed as be16 by 0x10326,
	 * and the halfword store of (hi << 8 | lo) puts the bytes in memory as {lo, hi}, so each slot reads
	 * back as be16(cal) = the stored value. */
	for (int i = 0; i < 16; i++) {
		((u16 *)0x82700)[i] = g820d1 << 8 | g820d0;  /* left X: centre */
		((u16 *)0x82720)[i] = g820d7 << 8 | g820d6;  /* left Y: centre */
		((u16 *)0x82740)[i] = g820e9 << 8 | g820e8;  /* left trigger: first value of its block */
		((u16 *)0x82760)[i] = g820ed << 8 | g820ec;  /* right trigger */
		((u16 *)0x82780)[i] = g820dd << 8 | g820dc;  /* right X: centre */
		((u16 *)0x827a0)[i] = g820e3 << 8 | g820e2;  /* right Y: centre */
	}
}

/* 0x6ea8 eight 16-byte records at 0x827c3 from the 20-byte table 0x19034, plus four gp words. DONE
 * Table entries {u16 a, pad, u32 b, u32 c, u32 d, u8 e, pad}: (a, b, c, d, e) =
 *   (0, 20000, 40000, 1000, 0) (1, 20000, 20000, 1000, 1) (2, 36000, 20000, 1000, 2) (3, 36000, 40000, 1000, 3)
 *   (4, 244000, 57000, 1000, 4) (5, 244000, 37000, 1000, 5) (6, 261000, 37000, 1000, 6) (7, 261000, 57000, 1000, 7)
 * Units unknown. Record byte +0xf is not written. */
void init_records_827c3(void)
{
	*(u16 *)(gp + 0x578) = 8;
	*(u32 *)(gp + 0x57c) = 300000;               /* 0x493e0 */
	*(u32 *)(gp + 0x580) = 80000;                /* 0x13880 */
	*(u32 *)(gp + 0x584) = 2000;                 /* 0x7d0 */
	for (int i = 0; i < 8; i++) {
		const u8 *t = (const u8 *)0x19034 + i * 20;
		u8 *r = (u8 *)0x827c3 + i * 16;
		st32(r + 0, le32(t + 4));                /* bytewise stores, unaligned */
		st32(r + 4, le32(t + 8));
		st32(r + 8, le32(t + 12));
		st16(r + 12, le16(t + 0));
		r[14] = t[16];                           /* 0x827d1 + i * 16 */
	}
	*(u16 *)(gp + 0x50e) = 0;
	g80528 = 0;
}

/* 0x8744 GPIO set-up from the table 0x19718: 75 entries {u32 register, u8 value, pad[3]}, *reg = value. DONE
 * GPCR values: 0x80 input, 0x40 output, 0x00 alternate function, 0x04 pull-up (header GPCR_PORT_PIN_MODE_*).
 *   port A: GPOTRA 0, GPDRA 0, A0-A5 0x80, A6 0x00, A7 0x80
 *   port B: GPOTRB 0, GPDRB 0, B0-B6 0x80, B7 0x00
 *   port C: GPOTRC 0x10, GPDRC 0x10, C0-C3 0x00, C4 0x44, C5 0x80, C6 0x00, C7 0x40
 *   port D: GPOTRD 0, GPDRD 0, D0-D7 0x40
 *   port E: GPOTRE 0, GPDRE 0, E0-E7 0x40
 *   port F: GPOTRF 0, GPDRF 0, F0-F7 0x40
 *   port G: GPOTRG 0, GPDRG 0, G0 0x80, G1 0x40, G2-G7 0x80
 *   port H: GPOTRH 0, GPDRH 0, H0 0x80, H1 0x80, H2 0x00
 * (GPOTR = 0xf01671 + port, GPDR = 0xf01601 + port, GPCR per the header table gpio_group_to_reg.) */
void gpio_init_table(void)
{
	for (u32 off = 0; off != 0x258; off += 8)
		REG8(*(u32 *)(0x19718 + off)) = *(u8 *)(0x19718 + off + 4);
}

/* 0x8e76 stick power-up, once (0x82043). DONE */
void stick_power_up(void)
{
	if (g82043)
		return;
	REG8(0xf01607) |= 2;                         /* GPDRG bit 1 (G1 is an output per 0x8744) */
	delay(1);                                    /* 0xa3dc -> 0xa3ae: 70 writes to IT83XX_GCTRL_WNCKR per count */
	sspi_pins_init();                            /* 0x159ec */
	REG8(0xf01626) = 0;                          /* GPCRC6: alternate function */
	REG8(0xf0164a) = 0;                          /* GPCRH2: alternate function */
	spi_block_init();                            /* 0x18868 */
	adc_start();                                 /* 0xe6ce */
	g820c0 = 2;                                  /* one-shot GPIO timer in input_pass (per_tick.c 0x7054) */
	g82043 = 1;
}

/* 0x9c24 I2C/SMBus block set-up from the table 0x19a64: 31 entries {u32 register, u8 value, pad[3]}, then
 * the code continues into 0x9c3a (no return between): enable interrupt source ISR0/IER0 bit 4 and reply
 * 0xd2 to the EC. DONE
 *   f01c22=15 f01c23=25 f01c24=03 f01c25=15 f01c26=19 f01c27=b8 f01c28=01 f01c33=00 f01c40=14 f01c41=13
 *   f01c42=10 f01c10=31 f01c21=11 f01c32=11 f01c0c=02 f01c1d=00 f01c53=00 f01c00=ff f01c0b=ff f01c3f=00
 *   f01c19=00 f01c44=00 f01c5a=00 f01c54=00 f01c34=00 f01c60=00 f01c61=00 f01c01=02 f01c12=02 f01c2a=02
 *   f01c5e=0a
 * (f01c00 / f01c11 / f01c29 are the channel status registers, f01c10 / f01c21 / f01c32 ctl2, f01c01 / f01c12 /
 *  f01c2a ctl, f01c0b the slave status read by 0xad1a. Other roles: No data available.) */
void smb_init_table(void)
{
	for (u32 off = 0; off != 0xf8; off += 8)
		REG8(*(u32 *)(0x19a64 + off)) = *(u8 *)(0x19a64 + off + 4);
	REG8(0xf01100) = 0x10;                       /* ISR0: clear bit 4 */
	REG8(0xf01104) |= 0x10;                      /* IER0 bit 4 (re-enabled the same way after 0xad1a) */
	smb_init_done();                             /* 0x872a: ec_reply(0xd2, 1) (0x843e), g8202e = 1 */
}

/* ---------------------------------------------------------------- I2C master (3 channels) */

/* 0x9cb4 1 unless bits 0-1 of the channel's pinctl register (tB[2]: 0xf01c0a / 0xf01c1b / 0xf01c31) are both
 * set. fexti33 #1 keeps bits 0-1; (v & 3) - 3 > 0 unsigned means v & 3 != 3. DONE */
int smb_pinctl_low_bits_not_3(int ch)
{
	return (REG8(tB(ch)[2]) & 3) != 3;
}

/* 0x9cd8 1 for channel 2 while GRC7 bit 7 is set (channel 2 then uses the C7 / F7 pin pair). DONE */
int smb_ch2_alt_pins(int ch)
{
	if ((s8)REG8(0xf016f6) < 0)                  /* IT83XX_GPIO_GRC7 bit 7 */
		return ch == 2;                          /* (ch - 2) < 1 unsigned */
	return 0;
}

/* 0x9cf2 reset a channel: kill bit pulse, clear status, drive both pins high as GPIO outputs, give them back
 * to the controller, then reprogram ctl2 / pinctl. DONE */
void smb_reset(int ch)
{
	u8 *ctl = (u8 *)tA(ch)[0];
	*ctl |= 2;
	*ctl &= ~2;
	REG8(tB(ch)[0]) = 0xfe;                      /* clear status */
	if (smb_ch2_alt_pins(ch) == 1) REG8(0xf01627) = 0x40;   /* GPCRC7 output */
	else                           REG8(tB(ch)[3]) = 0x40;  /* clock pin output */
	REG8(tB(ch)[4]) = 0x40;                      /* data pin output */
	if (smb_ch2_alt_pins(ch) == 1) {
		REG8(0xf01603) |= 0x80;                  /* GPDRC bit 7 */
		REG8(0xf01606) |= 0x80;                  /* GPDRF bit 7 */
	} else {
		REG8(tB(ch)[5]) |= ((u8 *)tB(ch))[0x18]; /* GPDRC |= pin mask */
	}
	if (smb_ch2_alt_pins(ch) == 1) REG8(0xf01627) = 0;      /* GPCRC7 alternate function */
	else                           REG8(tB(ch)[3]) = 0;
	REG8(tB(ch)[4]) = 0;
	REG8(tB(ch)[1]) = 2;                         /* ctl2 */
	REG8(tB(ch)[2]) = 3;                         /* pinctl */
	REG8(tB(ch)[2]) = 7;
	REG8(tB(ch)[1]) = 0x11;
}

/* 0x9dc0 1 when both pins of the channel are in alternate-function mode (GPCR value 0, bit 2 ignored). DONE */
int smb_pins_in_function_mode(int ch)
{
	if (smb_ch2_alt_pins(ch) == 1) {
		if (REG8(0xf01627) & ~4) return 0;       /* GPCRC7 */
		return (REG8(0xf0163f) & ~4) == 0;       /* GPCRF7 */
	}
	if (REG8(tB(ch)[3]) & ~4) return 0;
	return (REG8(tB(ch)[4]) & ~4) == 0;
}

/* 0x9e02 channel ready check before a transfer. Retry counter *tB[7] (0x80189 + ch), limit g8018f. DONE */
int smb_ready(int ch)
{
	if (!smb_pins_in_function_mode(ch))          /* 0x9dc0 */
		return 0;
	u8 *retry = (u8 *)tB(ch)[7];
	if (smb_pinctl_low_bits_not_3(ch) == 1) {    /* 0x9cb4 */
		u8 c = *retry;
		*retry = c + 1;
		if (g8018f < c)                          /* unsigned */
			smb_reset(ch);                       /* 0x9cf2 */
		return 0;
	}
	*retry = 0;
	return 1;
}

/* 0xb71e. DONE */
void clear_803d0_803e0(void)
{
	g803e0 = 0; g803e1 = 0; g803e2 = 0;
	g803d0 = 0; g803d1 = 0; g803d2 = 0;
}

/* 0xc8fc arm the transfer timeout: timer start (0x15bb6, argument 0x1a; r0 = 0 is ignored there), then
 * IELMR2 |= 0x20, ISR2 = 0x20 (clear), IER2 |= 0x20. DONE */
void smb_timeout_start(void)
{
	timer_start(0, 0x1a);                        /* 0x15bb6 */
	REG8(0xf0110a) |= 0x20;                      /* IELMR2 */
	REG8(0xf01102) = 0x20;                       /* ISR2 */
	REG8(0xf01106) |= 0x20;                      /* IER2 */
}

/* 0xc92a stop the timeout. DONE */
void smb_timeout_stop(void)
{
	timer_stop(0);                               /* 0x15c50 (argument unused there) */
}

/* 0xc934 timeout flag: ISR2 bit 5. DONE */
int smb_timeout_expired(void)
{
	return (REG8(0xf01102) >> 5) & 1;
}

/* 0xc942 restart the timeout count: IT83XX_ETWD_ETWCTRL |= 4. DONE */
void smb_timeout_restart(void)
{
	REG8(0xf01f05) |= 4;
}

/* 0xcba8 write len bytes (len counted as u8 after the first decrement) to addr on channel ch.
 * Returns 1 when the finish bit arrives after all bytes were sent, else 0. DONE */
int smb_write(int ch, u8 addr, u32 len, const u8 *buf)
{
	if (len == 0) return 0;
	if (!smb_ready(ch)) return 0;                /* 0x9e02 (r1 = 1 is passed but unused) */
	u8 *ctl2 = (u8 *)tB(ch)[1];
	u8 *status = (u8 *)tA(ch)[3];
	u8 *data = (u8 *)tA(ch)[6];
	int ok;
	*ctl2 = 0x13;
	*(u8 *)tA(ch)[1] = addr;
	*data = buf[0];
	*(u8 *)tA(ch)[0] = 0x5c;                     /* start */
	smb_timeout_start();                         /* 0xc8fc */
	for (;;) {
		if (smb_timeout_expired()) { ok = 0; break; }
		u8 s = *status;
		if (!(s & 0xfe)) continue;
		if (s & 0x7c) {                          /* error */
			if (s & 0x18) smb_reset(ch);
			ok = 0;
			break;
		}
		if (s & 2) {                             /* finished */
			smb_timeout_stop();
			ok = (len == 0);
			break;
		}
		/* byte done (bit 7) */
		if (len != 0) {
			len = (u8)(len - 1);
			if (len) *data = *++buf;
			else     *ctl2 = 0x11;               /* last byte */
			*status = 0xfc;
		}
		smb_timeout_restart();                   /* 0xc942 */
	}
	if (smb_timeout_expired() == 1)
		smb_reset(ch);
	*ctl2 = 0x11;
	*status = 0xfe;
	smb_timeout_stop();
	return ok;
}

/* 0xcc92 same as 0xcba8, instruction for instruction, except the remaining count is kept as u16 (zeh33 at
 * 0xcd2e instead of zeb33), so blocks longer than 255 bytes work. DONE */
int smb_write_long(int ch, u8 addr, u32 len, const u8 *buf);

/* 0xcd7c write wlen bytes, then read rlen bytes into rbuf without a stop in between (ctl2 |= 0x0c).
 * Stack argument len_prefix: when nonzero, the first two bytes read form a little-endian length
 * (first byte low); if that length is 3 or more the remaining count becomes length - 2, else the length.
 * Returns 1 when the finish bit arrives with the read count at 0, else 0. DONE */
int smb_write_read(int ch, u8 addr, u32 wlen, const u8 *wbuf, u16 rlen, u8 *rbuf, u8 len_prefix)
{
	if (wlen == 0) return 0;
	if (!smb_ready(ch)) return 0;
	u8 *ctl2 = (u8 *)tB(ch)[1];
	u8 *ctl = (u8 *)tA(ch)[0];
	u8 *status = (u8 *)tA(ch)[3];
	u8 *data = (u8 *)tA(ch)[6];
	u8 lenbuf[2];                                /* sp+0x1c */
	int left = 2;                                /* length bytes still to capture (fp) */
	*ctl2 = 0x13;
	*(u8 *)tA(ch)[1] = addr & 0xfe;
	*data = wbuf[0];
	*ctl = 0x5c;
	smb_timeout_start();

	/* write phase */
	for (;;) {
		if (smb_timeout_expired()) goto fail;
		u8 s = *status;
		if (!(s & 0xfc)) continue;
		if (s & 0x7c) { if (s & 0x18) smb_reset(ch); goto fail; }
		if (s & 2) { smb_timeout_stop(); continue; }   /* finish during the write phase: stop the timer and keep polling */
		wlen = (u8)(wlen - 1);
		if (wlen) {
			*data = *++wbuf;
			*status = 0xfc;
			smb_timeout_restart();
			continue;
		}
		*ctl2 |= 0x0c;                           /* switch to read */
		*status = 0xfc;
		if (rlen == 1) *ctl |= 0x20;             /* last byte */
		*ctl2 &= ~4;
		smb_timeout_restart();
		break;
	}

	/* read phase */
	for (;;) {
		if (smb_timeout_expired()) goto fail;
		u8 s = *status;
		if (!(s & 0xfe)) continue;
		if (s & 0x7c) {
			if (s & 0x18) smb_reset(ch);
			smb_timeout_stop();
			goto fail;
		}
		if (!(s & 0x80)) {                       /* finished */
			smb_timeout_stop();
			rlen = (rlen == 0);                  /* slti r6, r6, #1 */
			goto out;
		}
		if (rlen != 0) {
			u8 b = *data;
			rlen = (u16)(rlen - 1);
			*rbuf++ = b;
			if (len_prefix && left) {
				left = (u8)(left - 1);
				lenbuf[left] = b;
				if (left == 0) {
					rlen = (u16)(lenbuf[0] << 8 | lenbuf[1]);   /* second byte high */
					if (rlen >= 3) rlen = (u16)(rlen - 2);
				} else {
					left = 1;
				}
			}
			if (rlen == 1) *ctl |= 0x20;
		}
		*status = 0xfc;
		smb_timeout_restart();
	}
fail:
	rlen = 0;
out:
	if (smb_timeout_expired() == 1)
		smb_reset(ch);
	*status = 0xfe;
	*ctl2 = 0x11;
	smb_timeout_stop();
	return rlen;
}

/* ---------------------------------------------------------------- external ADC */

/* 0xe6ce configure the external stick/trigger ADC over the SPI master and arm the 300-tick start-up
 * countdown that ends in input_pass (per_tick.c 0x7054). DONE */
void adc_start(void)
{
	spi_xfer(0x7d, 0xac, 0);  spi_wait();        /* 0x15ab0, 0x15a46 */
	delay_irq_masked(1);                         /* 0xa3c8: int_mask = 0 (0x9194), 0xa3ae(1), 0x9170 restores */
	spi_xfer(0x5a, 0, 0);     spi_wait();
	spi_xfer(0x30, 0, 0);     spi_wait();
	spi_xfer(0x1a, 0x20, 0);  spi_wait();
	spi_xfer(0x20, 0xff, 0);  spi_wait();
	g820c7 = 0x2c; g820c8 = 1;                   /* le16 300 */
}
