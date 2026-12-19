/*
 * RC74XA controller MCU firmware v322 (FGA80101.RC74XA.322), bank A.
 * Hand decompilation, batch 00-boot-1 (boot code 0x0-0x1000 and ITE loader 0x1e000-0x1e924),
 * read from decomp/all/fn_<addr>.dis and from objdump of ana/keyA.bin where the listing is empty (0x100,
 * 0x238, 0x3e8).
 * RAM: g8xxxx = byte at 0x8xxxx. The boot code sets gp = 0x80038 (0xc5c), so lbi.gp [+#-8] is g80030 here,
 * not the application's gp = 0x80000. Peripherals 0xf01xxx / 0xf02xxx (IT83xx map, ref/it83xx-registers.h).
 * Status per function: DONE = every instruction accounted for.
 *
 * Sources used for register names beyond the local header (IT83xx family, same vendor; IT8297 unverified):
 * - chrome-ec chip/it83xx/flash.c: ECINDAR3 = 0x4f enters flash "follow mode", ECINDAR1 = 0xfd drives the
 *   flash chip select FSCE# low and 0xfe high, ECINDDR writes/reads SPI bytes; exit with ECINDAR3 = 0x40,
 *   ECINDAR2 = 0. Flash commands there: 0x06 WREN, 0x04 WRDI, 0x05 RDSR (bit0 busy, bit1 WEL), 0xd7 sector
 *   erase, 0xad AAI word program. SCARnL/M/H hold the flash address of code copied into scratch SRAM.
 * - chrome-ec core/nds32/init.S: e-flash signature at 0x80.
 * - chrome-ec chip/it83xx/system.c: GCTRL_WNCKR (0xf0200b) write = wait ~15.25 us. GCTRL_RSTS (0xf02006)
 *   bits 0-1 = reset cause.
 * - chrome-ec chip/it83xx/registers.h: GPCR bit7 input, bit6 output, bit2 pull-up, bit1 pull-down,
 *   bits 7:6 = 0 alternate function. config_chip.h: INTC base 0xf01100.
 *
 * Data in this range
 * - 0x04-0x7f zero. 0x80-0x8f e-flash signature a5 a5 a5 a5 a5 a5 a5 b5 85 12 5a 5a aa aa 55 55
 *   (chrome-ec init.S has a5 x6, a5/a4, b4, then the same 8 bytes; byte 7 here is b5, meaning of the
 *   difference unknown). 0x90-0x9f ASCII "IT8297-BOOT-V1.1". 0xa0-0x7fd zero. 0xe74-0xfff 0xff (erased).
 * - Slot table at flash 0x3fc00 (outside the 128 KiB bank A image; read from backup/x20-mcu-
 * dump-2026-12-18.bin,
 *   whose first 128 KiB equal ana/keyA.bin):
 *     0x3fc00 slot 0: start 0x00002002, end 0x0001dfff, header 0x00002000
 *     0x3fc0c slot 1: start 0x00020002, end 0x0003bfff, header 0x00020000
 *     0x3fc18 byte 0x00 = slot tried first, 0x3fc19 0xe8 (unused here), 0x3fc1a le16 0x1b4c = table valid.
 *   Header word of bank A at 0x2000 is 39 ac (big endian 0x39ac); the negated 16-bit byte sum of
 *   0x2002-0x1dfff is 0x39ac, so bank A passes the check (computed with python).
 * - The inventory lists no RAM for 0x800 and 0x836 because Ghidra did not resolve the boot gp; the g8xxxx
 *   addresses below are gp 0x80038 + offset.
 * - Runtime view of 0x0-0x3ff: after 0xdd6 starts a bank, the application calls 0x100 and 0x238 and its
 *   vector table jumps only make sense if flash 0x1dc00-0x1dfff (last 1 KiB of the bank, end - 1023) appears
 *   at 0x0-0x3ff: 0x1dc00 holds "j +0x2100" (application reset 0x2100) and 0x1dc04.. "j" to 0x298e...
 *   So 0x100, 0x238, 0x3e8 below are decoded from 0x1dd00, 0x1de38, 0x1dfe8.
 *
 * ITE loader 0x1e000-0x1f3ff ("ITE Upgrade Mode", USB 048d:89dc). It sets gp = 0x81100 but never uses gp.
 *
 * Register names beyond the local header (IT83xx/IT8xxx2 family, same vendor; IT8297 layout unverified):
 * - USB device controller 0xf02f00, from Zephyr soc/ite/ec/it8xxx2/chip_chipregs.h (struct usb_it82xx2_regs)
 *   and drivers/usb/device/usb_dc_it82xx2.c:
 *     0xf02f40/44 EP0/EP1 control: bit0 enable, bit1 ready, bit2 out-data sequence (DATA1), bit3 send stall,
 *       bit5 direction. 0xf02f41 EP0 status (bits 0-3 error mask 0x0f in Zephyr, bit5 stall sent).
 *     0xf02f42 EP0 transaction type (0 SETUP, 1 IN, 2 OUT), 0xf02f43 EP0 NAK transaction type.
 *     0xf02f50 DC control: bit0 global enable, bit3 direct control, bit4 FS line polarity, bit5 FS line rate,
 *       bit6 connect to host (internal pull-up). 0xf02f52 DC interrupt status: bit0 transaction done,
 *       bit1 resume, bit2 bus reset, bit3 SOF, bit4 NAK sent (write 1 clears). 0xf02f54 DC address.
 *     0xf02f60 EP0 RX FIFO data, 0x62/0x63 RX count MSB/LSB, 0x64 RX FIFO control (bit0 force empty),
 *       0x70 EP0 TX FIFO data, 0x74 TX FIFO control. EP1: same at +0x20 (0x80, 0x82, 0x83, 0x84, 0x90, 0x94).
 *     0xf02fe0 host/device control (bit1 reset core), 0xf02fe4 / 0xf02fe8 port 0/1 misc (bit4 DP/DM pull-down).
 *     0xf02f58 and 0xf02f76 are reserved in the IT8xxx2 map: meaning unknown.
 * - Flash follow mode and commands: chrome-ec chip/it83xx/flash.c (see above).
 * - Watchdog: chrome-ec chip/it83xx/watchdog.c and system.c. ETWCFG 0x30 = key match + clock from ET1PSR,
 *   EWDKEYR 0x5c = reload, any other key value = reset. ET1PSR 0/1/2: the arithmetic in 0x1e14c fits
 *   32.768 kHz / 1.024 kHz / 32 Hz.
 * - GCTRL_WNCKR (0xf0200b) write = wait ~15.25 us (chrome-ec system.c), so 66 writes ~ 1.0 ms.
 *
 * Loader RAM: the control state S is at 0x80540:
 *   S+0 (0x80540) halt flag (set by SET_FEATURE(ENDPOINT_HALT) with wIndex 0; while set, SET_ADDRESS,
 *   GET_DESCRIPTOR, GET/SET_CONFIGURATION do nothing), S+1 bus reset handled in this pass, S+2 pending
 *   address, S+3 request result (1 done, 2 stall), S+4..S+0x43 64-byte EP0 buffer (the feature report,
 *   0x80544..), S+0x44 HID idle, S+0x45 HID protocol, S+0x46 configuration, S+0x47 EP0 stage
 *   (0 setup, 1 data, 2 status out, 3 status in). 0x80000-0x803ff = 1 KiB flash data buffer.
 *   0x80f0f = 0x33 requests a reset after the current SET_REPORT.
 *
 * Feature report (63 bytes, no report ID, received by SET_REPORT into 0x80544, returned by GET_REPORT with
 * wValue high byte 3) = upgrade command, byte r[0] at 0x80544:
 *   0xc0 fill the 1 KiB buffer with 0xff.
 *   0xc1 copy r[3] bytes from r[4..] (0x80548) into buffer offset le16(r[1..2]). No bound on offset or count.
 *   0xc2 erase r[4] 1 KiB sectors from flash address r[3]:r[2]:00.
 *   0xc3 program le16(r[4..5]) bytes from the buffer to flash address r[3]:r[2]:00 (r[1] is not used).
 *   0xc4 reset after the status stage (0x1eab0).
 *   0xd0 16-bit byte sum of the buffer into r[1..2].
 *   0xd1 read r[4] flash bytes from r[3]:r[2]:r[1] into r[5..] (count not bounded).
 *   0x07 read r[4] (clamped to 10) bytes of memory at r[3]:r[2]:r[1] into r[5..].
 *   0x08 write r[4] (clamped to 10) bytes from r[5..] to memory at r[3]:r[2]:r[1].
 *   No flash or memory address is range checked (boot code, loader and the slot table can be erased).
 *
 * Data
 * - 0x1e06c-0x1e06f two nop16. 0x1e070-0x1e07f e-flash signature bytes a5 a5 a5 a5 a5 a5 a5 b5 85 12 5a 5a
 *   aa aa 55 55 (same as 0x80). 0x1e080-0x1e0a3 ASCII "ITE8297-BBK-V0.21080-08-20221207PID-89DC".
 * 0x1e0a4-0x1e0af
 *   zero. Whether hardware uses this signature copy is unknown.
 * - 0x1edac-0x1efff zero. 0x1f2fa-0x1f2fb zero (padding).
 * - 0x1f2fc device descriptor: USB 2.00, class 0, EP0 64 bytes, VID 0x048d, PID 0x89dc, bcdDevice 0x0001,
 *   iManufacturer 1, iProduct 2, iSerial 0, 1 configuration.
 * - 0x1f310 configuration descriptor (34 bytes): 1 interface, value 1, bus powered (0x80), 100 mA.
 *   0x1f319 interface 0: 1 endpoint, class 3 (HID), subclass 0, protocol 0.
 *   0x1f322 HID descriptor: bcdHID 0x0110, 1 report descriptor of 21 bytes.
 *   0x1f32b endpoint 0x81 interrupt IN, 64 bytes, interval 1.
 * - 0x1f332-0x1f333 zero. 0x1f334 second device descriptor (VID 0x1db7, PID 0x0220, bcdDevice 0x0100):
 *   no reference anywhere in the image.
 * - 0x1f346-0x1f347 zero. Strings: 0x1f348 language 0x0409, 0x1f34c "ITE Tech. Inc.", 0x1f36c "ITE Upgrade
 *   Mode", 0x1f390 "I8380689FA08" (index 3, not referenced by the device descriptor). 0x1f3aa-0x1f3af zero.
 * - 0x1f3b0 report descriptor (21 bytes): usage page 0xff89, usage 0xdb, application collection, usage 1,
 *   logical 0-255, 8 bits x 63, feature (data, array, absolute), end.
 * - 0x1f3c5-0x1f3c7 zero. 0x1f3c8 endpoint control register table: 0xf02f40, 0xf02f44, 0xf02f48, 0xf02f4c.
 *   The callers accept endpoint numbers up to 4; entry 4 reads 0x1f3d8 = 0xffffffff (erased flash).
 * - 0x1f3dc-0x1f3ff 0xff.
 */

