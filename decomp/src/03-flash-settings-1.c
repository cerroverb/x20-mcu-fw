/*
 * RC74XA controller MCU firmware v322 (FGA80101.RC74XA.322), bank A.
 * Hand decompilation, batch 03-flash-settings-1, read from decomp/all/fn_<addr>.dis (stock image).
 * RAM: g8xxxx = byte at 0x8xxxx (gp = 0x80000). Peripherals 0xf01xxx / 0xf02xxx (IT83xx map).
 * Status per function: DONE = every instruction accounted for.
 *
 * No flash erase or program sequence is in this batch. The only flash access is the memory-mapped
 * read 0x626a. Its two callers (0x63ba settings_save and 0x628a) wrap it in irq_off 0x91a0 /
 * irq_on 0x9180 and set 0x800ef = 1 around it.
 * Settings layout read by 0x63ba: flash 0x3d000-0x3d3ff -> buffer 0x80b00, first 512 bytes -> 0x80f00.
 * So record 0x80f00 = flash 0x3d000, records 0x80f10-0x80fc0 = flash 0x3d010-0x3d0c0,
 * 0x80bd0-0x80bd4 = flash 0x3d0d0-0x3d0d4.
 */

/* 0x3b74 memcpy(dst, src, n), byte by byte, returns dst. 39 callers. DONE */
void *memcpy(void *dst, const void *src, u32 n)
{
	u8 *d = dst;
	const u8 *s = src, *e = s + n;
	if (n == 0) return dst;
	do *d++ = *s++; while (s != e);
	return dst;
}

/* 0x3b88 memset(dst, c, n), byte by byte, returns dst. 24 callers. DONE */
void *memset(void *dst, u8 c, u32 n)
{
	u8 *d = dst, *e = d + n;
	while (d != e) *d++ = c;
	return dst;
}

/* 0x624e 1 when the first byte of all twelve 16-byte records 0x80f10, 0x80f20 .. 0x80fc0 is 0, else 0. DONE */
int settings_records_empty(void)
{
	for (u8 *r = (u8 *)0x80f10; r != (u8 *)0x80fd0; r += 0x10)
		if (*r) return 0;
	return 1;
}

/* 0x626a copy n bytes from src (memory-mapped flash, e.g. 0x3d000) to dst, three nops after each byte.
 * Argument order is (src, dst, n): "lb $r3, [$r0 + $r5]" reads at src + offset, "sbi.bi" writes dst.
 * The reason for the nops is not visible in the code. Interrupts are not touched here (callers turn
 * them off). DONE */
void flash_read(const u8 *src, u8 *dst, u32 n)
{
	for (u8 *d = dst, *e = dst + n; d != e; d++) {
		*d = src[d - dst];
		nop(); nop(); nop();
	}
}

/* 0x6386 three bytes from the settings buffer, valid when flash 0x3d0d0 (g80bd0) == 1. Defaults 0xff, 0, 0. DONE */
void settings_load_a9b(void)
{
	if (g80bd0 == 1) {
		g80a9b = g80bd2;
		g80a9c = g80bd3;
		g80a9d = g80bd4;
	} else {
		g80a9b = 0xff;
		g80a9c = 0;
		g80a9d = 0;
	}
}

/* 0xb01c apply one 16-byte settings record p (from flash via 0x63ba, or from 0x151b4 / 0x15578).
 * Fields used: p[0] index (0 = all), p[1] case (stored in g80a06, also the light effect number in
 * per_tick.c 0x80a00 notes), p[2], p[3], p[4], p[10], p[9], p[8] values, p[5] level byte, p[6] sub-mode,
 * p[7] flag byte.
 *   level = (u8)((0xff - p[5]) / 10), signed division "divsr $r6, $r6, $r6, $r2" (Rt == Rs, quotient
 *           used; the remainder write is skipped when Rt == Rs in GCC's nds32 divsi3 form, not verified
 *           in an ISA document here).
 *   flag  = (p[7] == 0xff), via "slti $r0, ($r0 - 255), #1" (unsigned).
 * Per-index arrays: A = 0x81000, B = 0x81010, C = 0x81020, D = 0x81030, E = 0x81040, F = 0x81050,
 * written at [p[0] - 1]. Only cases 0 and 14 check p[0] (< 9); cases 1 and 10 write at
 * 0x80fff + p[0] etc. for any p[0] up to 255 (no bound).
 * Switch: halfword table at 0xb070, 15 entries, target = 0xb070 + entry; p[1] >= 15 returns.
 *   0 -> 0xb314, 1 -> 0xb08e, 2 -> 0xb15a, 3 -> 0xb176, 4 -> 0xb1c2, 5 -> 0xb1f6, 6 -> 0xb212,
 *   7 -> 0xb24a, 8 -> 0xb27c, 9 -> 0xb35c (return), 10 -> 0xb2b4, 11 -> 0xb2e6, 12 -> 0xb2f4,
 *   13 -> 0xb302, 14 -> 0xb314.
 * Meaning of the values (inference only: three bytes per LED look like colour components) is not
 * established by this code. DONE */
