/*
 * RC74XA controller MCU firmware v322 (FGA80101.RC74XA.322), bank A.
 * Event 6 callees, part 2 (batch 10): light effect 4 and its starter, haptic driver register writes,
 * stick-as-button press / release, button release for both mappings. Conventions: decomp/CONVENTIONS.md.
 *
 * sub_cba8(ch, dev, len, buf) is not read here (234 bytes, 18 callers). Its first lines index the
 * tables 0x19980 + ch * 32 and 0x199e0 + ch * 0x2c, write dev and buf[0] through pointers taken from
 * them and wait on a status byte, so it is taken to be a bus master write of len bytes to device dev on
 * channel ch (inference). Every call below uses ch = 1 and the 3-byte buffer g804ac (gp+0x4ac).
 * The four dev values 0xb0, 0xb2, 0xb4, 0xb6 are the same four codes used by the 30 ms one-shot timers
 * (0x12ef2 in per_tick.c) and 0x10dac is called 12 times from the output report handler 0xbde2,
 * so they are taken to be four haptic (rumble) driver chips (inference, chip not identified).
 *
 * divr / divsr with Rt == Rs: the quotient is used (same reading as 0x6f7e / 0x149ba in per_tick.c).
 */

/* 0xde76 effect 2 tick: every g80a9e-th step of the effect counter. DONE */
void effect2_tick(void)
{
	if (le32(&g80a28) % g80a9e == 0)         /* divr, unsigned */
		sub_dbe4();                          /* see batch 09 */
}

/* 0xde92 effect request 2 starter: lights off, then effect 4 (0xe6b2) every 5th step. DONE */
void effect_request2_start(void)
{
	sub_16ac6(0, 0, 0);                      /* see batch 11 */
	sub_18afa(0, 0, 0);                      /* see batch 11 */
	g80a0f = 0xff;                           /* request consumed */
	le32_store(&g80a28, 0);                  /* effect step counter */
	g80a14 = 0xff;                           /* global brightness, current */
	g80a15 = 0xff;                           /* global brightness, target */
	g80a9e = 5;                              /* step divider */
	g80a2c = 4;                              /* running effect 4 */
	REG8(0xf01839) = g820a8;                 /* PWM block +0x39 (name not in the header): steady duty */
	g820a7 = g820a8;
}

/* 0xe30e side light colour for the current breathing step. Table 0x19eb8 is a 72-entry curve
 * (0, 5, 10 ... 127 at index 18, then down to 0 at index 70). DONE */
void effect4_side_colour(void)
{
	if (g80140 == 1) {
		sub_16b14(0xff, 0, 0, 0);            /* see batch 11 */
		return;
	}
	u8 t = curve_19eb8[g8012d];              /* lb, zero-extended; curve values are 0..127 */
	if (g800e4 & 0x10)
		sub_16b14(0xff, (u8)(g80a9b * t / 255), (u8)(g80a9c * t / 255), (u8)(g80a9d * t / 255));   /* divsr */
	else
		sub_16b14(0xff, 0, 0, 0);
}

/* 0xe36a effect 4 step (breathing on all lights). Colour planes 0x81300 / 0x81400 / 0x81500 as in
 * 0x6f7e (per_tick.c). Cost when 0x800e9 bit 2 is set: 24 signed divisions, plus 12 in the first block.
 * DONE */
void effect4_step(void)
{
	int i;

	/* first block: LEDs 0-3 */
	if (g80113 == 0 || g80140 == 1) {
		for (i = 0; i < 4; i++) g81300[i] = g81400[i] = g81500[i] = 0;
		sub_186f0(0, 0, 0, 0);               /* empty (ret5) */
	} else if (g8012d < 0x2e) {              /* unsigned compare, includes 0 */
		for (i = 0; i < 4; i++) {
			/* index (g8012d - 1) * 4 + i spans -4 .. 179: g8012d = 0 reads 0x19eb4-0x19eb7, and
			 * indices above 71 read the bytes after the 72-entry curve (contents not identified) */
			u8 t = *(u8 *)(0x19eb8 + (g8012d - 1) * 4 + i);   /* lb, zero-extended */
			g81500[i] = g80a9b * t / 255;    /* divsr */
			g81400[i] = g80a9c * t / 255;
			g81300[i] = g80a9d * t / 255;
		}
	} else if (g8012d < 0x48) {
		for (i = 0; i < 4; i++) g81300[i] = g81400[i] = g81500[i] = 0;
	}

	/* eight LEDs from the colour table gp+0x560 (3 bytes per LED), scaled by the curve */
	if (g800e9 & 4) {
		if (g80140 == 0) {
			u8 t = curve_19eb8[g8012d];
			for (i = 0; i < 8; i++) {        /* unrolled in the listing, 0xe4ae-0xe606 */
				g81300[i] = *(u8 *)(gp + 0x560 + 3 * i) * t / 255;
				g81400[i] = *(u8 *)(gp + 0x561 + 3 * i) * t / 255;
				g81500[i] = *(u8 *)(gp + 0x562 + 3 * i) * t / 255;
			}
			sub_18b6e();                     /* sends the colour planes, see batch 11 */
			REG8(0xf01839) = 0xff;
		} else if (g820b0 == 1) {
			REG8(0xf01839) = 0;
		}
	}

	if (g80140 == 1 && g82207 == 0)
		REG8(0xf01808) = 0;                  /* IT83XX_PWM_DCR6 */
	else
		REG8(0xf01808) = curve_19eb8[g8012d];

	effect4_side_colour();                   /* 0xe30e */

	g8012d = (u8)(g8012d + 1) < 0x48 ? g8012d + 1 : 0;

	if (!(g800e4 & 0x20))
		for (i = 0; i < 4; i++) g81300[i] = g81400[i] = g81500[i] = 0;
}

