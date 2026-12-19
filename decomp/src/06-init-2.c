/*
 * RC74XA controller MCU firmware v322 (FGA80101.RC74XA.322), bank A.
 * Hand decompilation, batch 06-init-2: stick calibration load / check / defaults, flash setting loaders and
 * the set-up of four devices on I2C channel 1 (8-bit addresses 0xb0, 0xb2, 0xb4, 0xb6).
 * Read from decomp/all/fn_<addr>.dis (stock image ana/keyA.bin).
 * RAM: g8xxxx = byte at 0x8xxxx (gp = 0x80000). be16(&gA) = gA << 8 | gA+1. le16 / le32 = little endian.
 * Status per function: DONE = every instruction accounted for.
 *
 * Notation for the I2C-channel-1 transfers (routines in 05-init-1.c), all with channel 1:
 *   RD(dev, reg, n)  = g804ac = reg; smb_write_read(1, dev, 1, &g804ac, n, &g80530, 0)     (0xcd7c)
 *   WR(dev, b0, ...) = g804ac.. = b0, ...; smb_write(1, dev, count, &g804ac)                (0xcba8)
 *   Every RD / WR whose result is checked returns 0 from the routine on failure ("?" below).
 *   RD results all land in the same buffer 0x80530 and are not read back by these routines.
 * The device type is not identified by this code. The blobs written to 0xb0 / 0xb2 by 0xe970 hold one
 * period of a signed sine wave after a 6-byte header (from their values; inference only).
 * Flash 0x3c000-0x3ffff is outside the 128 KiB image: the stored values are not available (No data available).
 */

/* ---------------------------------------------------------------- device set-up, variant A (0xe738 + 0xe970) */

/* 0xe738 device register sequence (common to 0xec9c). Returns 1 when every transfer succeeded. DONE */
int bus1_dev_setup(u8 dev)
{
	RD(dev, 0x00, 1) ?;
	WR(dev, 0x00, 0xaa) ?;
	RD(dev, 0x00, 1) ?;
	WR(dev, 0x34, 0x00, 0x00, 0x01, 0x00, 0x00) ?;      /* 6 bytes */
	RD(dev, 0x64, 1) ?;
	WR(dev, 0x2d, 0x18) ?;
	WR(dev, 0x21, 0x00) ?;
	WR(dev, 0x77, 0xc0) ?;
	RD(dev, 0x00, 0x20) ?;
	RD(dev, 0x20, 0x13) ?;
	RD(dev, 0x33, 0x10) ?;
	RD(dev, 0x43, 7) ?;
	RD(dev, 0x4c, 0x0d) ?;
	RD(dev, 0x5a, 8) ?;
	RD(dev, 0x64, 2) ?;
	RD(dev, 0x6a, 3) ?;
	return RD(dev, 0x73, 7) != 0;
}

/* 0xe970 load a waveform blob into the device and read it back in 32-byte pieces. DONE
 * Stack buffers: a = sp+0xc8 <- 0xbe bytes of flash 0x19f00, b = sp+0x14 <- 0xb1 bytes of flash 0x19fc0.
 * Devices 0xb0 / 0xb2 get a (0xbe bytes), 0xb4 / 0xb6 get 0xb7 bytes from b: only 0xb1 were copied, so
 * bytes 0xb1-0xb3 are whatever is on the stack and bytes 0xb4-0xb6 are the first three bytes of a. */
