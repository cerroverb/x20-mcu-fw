/*
 * RC74XA controller MCU firmware v322 (FGA80101.RC74XA.322), bank A.
 * Hand decompilation, batch 18-unreferenced-1, read from decomp/all/fn_<addr>.dis (stock image).
 * RAM: g8xxxx = byte at 0x8xxxx (gp = 0x80000). Peripherals 0xf01xxx / 0xf02xxx (IT83xx map).
 * Status per function: DONE = every instruction accounted for. Conventions: decomp/CONVENTIONS.md.
 *
 * How each function is reached. Searched in ana/keyA.bin and ana/keyA.dis (whole image, also code outside the
 * Ghidra inventory): the address as an aligned or unaligned LE32 word, as an aligned LE16 halfword, as a movi
 * constant, as a sethi/ori or sethi/addi pair, and as a jal / j / branch target. Every LE16 hit for this batch
 * lies inside an instruction or inside data that is not a pointer table (HID report descriptor at 0x5d12, the
 * tangent table at 0x1b274), so none is a reference. No LE32 hit exists (the one for 0x48d0 at 0x11513 is
 * unaligned, inside code). No sethi/ori pair builds any of these addresses.
 * Fall-through: every inventory function or gap before a function of this batch ends in ret5 or pop25, so none
 * of these functions is the continuation of the code before it. 0x8fe0 itself falls through into 0x9088.
 *
 * Why Ghidra saw no callers for the live ones: their callers are code Ghidra did not make a function of:
 *   0x2400 main (called by the C start-up at 0x2206: sethi/ori r15 = 0x2400, jral), 0x6c90 (a switch, called by
 *   0x5474), 0x1585c. 0x59f4 is reached by a tail jump (j) from 0x18f8e.
 * main 0x2400, for reference: if (sub_6748() == 0x33) { sub_8fc8(); g80145 = 0; sub_6746(); sub_a300();
 *   idle_hook(); } else { early_init() 0x90f6; app_init() 0x685e; irq_status_clear_and_enable() 0x91c8;
 *   settings_save_call() 0x6ac8; } then main_loop 0x248c.
 */

/* ================================================================ live: start-up path from main 0x2400 */

/* 0x90f6 early init. Reached via jal at 0x247c in main 0x2400 (not an inventory function). DONE */
void early_init(void)
{
	sub_8fde();                                  /* empty, below */
	ram_defaults_8fe0();                         /* 0x8fe0 */
	events_clear();                              /* 0x9092 */
	sub_a300();                                  /* 1 ms tick timer set-up (per_tick.c 0x3894 note) */
	kbs_ecpm_init();                             /* 0x90bc */
	REG8(0xf01640) = 0;                          /* GPIO + 0x40 (GPCRG0 in src/07-init-3.c) */
	REG8(0xf01641) = 0;                          /* GPIO + 0x41 */
	kbd_extra_columns_count();                   /* 0x9768 */
	flash_mode_select(0x4f);                     /* 0x8fb8 */
}

/* 0x8fde empty (ret5). Reached via jal at 0x90f8 in early_init. DONE */
void sub_8fde(void) { }

/* 0x8fe0 RAM defaults. Reached via jal at 0x90fc in early_init. The inventory body ends at 0x9087; the code
 * falls through into 0x9088 (an inventory function of its own, batch 17-table-targets-1), which stores
 * g8011c = 0, g80021 = 0 and returns. Both parts are written here as one routine. DONE (0x9088 included) */
void ram_defaults_8fe0(void)
{
	g800b4 = 0x22;
	g80096 = 0x2a;
	g800b5 = 0x30;
	g80023 = 0x0f;
	g80024 = 0;
	g80026 = 0;
	le16_store(&g800b8, (le16(&g800b8) & ~0x3c) | 0x28);
	le16_store(&g800b0, le16(&g800b0) & ~0x04);
	g80119 = 0;
	le16_store(&g800b8, (le16(&g800b8) & 0x1ff) | 0x6400);
	g8011a = 0;
	le16_store(&g800b0, le16(&g800b0) | 0x01);
	le16_store(&g800b0, le16(&g800b0) & ~0x20);
	le16_store(&g800b0, le16(&g800b0) & ~0x08);
	le16_store(&g800b0, le16(&g800b0) & ~0x10);
	g8011b = 0;
	le16_store(&g800b0, le16(&g800b0) | 0x40);
	g80020 = 0x10;
	g8011c = 0;                                  /* 0x9088 */
	g80021 = 0;                                  /* 0x908c, ret5 at 0x9090 */
}

/* 0x9092 clear the 32 event flags 0x80000-0x8001f (eight word stores) and 0x80025, 0x80027, 0x80040,
 * 0x80041. Reached via jal at 0x9100 in early_init. DONE */
void events_clear(void)
{
	g80027 = 0;
	le32_store(&g80000, 0);
	g80040 = 0;
	le32_store(&g80004, 0);
	g80041 = 0;
	le32_store(&g80008, 0);
	le32_store(&g8000c, 0);
	le32_store(&g80010, 0);
	le32_store(&g80014, 0);
	le32_store(&g80018, 0);
	le32_store(&g8001c, 0);
	g80025 = 0;
}

/* 0x90bc keyboard-scan control bytes and ECPM clock sequence. Reached via jal at 0x9108 in early_init.
 * The two KBS values come from the table 0x19970 = {0xf01d02, 5, 0xf01d05, 4} (u32 address, u32 value);
 * the code reads only the values (bytes 0x19974 = 5, 0x1997c = 4) and uses fixed addresses. The ECPM
 * sequence is the same as in loader_main (src/01-boot-2.c). DONE */