/* 0x0000 reset vector. DONE */
void reset_vector(void)
{
	goto boot_start;                             /* j 0xc00 */
}

/* 0x0100 runtime address; code at flash 0x1dd00 (mapped there by 0xd92). DONE */
/*
 * Flash sector erase through follow mode. Called by the application with addr 0x3d000 (0x613a). Returns
 * nothing (r0 is 0xf01000 on return). Every RDSR wait gives up after 0xffff reads.
 */
void flash_sector_erase(u32 addr)                /* addr kept at sp+4: bytes sp+6, sp+5, sp+4 sent */
{
	u16 n;
	REG8(0xf0103e) = 0x7f;   /* ECINDAR3: bit6 internal flash + 0xf follow mode; bits 4-5 meaning unknown */
	REG8(0xf0103d) = 0xff;   /* ECINDAR2 */
	REG8(0xf0103c) = 0xff;   /* ECINDAR1 */
	REG8(0xf0103b) = 0xff;   /* ECINDAR0 */
	REG8(0xf0103c) = 0xfe; REG8(0xf0103f) = 0;            /* FSCE# high */
	REG8(0xf0103c) = 0xfd; REG8(0xf0103f) = 0x06;         /* WREN */
	REG8(0xf0103c) = 0xfe; REG8(0xf0103f) = 0;
	REG8(0xf0103c) = 0xfd; REG8(0xf0103f) = 0x05;         /* RDSR */
	n = 0;
	do n++; while ((REG8(0xf0103f) & 3) != 2 && n != 0xffff);   /* wait WEL set, not busy */
	REG8(0xf0103c) = 0xfe; REG8(0xf0103f) = 0;
	REG8(0xf0103c) = 0xfd; REG8(0xf0103f) = 0xd7;         /* sector erase */
	REG8(0xf0103f) = addr >> 16;
	REG8(0xf0103f) = addr >> 8;
	REG8(0xf0103f) = addr;
	REG8(0xf0103c) = 0xfe; REG8(0xf0103f) = 0;
	REG8(0xf0103c) = 0xfd; REG8(0xf0103f) = 0x05;         /* RDSR */
	n = 0;
	do n++; while ((REG8(0xf0103f) & 1) && n != 0xffff); /* wait not busy */
	REG8(0xf0103c) = 0xfe; REG8(0xf0103f) = 0;
	REG8(0xf0103c) = 0xfd; REG8(0xf0103f) = 0x04;         /* WRDI */
	REG8(0xf0103c) = 0xfe; REG8(0xf0103f) = 0;
	REG8(0xf0103c) = 0xfd; REG8(0xf0103f) = 0x05;         /* RDSR */
	n = 0;
	do n++; while ((REG8(0xf0103f) & 3) && n != 0xffff); /* wait WEL clear, not busy */
	REG8(0xf0103c) = 0xfe;
	REG8(0xf0103f) = 0;
	REG8(0xf0103e) = 0x40;                                 /* leave follow mode, keep internal flash */
	REG8(0xf0103d) = 0;
}

