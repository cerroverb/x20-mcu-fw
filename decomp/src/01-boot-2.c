/*
 * RC74XA controller MCU firmware v322 (FGA80101.RC74XA.322), bank A.
 * Hand decompilation, batch 01-boot-2 (ITE loader 0x1e9b4-0x1f2b2), read from decomp/all/fn_<addr>.dis.
 * RAM: g8xxxx = byte at 0x8xxxx (absolute; the loader does not use gp). Peripherals 0xf01xxx / 0xf02xxx.
 * Status per function: DONE = every instruction accounted for.
 * Register sources, the control state S at 0x80540, the upgrade command (feature report) format and the
 * descriptor and pointer tables at 0x1f2fc-0x1f3d7 are described in the header of 00-boot-1.c.
 */

/* 0x1e9b4 copy the 63-byte report (0x80544) to dst; the only dst used is 0x80544 itself. DONE */
u32 feature_report_get(u8 *dst)
{
	memcpy_u8n(dst, &g80544, 0x3f);
	return 0x3f;
}

/* 0x1e9cc GET_REPORT (feature, wValue high byte 3) or SET_REPORT handling. Returns the reply length. DONE */
u32 hid_report(u16 req, u16 wvalue, u8 *dst)
{
	if (req == 1) {
		if ((wvalue >> 8) != 3) return 0;
		return feature_report_get(dst);
	}
	if (req == 9)
		return upgrade_command();
	return 0;
}

/* 0x1e9f2 delay of about n ms (66 WNCKR waits of ~15.25 us per unit). DONE */
void delay_ms(u16 n)
{
	u16 i;
	u8 k;
	for (i = 0; i < n; i++)
		for (k = 0; k != 0x42; k++)
			REG8(0xf0200b) = 0;
}

/* 0x1ea1a USB device controller init and connect. DONE */
void usb_init(void)
{
	REG8(0xf02fe0) = 2;                          /* reset core */
	delay_ms(1);
	REG8(0xf02fe4) &= 0xef;                      /* port 0, 1: DP/DM pull-down off */
	REG8(0xf02fe8) &= 0xef;
	REG8(0xf02fe0) = 0;
	REG8(0xf02f50) = 8;                          /* direct control, disabled */
	delay_ms(1);
	REG8(0xf02f76) = 2;                          /* unknown */
	REG8(0xf02f58) = 1;                          /* unknown */
	REG8(0xf02f50) = 0x40;                       /* connect (pull-up) */
	REG8(0xf02f50) = 0x71;                       /* connect, full speed rate and polarity, enable */
	REG8(0xf02f54) = 0;
	REG8(0xf02f52) = 4;
	REG8(0xf02f40) = 1;                          /* EP0 enable */
	REG8(0xf02f44) = 0x23;                       /* EP1 enable, ready, IN */
	while (REG8(0xf02f52) & 4) {
		REG8(0xf02f52) = 4;
		watchdog_feed();
	}
}

/* 0x1eaa8 wrapper of 0x1ea1a. DONE */
void usb_init2(void)
{
	usb_init();
}

/* 0x1eab0 disconnect and reset the chip by writing a wrong watchdog key. DONE */
/*
 * Same sequence as chrome-ec system_reset. 0xf01058 (SMFI+0x58) bit 6: not in the header, meaning unknown.
 * Never returns.
 */
void loader_reset(void)
{
	delay_ms(5);
	REG8(0xf02f50) = 8;                          /* pull-up off */
	delay_ms(1000);
	REG8(0xf01058) |= 0x40;
	REG8(0xf02006) |= 3;                         /* GCTRL_RSTS: clear reset cause */
	REG8(0xf01f01) |= 0x20;                      /* ETWCFG key match */
	REG8(0xf01f07) = 0;                          /* wrong key -> reset */
	for (;;) ;
}