void kbs_ecpm_init(void)
{
	REG8(0xf01d02) = *(u8 *)0x19974;             /* KSOCTRL = 5 */
	REG8(0xf01d05) = *(u8 *)0x1997c;             /* KSICTRL = 4 */
	REG8(0xf01e21) = 0x40;                       /* ECPM + 0x21, not in the header */
	REG8(0xf01e20) = 0x88;                       /* ECPM + 0x20, not in the header */
	REG8(0xf01e40) = 3;                          /* ECPM + 0x40, not in the header */
	REG8(0xf01e20) = 0x80;
}

/* 0x9768 g80181 = number of the pins GPIO+0x40 / +0x41 whose control byte, bit 2 ignored, is 0. The clamp to
 * 2 can never trigger (the count is at most 2). g80181 + 15 is the last keyboard column scanned by 0x969a
 * and 0x9940, so g80181 is the number of extra scan columns (inference). Reached via jal at 0x911a in
 * early_init (live) and at 0x9908 in kbd_scan_init (no reference). DONE */
void kbd_extra_columns_count(void)
{
	g80181 = 0;
	if ((REG8(0xf01640) & 0xfb) == 0)
		g80181 = 1;
	if ((REG8(0xf01641) & 0xfb) == 0)
		g80181++;
	if (!(g80181 < 3))
		g80181 = 2;
}

/* 0x8fb8 g8019f = 0x4f when mode == 0x4f, else 0x0f. 0x4f and 0x0f are the two mode values that
 * ec_indirect_read (0x8f44) accepts in r3 (inference that g8019f feeds it; no reader of g8019f was searched).
 * Reached via jal at 0x9122 in early_init (argument 0x4f). DONE */
void flash_mode_select(u8 mode)
{
	g8019f = (mode == 0x4f) ? 0x4f : 0x0f;
}

/* 0x91c8 write 0xff to ISR0-ISR12 (write one to clear), set int_mask, enable interrupts. Reached via jal at
 * 0x2484 in main 0x2400. DONE */
void irq_status_clear_and_enable(void)
{
	REG8(0xf01100) = 0xff;                       /* ISR0 */
	REG8(0xf01101) = 0xff;                       /* ISR1 */
	REG8(0xf01102) = 0xff;                       /* ISR2 */
	REG8(0xf01103) = 0xff;                       /* ISR3 */
	REG8(0xf01114) = 0xff;                       /* ISR4 */
	REG8(0xf01118) = 0xff;                       /* ISR5 */
	REG8(0xf0111c) = 0xff;                       /* ISR6 */
	REG8(0xf01120) = 0xff;                       /* ISR7 */
	REG8(0xf01124) = 0xff;                       /* ISR8 */
	REG8(0xf01128) = 0xff;                       /* ISR9 */
	REG8(0xf0112c) = 0xff;                       /* ISR10 */
	REG8(0xf01130) = 0xff;                       /* ISR11 */
	REG8(0xf01134) = 0xff;                       /* ISR12 */
	int_mask_restore_copy();                     /* 0x91b8 */
	int_mask_restore();                          /* 0x9170, same body */
	setgie_e();                                  /* "setgie.e", then dsb */
}

/* 0x91b8 int_mask = 0x40010002, dsb. Same instructions as 0x9170 (idle hook part 2, per_tick.c); the caller
 * runs both back to back. Reached via jal at 0x9204 in irq_status_clear_and_enable. DONE */
void int_mask_restore_copy(void)
{
	mtsr_int_mask(0x40010002);
	dsb();
}

/* 0x6ac8 frame-only wrapper. Reached via jal at 0x2488 in main 0x2400. DONE */
void settings_save_call(void)
{
	settings_save_reload();                      /* 0x6aac */
}

/* 0x6aac save settings, then copy two bytes of the 0x80f00 record buffer into RAM. Reached via jal at 0x6aca
 * in settings_save_call. DONE */
void settings_save_reload(void)
{
	settings_save();                             /* 0x63ba */
	g800e4 = g80ff1;
	g800e9 = g80ff5;
}

/* ================================================================ live: USB */

/* 0x59f4 frame-only wrapper. Reached by a tail jump (j at 0x18f8e, usb_irq, IRQ 22, src/04-interrupts-1.c).
 * DONE */
void usb_irq_body_call(void)
{
	usb_irq_body();                              /* 0x52be */
}

/* 0x52be USB interrupt body. Reached via jal at 0x59f6 (0x59f4). struct usbctl as in src/12-ev0-usb-1.c;
 * +0x04 b4 and +0x12 h18 (idle count, usb_idle_track) are also written here. DONE */