/* 0x0238 runtime address; code at flash 0x1de38 (same bytes as 0x1de38 in batch 22-unreferenced-5). DONE */
/*
 * Flash program with AAI word program 0xad, two bytes per command; the address is sent only with the first
 * word. Called by the application as (0x3d000, len, buf) at 0x6146. len is u16, compared unsigned, step 2.
 * Each word waits for not-busy with at most 0xffff RDSR reads.
 */
void flash_program_words(u32 addr, u16 len, const u8 *buf)   /* addr at sp+4 and sp+0xc, len at sp+2 */
{
	u16 n, i;
	REG8(0xf0103e) = 0x7f; REG8(0xf0103d) = 0xff; REG8(0xf0103c) = 0xff; REG8(0xf0103b) = 0xff;
	REG8(0xf0103c) = 0xfe; REG8(0xf0103f) = 0;
	REG8(0xf0103c) = 0xfd; REG8(0xf0103f) = 0x06;         /* WREN */
	REG8(0xf0103c) = 0xfe; REG8(0xf0103f) = 0;
	REG8(0xf0103c) = 0xfd; REG8(0xf0103f) = 0x05;         /* RDSR */
	n = 0;
	do n++; while ((REG8(0xf0103f) & 3) != 2 && n != 0xffff);
	for (i = 0; i < len; i += 2) {                         /* r3 counter, compared as zeh(r3) < len */
		REG8(0xf0103c) = 0xfe; REG8(0xf0103f) = 0;
		REG8(0xf0103c) = 0xfd; REG8(0xf0103f) = 0xad;     /* AAI word program */
		if (i == 0) {
			REG8(0xf0103f) = addr >> 16;
			REG8(0xf0103f) = addr >> 8;
			REG8(0xf0103f) = addr;
		}
		REG8(0xf0103f) = buf[i];
		REG8(0xf0103f) = buf[i + 1];
		REG8(0xf0103c) = 0xfe; REG8(0xf0103f) = 0;
		REG8(0xf0103c) = 0xfd; REG8(0xf0103f) = 0x05;     /* RDSR */
		n = 0;
		do n++; while ((REG8(0xf0103f) & 1) && n != 0xffff);
	}
	REG8(0xf0103c) = 0xfe; REG8(0xf0103f) = 0;
	REG8(0xf0103c) = 0xfd; REG8(0xf0103f) = 0x04;         /* WRDI, ends AAI */
	REG8(0xf0103c) = 0xfe; REG8(0xf0103f) = 0;
	REG8(0xf0103c) = 0xfd; REG8(0xf0103f) = 0x05;
	n = 0;
	do n++; while ((REG8(0xf0103f) & 3) && n != 0xffff);
	REG8(0xf0103c) = 0xfe;
	REG8(0xf0103f) = 0;
	REG8(0xf0103e) = 0x40;
	REG8(0xf0103d) = 0;
}

/* 0x03e8 not a function. DONE */
/*
 * File bytes 0x3e8-0x42b are zero and the runtime copy (flash 0x1dfe8) is 0xff (erased). No caller in the
 * image (inventory callers=0); the Ghidra seed came from the constant 0x3e8 (1000) in the tables at
 * 0x19038-0x190b4 (inventory/pointer-tables.txt). Nothing to decompile.
 */

/* 0x0800 bank checksum. DONE */
/*
 * Sum of the bytes start..end (inclusive, unsigned compare), negated, as u16, against the big-endian word at
 * hdr. Returns 1 on match. Writes boot scratch RAM (gp = 0x80038).
 */
u32 bank_checksum_ok(const u8 *start, const u8 *end, const u8 *hdr)
{
	u16 want = hdr[0] << 8 | hdr[1];
	u32 sum = 0;
	g_le32(0x80018) = (u32)start;
	while (!(end < start))                       /* slt45 r1, r0 */
		sum += *start++;
	sum = (u16)-sum;
	g_le32(0x80014) = (u32)start;                /* end + 1 */
	g_le32(0x80008) = sum;
	g80030 = (sum == want);
	return sum == want;
}