/* 0x1eb08 HID class requests. DONE */
/*
 * 1 GET_REPORT, 2 GET_IDLE, 3 GET_PROTOCOL, 9 SET_REPORT, 10 SET_IDLE, 11 SET_PROTOCOL; others 0x86.
 * GET_REPORT with nothing to return -> 0x9e.
 */
u32 hid_class_request(const u8 *setup, u8 *S)
{
	u32 n;
	switch (setup[1]) {
	case 2:
		S[4] = S[0x44];
		ep0_control_read(S + 4, 1, S);
		return 0;
	case 3:
		S[4] = S[0x45];
		ep0_control_read(S + 4, 1, S);
		return 0;
	case 1:
		n = hid_report(1, le16(setup + 2), S + 4);
		if (n == 0) return 0x9e;
		ep0_control_read(S + 4, n, S);
		return 0;
	case 9:
		g80f0f = 0;
		if (!ep0_data_out(S + 4, setup[7] << 8 | setup[6], S)) return 0;
		hid_report(setup[1], le16(setup + 2), 0);   /* runs upgrade_command */
		ep0_status_in(S);
		if (g80f0f == 0x33)
			loader_reset();
		return 0;
	case 10:
		S[0x44] = setup[3];
		ep0_status_in(S);
		return 0;
	case 11:
		S[0x45] = setup[2];
		ep0_status_in(S);
		return 0;
	default:
		return 0x86;
	}
}

/* 0x1ebc2 SETUP handling. DONE */
/*
 * ep is 0 (r0 left 0 by the caller's loop). EP0 status bits 0-2 set: flush the RX FIFO, re-arm, wait for
 * ready to clear, and retry if the last token was SETUP. Then read 8 setup bytes, dispatch standard (type 0)
 * or class (type 0x20) requests; vendor/reserved types and nonzero handler results give S[3] = 2 (stall),
 * success S[3] = 1.
 */
void ep0_setup(u8 ep, u8 *S)
{
	u8 setup[8];                                 /* sp+8 */
	u8 st, type;
	u32 r;
	for (;;) {
		st = REG8(0xf02f41);
		if (!(st & 1) && !(st & 2) && !(st & 4))
			break;
		REG8(0xf02f64) = 1;
		REG8(0xf02f52) = 0x11;
		ep0_arm();
		while (REG8(0xf02f40) & 2)
			if (bus_reset_poll(S)) return;
		if (!ep0_token_is(0)) return;            /* r0 = 0 from the loop test */
		REG8(0xf02f52) = 0x11;
	}
	if (!rx_fifo_read(setup, 8, ep)) {
		ep0_arm();
		return;
	}
	REG8(0xf02f52) = 0x11;
	type = setup[0] & 0x60;
	if (type == 0)
		r = std_request(setup, S);
	else if (type == 0x20)
		r = hid_class_request(setup, S);
	else
		r = 1;                                   /* takes the stall path */
	S[3] = r ? 2 : 1;
}

/* 0x1ec64 wait for EP0 to finish (ready clear), handling bus resets, then process a SETUP. DONE */
void ep0_poll(u8 *S)
{
	S[0x47] = 0;
	do bus_reset_poll2(S); while (REG8(0xf02f40) & 2);
	ep0_setup(0, S);
}

/* 0x1ec88 USB main loop, never returns. DONE */
/*
 * A stall result writes EP0 control 0x0b (enable, ready, stall) and then at once 3 (0x1e3c0); whether a stall
 * goes out between the two writes is unknown.
 */
void usb_main_loop(void)
{
	u8 *S = (u8 *)0x80540;
	S[0] = S[1] = S[2] = S[3] = 0;
	S[0x44] = 0;
	S[0x45] = 1;
	for (;;) {
		ep0_poll(S);
		u8 res = S[3];
		S[1] = 0;
		if (res != 2) continue;
		S[3] = 0;
		REG8(0xf02f40) = 0x0b;
		ep0_arm();
		REG8(0xf02f52) = 0x11;
	}
}