void usb_irq_body(void)
{
	struct usbctl *u;                            /* fp = gp + 0x4b8, reloaded each time */
	u8 setup_seen = 0;                           /* sp + 7 */

	REG8(0xf01102) = 0x40;                       /* ISR2 bit 6 (IRQ 22) */
	if (usb_suspended_wake_armed())              /* 0xbaec */
		g8059c = 0;
	if (REG8(0xf02f52) & 0x04) {                 /* bus reset */
		REG8(0xf02f53) = 1;
		usb_bus_reset();                         /* 0x521e */
		raise_event0();                          /* 0xd3bc */
		return;
	}
	if (!(REG8(0xf02f52) & 0x01))
		return;
	u = *(struct usbctl **)&g804b8;
	le16_store(&u->h18, 0);
	if (REG8(0xf02f41) & 0x20) {
		if (REG8(0xf02f40) & 0x08)
			REG8(0xf02f40) &= ~0x08;
		u->b4 = 0;
	}
	REG8(0xf02f52) = 1;
	if (REG8(0xf02f40) & 0x02)
		return;
	switch (u->b1) {
	case 3:
		if (ep0_type_is(2, &setup_seen))         /* 0x4b9a */
			goto status_done;
		if (setup_seen)
			u->b1 = 0;
		raise_event0();
		return;
	case 4:
		if (!ep0_type_is(1, &setup_seen)) {
			if (setup_seen)
				u->b1 = 0;
			raise_event0();
			return;
		}
		if (u->b0 != 0) {
			REG8(0xf02f54) = u->b0;              /* device address from SET_ADDRESS */
			u->b0 = 0;
		}
		goto status_done;
	case 0:
		if (setup_read() != 0) {                 /* 0x4d36 */
			raise_event0();
			return;
		}
		/* fall through: u->b1 is reloaded and tested */
	default:
		if (u->b1 != 0) {
			raise_event0();
			return;
		}
		goto status_done;
	}
status_done:
	REG8(0xf02f40) = 1;
	u->b1 = 0;
}

/* 0x53a6 USB start: wake-up unit bits, state block pointer, clear state, controller init. Reached via jal at
 * 0xaeaa in 0xae70 (USB report scheduler init, per_tick.c). DONE */
void usb_start(void)
{
	REG8(0xf01b14) &= ~0x04;                     /* WUC + 0x14, not in the header */
	REG8(0xf01b15) = 0x04;                       /* WUC + 0x15 */
	REG8(0xf01b14) |= 0x08;
	REG8(0xf01b15) = 0x08;
	le32_store(&g804b8, 0x806c4);                /* struct usbctl lives at 0x806c4 */
	usb_state_clear(0);                          /* 0x51b0, see src/12-ev0-usb-1.c 0x51d8 note */
	usb_hw_init();                               /* 0x524e */
}

/* 0x524e USB controller init. Reached via jal at 0x53dc in usb_start. 0xf02fe0 and 0xf02fe8 are not in the
 * header; 0xf02fe4 is P0MCR and bit 4 is USB_DP_DM_PULL_DOWN_EN there. DONE */
void usb_hw_init(void)
{
	REG8(0xf02fe0) = 2;
	delay_call(1);                               /* 0xa3dc */
	REG8(0xf02fe4) &= ~0x10;                     /* P0MCR: D+/D- pull-downs off */
	REG8(0xf02fe8) &= ~0x10;
	REG8(0xf02fe0) = 0;
	REG8(0xf02f76) = 5;
	REG8(0xf02f58) = 1;
	REG8(0xf02f50) = 0x71;
	REG8(0xf02f52) = 0x0d;
	REG8(0xf02f53) = 0x0d;
	REG8(0xf01106) |= 0x40;                      /* IER2 bit 6: IRQ 22 (USB) */
	REG8(0xf02f54) = 0;                          /* device address 0 */
	usb_endpoints_reset();                       /* 0x4b50 */
	g82032 = 1;
}

/* ================================================================ live: 0x6c90 sub-commands */

/* 0x6c90 (not an inventory function, not in any batch; written here because it is the only way to the five
 * handlers below). Called by 0x5474 (batch 13) when that routine's r3 == 0. Switch on r0 - 2 < 6 with the
 * byte offset table 0x6cac = {06 52 10 28 40 4a} (targets 0x6cb2, 0x6cfe, 0x6cbc, 0x6cd4, 0x6cec, 0x6cf6).
 * Each handler gets (src = r2, len = r1). DONE */
void subcmd_dispatch(u8 cmd, u16 len, const u8 *src)
{
	switch (cmd) {
	case 2: cmd2_set_50e(src, len); break;                                 /* 0x6b00 */
	case 3: break;
	case 4: g827c2 = 0; g82060 = 0; cmd4_set_entries(src, len); break;     /* 0x6b34 */
	case 5: g827c2 = 0; g82060 = 0; cmd5_fill_entries(src, len); break;    /* 0x6b92 */
	case 6: cmd6_set_827c2(src, len); break;                               /* 0x6c08 */
	case 7: cmd7_set_827c1(src, len); break;                               /* 0x6c52 */
	}
}

/* The five handlers copy len bytes into a stack buffer with mem_copy (0x8f18) and check byte 0 again. None
 * bounds len: the buffer starts 3 (0x6b00), 51 (0x6b34), 12 (0x6b92) or 4 (0x6c08, 0x6c52) bytes before the
 * saved registers of its push25 frame. Whether 0x5474 or its callers bound len was not checked.
 * 0x82840 holds 32 bytes (cleared as such by 0x6c08 / 0x6c52), 8 u32 entries; the entry index is checked only
 * against le16(&g80578), not against 8. Units of all values unknown. */

/* 0x6b00 reached via jal at 0x6cb6 in 0x6c90 (case 2). Buffer at sp + 0xd. DONE */
void cmd2_set_50e(const u8 *src, u16 len)
{
	u8 p[3];                                     /* sp + 0xd */
	mem_copy(p, src, len);
	if (p[0] != 2)
		return;
	u16 v = le16(&p[1]);                         /* lhi at sp + 0xe */
	le16_store(&g8050e, (v < le16(&g80578)) ? v : 0);
}