/* 0xe6b2 effect 4 tick: every g80a9e-th step of the effect counter. DONE */
void effect4_tick(void)
{
	if (le32(&g80a28) % g80a9e == 0)         /* divr, unsigned */
		effect4_step();                      /* 0xe36a */
}

/* 0xec66 haptic driver dev: bytes {0x12, 0xf0}, then {0x08, 0x04, 0x01}. DONE */
void haptic_cmd_ec66(u8 dev)
{
	g804ac = 0x12; g804ad = 0xf0;
	sub_cba8(1, dev, 2, &g804ac);
	g804ac = 0x08; g804ad = 0x04; g804ae = 0x01;
	sub_cba8(1, dev, 3, &g804ac);
}

/* 0xef74 haptic driver dev: bytes {0x16, 0x0f}, then {0x08, 0x04, 0x01}. DONE */
void haptic_cmd_ef74(u8 dev)
{
	g804ac = 0x16; g804ad = 0x0f;
	sub_cba8(1, dev, 2, &g804ac);
	g804ac = 0x08; g804ad = 0x04; g804ae = 0x01;
	sub_cba8(1, dev, 3, &g804ac);
}

/* 0xefaa haptic driver dev: bytes {0x08, 0x07}, then {0x09, 0x01}. Sent by the 30 ms one-shot
 * (0x12ef2) through 0x10eaa. DONE */
void haptic_cmd_efaa(u8 dev)
{
	g804ac = 0x08; g804ad = 0x07;
	sub_cba8(1, dev, 2, &g804ac);
	g804ac = 0x09; g804ad = 0x01;
	sub_cba8(1, dev, 2, &g804ac);
}

/* 0xefdc haptic driver dev: bytes {0x07, v}. DONE */
void haptic_set07(u8 dev, u8 v)
{
	g804ac = 0x07; g804ad = v;
	sub_cba8(1, dev, 2, &g804ac);
}

/* 0xf598 haptic driver dev: bytes {0x0a, v}. DONE */
void haptic_set0a(u8 dev, u8 v)
{
	g804ac = 0x0a; g804ad = v;
	sub_cba8(1, dev, 2, &g804ac);
}

/* The one-shot armed flag of each driver (see 0x12ef2 in per_tick.c). */
static u8 *haptic_armed(u8 dev)
{
	switch (dev) {
	case 0xb0: return &g8206f;
	case 0xb2: return &g82070;
	case 0xb4: return &g8207c;
	case 0xb6: return &g8207d;
	}
	return 0;
}

/* 0x10d3e haptic driver dev: {0x07, v} (v = the caller's r1, passed through unchanged), then
 * 0xec66; cancels a pending one-shot. The switch on dev is written out as four compare-and-return
 * blocks in the listing; haptic_armed() above only shortens it. DONE */
void haptic_cmd_10d3e(u8 dev, u8 v)
{
	haptic_set07(dev, v);                    /* 0xefdc */
	haptic_cmd_ec66(dev);
	u8 *armed = haptic_armed(dev);
	if (armed && *armed == 1)
		*armed = 0;
}

/* 0x10dac haptic driver dev: {0x0a, b}, {0x07, a}, then 0xef74; cancels a pending one-shot.
 * Called 12 times from the output report handler 0xbde2. DONE */
void haptic_cmd_10dac(u8 dev, u8 a, u8 b)
{
	haptic_set0a(dev, b);                    /* 0xf598 */
	haptic_set07(dev, a);                    /* 0xefdc */
	haptic_cmd_ef74(dev);
	u8 *armed = haptic_armed(dev);
	if (armed && *armed == 1)
		*armed = 0;
}