/* 0x1ece2 point SCAR0 at flash address a (bits 8-23; SCAR0L = 0). DONE */
/*
 * Called with 0x1f000, the block that holds the loader's flash routines 0x1f000-0x1f2f9 (chrome-ec copies
 * flash-writing code to scratch SRAM the same way). SCAR0H = 0x80 first: meaning unknown.
 */
void scar0_set(u32 a)
{
	REG8(0xf01042) = 0x80;
	REG8(0xf01040) = 0;
	REG8(0xf01041) = a >> 8;
	REG8(0xf01042) = a >> 16;
}

/* 0x1ed10 1 if 0xf020ff == 0x99: the application writes 0x99 there (0x4c72) before j 0x1e000. DONE */
u32 loader_entered_from_app(void)
{
	return REG8(0xf020ff) == 0x99;
}

/* 0x1ed26 loader main. DONE */
/*
 * 0xf01e20 / 0xf01e21 / 0xf01e40 (ECPM block, not in the header) and 0xf016fd (GPIO block, not in the
 * header): meaning unknown. Both paths hold 0xf016fd = 0x8c for a delay (120 ms from boot, 1.2 s from the
 * application) and then write 0. Never returns.
 */
u32 loader_main(void)
{
	u32 from_app = loader_entered_from_app();
	if (!from_app) {
		REG8(0xf01e21) = 0x40;
		REG8(0xf01e20) = 0x88;
		REG8(0xf01e40) = 3;
		REG8(0xf01e20) = 0x80;
		REG8(0xf016fd) = 0x8c;
		delay_ms(120);
		REG8(0xf016fd) = from_app;               /* 0 */
	} else {
		REG8(0xf016fd) = 0x8c;
		delay_ms(1200);
		REG8(0xf016fd) = 0;
	}
	scar0_set(0x1f000);
	watchdog_start(600000);                      /* 10 min */
	usb_init2();
	usb_main_loop();
	return 1;                                    /* not reached */
}

/* 0x1f000 flash RDSR (0x05), returns the status byte. DONE */
u8 flash_rdsr(void)
{
	u8 st;
	REG8(0xf0103c) = 0xfd;                       /* FSCE# low */
	REG8(0xf0103f) = 0x05;
	st = REG8(0xf0103f);
	REG8(0xf0103c) = 0xfe;                       /* FSCE# high */
	REG8(0xf0103f) = 0;
	return st;
}

/* 0x1f026 flash WREN (0x06). DONE */
void flash_wren(void)
{
	REG8(0xf0103c) = 0xfd;
	REG8(0xf0103f) = 0x06;
	REG8(0xf0103c) = 0xfe;
	REG8(0xf0103f) = 0;
}

/* 0x1f04a flash sector erase 0xd7 at address a << 8. DONE */
void flash_erase_cmd(u16 a)
{
	REG8(0xf0103c) = 0xfd;
	REG8(0xf0103f) = 0xd7;
	REG8(0xf0103f) = a >> 8;
	REG8(0xf0103f) = a;
	REG8(0xf0103f) = 0;
	REG8(0xf0103c) = 0xfe;
	REG8(0xf0103f) = 0;
}

/* 0x1f07e flash WRDI (0x04). DONE */
void flash_wrdi(void)
{
	REG8(0xf0103c) = 0xfd;
	REG8(0xf0103f) = 0x04;
	REG8(0xf0103c) = 0xfe;
	REG8(0xf0103f) = 0;
}

/* 0x1f0a2 command 0xc2: erase r[4] sectors of 1 KiB from r[3]:r[2]:00 (r[1] ignored). DONE */
/*
 * Waits have no timeout. Leaves ECINDAR3 = 0.
 */