/* 0x6b34 reached via jal at 0x6cce in 0x6c90 (case 4). Buffer at sp + 0xd: [0] = 4, [1] = count n, [2] bit 0
 * = flag, u16 index i at [3 + 2k] (sp + 0x10 + 2k), u32 value at [0x13 + 4k] (sp + 0x20 + 4k). DONE */
void cmd4_set_entries(const u8 *src, u16 len)
{
	u8 p[51];                                    /* sp + 0xd .. sp + 0x3f */
	mem_copy(p, src, len);
	if (p[0] != 4)
		return;
	for (u8 k = 0; k < p[1]; k++) {
		u16 i = le16(&p[3 + 2 * k]);
		if (i < le16(&g80578))
			((u32 *)0x82840)[i] = le32(&p[0x13 + 4 * k]);
	}
	g80528 = p[2] & 1;
}

/* 0x6b92 reached via jal at 0x6ce6 in 0x6c90 (case 5). Buffer at sp + 0xc: [0] = 5, [1] bit 0 = flag,
 * u16 first at [2], u16 last at [4], u32 value at [6]. Entries first..last all get the value. The two u16
 * fields are each loaded twice (6baa/6bae and 6bba/6bbe; the first load is overwritten). DONE */
void cmd5_fill_entries(const u8 *src, u16 len)
{
	u8 p[12];                                    /* sp + 0xc */
	mem_copy(p, src, len);
	if (p[0] != 5)
		return;
	u16 first = le16(&p[2]), last = le16(&p[4]);
	if (!(first < le16(&g80578)) || !(last < le16(&g80578)) || last < first)
		return;
	for (u16 i = first; !(last < i); i++)
		memcpy((u32 *)0x82840 + i, &p[6], 4);    /* 0x3b74 */
	g80528 = p[1] & 1;
}

/* 0x6c08 reached via jal at 0x6cf0 in 0x6c90 (case 6). Buffer at sp + 0xc. DONE */
void cmd6_set_827c2(const u8 *src, u16 len)
{
	u8 p[4];
	mem_copy(p, src, len);
	if (p[0] != 6)
		return;
	g80527 = p[1];
	if (g80527 != 0)
		mem_fill_8f30((u8 *)0x82840, 0, 0x20);   /* 0x8f30 (dst, byte, u16 len), batch 13 */
	g827c2 = g80527;
	if (g827c2 == 1)
		g8012f = 1;                              /* settings changed: saved by every_50ms */
}

/* 0x6c52 reached via jal at 0x6cfa in 0x6c90 (case 7). Buffer at sp + 0xc. DONE */
void cmd7_set_827c1(const u8 *src, u16 len)
{
	u8 p[4];
	mem_copy(p, src, len);
	if (p[0] != 7)
		return;
	g80529 = p[1];
	if (g80529 != 0)
		mem_fill_8f30((u8 *)0x82840, 0, 0x20);
	g827c1 = g80529;
}

/* ================================================================ keyboard matrix scan (no reference found) */

/* The whole keyboard-scan family has no reachable caller: 0x9940 and 0x98fc have no reference, 0x9baa
 * (batch 19) has none, and 0xa88a (batch 19, called from 0x9940 and 0x9baa) leads to 0xa7ec and 0xa706.
 * KBS registers: 0xf01d04 KSI, 0xf01d10 + n is KSO<n>LSDR in the header; here the code reads 0xf01d10 + col
 * as the inverted row bits of column col (inference from use). */

/* 0x98fc keyboard scan init. No reference found. DONE */
void kbd_scan_init(void)
{
	REG8(0xf01d04) = 0xff;                       /* KSI */
	kbd_extra_columns_count();                   /* 0x9768 */
	load_80127_from_flash();                     /* 0x6492 */
	kbd_keymap_to_ram();                         /* 0x7efe */
	key_queue_reset();                           /* 0x9872 */
	kbd_vars_init();                             /* 0x974e */
	irq9_ack_unmask();                           /* 0x97fa */
	kbd_last_key_clear();                        /* 0x98ea */
}

/* 0x6492 read flash sector 0x3c000 into 0x80b00, g80127 = byte 0x36 of it (flash 0x3c036). Reached via jal at
 * 0x990c in kbd_scan_init only. DONE */
void load_80127_from_flash(void)
{
	flash_read_sector(0x3c000);                  /* 0x628a, r1 = 0x80b00 and r2 = 0x400 are passed but unused */
	g80127 = g80b36;
}

/* 0x7efe g804a0 / g804a4 = scan-code table pointers, copy 128 bytes of the first table to 0x81700 and point
 * g804a0 there. All values of g80127 (1, 2, 3, other) select the same table 0x19688. In this image 0x19688
 * holds "ITE Tech. Inc." and then the event table 0x19698, so the copied bytes are not a key map (inference:
 * the table symbol is a leftover of the ITE keyboard library). Reached via jal at 0x9910 in kbd_scan_init
 * only. DONE */
void kbd_keymap_to_ram(void)
{
	le32_store(&g804a0, 0x19688);                /* same constant on every g80127 branch */
	le32_store(&g804a4, 0x194d4);
	kbd_keymap_copy();                           /* 0x7ecc */
	le32_store(&g804a0, 0x81700);
}

/* 0x7ecc copy 128 bytes from the table at g804a0 to 0x81700, three nop per byte. The source address is formed
 * as g804a0 + dst + 0xfff7e900 (= g804a0 + dst - 0x81700). Reached via jal at 0x7f30 in kbd_keymap_to_ram.
 * DONE */