void settings_apply_record(const u8 *p)
{
	u8 idx = p[0], sel = p[1];
	u8 level = (u8)((s32)(0xff - p[5]) / 10);
	u8 flag = (p[7] == 0xff);

	g80a06 = sel;
	if (sel >= 15) return;

	switch (sel) {
	case 1:                                                  /* 0xb08e */
		if (idx == 0) {
			memset(A, p[4], 8);  memset(B, p[3], 8);  memset(C, p[2], 8);
			memset(D, p[10], 8); memset(E, p[9], 8);  memset(F, p[8], 8);
		} else {
			A[idx - 1] = p[4]; B[idx - 1] = p[3]; C[idx - 1] = p[2];
			D[idx - 1] = p[10]; E[idx - 1] = p[9]; F[idx - 1] = p[8];
		}
		/* 0xb10e: 2 if any of the 48 bytes D, E, F (0x81030-0x8105f) is nonzero, else 1
		 * (1 is stored on every zero byte before the first nonzero one) */
		g80a3e = 1;
		for (u8 *q = (u8 *)0x81030; q != (u8 *)0x81060; q++)
			if (*q) { g80a3e = 2; break; }
		if (level == 1)      g80a59 = 4;
		else if (level == 2) g80a59 = 8;
		else if (level == 3) g80a59 = 0xc;
		return;
	case 2:                                                  /* 0xb15a */
		if (level == 1)      g80a5f = 4;
		else if (level == 2) g80a5f = 8;
		else if (level == 3) g80a5f = 0xd;
		return;
	case 3:                                                  /* 0xb176 */
		g80a64 = p[6];
		if (p[6] < 2) {
			if (level == 1)      g80a65 = 4;
			else if (level == 2) g80a65 = 8;
			else if (level == 3) g80a65 = 0xd;
		} else if (p[6] - 2 < 2) {                           /* p[6] is 2 or 3 */
			if (level == 1)      g80a65 = 4;             /* via 0xb186 */
			else if (level == 2) g80a65 = 0xc;
			else if (level == 3) g80a65 = 0x14;
		}
		return;
	case 4:                                                  /* 0xb1c2 */
		g80a6f = p[4]; g80a70 = p[3]; g80a71 = p[2];
		if (level == 1)      g80a6e = 8;
		else if (level == 2) g80a6e = 0x15;
		else if (level == 3) g80a6e = 0x30;
		g80a72 = flag;
		return;
	case 5:                                                  /* 0xb1f6 */
		if (level == 1)      g80a86 = 8;
		else if (level == 2) g80a86 = 4;
		else if (level == 3) g80a86 = 0;
		return;
	case 6:                                                  /* 0xb212 */
		g80a96 = p[4]; g80a97 = p[3]; g80a98 = p[2];
		if (level == 1)      g80a9a = 0x18;
		else if (level == 2) g80a9a = 0x30;
		else if (level == 3) g80a9a = 0x48;
		g80a99 = flag;
		return;
	case 7:                                                  /* 0xb24a */
		g80abf = p[4]; g80ac0 = p[3]; g80ac1 = p[2];
		if (level == 1)      g80abe = 0xc;
		else if (level == 2) g80abe = 0x18;
		else if (level == 3) g80abe = 0x24;
		g80ac2 = flag;
		return;
	case 8:                                                  /* 0xb27c */
		g80adb = p[4]; g80adc = p[3]; g80add = p[2];
		if (level == 1)      g80ada = 0x18;
		else if (level == 2) g80ada = 0x30;
		else if (level == 3) g80ada = 0x54;
		g80ade = flag;
		return;
	case 9:                                                  /* 0xb35c */
		return;
	case 10:                                                 /* 0xb2b4 */
		if (idx == 0) {
			memset(A, p[4], 16); memset(B, p[3], 16); memset(C, p[2], 16);
		} else {
			A[idx - 1] = p[4]; B[idx - 1] = p[3]; C[idx - 1] = p[2];   /* tail shared with case 0 at 0xb34e */
		}
		return;
	case 11:                                                 /* 0xb2e6 */
		g80a7b = p[4]; g80a7c = p[3]; g80a7d = p[2];
		return;
	case 12:                                                 /* 0xb2f4 */
		g80af8 = p[4]; g80af9 = p[3]; g80afa = p[2];
		return;
	case 13:                                                 /* 0xb302 */
		g81d08 = p[4]; g81d09 = p[3]; g81d0a = p[2];
		return;
	case 0: case 14:                                         /* 0xb314 */
		if (idx >= 9) return;
		g800e3 = 0;
		if (idx == 0) {
			memset(A, p[4], 8); memset(B, p[3], 8); memset(C, p[2], 8);   /* last call shared at 0xb2d6 */
		} else {
			A[idx - 1] = p[4]; B[idx - 1] = p[3]; C[idx - 1] = p[2];
		}
		return;
	}
}