/* 0x10eaa haptic driver dev: 0xefaa, then arm its one-shot flag (the caller 0x12ef2 clears it again). DONE */
void haptic_cmd_10eaa(u8 dev)
{
	haptic_cmd_efaa(dev);
	u8 *armed = haptic_armed(dev);
	if (armed)
		*armed = 1;
}

/* Special-function helpers. Press side as in press_direct (0x10ef4), codes 1-40, table halfword
 * offsets at 0xfebc. Codes 20, 24, 36, 37 do nothing. Helpers are in batch 09. */
static void stick_special_press(u8 code)
{
	switch (code) {
	case 1:  sub_79de(); break;      case 2:  sub_78ac(); break;
	case 3:  sub_78d2(); break;      case 4:  sub_7948(); break;
	case 5:  sub_7866(); break;      case 6:  sub_77ce(0); break;
	case 7:  sub_7812(0); break;     case 8:  sub_7a14(0); break;
	case 9:  sub_7a24(0); break;     case 10: sub_7680(0); break;
	case 11: sub_76a0(0); break;     case 12: sub_7690(0); break;
	case 13: sub_76b0(0); break;     case 14: sub_76d0(); break;
	case 15: sub_7746(0); break;     case 16: sub_778a(0); break;
	case 17: sub_7714(); break;      case 18: sub_7736(0); break;
	case 19: sub_7660(0); break;     case 21: sub_7918(0); break;
	case 22: sub_754a(); break;      case 23: sub_75b6(); break;
	case 25: sub_7592(); break;      case 26: sub_bb3e(9, 0); break;
	case 27: sub_bb3e(0xa, 0); break; case 28: sub_bb3e(0xb, 0); break;
	case 29: sub_bb3e(0xc, 0); break; case 30: sub_756e(); break;
	case 31: sub_75fe(); break;      case 32: sub_7622(); break;
	case 33: sub_7a84(); break;      case 34: queue_modifier_event(); break;   /* 0x75da */
	case 35: sub_bb3e(8, 0); break;  case 38: sub_7636(); break;
	case 39: sub_7b0c(); break;      case 40: sub_7b30(); break;               /* 0x7b30 = sub_7b20(0) */
	}
}

/* Release side, codes 1-40. Identical case lists in 0x116be (word table 0x1182c), 0x11a54 (word table
 * 0x11bbc) and 0x10080 (halfword table 0x100bc), except code 40: see release40. */
static void special_release(u8 code, void (*release40)(void))
{
	switch (code) {
	case 1:  sub_79fa(); break;      case 2:  sub_78c8(); break;
	case 3:  sub_78ee(); break;      case 4:  sub_7964(); break;
	case 5:  sub_7882(); break;      case 6:  sub_77ce(1); break;
	case 7:  sub_7812(1); break;     case 8:  sub_7a14(1); break;
	case 9:  sub_7a24(1); break;     case 10: sub_7680(1); break;
	case 11: sub_76a0(1); break;     case 12: sub_7690(1); break;
	case 13: sub_76b0(1); break;     case 14: sub_76ec(); break;
	case 15: sub_7746(1); break;     case 16: sub_778a(1); break;
	case 17: sub_771e(); break;      case 18: sub_7736(1); break;
	case 19: sub_7660(1); break;     case 21: sub_7918(1); break;
	case 22: sub_7554(); break;      case 23: sub_75c0(); break;
	case 25: sub_759c(); break;      case 26: sub_bb3e(9, 1); break;
	case 27: sub_bb3e(0xa, 1); break; case 28: sub_bb3e(0xb, 1); break;
	case 29: sub_bb3e(0xc, 1); break; case 30: sub_7578(); break;
	case 31: sub_7608(); break;      case 32: sub_762c(); break;
	case 33: sub_7a8e(); break;      case 34: sub_75e4(); break;
	case 35: sub_bb3e(8, 1); break;  case 38: sub_764a(); break;
	case 39: sub_7b16(); break;      case 40: release40(); break;
	}                                        /* 20, 24, 36, 37: nothing */
}

/* 0xfe80 stick direction pressed (from sticks_as_buttons 0x13da4). map = stick map, latch = direction
 * latch byte (0x82022-0x82027), slot = direction index. The latch is set on every path. DONE */
void stick_dir_press(u8 *map, u8 *latch, int slot)
{
	switch (map[0]) {
	case 2:                                  /* keyboard key */
		keyboard_key(map[slot + 2], 0);      /* 0xa6d8 */
		break;
	case 5:                                  /* special function */
		if ((u8)(map[slot + 6] - 1) < 40)
			stick_special_press(map[slot + 6]);
		break;
	case 3:                                  /* mouse button (table byte offsets 0x1003c) */
		if (map[0xa] == 6)
			break;
		switch (map[slot + 0xb]) {
		case 1: g80521 |= 1; break;          /* left */
		case 2: g80521 |= 2; break;          /* right */
		case 3: g80521 |= 4; break;          /* middle */
		case 4: g80518 = 1; break;           /* wheel +1 */
		case 5: g80518 = 0xff; break;        /* wheel -1 */
		}
		g82002 = 1;                          /* raise event 2 */
		usb_wake_on_input();                 /* 0xfe62 */
		break;
	}
	*latch = 1;
}