void kbd_keymap_copy(void)
{
	for (u8 *d = (u8 *)0x81700; d != (u8 *)0x81780; d++) {
		*d = ((u8 *)le32(&g804a0))[d - (u8 *)0x81700];
		nop(); nop(); nop();
	}
}

/* 0x974e g8004b = 0, g80124 = 0x3c, g80123 = 3 (units unknown). Reached via jal at 0x9918 in kbd_scan_init
 * only. DONE */
void kbd_vars_init(void)
{
	g8004b = 0;
	g80124 = 0x3c;
	g80123 = 3;
}

/* 0x98ea forget the last pressed key: column 0x52c = 0xff, row 0x52b = 0xff, hold count 0x52a = 0.
 * Reached via jal at 0x9920 in kbd_scan_init only. DONE */
void kbd_last_key_clear(void)
{
	g8052c = 0xff;
	g8052b = 0xff;
	g8052a = 0;
}

/* 0x9926 returns 1 unless (col, row) is the last pressed key and its hold count g8052a is nonzero (then 0).
 * Reached via jal at 0x9aae in kbd_matrix_scan only. DONE */
int kbd_key_is_new(u8 col, u8 row)
{
	if (col != g8052c || row != g8052b)
		return 1;
	return g8052a < 1;
}

/* 0x98c2 returns 1 when (g80051 - g80050) mod 64 > 31 (g80050 / g80051 read and write index of a 64-entry
 * ring, inference). Reached via jal at 0x9994 and 0x9a5a in kbd_matrix_scan and at 0x9bde in 0x9baa
 * (batch 19); none of them is reachable. DONE */
int key_ring_over_half(void)
{
	u8 n = g80051;
	if (g80051 < g80050)
		n += 0x40;
	return (u8)(n - g80050) > 0x1f;
}

/* 0x9616 g80052 = g80051. Reached via jal at 0xa7fe in 0xa7ec (batch 19, not reachable, see above). DONE */
void copy_80051_to_80052(void)
{
	g80052 = g80051;
}

/* 0x969a ghost-key check for column col with new row bits a (inference from the logic: returns 1 when another
 * column shares a pressed row with this one and more than one row is involved). No reference found. DONE */
u8 kbd_ghost_check(u8 a, u8 col)
{
	u8 done = 0, ghost = 0;                      /* sp + 7, sp + 6 */
	u8 rows = 0;                                 /* r2 */

	if (a == 0)
		done = 1;
	if (!done) {
		rows = (u8)(~REG8(0xf01d10 + col) | a);
		if (rows == 0)
			done = 1;
	}
	u8 c = col;
	while (!done) {
		c = (u8)(c + 1);
		if ((s32)(g80181 + 15) < (s32)c)         /* slts45, then cmovn: c = 0 */
			c = 0;
		if (c == col)
			done = 1;
		if (done)
			break;
		u8 other = (u8)~REG8(0xf01d10 + c);
		if (other == 0 || (other & rows) == 0)
			continue;
		if (a != (other & rows)) {
			ghost = 1;
			done = 1;
		}
		if (done)
			break;
		u8 t = rows, bit;                        /* shift out the lowest set bit of rows */
		do { bit = t & 1; t >>= 1; } while (bit == 0);
		if (t != 0) {                            /* rows has more than one bit */
			ghost = 1;
			done = 1;
		}
	}
	return ghost;
}

/* 0x9940 keyboard matrix scan: release pass, then press pass, over columns 0 .. g80181 + 15. Key code byte
 * g8004a = (column & 0xf) << 4 | row; g80120 = 1 for columns >= 16 (picks the second table in 0xa88a).
 * 0xa88a(code, 1) for a release and 0xa88a(code, 0) for a press (1 = release, 0 = press as in key_code_out,
 * inference). g8006d[col] holds the debounced row bits. No reference found. DONE */
void kbd_matrix_scan(void)
{
	u8 col, nib, row, diff;

	if (!((le32(&g80040) >> 4) & 1)) {
		g80040 |= 0x10;
		if (g80660)
			sub_b6e0();
	}
	g80054 &= ~0x04;

	/* release pass: r9 = col, fp = nib */
	for (col = 0, nib = 0; !((s32)(g80181 + 15) < (s32)col); col = (u8)(col + 1), nib = (nib + 1) & 0xf) {
		if (key_ring_over_half())                /* 0x98c2 */
			continue;
		diff = (u8)~REG8(0xf01d10 + col) ^ g8006d[col];
		if (diff == 0)
			continue;
		g80120 = (col < 0x10) ? 0 : 1;           /* r0 is the 0 returned by 0x98c2 */
		for (row = 0; row != 8; row++) {
			if (!((diff >> row) & 1))
				continue;
			g8004a = (g8004a & 0x0f) | (u8)(nib << 4);
			g8004a = (g8004a & 0xf8) | (row & 7);
			if ((g8006d[col] >> row) & 1) {
				sub_a88a(g8004a, 1);             /* batch 19 */
				g8006d[col] &= ~(1 << row);
				diff &= ~(1 << row);
			}
		}
	}

	/* press pass: r7 = col, r9 = nib, fp = row, r8 = changed bits */
	for (col = 0, nib = 0; !((s32)(g80181 + 15) < (s32)col); col = (u8)(col + 1), nib = (nib + 1) & 0xf) {
		if (key_ring_over_half())
			goto col_done;
		diff = (u8)~REG8(0xf01d10 + col) ^ g8006d[col];
		if (diff == 0)
			goto col_done;
		g80120 = (col < 0x10) ? 0 : 1;
		for (row = 0; row != 8; row++) {
			if (!kbd_key_is_new(col, row))       /* 0x9926 */
				continue;
			if (!((diff >> row) & 1))
				continue;
			g8004a = (g8004a & 0x0f) | (u8)(nib << 4);
			g8004a = (g8004a & 0xf8) | (row & 7);
			if ((g8006d[col] >> row) & 1)
				continue;                        /* still down: release pass handles changes */
			sub_a88a(g8004a, 0);
			g8004b = g8004a;
			g8052a = 0x28;                       /* hold count, unit unknown */
			g8052c = col;
			g8052b = row;
			le32_store(&g80050, (le32(&g80050) & 0xf0ffffff) | 0x02000000);   /* g80053 low nibble = 2 */
			g80125 = g80124;
			g80121 = (g80120 == 1) ? 1 : 0;
			g8006d[col] |= 1 << row;
			diff &= ~(1 << row);
		}
col_done:
		if (g8006d[col] != 0)
			g80054 |= 0x04;                      /* some key held */
	}

	if (!((le32(&g80054) >> 2) & 1))
		key_state_clear();                       /* 0x984a */
	REG8(0xf01d33) = 1;                          /* KBS + 0x33, not in the header (also written by irq9) */
	REG8(0xf01105) |= 0x02;                      /* IER1 bit 1: IRQ 9 */
}