int bus1_dev_load_wave(u8 dev)
{
	u8 a[0xbe], b[0xb4];                                  /* b runs into a on the stack */
	memcpy(a, 0x19f00, 0xbe);                             /* 0x3b74 */
	memcpy(b, 0x19fc0, 0xb1);
	RD(dev, 0x43, 2) ?;
	WR(dev, 0x43, 0x0c, 0x68) ?;
	WR(dev, 0x40, 0x08, 0x00) ?;
	int big = ((dev & 0xfd) - 0xb0) < 1;                  /* dev 0xb0 or 0xb2 (unsigned compare) */
	smb_write_long(1, dev, big ? 0xbe : 0xb7, big ? a : b) ?;   /* 0xcc92 */
	WR(dev, 0x40, 0x08, 0x00) ?;  RD(dev, 0x42, 0x20) ?;
	WR(dev, 0x40, 0x08, 0x20) ?;  RD(dev, 0x42, 0x20) ?;
	WR(dev, 0x40, 0x08, 0x40) ?;  RD(dev, 0x42, 0x20) ?;
	WR(dev, 0x40, 0x08, 0x60) ?;  RD(dev, 0x42, 0x20) ?;
	WR(dev, 0x40, 0x08, 0x80) ?;  RD(dev, 0x42, 0x20) ?;
	WR(dev, 0x40, 0x08, 0xa0) ?;
	RD(dev, 0x42, big ? 0x1c : 0x0a) ?;
	WR(dev, 0x43, 0x04, 0x28) ?;
	return WR(dev, 0x49, 0x54) != 0;
}

/* ---------------------------------------------------------------- device set-up, variant B (0xec9c + 0xf658) */

/* 0xec9c the 17 transfers of 0xe738 (same registers, lengths and values, compared instruction by
 * instruction), then five more writes. DONE */
int bus1_dev_setup_b(u8 dev)
{
	RD(dev, 0x00, 1) ?;
	WR(dev, 0x00, 0xaa) ?;
	RD(dev, 0x00, 1) ?;
	WR(dev, 0x34, 0x00, 0x00, 0x01, 0x00, 0x00) ?;
	RD(dev, 0x64, 1) ?;
	WR(dev, 0x2d, 0x18) ?;
	WR(dev, 0x21, 0x00) ?;
	WR(dev, 0x77, 0xc0) ?;
	RD(dev, 0x00, 0x20) ?;
	RD(dev, 0x20, 0x13) ?;
	RD(dev, 0x33, 0x10) ?;
	RD(dev, 0x43, 7) ?;
	RD(dev, 0x4c, 0x0d) ?;
	RD(dev, 0x5a, 8) ?;
	RD(dev, 0x64, 2) ?;
	RD(dev, 0x6a, 3) ?;
	RD(dev, 0x73, 7) ?;
	WR(dev, 0x3c, 0x0c) ?;
	WR(dev, 0x3a, 0x30) ?;
	WR(dev, 0x16, 0x0f) ?;
	WR(dev, 0x12, 0x00) ?;
	return WR(dev, 0x49, 0x54) != 0;
}

/* 0xf5b2 select page / offset (write 0x40, page, offset; result ignored) and read up to 32 bytes of
 * register 0x42. The last piece of each blob is shorter. Returns the read result. DONE */
int bus1_dev_read_piece(u8 page, u8 offset, u8 dev)
{
	g804ac = 0x40; g804ad = page; g804ae = offset;
	smb_write(1, dev, 3, &g804ac);
	g804ac = 0x42;
	u16 n = 0x20;
	if (dev == 0xb0)      { if (page == 0x0a && offset == 0x80) n = 0x11; }
	else if (dev == 0xb2) { if (page == 4 && offset == 0xe0) n = 0x15; }
	else                  { if (page == 0 && offset == 0xa0) n = 6; }
	return smb_write_read(1, dev, 1, &g804ac, n, &g80530, 0);
}

/* 0xf658 load the device's blob and read it back page by page (8 pieces of 32 bytes per page). DONE
 *   0xb0: 0xaf2 bytes from flash 0x1a674, read back pages 0..0x0a, stopping after offset 0x80 of page 0x0a
 *   0xb2: 0x556 bytes from flash 0x1a11c, read back pages 0..4, stopping after offset 0xe0 of page 4
 *   other: 0xa7 bytes from flash 0x1a074, read back page 0 offsets 0x00..0xa0
 * Each loop also stops after 13 pages (never reached with these limits). */
