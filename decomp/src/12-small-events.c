/*
 * RC74XA controller MCU firmware v322 (FGA80101.RC74XA.322), bank A.
 * Small event-path routines left over from per_tick.c (batches 12 and 18). Conventions: decomp/CONVENTIONS.md.
 */

/* 0xfad8 button event hook (arg r0 = button code). Only with gamepad processing on (0x82068).
 * When 0x80111 == 1 it raises event 8 instead of looking at the code. DONE */
void button_event_hook(u8 code)
{
	if (g82068 == 0)
		return;
	if (g80111 == 1) {
		g80008 = 1;                          /* event 8: status reply 0xd0 to the EC (0x8704 clears 0x80111) */
		return;
	}
	if (code == 0x13)
		g82009 = 1;
	else if (code == 0x14)
		g8200a = 1;
}

/* 0x7f40 returns bit 2 of the word at 0x80054. DONE */
u32 usb_flag_bit2(void)
{
	return (le32(&g80054) >> 2) & 1;
}

/* 0xbb9a USB bus idle tracking with suspend entry (event 1 path). Only when 0x82032 != 0 and not already
 * suspended (gp+0x59c). 0xf02f52 is a write-one-to-clear status register (unit block 0xf02fxx, name unknown);
 * bit 3 is treated as "bus activity seen". DONE */
void usb_idle_track(void)
{
	u8 *usb = (u8 *)le32(&g804b8);           /* USB state block, +0x12 idle count (u16), +0x14 activity flag */
	int idle;

	if (g82032 == 0 || g8059c != 0)
		return;
	if (REG8(0xf02f52) & 0x08) {
		if (usb_flag_bit2() == 1) {
			le16_store(&g800f4, 300);        /* suspend grace, counted down by the 10 ms timer */
			sub_bb58(2);
		}
		REG8(0xf02f52) = 0x0a;               /* clear bits 1 and 3 */
		le16_store(usb + 0x12, 0);
		usb[0x14] = 1;
		idle = 0;
	} else {
		u16 n = le16(usb + 0x12);
		if (usb[0x14]) {
			if (n < 8) { le16_store(usb + 0x12, n + 1); idle = 0; }   /* unsigned compare */
			else idle = 1;
		} else {
			if (n < 5000) { le16_store(usb + 0x12, n + 1); idle = 0; }
			else idle = 1;
		}
	}
	/* 0xf016e0 bit 4 clear and bit 5 set (register name unknown, GPIO block) */
	if (!(REG8(0xf016e0) & 0x10) && (REG8(0xf016e0) & 0x20) && idle) {
		sub_6030(0xa9);
		g8059c = 1;                          /* suspended */
		REG8(0xf02f52) = REG8(0xf02f52);     /* clear every pending status bit */
	}
}

/* 0xbd98 the same activity check without suspend: on bus activity (0xf02f52 bit 3) clear it (write 8),
 * reset the idle count and set the activity flag. DONE */
void usb_activity_check(void)
{
	if (REG8(0xf02f52) & 0x08) {
		u8 *usb = (u8 *)le32(&g804b8);
		REG8(0xf02f52) = 0x08;
		le16_store(usb + 0x12, 0);
		usb[0x14] = 1;
	}
}