/* Called from 0xa7ec / 0xa706 / 0xa88a (batch 19), not reachable (see above). DONE for each:
 *   0x7b44 (r0 not read, flag r1): if (flag == 0) g80a03 = ((u8 *)le32(&g804a8))[g80067]. jal at 0xa7f2.
 *   0x7b5c returns 0. jal at 0xa7f6.
 *   0x7b60 empty (ret5). jal at 0xa8fe in 0xa88a.
 *   0x7cea returns 0. jal at 0xa7b8 in 0xa706.
 *   0x7cee returns 0. jal at 0xa7d6 in 0xa706. */
void scan_byte_from_table(u8 unused, u8 flag)   /* 0x7b44 */
{
	if (flag == 0)
		g80a03 = ((u8 *)le32(&g804a8))[g80067];
}
int ret0_7b5c(void) { return 0; }               /* 0x7b5c */
void empty_7b60(void) { }                       /* 0x7b60 */
int ret0_7cea(void) { return 0; }               /* 0x7cea */
int ret0_7cee(void) { return 0; }               /* 0x7cee */

/* 0x7e74 key code filter. 0xec: returns g80149 < 0x14 (unsigned). 0x82: when g80148 == 1 returns 1, and with
 * flag == 0 first calls sub_bb58(0xb9) (per_tick.c note: 0xbb58 queues reports through queue_event).
 * Other codes, or 0x82 with g80148 != 1: returns 0. Reached via jal at 0xa860 in 0xa7ec (not reachable).
 * DONE */
int key_code_filter(u8 code, u8 flag)
{
	if (code == 0xec)
		return g80149 < 0x14;
	if (code == 0x82 && g80148 == 1) {
		if (flag == 0)
			sub_bb58(0xb9);
		return 1;                                /* r6 = g80148 = 1 */
	}
	return 0;
}

/* 0x7f92 empty (ret5). Reached via jal at 0xa03e in 0x9fa6 (batch 19, no reference found). DONE */
void empty_7f92(void) { }

/* ================================================================ bus transfers (sub_9e4a, batch 19) */

/* sub_9e4a(ch, addr, a, b, ptr, flag): per-channel transfer using the table 0x199e0 + ch * 0x2c, the same
 * table the smb_* routines use (src/10-ev6-input-timers-2.c). Device byte 0x08 / 0x0c, with bit 7 set
 * 0x88 / 0x8c (sign tested in 0x9e4a: read direction, inference). Each wrapper returns 0 when 0x9e4a returned
 * nonzero, 7 when it returned 0. DONE for each:
 *   0x7f94 smb_xfer_08(ch, a, b, ptr) -> sub_9e4a(ch, 0x08, a, b, ptr, 0). jal at 0x8bc8 (0x8bae, no reference)
 *          and 0x15848 (0x1580c, batch 21, called from 0x1585c: not an inventory function, no reference found).
 *   0x7fb4 smb_xfer_88(ch, a, b, ptr) -> sub_9e4a(ch, 0x88, a, b, ptr, 0). jal at 0x15836 (0x1580c).
 *   0x7fd6 smb_xfer_0c(ch, a, b, ptr) -> sub_9e4a(ch, 0x0c, a, b, ptr, 0). No reference found.
 *   0x7ff6 smb_xfer_8c(ch, a, b, u16 v): v is stored at sp + 0xe and its address passed:
 *          sub_9e4a(ch, 0x8c, a, b, &v, 0). No reference found. */
u8 smb_xfer_08(u8 ch, u32 a, u32 b, void *ptr)  /* 0x7f94; 0x7fb4, 0x7fd6 differ only in 0x88, 0x0c */
{
	return sub_9e4a(ch, 0x08, a, b, ptr, 0) ? 0 : 7;
}
u8 smb_xfer_8c(u8 ch, u32 a, u32 b, u16 v)     /* 0x7ff6 */
{
	return sub_9e4a(ch, 0x8c, a, b, &v, 0) ? 0 : 7;
}