/* 0x0836 I2C slave to flash bridge. DONE */
/*
 * No caller in the image. Assumes the boot gp 0x80038 (it is boot code and gp is not set here). Runs forever.
 * Slave registers 0xf01c08 (address 0x5b, set by 0xcf4), 0xf01c09 (data), 0xf01c0b (status, written back to
 * clear) match the IT83xx channel-A slave block RESLADR 0x48 / SLDA 0x49 / SLSTA 0x4b shifted by -0x40; SLSTA
 * bits from the header: bit1 SDS data, bit3 RCS read cycle, bit5 SPDS stop. Protocol (from the code): first
 * written byte = command. Command 0x0b = memory read: written bytes 1-3 form a big-endian 24-bit address
 * (stored at g80036, g80035, g80034, word g80034 copied to the pointer g80038); every read returns the byte
 * at that pointer (pointer is not advanced). Any other command: FSCE# goes low, the command byte and every
 * later written byte are sent to the flash (ECINDDR), reads return ECINDDR (flash data out). A stop raises
 * FSCE#. r6 (last command) is not initialised.
 */
void i2c_flash_bridge(void)
{
	u8 cmd;                                      /* r6, uninitialised on entry */
	u8 st, b, idx;
	g80040 = 0;
	boot_pins_and_i2c_slave_init();              /* 0xcf4 */
	g8003d = 0;                                  /* byte index in the current transfer */
	for (;;) {
		g80030++;                                /* loop counter */
		st = REG8(0xf01c0b);
		g8003c = st;
		REG8(0xf01c0b) = st;                     /* clear */
		if (g8003c & 2) {                        /* SDS: a data byte */
			if (g8003c & 8) {                    /* RCS: master reads */
				b = (cmd == 0x0b) ? *(u8 *)g_le32(0x80038) : REG8(0xf0103f);
				REG8(0xf01c09) = b;
				REG8(0xf01c09) = b;              /* written twice */
			} else {                             /* master writes */
				(void)REG8(0xf01c09);            /* first read discarded */
				idx = g8003d;
				b = REG8(0xf01c09);
				if (idx == 0) {
					if (b == 0x0b) {
						g_le32(0x80034) = 0;
						cmd = b;
					} else {
						REG8(0xf0103c) = 0xfd;   /* FSCE# low */
						cmd = b;
						REG8(0xf0103f) = b;
					}
				} else if (cmd != 0x0b) {
					REG8(0xf0103f) = b;
				} else if (idx == 1) {
					g80036 = b;
				} else if (idx == 2) {
					g80035 = b;
				} else if (idx == 3) {
					g80034 = b;
					g_le32(0x80038) = g_le32(0x80034);
				}
				g8003d++;
			}
		}
		if (g8003c & 0x20) {                     /* SPDS: stop */
			g8003d = 0;
			REG8(0xf0103c) = 0xfe;               /* FSCE# high */
			REG8(0xf0103f) = 0xff;
		}
	}
}

/* 0x0904 pin set-up before the loader (called by 0xdd6 just before j 0x1e000). DONE */
/*
 * 0xf02009 (GCTRL+9) and 0xf01c5e / 0xf01c62: not in the header, meaning unknown. The pattern (select 1,
 * set bits in 0x1c5e, select 2, set bits in 0x1c62) suggests 0xf02009 selects a register page; inference
 * only.
 */
void loader_pin_setup(void)
{
	REG8(0xf02009) = 1;
	REG8(0xf01c5e) |= 0x0a;
	REG8(0xf02009) = 2;
	REG8(0xf01c62) |= 0x0a;
	REG8(0xf01620) = 0;                          /* GPCRC0..C3 = 0: alternate function, no pulls */
	REG8(0xf01621) = 0;
	REG8(0xf01622) = 0;
	REG8(0xf01623) = 0;
}

/* 0x0c00 boot start (crt0). DONE */
/*
 * System registers: ILMB = 0xf, INT_MASK bit 31 cleared, IVB bits 14-15 (ESZ, vector entry size, per the
 * AndeStar ISA; not checked locally) cleared, PSW bits 1-2 (INTL) cleared, IPSW = PSW | 1 (GIE), DLMB =
 * 0x80001 (DLM at 0x80000, enable bit 0).
 */
void boot_start(void)
{
	u8 *p;
	u32 n;
	mtsr(ILMB, 0xf);
	mtsr(INT_MASK, mfsr(INT_MASK) & 0x7fffffff);
	mtsr(IVB, mfsr(IVB) & ~0xc000);
	isb();
	mtsr(PSW, mfsr(PSW) & ~6);
	mtsr(IPSW, (mfsr(PSW) & ~6) | 1);
	isb();
	mtsr(DLMB, 0x80001);
	dsb();
	gp = 0x80038;
	sp = 0x82bf0;
	for (p = (u8 *)0x80000, n = 0x100; n; n--) *p++ = 0;    /* clear 0x80000-0x800ff */
	/* copy loop with length 0 (src = dst = 0x80070): skipped */
	for (p = (u8 *)0x80000, n = 0x70; n; n--) *p++ = 0;     /* clear 0x80000-0x8006f again */
	/* "bnez $r15, 0xcda" branches to the next instruction: no effect */
	save_reset_cause();                          /* 0xe60, via jral */
	boot_select_bank();                          /* 0xdd6, via jral; does not return */
	for (;;) ;                                   /* 0xcf2 */
}

/* 0x0cf4 boot pin and I2C slave set-up. DONE */
/*
 * Only caller: 0x836 (itself uncalled). 0xf01c08/0c/10/3f/5e/60/62 are SMBus-block registers; 0x08 = slave
 * address (see 0x836), 0x0c and 0x10 match SICR 0x4c and HOCTL2 0x50 shifted by -0x40 (HOCTL2 bit5 = SLVEN in
 * the header). 0xf01c3f, 0x5e, 0x60, 0x62: meaning unknown. 0xf01c3f = 0x80 | ((0x68 + (GPDRF >> 4)) & 0x7f):
 * a second address 0x68-0x77 chosen by GPF4-GPF7 with an enable bit 7 (like RESLADR2/ENADDR2) is an
 * inference, not confirmed.
 */
