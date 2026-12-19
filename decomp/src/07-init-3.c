/*
 * RC74XA controller MCU firmware v322 (FGA80101.RC74XA.322), bank A.
 * Hand decompilation, batch 07-init-3: flash setting loaders, saved power state, I2C channel-1 device start,
 * report and LED colour defaults, timeout timer, SPI master pins and the 0xf03a00 block.
 * Read from decomp/all/fn_<addr>.dis (stock image ana/keyA.bin).
 * RAM: g8xxxx = byte at 0x8xxxx (gp = 0x80000). le16 / le32 = little endian.
 * Status per function: DONE = every instruction accounted for.
 * Flash 0x3c000-0x3ffff is outside the 128 KiB image: the stored values are not available (No data available).
 * INTC registers at 0xf01100 + n as in 05-init-1.c (ISR2 = 0xf01102, IER2 = 0xf01106).
 */

/* 0x12332 copy of the calibration block and 9 more flash bytes: 0x82450-0x82470 <- 0x820d0-0x820f0 (33 bytes),
 * 0x82471-0x82479 <- flash 0x3c0b1-0x3c0b9. Runs before the validity check 0x12284, so 0x82450 holds the block
 * as loaded from flash. DONE */
void copy_cal_to_82450(void)
{
	REG8(0xf02047) = 0;                          /* GCTRL + 0x47, not in the header */
	memcpy(0x82450, 0x820d0, 33);                /* lmw/smw 16 + 16, then one byte */
	memcpy(0x82471, 0x3c0b1, 9);                 /* 0x3b74 */
}

/* 0x12370 g820fb <- flash 0x3c086. DONE */
void load_820fb(void)
{
	REG8(0xf02047) = 0;
	g820fb = *(u8 *)0x3c086;
}

/* 0x12dd6 one start attempt for the four I2C channel-1 devices (from app_init and the 1 s job 0x72dc).
 * Only after the stick power-up (g82043) and once the one-shot timer g820c0 has run out.
 * g8201b selects variant A (0x10b44, once: g820c1) or variant B (0x10c46, up to 5 failed tries counted in
 * g8206c, done flag g82004). DONE */
void bus1_devices_init_step(void)
{
	if (g82043 == 0) return;
	if (g820c0) return;
	if (g8201b == 0) {
		if (g820c1 == 0)
			bus1_devices_init_a();               /* 0x10b44 */
		return;
	}
	if (g8206c >= 5) return;                     /* unsigned */
	if (g82004) return;
	if (bus1_devices_init_b())                   /* 0x10c46 */
		g82004 = 1;
	else
		g8206c++;
}

/* 0x12ea2 REG8(0xf02047) = 0 (GCTRL + 0x47, not in the header). DONE */
void gctrl_47_clear(void)
{
	REG8(0xf02047) = 0;
}

/* 0x12ed6 report buffer defaults: 0x80550-0x8055f <- flash 0x1b168 (via a 16-byte stack copy):
 * 0b 00 80 00 80 00 80 00 80 00 00 00 00 00 00 00. DONE */
void report_init(void)
{
	u8 tmp[16];
	memcpy(tmp, 0x1b168, 16);                    /* lmw.bi / smw.bi */
	memcpy(0x80550, tmp, 16);                    /* 0x3b74 */
}

/* 0x12fae save the power state record {mode, value} to flash 0x3c0c0 (0x62ec).
 * mode 1: {1, g8010e}. mode 2: {2, 0}. Any other mode: the two stack bytes are written uninitialised. DONE */
void save_power_state(u8 mode)
{
	u8 rec[2];                                   /* sp+4 */
	if (mode == 1)      { rec[0] = 1; rec[1] = g8010e; }
	else if (mode == 2) { rec[0] = 2; rec[1] = 0; }
	flash_write(0x3c0c0, 2, rec);
}

/* 0x12fde le16 g821ac <- flash 0x3c0c0 (g821ac = record mode, g821ad = saved power state). DONE */
void load_saved_power_state(void)
{
	*(u16 *)&g821ac = *(u16 *)0x3c0c0;
}

/* 0x1494e g8205f <- flash 0x3c0ba. DONE */
void load_8205f(void)
{
	g8205f = *(u8 *)0x3c0ba;
}

/* 0x14a8e 0x820a8-0x820aa <- flash 0x3c0bb-0x3c0bd (app_init then sets g820a8 = 0xff). DONE */
void load_820a8(void)
{
	memcpy(0x820a8, 0x3c0bb, 3);
}

/* 0x14b24 eight 3-byte colour entries at 0x80560-0x80577 from two flash triples, each with its byte order
 * reversed: A = {F[0x3c05a], F[0x3c059], F[0x3c058]}, B = {F[0x3c05d], F[0x3c05c], F[0x3c05b]}.
 * Order of the entries: A A B B A A B B. DONE */
void led_colours_init(void)
{
	u8 a[3], b[3];                               /* sp+0, sp+4 */
	const u8 *f = (const u8 *)0x3c058;
	a[0] = f[2]; a[1] = f[1]; a[2] = f[0];       /* lhi + lbi, then bytes 0 and 2 swapped */
	b[0] = f[5]; b[1] = f[4]; b[2] = f[3];       /* memcpy of 0x3c05b, then bytes 0 and 2 swapped */
	u8 *d = (u8 *)0x80560;                       /* gp+0x560 */
	memcpy(d + 0x00, a, 3);
	memcpy(d + 0x03, a, 3);
	memcpy(d + 0x06, b, 3);
	memcpy(d + 0x09, b, 3);
	memcpy(d + 0x0c, a, 3);
	memcpy(d + 0x0f, a, 3);
	memcpy(d + 0x12, b, 3);
	memcpy(d + 0x15, b, 3);
}