/* 0x8bae read byte 0x80166 from device 0x08 on channel g80163 (a = g80164, b = 9), store the status in g80169,
 * then the remote-wake check. r0 / r1 are computed before 0x8b9a (g80166 & (g8017b ^ g80166), then 1 when
 * nonzero) but 0x8b9a reads neither, so the newly-set-bits test has no effect. No reference found. DONE */
void poll_80166(void)
{
	g80165 = 9;
	g80169 = smb_xfer_08(g80163, g80164, 9, &g80166);    /* 0x7f94 */
	usb_wake_flag_if_armed();                    /* 0x8b9a; dead r0 / r1 setup, see above */
	g8017b = g80166;
}

/* 0x8b9a if USB is suspended with remote wakeup armed, g80adf = 1. Same body as irq_usb_wake_flag (0x37b6,
 * src/04) inside a push25 frame. Reached via jal at 0x8be0 in 0x8bae (no reference). DONE */
void usb_wake_flag_if_armed(void)
{
	if (usb_suspended_wake_armed())              /* 0xbaec */
		g80adf = 1;
}

/* ================================================================ other code with no reference found */

/* 0x48d0 frame-only wrapper of 0x4214 (keycode handler, per_tick.c 0x4528 note), r0 passed through.
 * No reference found. DONE */
void keycode_4214_call(void *p) { sub_4214(p); }

/* 0x5246 frame-only wrapper of usb_bus_reset (0x521e). No reference found. DONE */
void usb_bus_reset_call(void) { usb_bus_reset(); }

/* 0x646a calls 0x87a0 then 0x879c; both are a lone ret5. No reference found. DONE */
void empty_pair_646a(void) { sub_87a0(); sub_879c(); }

/* 0x648a frame-only wrapper of 0x165b6 (batch 21). No reference found. DONE */
void call_165b6(void) { sub_165b6(); }

/* 0x6176 save settings to two flash sectors. Same idea as settings_save (0x63ba) but writes both 0x3d000 and
 * 0x3d400. Interrupts: irq_off twice, irq_on once at the end. No reference found. DONE */
void settings_save_two_sectors(void)
{
	g800ef = 1;
	memset((u8 *)0x80b00, 0, 0x400);
	memcpy((u8 *)0x80b00, (u8 *)0x80f00, 0x200);
	memcpy((u8 *)0x80d00, (u8 *)0x81000, 0x200);
	g80bf0 = g800e5;
	g80bf1 = g800e4;
	irq_off();                                   /* 0x91a0 */
	flash_sector_erase(0x3d000);                 /* 0x0100 */
	flash_program_words(0x3d000, 0x400, (u8 *)0x80b00);   /* 0x0238 */
	memset((u8 *)0x80b00, 0, 0x400);
	memcpy((u8 *)0x80b00, (u8 *)0x81200, 0x100);
	memcpy((u8 *)0x80c00, (u8 *)0x81ae0, 16);    /* lmw.bi / smw.bi r2-r5 */
	g80c0f = g80a0c;                             /* overwrites the last copied byte */
	irq_off();
	flash_sector_erase(0x3d400);
	flash_program_words(0x3d400, 0x400, (u8 *)0x80b00);
	irq_on();                                    /* 0x9180 */
	g800ef = 0;
	memset((u8 *)0x81800, 0, 0x300);
	memset((u8 *)0x80b00, 0, 0x400);
}

/* 0x74a2 deep doze with wake-up group 7 armed and an optional wake timer of 300 (unit of timer_start, ms by
 * the inference in src/07). After wake: event 1 raised, g800cf = 1, le16(&g800f4) = 300 (suspend grace, see
 * usb_idle_track). No reference found. DONE */
void deep_doze_group7(void)
{
	irq_96_20_off();                             /* 0xa35a */
	if (sub_48fc(1) == 0) {
		timer_start(0, 300);                     /* 0x15bb6, r0 = the 0 just returned (unused) */
		REG8(0xf0110a) |= 0x20;                  /* IELMR2 bit 5 */
		REG8(0xf01102) = 0x20;                   /* ISR2 bit 5 */
		REG8(0xf01106) |= 0x20;                  /* IER2 bit 5 */
	}
	wake_group7_arm();                           /* 0x7464 */
	deep_doze();                                 /* 0xac4a */
	/* 13 x nop */
	irq_96_20_on();                              /* 0xa384 */
	wake_group7_disarm();                        /* 0x747c */
	timer_stop(0);                               /* 0x15c50 */
	g800cf = 1;
	g80001 = 1;                                  /* raise event 1 */
	le16_store(&g800f4, 300);
}

/* 0x7464 reached via jal at 0x74da in 0x74a2 only. DONE */
void wake_group7_arm(void)
{
	REG8(0xf01b03) = 0xff;                       /* WUEMR4 */
	REG8(0xf01b07) = 0xff;                       /* WUESR4 */
	REG8(0xf01120) = 0xff;                       /* ISR7 */
	REG8(0xf01121) = 0xff;                       /* IER7 */
}

/* 0x747c reached via jal at 0x751a in 0x74a2 only. DONE */
void wake_group7_disarm(void)
{
	REG8(0xf01121) = 0;                          /* IER7 */
	REG8(0xf01b07) = 0xff;                       /* WUESR4 */
	REG8(0xf01120) = 0xff;                       /* ISR7 */
}