void boot_pins_and_i2c_slave_init(void)
{
	u8 a;
	REG8(0xf0163c) = 0x84;                       /* GPCRF4..F7: input + pull-up */
	REG8(0xf0163d) = 0x84;
	REG8(0xf0163e) = 0x84;
	REG8(0xf0163f) = 0x84;
	REG8(0xf01620) = 0x04;                       /* GPCRC0, C1: alternate function + pull-up */
	REG8(0xf01621) = 0x04;
	REG8(0xf02009) = 5;                          /* unknown, see 0x904 */
	REG8(0xf0200b) = 0;                          /* GCTRL_WNCKR x3: ~46 us */
	REG8(0xf0200b) = 0;
	REG8(0xf0200b) = 0;
	a = ((REG8(0xf01606) >> 4) + 0x68) & 0x7f;   /* GPDRF read; pin level vs latch unverified */
	REG8(0xf01c5e) = 0x0a;
	REG8(0xf01c62) = 0x0a;
	REG8(0xf01c10) = 0xa0;
	REG8(0xf01c0c) = 0;
	REG8(0xf01c60) = 0;
	REG8(0xf01c08) = 0x5b;                       /* slave address */
	REG8(0xf01c3f) = a | 0x80;
	REG8(0xf01100) = 0x10;                       /* INTC+0 (ISR0 in IT83xx): clear bit 4 (IRQ 4 = SMB_D) */
	REG8(0xf01c10) &= 0x7f;
	REG8(0xf0103e) = 0x4f;                       /* ECINDAR3: follow mode, internal flash */
	REG8(0xf0103d) = 0xff;                       /* ECINDAR2 */
	REG8(0xf0103b) = 0;                          /* ECINDAR0 */
	REG8(0xf0103c) = 0xfe;                       /* ECINDAR1: FSCE# high */
	REG8(0xf0103f) = 0xff;                       /* ECINDDR */
}

/* 0x0d92 SCAR0 (scratch SRAM 0 flash address, SMFI 0xf01040-0xf01042) set-up. DONE */
/*
 * Writes SCAR0H = 0x87, then SCAR0 = a (H = bits 16-18 only), then, if b != a, SCAR0 = b. The only caller
 * passes a = bank end - 1023 (0x1dc00 for bank A) and b = 0, so SCAR0 ends as 0. Hardware meaning of 0x87 and
 * of the second write is unknown; the observed effect (application vectors and 0x100/0x238 calls) is that
 * flash a..a+0x3ff appears at 0x0-0x3ff.
 */
void scar0_map(u32 a, u32 b)
{
	REG8(0xf01042) = 0x87;
	REG8(0xf01040) = a;
	REG8(0xf01041) = a >> 8;
	REG8(0xf01042) = (a >> 16) & 7;
	if (b != a) {
		REG8(0xf01040) = b;
		REG8(0xf01041) = b >> 8;
		REG8(0xf01042) = (b >> 16) & 7;
	}
}

/* 0x0dd6 bank selection. DONE */
/*
 * Never returns. Slot table entries are 12 bytes {start, end, hdr} at 0x3fc00. g80010 = table pointer, g80030
 * = boot result (1 bank started, 2 loader). Bytes 0xe10-0xe17 (g80030 = 3, then hang at 0xe5e) are
 * unreachable: they follow "j 0x1e000" and nothing branches to them; 0xe5e is reached only from 0xe16.
 */
void boot_select_bank(void)
{
	struct slot { u32 start, end, hdr; } *t;
	u32 retry, i;
	setgie_d();                                  /* interrupts off */
	dsb(); dsb();
	REG8(0xf0103e) = 0x40;                       /* ECINDAR3: internal flash for indirect reads */
	g_le32(0x80010) = 0x3fc00;
	if (le16(0x3fc1a) == 0x1b4c) {
		for (retry = 0; ; retry = 1) {
			t = (void *)g_le32(0x80010);
			i = (*(u8 *)0x3fc18 + retry) & 1;    /* read through the table pointer: byte at table+0x18 */
			if (bank_checksum_ok((u8 *)t[i].start, (u8 *)t[i].end, (u8 *)t[i].hdr)) {   /* 0x800 */
				g80030 = 1;
				scar0_map(t[i].end - 1023, 0);   /* 0xd92 */
				goto *0;                         /* j 0x0: application vector 0 (0x2100 for bank A) */
			}
			if (retry == 1)
				break;
		}
	}
	g80030 = 2;
	loader_pin_setup();                          /* 0x904 */
	goto ite_loader_start;                       /* j 0x1e000 */
}

/* 0x0e60 save the reset cause. DONE */
void save_reset_cause(void)
{
	g80031 = REG8(0xf02006);                     /* GCTRL_RSTS (bits 0-1 reset cause) */
	REG8(0xf02049) = 0;                          /* GCTRL+0x49: not in the header, meaning unknown */
}
/* 0x1e000 loader start (crt0). Entered by "j" from 0xdd6 and from the application 0x4c4e. DONE */
void ite_loader_start(void)
{
	u8 *p;
	u32 n;
	mtsr(ILMB, 0xf);
	mtsr(IVB, mfsr(IVB) & ~0xc000);
	isb();
	mtsr(PSW, mfsr(PSW) & ~6);
	mtsr(IPSW, (mfsr(PSW) & ~6) | 1);
	isb();
	mtsr(DLMB, 0x80001);
	dsb();
	gp = 0x81100;
	fp = 0x81000;
	sp = 0x83000;
	goto clear;                                  /* j8 over the data block 0x1e06c-0x1e0af */
clear:
	for (p = (u8 *)0x80000, n = 0x3000; n; n--) *p++ = 0;   /* clear 0x80000-0x82fff (r2 = 0) */
	/* copy loop with length 0 (src 0x8, dst 0x81000) and clear loop with length 0 at 0x81000: skipped */
	loader_main();                               /* 0x1ed26, via jral5 */
	for (;;) ;                                   /* 0x1e118 */
}

/* 0x1e11a watchdog feed. DONE */
/*
 * Callers: 0x1e412 (only while a USB bus reset is pending) and 0x1ea1a. ETWCFG bit3 meaning unknown
 * (chrome-ec locks the block with 0x3f).
 */
void watchdog_feed(void)
{
	if (REG8(0xf01f01) & 0x20)                   /* ETWCFG key match enabled */
		REG8(0xf01f07) = 0x5c;                   /* EWDKEYR */
	else if (!(REG8(0xf01f01) & 8))
		REG8(0xf01f06) = 0xff;                   /* EWDCNTLLR */
}