int bus1_dev_load_blob(u8 dev)
{
	WR(dev, 0x2d, 0x30, 0x00);                            /* result ignored */
	RD(dev, 0x43, 2) ?;
	WR(dev, 0x43, 0x0c, 0x6a) ?;
	WR(dev, 0x40, 0x00, 0x00) ?;
	if (dev == 0xb0) {
		smb_write_long(1, 0xb0, 0xaf2, 0x1a674) ?;
		for (u8 pages = 1, page = 0, off = 0; ; pages++, page++) {
			for (u8 i = 8; i; i--) {
				bus1_dev_read_piece(page, off, 0xb0);  /* 0xf5b2, result ignored */
				off += 0x20;
				if (page == 0x0a && off == 0xa0) goto done;
			}
			if (page == 0x0a) { if (off == 0xa0) goto done; }
			else if (pages == 0x0d) goto done;
		}
	} else if (dev == 0xb2) {
		smb_write_long(1, 0xb2, 0x556, 0x1a11c) ?;
		for (u8 pages = 1, page = 0, off = 0; ; pages++, page++) {
			for (u8 i = 8; i; i--) {
				bus1_dev_read_piece(page, off, 0xb2);
				if (page == 4 && off == 0xe0) goto done;   /* checked before the step */
				off += 0x20;
			}
			if (page == 4) { if (off == 0xe0) goto done; }
			else if (pages == 0x0d) goto done;
		}
	} else {
		smb_write_long(1, dev, 0xa7, 0x1a074) ?;
		for (u8 pages = 1, page = 0, off = 0; ; pages++, page++) {
			for (u8 i = 8; i; i--) {
				bus1_dev_read_piece(page, off, dev);
				off += 0x20;
				if (page == 0 && off == 0xc0) goto done;
			}
			if (page == 0) { if (off == 0xc0) goto done; }
			else if (pages == 0x0d) goto done;
		}
	}
done:
	WR(dev, 0x43, 0x84, 0x2a) ?;
	return WR(dev, 0x43, 0x84, 0x2a) != 0;
}

/* ---------------------------------------------------------------- per-device register 0x5a */

/* 0xeff6 read-modify-write of one register on channel 1: new = (old & keep) | (val & ~keep).
 * Write buffer g804ac = {reg, new}. Returns 1 on success. DONE */
int bus1_update_bits(u8 dev, u8 reg, u32 keep, u8 val)
{
	u8 r = reg, old = 0;                                  /* sp+0xf, sp+0x17 */
	if (!smb_write_read(1, dev, 1, &r, 1, &old, 0))
		return 0;
	old = (old & keep) | (val & ~keep);
	g804ac = r; g804ad = old;
	return smb_write(1, dev, 2, &g804ac) != 0;
}

/* 0xf3e4 set bits 0-5 of register 0x5a of one device from its flash byte (keep mask 0xffffffc0) and set its
 * done flag. Unknown devices return 1 without a transfer. DONE */
int bus1_dev_set_5a(u8 dev)
{
	switch (dev) {
	case 0xb0: if (!bus1_update_bits(0xb0, 0x5a, 0xffffffc0, g82146)) return 0; g82007 = 1; break;
	case 0xb2: if (!bus1_update_bits(0xb2, 0x5a, 0xffffffc0, g82147)) return 0; g82008 = 1; break;
	case 0xb4: if (!bus1_update_bits(0xb4, 0x5a, 0xffffffc0, g821bf)) return 0; g82071 = 1; break;
	case 0xb6: if (!bus1_update_bits(0xb6, 0x5a, 0xffffffc0, g821c0)) return 0; g82072 = 1; break;
	}
	return 1;
}

/* 0x10b44 variant A for all four devices, then register 0x5a for each device whose value is in range.
 * Ranges (unsigned compare after the subtraction): le16 0x82148 / 0x8214a in 1210..1390,
 * (g821c2 << 8 | g821c1) and (g821c4 << 8 | g821c3) in 1590..1810. Units unknown. DONE */