/* One-argument forwarders to queue_event(code, f), same shape as ev_401e in src/09 (push25, store / reload r0
 * as r1, movi, jal). No reference found for any of them. DONE
 *   0x7670 0x4000   0x76f6 0x4008   0x78f8 0x4013   0x7908 0x4012   0x7928 0x400f   0x796e 0x4010
 *   0x797e 0x4011   0x798e 0x400b   0x799e 0x400c   0x79ae 0x400d   0x79be 0x400e   0x7a04 0x4017
 *   0x7a54 0x401c   0x7a64 0x401b   0x7e56 0x401d
 *   0x7a98 0x4026: called only by its press / release pair below.
 * Forwarders to key_ring_put(k, f) (0xbb3e): 0x7728 k = 3, 0x7e66 k = 4. No reference found. DONE
 * Press / release pair: 0x7aa8 -> 0x7a98(0) (jal at 0x7aac), 0x7ab2 -> 0x7a98(1) (jal at 0x7ab6).
 * No reference found for 0x7aa8 or 0x7ab2. DONE */
void ev_4000(int f) { queue_event(0x4000, f); }  /* 0x7670; same shape for every queue_event entry above */
void key_ring_3(int f) { key_ring_put(3, f); }   /* 0x7728; 0x7e66 the same with 4 */
void ev_4026_press(void)   { ev_4026(0); }       /* 0x7aa8 */
void ev_4026_release(void) { ev_4026(1); }       /* 0x7ab2 */

/* 0x8bee one step of a two-way LED multiplex (inference): PWM DCR1 / DCR5 / DCR7 off, select output 0 or 1 on
 * GPIO + 7 bits 0 / 1 (GPDRG by position, not named in the header), load the three duty values of slot
 * g8058a scaled by light_level, then toggle g8058a between 0 and 1. No reference found. DONE */
void led_mux_step(void)
{
	REG8(0xf01807) = 0;                          /* DCR5 */
	REG8(0xf01803) = 0;                          /* DCR1 */
	REG8(0xf01809) = 0;                          /* DCR7 */
	if (g8058a == 0) {
		REG8(0xf01607) &= ~0x02;
		REG8(0xf01607) |= 0x01;
	} else if (g8058a == 1) {
		REG8(0xf01607) &= ~0x01;
		REG8(0xf01607) |= 0x02;
	}
	u8 i = g8058a;
	u8 c1 = g81b0f[i], c5 = g81b1f[i];
	light_level(g81aff[i]);                      /* 0x16e78, result in le16(&g80a16) */
	REG8(0xf01809) = (u8)le16(&g80a16);          /* DCR7 */
	light_level(c1);
	REG8(0xf01803) = (u8)le16(&g80a16);          /* DCR1 */
	light_level(c5);
	REG8(0xf01807) = (u8)le16(&g80a16);          /* DCR5 */
	g8058a = ((u8)(g8058a + 1) < 2) ? (u8)(g8058a + 1) : 0;
}

/* 0x8f44 read count bytes through the EC indirect flash interface into dst. mode 0x4f: ECINDAR3 = 0x40
 * (EC_INDIRECT_READ_INTERNAL_FLASH), mode 0x0f: ECINDAR3 = 0; any other mode returns at once without
 * touching anything after the ECINDAR3 read. The 24-bit address a2:a1:a0 counts up with carry from a0 to a2;
 * a2 does not carry into ECINDAR3. ECINDAR3 is restored at the end. No reference found. DONE */
void ec_indirect_read(u8 a2, u8 a1, u8 a0, u8 mode, u16 count, u8 *dst)
{
	u8 saved = REG8(0xf0103e);                   /* ECINDAR3 */
	if (mode == 0x4f)
		REG8(0xf0103e) = 0x40;
	else if (mode == 0x0f)
		REG8(0xf0103e) = 0;
	else
		return;
	REG8(0xf0103d) = a2;                         /* ECINDAR2 */
	REG8(0xf0103c) = a1;                         /* ECINDAR1 */
	REG8(0xf0103b) = a0;                         /* ECINDAR0 */
	while (count != 0) {
		REG8(0xf0103d) = a2;
		REG8(0xf0103c) = a1;
		REG8(0xf0103b) = a0;
		*dst++ = REG8(0xf0103f);                 /* ECINDDR */
		if (++a0 == 0 && ++a1 == 0)
			++a2;
		count--;
	}
	REG8(0xf0103e) = saved;
}

/* 0x9216 irq_set(on != 0), result passed through. No reference found. DONE */
int irq_set_bool(int on) { return irq_set(on ? 1 : 0); }  /* 0x913a */

/* Frame-only wrappers of the periodic hooks. The tick path calls the hooks directly (per_tick.c), these
 * wrappers have no reference. 0x717e, 0x7180, 0x72d4, 0x72d6, 0x72d8, 0x72da, 0x739a, 0x739c, 0x739e are a
 * lone ret5. DONE for each:
 *   0x94ae -> 0x7140 every_30ms (empty)     0x94ce -> 0x7142 every_50ms       0x94d6 -> 0x717e
 *   0x94de -> 0x7180                        0x94e6 -> 0x7182 every_100ms      0x94ee -> 0x7236 standby_sleep_100ms
 *   0x94f6 -> 0x72d4                        0x94fe -> 0x72d6                  0x9506 -> 0x72d8
 *   0x950e -> 0x72da                        0x9516 -> 0x72dc every_1s         0x951e -> 0x739a
 *   0x9526 -> 0x739c                        0x952e -> 0x739e */
void every_50ms_call(void) { every_50ms(); }    /* 0x94ce; same shape for every entry above */