/* 0x1e14c watchdog start, ms in 1000..1800000, otherwise nothing. Called with 600000 (10 min). DONE */
void watchdog_start(u32 ms)
{
	u32 cnt;
	u8 psr;
	if (ms < 1000 || 1800000 < ms)
		return;
	if (60000 < ms) {
		cnt = (ms / 3125) * 100;   psr = 2;      /* 32 Hz */
	} else if (!(ms < 1801)) {
		cnt = (ms / 1000) << 10;   psr = 1;      /* 1.024 kHz */
	} else {
		cnt = ms * 3276 / 100;     psr = 0;      /* 32.768 kHz */
	}
	REG8(0xf01f02) = psr;                        /* ET1PSR */
	REG8(0xf01f03) = 0xff;                       /* ET1CNTLHR */
	REG8(0xf01f04) = 0xff;                       /* ET1CNTLLR, starts timer 1 */
	REG8(0xf01f01) |= 0x30;                      /* ETWCFG */
	REG8(0xf01f05) |= 0x10;                      /* ETWCTRL bit4 (chrome-ec: watchdog can be stopped) */
	REG8(0xf01f05) &= 0xdf;                      /* ETWCTRL bit5: meaning unknown */
	REG8(0xf01f09) = cnt >> 8;                   /* EWDCNTLHR */
	REG8(0xf01f06) = cnt;                        /* EWDCNTLLR, starts the watchdog */
}

/* 0x1e204 command 0xd0: 16-bit byte sum of the 1 KiB buffer into r[1..2]. DONE */
void cmd_buffer_sum(void)
{
	u8 *p = (u8 *)0x80000;
	u16 s = 0;
	do s += *p++; while (p != (u8 *)0x80400);
	g80545 = s;
	g80546 = s >> 8;
}

/* 0x1e230 command 0xd1: read flash r[3]:r[2]:r[1], r[4] bytes, into r[5..]. DONE */
void cmd_read_flash(void)
{
	flash_read(g80547 << 16 | g80546 << 8 | g80545, &g80549, g80548);   /* 0x1f2b2 */
}

/* 0x1e25e command 0xc3: program flash from the buffer. DONE */
void cmd_program_flash(void)
{
	flash_program(g80547 << 16 | g80546 << 8 | g80545,               /* 0x1f128 uses bits 8-23 only */
		      (u8 *)0x80000, g80549 << 8 | g80548);
}

/* 0x1e292 stall bit of endpoint ep. DONE */
u32 ep_stalled(u8 ep)
{
	return (*(u8 *)ep_ctrl_reg[ep] >> 3) & 1;   /* table 0x1f3c8 */
}

/* 0x1e2a6 set or clear the stall bit of endpoint ep. DONE */
void ep_set_stall(u8 ep, u8 on)
{
	if (on)
		*(u8 *)ep_ctrl_reg[ep] |= 8;
	else
		*(u8 *)ep_ctrl_reg[ep] &= 0xf7;
}

/* 0x1e2cc empty the TX FIFO of ep (1 or else 0) and write n bytes into it. DONE */
void tx_fifo_fill(const u8 *src, u8 n, u8 ep)
{
	u8 i;
	if (ep == 1) {
		REG8(0xf02f94) = 1;
		for (i = 0; i < n; i++) REG8(0xf02f90) = *src++;
	} else {
		REG8(0xf02f74) = 1;
		for (i = 0; i < n; i++) REG8(0xf02f70) = *src++;
	}
}

/* 0x1e316 CLEAR_FEATURE. DONE */
/*
 * wValue 1 (remote wakeup) accepted, 0 (endpoint halt) clears the halt flag (wIndex 0) or the stall bit of
 * endpoint wIndex & 0x7f, 2 (test mode) 0x8e, other 0x8d. The caller ignores the result.
 */
u32 std_clear_feature(const u8 *setup, u8 *S)
{
	u16 value = le16(setup + 2), index = le16(setup + 4);
	u8 ep;
	if (value == 1) return 0;
	if (value == 0) {
		if (index == 0) { S[0] = 0; return 0; }
		ep = index & 0x7f;
		if (ep >= 5) return 0x87;
		if (!(*(u8 *)ep_ctrl_reg[ep] & 1)) return 0x89;
		ep_set_stall(ep, 0);
		return 0;
	}
	if (value == 2) return 0x8e;
	return 0x8d;
}

/* 0x1e36a read up to n bytes from the RX FIFO of ep (1 or else 0). Returns 0 if the FIFO ran empty. DONE */
u32 rx_fifo_read(u8 *dst, u8 n, u8 ep)
{
	volatile u8 *lsb = (u8 *)(ep == 1 ? 0xf02f83 : 0xf02f63);   /* count LSB, MSB = lsb - 1, data = lsb - 3 */
	while (n) {
		if (lsb[-1] == 0 && lsb[0] == 0)
			return 0;
		*dst++ = lsb[-3];
		n--;
	}
	return 1;
}

/* 0x1e3aa EP0 last transaction type == t. DONE */
u32 ep0_token_is(u8 t)
{
	return REG8(0xf02f42) == t;
}

/* 0x1e3c0 EP0 enable + ready. DONE */
void ep0_arm(void)
{
	REG8(0xf02f40) = 3;
}

/* 0x1e3ce bus reset, once per main-loop pass (S[1]). Returns 1 when handled now. DONE */
u32 bus_reset_handle(u8 *S)
{
	if (S[1]) return 0;
	REG8(0xf02f64) = 1;                          /* flush EP0 RX, EP0 TX, EP1 RX, EP1 TX */
	REG8(0xf02f74) = 1;
	REG8(0xf02f84) = 1;
	REG8(0xf02f94) = 1;
	ep0_arm();
	REG8(0xf02f54) = 0;                          /* address 0 */
	REG8(0xf02f52) = 0x11;                       /* clear transaction done, NAK sent */
	S[1] = 1;
	return 1;
}

/* 0x1e412 handle a pending bus reset; feeds the watchdog per reset. Returns 1 if a reset was handled. DONE */
u32 bus_reset_poll(u8 *S)
{
	u32 r = 0;
	while (REG8(0xf02f52) & 4) {
		r = bus_reset_handle(S);
		REG8(0xf02f52) = 4;
		watchdog_feed();
	}
	return r;
}