int bus1_devices_init_a(void)
{
	if (!bus1_dev_setup(0xb0) || !bus1_dev_load_wave(0xb0)) return 0;   /* 0xe738, 0xe970 */
	if (!bus1_dev_setup(0xb2) || !bus1_dev_load_wave(0xb2)) return 0;
	if (!bus1_dev_setup(0xb4) || !bus1_dev_load_wave(0xb4)) return 0;
	if (!bus1_dev_setup(0xb6) || !bus1_dev_load_wave(0xb6)) return 0;
	if ((u32)(le16(&g8214a) - 1210) < 0xb5) {
		if (!bus1_dev_set_5a(0xb2)) return 0;
		g82008 = 1;
	}
	if ((u32)(le16(&g82148) - 1210) < 0xb5) {
		if (!bus1_dev_set_5a(0xb0)) return 0;
		g82007 = 1;
	}
	if ((u32)((g821c2 << 8 | g821c1) - 1590) < 0xdd) {
		if (!bus1_dev_set_5a(0xb4)) return 0;
		g82071 = 1;
	}
	if ((u32)((g821c4 << 8 | g821c3) - 1590) < 0xdd) {
		if (!bus1_dev_set_5a(0xb6)) return 0;
		g82071 = 1;                                       /* 0x82071 again, not 0x82072 (0xf3e4 sets that) */
	}
	g820c1 = 1;
	return 1;
}

/* 0x10c46 variant B (0xec9c + 0xf658) for all four devices, then the same register 0x5a step as 0x10b44.
 * Does not set g820c1. DONE */
int bus1_devices_init_b(void)
{
	if (!bus1_dev_setup_b(0xb0) || !bus1_dev_load_blob(0xb0)) return 0;
	if (!bus1_dev_setup_b(0xb2) || !bus1_dev_load_blob(0xb2)) return 0;
	if (!bus1_dev_setup_b(0xb4) || !bus1_dev_load_blob(0xb4)) return 0;
	if (!bus1_dev_setup_b(0xb6) || !bus1_dev_load_blob(0xb6)) return 0;
	if ((u32)(le16(&g8214a) - 1210) < 0xb5) {
		if (!bus1_dev_set_5a(0xb2)) return 0;
		g82008 = 1;
	}
	if ((u32)(le16(&g82148) - 1210) < 0xb5) {
		if (!bus1_dev_set_5a(0xb0)) return 0;
		g82007 = 1;
	}
	if ((u32)((g821c2 << 8 | g821c1) - 1590) < 0xdd) {
		if (!bus1_dev_set_5a(0xb4)) return 0;
		g82071 = 1;
	}
	if ((u32)((g821c4 << 8 | g821c3) - 1590) < 0xdd) {
		if (!bus1_dev_set_5a(0xb6)) return 0;
		g82071 = 1;
	}
	return 1;
}

/* ---------------------------------------------------------------- stick calibration and flash settings */

/* 0xf88c stick and trigger calibration block 0x820d0-0x820f0 (33 bytes, last byte = checksum) from the set
 * chosen by g82449 (flash 0x3c0b9): 0 -> flash 0x3c060-0x3c080, 1 -> flash 0x3c090-0x3c0b0, other -> nothing.
 * Block layout (be16): d0/d2/d4 left X centre/low/high, d6/d8/da left Y, dc/de/e0 right X, e2/e4/e6 right Y,
 * e8/ea left trigger ends, ec/ee right trigger ends, f0 checksum. DONE */
void load_stick_cal(void)
{
	REG8(0xf02047) = 0;                                   /* GCTRL + 0x47, not in the header */
	if (g82449 == 0)      memcpy(0x820d0, 0x3c060, 33);   /* lmw/smw 16 + 16, then one byte */
	else if (g82449 == 1) memcpy(0x820d0, 0x3c090, 33);
}

/* 0x12012 0x82400-0x8241f <- flash 0x3c060-0x3c07f (32 bytes). DONE */
void load_82400(void)
{
	REG8(0xf02047) = 0;
	memcpy(0x82400, 0x3c060, 32);
}