/* 0x14bc2 trigger direction flags: g821f7, g821f8 <- flash 0x3c0c2, 0x3c0c3. DONE */
void load_trigger_dir(void)
{
	memcpy(&g821f7, 0x3c0c2, 2);
}

/* 0x15998 SPI master control bits (r0 / r1 arguments unused). DONE */
void sspi_ctrl_init(void)
{
	REG8(0xf02605) &= ~0x40;                     /* SSPI + 5, not in the header: bit 6 cleared ... */
	REG8(0xf02605) |= 0x40;                      /* ... then set */
	REG8(0xf02601) &= 0xe3;                      /* IT83XX_SSPI_SPICTRL1: clear bits 2-4 */
	REG8(0xf02601) |= 0x40;
}

/* 0x159ec SPI master pins for the external ADC, then 0x15998(0, 0). DONE */
void sspi_pins_init(void)
{
	REG8(0xf01603) |= 0x20;                      /* GPDRC bit 5 high (ADC chip select, released; per_tick.c 0x15b4c pulls it low) */
	REG8(0xf01625) = 0x40;                       /* GPCRC5 output */
	REG8(0xf01640) = 0;                          /* GPCRG0 alternate function */
	REG8(0xf01647) = 0;                          /* GPCRG7 */
	REG8(0xf01645) = 0;                          /* GPCRG5 */
	REG8(0xf01646) = 0;                          /* GPCRG6 */
	REG8(0xf016ec) |= 0xc0;                      /* GPIO + 0xec, not in the header */
	REG8(0xf016ea) |= 0x0c;                      /* GPIO + 0xea, not in the header */
	REG8(0xf016e8) |= 1;                         /* IT83XX_GPIO_GRC23 */
	sspi_ctrl_init();                            /* 0x15998 */
}

/* 0x15bb6 start the timeout timer for t (1 .. 86400000; 0 or larger values return without a change).
 * Three ranges with a select value and a 24-bit count:
 *   t > 16000000: count = t / 3125 * 100, select 2
 *   t > 500000:   count = (t / 1000) << 10, select 1
 *   else:         count = t * 3276 / 100, select 0
 * The factors match t in ms with counts at 32 Hz / 1.024 kHz / 32.76 kHz (inference, not checked against a
 * data sheet). 0xc8fc passes t = 0x1a. r0 is not read. DONE */
void timer_start(int unused, u32 t)
{
	if (t - 1 > 0x5265bff)                       /* unsigned */
		return;
	u32 count; u8 sel;
	if (t > 0xf42400)      { count = t / 0xc35 * 100;  sel = 2; }
	else if (t > 0x7a120)  { count = (t / 1000) << 10; sel = 1; }
	else                   { count = t * 0xccc / 100;  sel = 0; }
	REG8(0xf01f0a) = sel;                        /* ETWD + 0x0a, not in the header */
	REG8(0xf01f0e) = (u8)(count >> 16);          /* ETWD + 0x0e */
	REG8(0xf01f0b) = (u8)(count >> 8);           /* ETWD + 0x0b */
	REG8(0xf01f0c) = (u8)count;                  /* ETWD + 0x0c */
	REG8(0xf01106) |= 0x20;                      /* IER2 bit 5 */
	REG8(0xf01102) = 0x20;                       /* ISR2: clear bit 5 */
	(void)REG8(0xf01f05);                        /* IT83XX_ETWD_ETWCTRL read twice, first value unused */
	REG8(0xf01f05) |= 4;
}

/* 0x15c50 stop the timeout timer: IER2 bit 5 off, ISR2 bit 5 cleared (r0 unused). DONE */
void timer_stop(int unused)
{
	REG8(0xf01106) &= ~0x20;
	REG8(0xf01102) = 0x20;
}

/* 0x18868 two identical register blocks at 0xf03a00 and 0xf03a10 (one value differs: 0x9b / 0x9c), each
 * enabled last with +0x00 = 1, and the pins GPCRH2 / GPCRC6 set to alternate function in between.
 * The header's IT83XX_SPI_* map (single block, 0xf03a00) does not describe a second block at +0x10, so
 * the offsets are given without names. Called from app_init and from stick_power_up. DONE */
void spi_block_init(void)
{
	REG8(0xf03a01) = 0x0a;
	REG8(0xf03a03) = 0x18;
	REG8(0xf03a02) = 0x1e;
	REG8(0xf03a04) = 4;
	REG8(0xf03a05) = 0x1d;
	REG8(0xf03a07) = 3;
	REG8(0xf03a08) = 1;
	REG8(0xf03a0a) = 0x9b;
	REG8(0xf03a0b) = 0x0b;
	REG8(0xf03a0c) = 0;
	REG8(0xf03a06) = 1;
	REG8(0xf0164a) = 0;                          /* GPCRH2 alternate function */
	REG8(0xf03a00) = 1;

	REG8(0xf03a11) = 0x0a;
	REG8(0xf03a13) = 0x18;
	REG8(0xf03a12) = 0x1e;
	REG8(0xf03a14) = 4;
	REG8(0xf03a15) = 0x1d;
	REG8(0xf03a17) = 3;
	REG8(0xf03a18) = 1;
	REG8(0xf03a1a) = 0x9c;
	REG8(0xf03a1b) = 0x0b;
	REG8(0xf03a1c) = 0;
	REG8(0xf03a16) = 1;
	REG8(0xf01626) = 0;                          /* GPCRC6 alternate function */
	REG8(0xf03a10) = 1;
}