/* 0x1e43e send one EP0 IN packet. DONE */
/*
 * Returns 1 when sent (or at once when no_wait), 0 on bus reset or when the completed transaction is not IN.
 * EP0 status bit 3 after completion: send again.
 */
u32 ep0_in_packet(const u8 *buf, u8 len, u8 data1, u8 no_wait, u8 *S)
{
	u8 c;
	for (;;) {
		tx_fifo_fill(buf, len, 0);
		REG8(0xf02f52) = 0x1b;
		c = REG8(0xf02f40) | 1;
		if (data1) c |= 6;                       /* ready + DATA1 */
		else       c = (c & 0xf9) | 2;           /* ready + DATA0 */
		REG8(0xf02f40) = c;
		if (no_wait) return 1;
		while (!(REG8(0xf02f52) & 1))
			if (bus_reset_poll(S)) return 0;
		REG8(0xf02f52) = 0x1b;
		if (!ep0_token_is(1)) return 0;
		if (!(REG8(0xf02f41) & 8)) return 1;
	}
}

/* 0x1e4c0 wrapper of 0x1e412. DONE */
u32 bus_reset_poll2(u8 *S)
{
	return bus_reset_poll(S);
}

/* 0x1e4c8 wait for a NAKed EP0 token of type t. DONE */
/*
 * Waits for EP0 status bit 4 (read with the NAK type register 0xf02f43 as "token NAKed") and returns 1 if the
 * NAKed token is type t. A NAKed SETUP re-arms EP0 and returns 0. Bus reset returns 0.
 */
u32 ep0_wait_token(u8 t, u8 *S)
{
	u8 nak;
	while (!(REG8(0xf02f41) & 0x10))
		if (bus_reset_poll(S)) return 0;
	nak = REG8(0xf02f43);
	if (t == nak) return 1;
	if (nak != 0) return 0;
	ep0_arm();
	return 0;
}

/* 0x1e500 status stage IN (zero-length DATA1); applies a pending SET_ADDRESS. DONE */
u32 ep0_status_in(u8 *S)
{
	u8 zero = 0;                                 /* sp+4 */
	if (!ep0_wait_token(1, S)) return 0;
	S[0x47] = 3;
	if (!ep0_in_packet(&zero, 0, 1, 0, S)) return 0;
	if (S[2]) {
		REG8(0xf02f54) = S[2];
		S[2] = 0;
	}
	ep0_arm();
	return 1;
}

/* 0x1e544 SET_ADDRESS. DONE */
u32 std_set_address(const u8 *setup, u8 *S)
{
	S[2] = setup[2];
	ep0_status_in(S);
	return 0;
}

/* 0x1e554 SET_FEATURE. DONE */
/*
 * wValue 0 (endpoint halt): wIndex 0 sets the halt flag S[0], else sets the stall bit of endpoint wIndex &
 * 0x7f. wValue 1 accepted. Sends the status stage itself; the caller 0x1e886 then calls 0x1e500 a second time
 * and ignores the result code.
 */
u32 std_set_feature(const u8 *setup, u8 *S)
{
	u16 value = le16(setup + 2), index = le16(setup + 4);
	u8 ep;
	if (value == 0) {
		if (index == 0) {
			S[0] = 1;
		} else {
			ep = index & 0x7f;
			if (ep >= 5) return 0x87;
			if (!(*(u8 *)ep_ctrl_reg[ep] & 1)) return 0x89;
			ep_set_stall(ep, 1);
		}
	} else if (value != 1) {
		return 0x8d;
	}
	ep0_status_in(S);
	return 0;
}

/* 0x1e5a2 SET_CONFIGURATION. DONE */
u32 std_set_configuration(const u8 *setup, u8 *S)
{
	S[0x46] = setup[2];
	ep0_status_in(S);
	return 0;
}

/* 0x1e5b4 status stage OUT. Returns 1 also when a bus reset interrupts the wait. DONE */
u32 ep0_status_out(u8 *S)
{
	if (!ep0_wait_token(2, S)) return 0;
	S[0x47] = 2;
	REG8(0xf02f52) = 0x1b;
	REG8(0xf02f40) = 3;
	while (!(REG8(0xf02f52) & 1))
		if (bus_reset_poll(S)) return 1;
	REG8(0xf02f52) = 1;
	if (!ep0_token_is(2)) return 0;
	ep0_arm();
	return 1;
}

/* 0x1e604 receive one EP0 OUT packet of n bytes into dst. DONE */
/*
 * EP0 status bit0: flush RX FIFO and retry; bits 1-2: retry. Returns 1 if bytes were read.
 */
u32 ep0_out_packet(u8 *dst, u8 n, u8 *S)
{
	u8 st;
	for (;;) {
		if (!ep0_wait_token(2, S)) return 0;
		REG8(0xf02f52) = 0x11;
		ep0_arm();
		while (!(REG8(0xf02f52) & 1))
			if (bus_reset_poll(S)) return 0;
		while (REG8(0xf02f40) & 2)               /* ready still set */
			if (bus_reset_poll(S)) return 0;
		REG8(0xf02f52) = 0x11;
		(void)REG8(0xf02f42);                    /* read, value discarded */
		if (!ep0_token_is(2)) return 0;
		st = REG8(0xf02f41);
		if (st & 1) { REG8(0xf02f64) = 1; continue; }
		if (st & 6) continue;
		return 0 < rx_fifo_read(dst, n, 0);
	}
}

/* 0x1e690 OUT data stage, len bytes in 64-byte packets. DONE */
/*
 * dst is not advanced between packets, so a stage longer than 64 bytes overwrites the start; the only caller
 * receives the 63-byte feature report.
 */
u32 ep0_data_out(u8 *dst, u16 len, u8 *S)
{
	u8 chunk;
	S[0x47] = 1;
	do {
		chunk = len < 0x40 ? len : 0x40;
		if (!ep0_out_packet(dst, chunk, S)) return 0;
		len -= chunk;
	} while (len);
	return 1;
}

/* 0x1e6c2 memset, u16 count. DONE */
void memset_u16n(u8 *dst, u8 c, u16 n)
{
	while (n) { *dst++ = c; n--; }
}