void cmd_erase_sectors(void)
{
	u16 a = (g80547 << 16 | g80546 << 8) >> 8;
	u8 n = g80548;
	REG8(0xf0103e) = 0x7f;                       /* follow mode, see 00-boot-1.c */
	REG8(0xf0103d) = 0xff;
	REG8(0xf0103c) = 0xff;
	REG8(0xf0103b) = 0xff;
	while (n) {
		flash_wren();
		while (!(flash_rdsr() & 2)) ;            /* WEL */
		flash_erase_cmd(a);
		while (flash_rdsr() & 1) ;               /* busy */
		a += 4;                                  /* 0x400 bytes */
		n--;
	}
	REG8(0xf0103e) = 0;
	REG8(0xf0103d) = 0;
}

/* 0x1f128 program len bytes from buf with AAI word program (0xad). DONE */
/*
 * Address sent is addr & 0xffff00: the low address byte is always 0. 0xf02260 (BRAM byte 0x60 in the IT83xx
 * map) counts the words; its use is unknown. len
 * is u16 and decremented by 2: an odd len never reaches 0. Waits have no timeout. Leaves ECINDAR3 = 0.
 */
void flash_program(u32 addr, const u8 *buf, u16 len)
{
	u8 first_done;
	REG8(0xf02260) = 0;
	REG8(0xf0103e) = 0x7f;
	REG8(0xf0103d) = 0xff;
	REG8(0xf0103c) = 0xff;
	REG8(0xf0103b) = 0xff;
	flash_wren();
	while (flash_rdsr() & 1) ;                   /* waits for not busy, WEL not checked */
	first_done = 0;                              /* r0 = r1 = 0 after the loop */
	while (len) {
		REG8(0xf02260)++;
		REG8(0xf0103c) = 0xfd;
		REG8(0xf0103f) = 0xad;
		if (!first_done) {
			REG8(0xf0103f) = addr >> 16;
			REG8(0xf0103f) = addr >> 8;
			REG8(0xf0103f) = 0;
		}
		REG8(0xf0103f) = buf[0];
		REG8(0xf0103f) = buf[1];
		REG8(0xf0103c) = 0xfe;
		REG8(0xf0103f) = 0;
		while (flash_rdsr() & 1) ;
		len -= 2;
		buf += 2;
		first_done = 1;
	}
	flash_wrdi();
	while (flash_rdsr() & 1) ;
	REG8(0xf0103e) = 0;
	REG8(0xf0103d) = 0;
}

/* 0x1f212 command 0x08: write min(r[4], 10) bytes from r[5..] to memory r[3]:r[2]:r[1]. DONE */
void cmd_write_ram(void)
{
	u8 n, *dst, *src = &g80549;
	if (!(g80548 < 11)) g80548 = 10;
	n = g80548;
	dst = (u8 *)(g80547 << 16 | g80546 << 8 | g80545);
	while (n) { *dst++ = *src++; n--; }
}

/* 0x1f262 command 0x07: read min(r[4], 10) bytes of memory r[3]:r[2]:r[1] into r[5..]. DONE */
void cmd_read_ram(void)
{
	u8 n, *src, *dst = &g80549;
	if (!(g80548 < 11)) g80548 = 10;
	n = g80548;
	src = (u8 *)(g80547 << 16 | g80546 << 8 | g80545);
	while (n) { *dst++ = *src++; n--; }
}

/* 0x1f2b2 read n flash bytes through ECINDAR / ECINDDR (indirect read, as chrome-ec flash.c). DONE */
void flash_read(u32 addr, u8 *dst, u16 n)
{
	REG8(0xf0103e) = 0x40;                       /* ECINDAR3: internal flash */
	while (n) {
		REG8(0xf0103d) = addr >> 16;             /* ECINDAR2 */
		REG8(0xf0103c) = addr >> 8;              /* ECINDAR1 */
		REG8(0xf0103b) = addr;                   /* ECINDAR0 */
		n--;
		*dst++ = REG8(0xf0103f);                 /* ECINDDR */
		addr++;
	}
}