/* 0x10080 stick direction released. Same shape as 0xfe80, latch cleared on every path. DONE
 * Code 40 calls 0x7b30 (= sub_7b20(0), the press helper) where the button release paths call 0x7b3a
 * (= sub_7b20(1)): "1020c: 49 ff bc 92 jal 0x7b30". */
void stick_dir_release(u8 *map, u8 *latch, int slot)
{
	switch (map[0]) {
	case 2:
		keyboard_key(map[slot + 2], 1);      /* 0xa6d8 */
		break;
	case 5:
		if ((u8)(map[slot + 6] - 1) < 40)
			special_release(map[slot + 6], sub_7b30);
		break;
	case 3:                                  /* table byte offsets 0x1023c */
		if (map[0xa] == 6)
			break;
		switch (map[slot + 0xb]) {
		case 1: g80521 &= ~1; break;
		case 2: g80521 &= ~2; break;
		case 3: g80521 &= ~4; break;
		case 4: case 5: g80518 = 0; break;
		}
		g82002 = 1;
		usb_wake_on_input();
		break;
	}
	*latch = 0;
}

/* One button release from a 22-byte profile entry, m = first byte of the chosen mapping
 * (entry + 0 for 0x11a54, entry + 0xb for 0x116be). Both listings have the same instructions with
 * all offsets shifted by 0xb. */
static void release_mapping(u8 *entry, u8 *m)
{
	switch (m[0]) {
	case 1:                                  /* gamepad output m[1], halfword tables 0x11a84 / 0x116f0 */
		switch (m[1]) {
		case 1:  gp16(0x506) &= ~0x001; break;
		case 2:  gp16(0x506) &= ~0x002; break;
		case 3:  gp16(0x506) &= ~0x004; break;
		case 4:  gp16(0x506) &= ~0x008; break;
		case 5:  gp16(0x506) &= ~0x010; break;
		case 6:  gp16(0x506) &= ~0x020; break;
		case 7:  gp16(0x506) &= ~0x100; break;
		case 8:  gp16(0x506) &= ~0x200; break;
		case 9:  g8051e &= 0xfe; break;
		case 10: g8051e &= 0xfd; break;
		case 11: g8051e &= 0xfb; break;
		case 12: g8051e &= 0xf7; break;
		case 13: g82062 = 0; break;
		case 14: g82063 = 0; break;
		case 17: gp16(0x506) &= ~0x040; break;
		case 18: gp16(0x506) &= ~0x080; break;
		case 19: gp16(0x506) &= ~0x400; break;
		}                                    /* 15, 16 and out of range: only the wake below */
		usb_wake_on_input();                 /* 0xfe62 */
		break;
	case 2:                                  /* modifier or keyboard key m[2] */
		if (m[2] == 0x8e)      { g8200b = 0; sub_75e4(); }
		else if (m[2] == 0x8f) { g82017 = 0; sub_75e4(); }
		else keyboard_key(m[2], 1);          /* 0xa6d8 */
		break;
	case 5:                                  /* special function m[3] */
		if ((u8)(m[3] - 1) < 40)
			special_release(m[3], sub_7b3a); /* code 34 shares the 0x75e4 call of the 0x8e/0x8f path */
		break;
	case 3:                                  /* mouse button m[4], byte tables 0x11d7c / 0x119f0 */
		switch (m[4]) {
		case 1: g80521 &= 0xfe; g82002 = 1; break;
		case 2: g80521 &= 0xfd; g82002 = 1; break;
		case 3: g80521 &= 0xfb; g82002 = 1; break;
		case 4: case 5: g80518 = 0; break;
		}
		usb_wake_on_input();
		break;
	case 4:                                  /* key sequence: m[5] keys at m[6..], released last first */
		for (s8 i = m[5] - 1; m[5] != 0 && i >= 0; i--)   /* seb33: counts as a signed byte */
			keyboard_key(m[6 + i], 1);       /* entry pointer reloaded from gp+0x48c each pass */
		break;
	}
}

/* 0x116be release_alt: release through the second mapping (entry + 0xb). DONE */
void release_alt(int b)
{
	u8 *entry = *(u8 **)(gp + 0x48c) + b * 22;
	release_mapping(entry, entry + 0xb);
}

/* 0x11a54 release_direct: release through the primary mapping (entry + 0). DONE */
void release_direct(int b)
{
	u8 *entry = *(u8 **)(gp + 0x48c) + b * 22;
	release_mapping(entry, entry);
}