/* 0x1e6d4 memcpy, u8 count (lb sign-extends, sb stores the low byte: plain copy). DONE */
void memcpy_u8n(u8 *dst, const u8 *src, u8 n)
{
	u32 i = 0;
	while (n) { dst[i] = src[i]; n--; i++; }
}

/* 0x1e6ee IN data stage: len bytes in 64-byte packets through the EP0 buffer S+4, starting with DATA1. DONE */
/*
 * No zero-length packet after an exact multiple of 64 (len 0 sends one empty packet).
 */
u32 ep0_data_in(const u8 *buf, u16 len, u8 *S)
{
	u8 chunk, data1 = 1;
	S[0x47] = 1;
	for (;;) {
		chunk = len < 0x40 ? len : 0x40;
		if (!ep0_wait_token(1, S)) return 0;
		memcpy_u8n(S + 4, buf, chunk);
		if (!ep0_in_packet(S + 4, chunk, data1, 0, S)) return 0;
		len -= chunk;
		if (len == 0) return 1;
		buf += chunk;
		data1 ^= 1;
	}
}

/* 0x1e74a control read: data stage, then status stage OUT. DONE */
u32 ep0_control_read(const u8 *buf, u16 len, u8 *S)
{
	u32 r = ep0_data_in(buf, len, S);
	if (r)
		r = ep0_status_out(S);
	return r;
}

/* 0x1e75e GET_DESCRIPTOR. DONE */
/*
 * Length = min(descriptor, wLength) (signed compare, wLength is 0..0xffff). Types 4 and 5 send a zero-length
 * data stage (r4 is the caller's value, unused at length 0). String index above 3 returns 0 without any data
 * stage.
 */
u32 std_get_descriptor(const u8 *setup, u8 *S)
{
	u8 type = setup[3], index = setup[2];
	u16 wlen = setup[7] << 8 | setup[6];
	const u8 *d;
	u16 n;
	switch (type) {
	case 1:    d = (u8 *)0x1f2fc; n = 0x12; break;
	case 2:    if (index) return 0x91;
		   d = (u8 *)0x1f310; n = 0x22; break;
	case 3:
		switch (index) {
		case 0: d = (u8 *)0x1f348; n = 4;    break;
		case 1: d = (u8 *)0x1f34c; n = 0x1e; break;
		case 2: d = (u8 *)0x1f36c; n = 0x22; break;
		case 3: d = (u8 *)0x1f390; n = 0x1a; break;
		default: return 0;
		}
		break;
	case 4: case 5: d = (u8 *)r4_of_caller; n = 0; break;
	case 6: case 7: return 0x92;
	case 0x21: d = (u8 *)0x1f322; n = 9;    break;
	case 0x22: d = (u8 *)0x1f3b0; n = 0x15; break;
	default:   return 0x93;                  /* 0, 8..0x20, above 0x22 */
	}
	if ((s32)wlen < (s32)n) n = wlen;
	ep0_control_read(d, n, S);
	return 0;
}

/* 0x1e80e GET_STATUS. DONE */
/*
 * Device and interface: 0. Endpoint: wIndex 0 -> halt flag S[0], else stall bit of wIndex & 0x7f (0x87 if >=
 * 5, 0x89 if its control byte is 0). Other recipients 0x8a. The caller ignores the result code.
 */
u32 std_get_status(const u8 *setup, u8 *S)
{
	u8 st[2];                                    /* sp+4, halfword cleared first */
	u16 index = le16(setup + 4);
	u8 rcpt = setup[0] & 0x1f, ep, v;
	*(u16 *)st = 0;
	if (rcpt < 2) {
		v = 0;
	} else if (rcpt == 2) {
		if (index == 0) {
			v = S[0];
		} else {
			ep = index & 0x7f;
			if (ep >= 5) return 0x87;
			if (*(u8 *)ep_ctrl_reg[ep] == 0) return 0x89;
			v = ep_stalled(ep);
		}
	} else {
		return 0x8a;
	}
	st[0] = v;
	st[1] = 0;
	ep0_control_read(st, 2, S);
	return 0;
}

/* 0x1e870 GET_CONFIGURATION. DONE */
u32 std_get_configuration(u8 *S)
{
	S[4] = S[0x46];
	ep0_control_read(S + 4, 1, S);
	return 0;
}

/* 0x1e886 standard request dispatch on bRequest. Unhandled (2, 4, 7, 10, 11, ...) -> 0x86. DONE */
u32 std_request(const u8 *setup, u8 *S)
{
	switch (setup[1]) {
	case 0:  std_get_status(setup, S); return 0;
	case 1:  std_clear_feature(setup, S); ep0_status_in(S); return 0;
	case 3:  std_set_feature(setup, S);   ep0_status_in(S); return 0;
	case 5:  if (S[0]) return 0; return std_set_address(setup, S);
	case 6:  if (S[0]) return 0; return std_get_descriptor(setup, S);
	case 8:  if (S[0]) return 0; return std_get_configuration(S);
	case 9:  if (S[0]) return 0; return std_set_configuration(setup, S);
	default: return 0x86;
	}
}

/* 0x1e8fa command 0xc1: copy r[3] bytes from r[4..] to buffer offset le16(r[1..2]). DONE */
void cmd_buffer_write(void)
{
	memcpy_u8n((u8 *)(0x80000 + (g80546 << 8 | g80545)), &g80548, g80547);
}

/* 0x1e924 upgrade command dispatch on r[0] (0x80544). Unknown codes do nothing. Returns 0. DONE */
u32 upgrade_command(void)
{
	switch (g80544) {
	case 0x07: cmd_read_ram();      break;   /* 0x1f262 */
	case 0x08: cmd_write_ram();     break;   /* 0x1f212 */
	case 0xc0: memset_u16n((u8 *)0x80000, 0xff, 0x400); break;
	case 0xc1: cmd_buffer_write();  break;
	case 0xc2: cmd_erase_sectors(); break;   /* 0x1f0a2 */
	case 0xc3: cmd_program_flash(); break;
	case 0xc4: g80f0f = 0x33;       break;   /* reset after the status stage */
	case 0xd0: cmd_buffer_sum();    break;
	case 0xd1: cmd_read_flash();    break;
	}
	return 0;
}