/* 0x1203e 8-bit sum of buf[start .. start + len - 1], index wrapping as u8. DONE */
u8 sum8(const u8 *buf, u8 start, u8 len)
{
	u8 sum = 0;
	for (u8 i = start; i != (u8)(start + len); i++)
		sum += buf[i];
	return sum;
}

/* 0x1205a stick and trigger calibration defaults, checksum, and save to flash 0x3c060 (set 0, whatever
 * g82449 selects). DONE */
void stick_cal_defaults(void)
{
	/* each stick axis: centre 0x0800, low end 0x047a, high end 0x0bd6 (be16) */
	g820d0 = 8; g820d1 = 0;    g820d2 = 4; g820d3 = 0x7a; g820d4 = 0x0b; g820d5 = 0xd6;
	g820d6 = 8; g820d7 = 0;    g820d8 = 4; g820d9 = 0x7a; g820da = 0x0b; g820db = 0xd6;
	g820dc = 8; g820dd = 0;    g820de = 4; g820df = 0x7a; g820e0 = 0x0b; g820e1 = 0xd6;
	g820e2 = 8; g820e3 = 0;    g820e4 = 4; g820e5 = 0x7a; g820e6 = 0x0b; g820e7 = 0xd6;
	/* triggers: direction flags g821f7 / g821f8 from flash 0x3c0c2 / 0x3c0c3 (0x14bc2) */
	if (g821f7 == 1) { g820e8 = 5;    g820e9 = 0x14; g820ea = 4;    g820eb = 0x4c; }   /* 0x0514, 0x044c */
	else             { g820e8 = 0x0a; g820e9 = 0xf0; g820ea = 0x0c; g820eb = 0x1c; }   /* 0x0af0, 0x0c1c */
	if (g821f8 == 1) { g820ec = 5;    g820ed = 0x14; g820ee = 4;    g820ef = 0x4c; }
	else             { g820ec = 0x0a; g820ed = 0xf0; g820ee = 0x0c; g820ef = 0x1c; }
	g820f0 = sum8(&g820d0, 0, 32);                        /* 0x1203e */
	flash_write(0x3c060, 0x21, &g820d0);                  /* 0x62ec */
}

/* 0x12166 0x82146-0x8214b <- flash 0x3c081-0x3c086, 0x821bf-0x821c4 <- flash 0x3c087-0x3c08c.
 * Used by 0xf3e4 (bytes 0x82146, 0x82147, 0x821bf, 0x821c0) and 0x10b44 (le16 0x82148, 0x8214a,
 * 0x821c1/2, 0x821c3/4). DONE */
void load_82146_821bf(void)
{
	memcpy(0x82146, 0x3c081, 6);
	memcpy(0x821bf, 0x3c087, 6);
}

/* 0x12258 1 when buf[0..n-1] is all 0x00 or all 0xff (also for n == 0), else 0. DONE */
int all_zero_or_all_ff(const u8 *buf, u8 n)
{
	int all_ff = 1, all_zero = 1;                         /* r2, r3 */
	for (const u8 *p = buf; (u8)(p - buf) < n; p++) {
		u8 b = *p;
		if (b == 0) { all_ff = 0; continue; }
		all_zero = 0;
		if (b != 0xff) all_ff = 0;
	}
	return all_zero ? 1 : all_ff;
}

/* 0x12284 1 when the calibration block is unusable: checksum g820f0 wrong, or the 32 bytes are blank
 * (all 0x00 or all 0xff). DONE */
int stick_cal_invalid(void)
{
	if (g820f0 != sum8(&g820d0, 0, 32))
		return 1;
	return all_zero_or_all_ff(&g820d0, 32) == 1;
}

/* 0x122fa 0x82420-0x82449 <- flash 0x3c090-0x3c0b9 (42 bytes: 16 + 16 + 8 + one halfword).
 * g82449 (flash 0x3c0b9) selects the calibration set in 0xf88c; 0x72dc saves it back. DONE */
void load_82420(void)
{
	REG8(0xf02047) = 0;
	memcpy(0x82420, 0x3c090, 42);
}
