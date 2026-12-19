/*
 * RC74XA controller MCU firmware v322 (FGA80101.RC74XA.322), bank A.
 * Hand decompilation, batch 19-unreferenced-2, read from decomp/all/fn_<addr>.dis (stock image).
 * RAM: g8xxxx = byte at 0x8xxxx (gp = 0x80000). Peripherals 0xf01xxx / 0xf02xxx (IT83xx map).
 * Status per function: DONE = every instruction accounted for. Conventions: decomp/CONVENTIONS.md.
 *
 * How each function is reached. Searched in ana/keyA.bin and ana/keyA.dis: the address as a LE32 word, as an
 * aligned LE16 halfword, as a movi constant, as a sethi/ori or sethi/addi pair, and as a jal / j / branch
 * target in every listing. No LE32 hit exists. The LE16 hits are not references: 0xa5a2 at 0x1b1b8 and
 * 0xd4d2 at 0x19fa6 / 0x1abba lie in ascending byte curves, and the 0xa706 hits at 0xc700 / 0xc718 / 0xc73a
 * are the bytes of "lbi.gp r0, [+#0x6a7]" (0xc6fe, 0xc716, 0xc738). No sethi/ori pair builds any of these
 * addresses. Fall-through: the code before every function of this batch ends in ret5 or pop25 (for the
 * gap-preceded ones: 0xa5a0 ret5, 0xa632 ret5, 0xb6de ret5, 0xc870 pop25, 0xca62 ret5).
 *
 * Roots with no reference found: 0x9baa, 0x9fa6, 0xa07e, 0xa1a0, 0xa212, 0xaf46, 0xafc8, 0xb47e, 0xc872,
 * 0xca64, 0xd4d2, 0xda2c. All other functions of this batch are called only from these roots, from the
 * keyboard scan 0x9940 (no reference, src/18-unreferenced-1.c) or from the 0x9e4a wrappers 0x7f94-0x7ff6
 * (src/18), whose callers 0x8bae and 0x1580c are also unreachable (src/18). 0xb6e0 is also called from 0xae70
 * (USB report scheduler init, per_tick.c), for which the same search finds no reference either.
 * Inference: none of this batch runs in the stock image.
 */

/* ================================================================ keyboard matrix (with src/18 0x9940) */

/* 0x9baa re-send every key held in the debounced matrix g8006d..g8007c (16 columns): for each set bit (row)
 * of each nonzero column byte, unless key_ring_over_half, kbd_scan_key_event(code, 1) then (code, 0)
 * (release then press, inference as in src/18 kbd_matrix_scan). code is the stack byte sp+0xc: bits 4-7 =
 * column, bits 0-2 = row; bit 3 keeps whatever the uninitialised slot held. The column counter wraps at 16
 * (fexti33 #3). No reference found. DONE */
void kbd_resend_held_keys(void)
{
	u8 code;                                     /* sp + 0xc, not initialised */
	u8 *p = &g8006d;                             /* fp */
	u32 col = 0;                                 /* r6 */
	do {
		u8 bits = *p++;
		if (bits) {
			for (u32 row = 0; row != 8; row++) {
				if (!((bits >> row) & 1))       /* re-read as p[-1] each time */
					continue;
				if (key_ring_over_half())        /* 0x98c2 */
					continue;
				code = (code & 0x0f) | (u8)(col << 4);
				code = (code & 0xf8) | (row & 7);
				kbd_scan_key_event(code, 1);     /* 0xa88a */
				kbd_scan_key_event(code, 0);     /* r1 = the 0 returned by 0x98c2, kept at sp+4 */
			}
		}
		col = (col + 1) & 0xf;
	} while (p != &g8007d);
}

/* 0xa88a one key event from the matrix scan (code = column << 4 | row, op 1 or 0). g800ff bit 6 set:
 * capture mode, when g800fc == 0xff and op == 0 store row in g800fa, column in g800fb and g800fc = 0x33
 * (g80120 == 0) or 0x44, then return; otherwise ignore. Normal mode: index = row << 4 | column into the table
 * at le32 g804a0 (g80120 == 0) or column + row * 3 into the table at le32 g804a4; g80067 = index, g80066 =
 * table byte, empty_7b60, then kbd_key_dispatch(g80066, op). Called by 0x9940 (0x9a06, 0x9af2) and 0x9baa
 * (0x9c0c, 0x9c18), both roots without reference. DONE */
void kbd_scan_key_event(u8 code, u8 op)
{
	u8 row = code & 7, col = code >> 4, idx;
	if (g800ff & 0x40) {
		if (g800fc == 0xff && op == 0) {
			g800fa = row;
			g800fb = col;
			g800fc = g80120 ? 0x44 : 0x33;
		}
		return;
	}
	if (g80120 == 0) {
		idx = (u8)(row << 4 | col);              /* seb33: row <= 7, so always positive */
		g80067 = idx;
		g80066 = ((u8 *)le32(&g804a0))[idx];
	} else {
		idx = (u8)(col + row * 3);
		g80067 = idx;
		g80066 = ((u8 *)le32(&g804a4))[idx];
	}
	empty_7b60(row, col);                        /* 0x7b60, ret5 */
	kbd_key_dispatch(g80066, op);                /* 0xa7ec */
}

/* 0xa7ec translate and emit one key code. g800bd = g80025 on entry (working copy of the lock-state byte,
 * inference from 0xa5a2 / 0xa634 / 0xa706), written back at the end, then notify_queue_put(1).
 *   code >= 0xe0: 2-byte entries at 0x194ec, index (code - 0xe0) * 2 (mod 256), + 1 when 0xa5a2 returns 1.
 *   0x9c <= code < 0xe0: 8-byte entries {u32 flags (0x20 or 0x30), u32 table} at 0x191b8 + (code - 0x9c) * 8
 *     (the 42 pairs of src/17); the flags byte (lb, low byte of the first word) selects which state bits
 *     key_state_bits combines into the index; code = table[index].
 *   code < 0x9c: unchanged.
 * Then key_code_filter may zero the code, 0x8f becomes 0x8e (0xa6b2) and key_code_out(code, op).
 * ret0_7b5c never returns 0xff, so the early exit is dead. Called by 0xa88a (0xa90c). DONE */
void kbd_key_dispatch(u8 code, u8 op)
{
	u8 out = code;                               /* r6 */
	scan_byte_from_table(code, op);              /* 0x7b44 */
	if (ret0_7b5c() == 0xff)                     /* 0x7b5c */
		return;
	copy_80051_to_80052();                       /* 0x9616 */
	g800bd = g80025;
	if (code >= 0xe0) {
		u8 i = (u8)((code + 0x20) << 1);
		if (key_latch_bit_80240(code, op) == 1)  /* 0xa5a2 */
			i++;
		out = ((const u8 *)0x194ec)[i];
	} else if (code >= 0x9c) {
		const u32 *e = (const u32 *)(0x191b8 + (u8)(code + 0x64) * 8);
		u8 i = key_state_bits((u8)e[0], code, op);   /* 0xa706 */
		out = ((const u8 *)e[1])[i];
	}
	if (key_code_filter(out, op))                /* 0x7e74 */
		out = 0;
	key_code_out(key_8f_to_8e(out), op);         /* 0xa6b2, 0xa6d8 */
	g80025 = g800bd;
	notify_queue_put(1);                         /* 0xbb58 */
}

/* 0xa706 build a small index from state bits, one bit per flag set in flags (bit 0 of flags is not used):
 *   flags & 2:    first bit = (g800bd bit 1 | bit 2), counter starts at 1; else counter 0, result 0
 *   flags & 4:    g800bd bit 3            flags & 8:    g800bd bit 4
 *   flags & 0x10: key_latch_bit_8058c(code, op) == 1
 *   flags & 0x20: key_latch_bit_80240(code, op) == 1
 *   flags & 0x40: ret0_7cea() == 0xff (never)   flags & 0x80: ret0_7cee() == 0xff (never)
 * Each tested flag takes the next bit position whether or not its condition holds (the 0x80 test is last
 * and does not advance). Called by 0xa7ec (0xa854). DONE */
u8 key_state_bits(u8 flags, u8 code, u8 op)
{
	u8 r, n;
	if (flags & 2) {
		n = 1;
		r = ((g800bd >> 1) | (g800bd >> 2)) & 1;
	} else {
		n = 0;
		r = 0;
	}
	if (flags & 4)    { if ((g800bd >> 3) & 1) r |= 1 << n;                  n++; }
	if (flags & 8)    { if ((g800bd >> 4) & 1) r |= 1 << n;                  n++; }
	if (flags & 0x10) { if (key_latch_bit_8058c(code, op) == 1) r |= 1 << n; n++; }   /* 0xa634 */
	if (flags & 0x20) { if (key_latch_bit_80240(code, op) == 1) r |= 1 << n; n++; }   /* 0xa5a2 */
	if (flags & 0x40) { if (ret0_7cea() == 0xff) r |= 1 << n;                n++; }
	if (flags & 0x80) { if (ret0_7cee() == 0xff) r |= 1 << n; }
	return r;
}

/* 0xa5a2 per-code latch bit in the bit array 0x80240, bit (code - 0x90) (byte >> 3, bit & 7), gated by
 * g800bd bit 6. code < 0x9c (unsigned): return 0. op == 1: clear the bit, return its old value. Otherwise:
 * when g800bd bit 6 is set and op == 0, set the bit; then return 1 when g800bd bit 6 is set, else the bit.
 * Called by 0xa706 (0xa79e) and 0xa7ec (0xa824). DONE */
u8 key_latch_bit_80240(u8 code, u8 op)
{
	if (code < 0x9c)
		return 0;
	u32 i = code - 0x90;
	u8 *b = &g80240 + (i >> 3);
	u8 m = 1 << (i & 7);
	u8 gate = (g800bd >> 6) & 1;
	if (op == 1) {
		u8 old = (*b >> (i & 7)) & 1;
		*b &= ~m;
		return old;
	}
	if (gate && op == 0)
		*b |= m;
	if ((g800bd >> 6) & 1)
		return 1;
	return (*b >> (i & 7)) & 1;
}

/* 0xa634 same as 0xa5a2 with the bit array 0x8058c (cleared by 0xa620) and gate g800bd bit 0. The load of
 * g800bd at 0xa656 is overwritten at once (dead). Called by 0xa706 (0xa780). DONE */
u8 key_latch_bit_8058c(u8 code, u8 op)
{
	if (code < 0x9c)
		return 0;
	u32 i = code - 0x90;
	u8 *b = &g8058c + (i >> 3);
	u8 m = 1 << (i & 7);
	if (op == 1) {
		u8 old = (*b >> (i & 7)) & 1;
		*b &= ~m;
		return old;
	}
	if ((g800bd & 1) && op == 0)
		*b |= m;
	if (g800bd & 1)
		return 1;
	return (*b >> (i & 7)) & 1;
}

/* 0xa6b2 0x8e: g803ca = 1. 0x8f: g803ca = 0 and the code becomes 0x8e. Returns the code. Called by 0xa7ec
 * (0xa86a). DONE */
u8 key_8f_to_8e(u8 code)
{
	if (code == 0x8e) { g803ca = 1; return code; }
	if (code == 0x8f) { g803ca = 0; return 0x8e; }
	return code;
}

/* 0xb6e0 clear key and combo state: g80661, g806dd, g806de, 30 bytes 0x806df-0x806fc and 30 bytes
 * 0x8073f-0x8075c (same loop, second store at +0x60), g8069e, 33 bytes 0x80668-0x80688, g80660.
 * Called by 0x9940 (0x9962) and 0xae70 (0xaea6); neither has a reference. DONE */
void key_state_reset_806xx(void)
{
	g80661 = 0; g806dd = 0; g806de = 0;
	for (u8 *p = &g806df; p != &g806df + 30; p++) {
		p[0] = 0;
		p[0x60] = 0;
	}
	g8069e = 0;
	for (u32 i = 0; i != 0x21; i++)
		(&g80668)[i] = 0;
	g80660 = 0;
}

/* ================================================================ I2C master (SMB, tables in src/05-init-1.c) */

/*
 * tA(ch) = 0x199e0 + ch * 0x2c and tB(ch) = 0x19980 + ch * 32 as in src/05-init-1.c. This batch uses more
 * tA words: [2] command byte, [4] data 0, [5] data 1, [6] block data, [10] PEC value. The control values
 * (0x40 start, 0x80 with PEC, 0x04 / 0x08 / 0x0c in bits 2-4, 0x20 last byte) and the address bit 0 for
 * read match the ITE SMBus host interface (HOCTL / TRASLA / HOCMD / D0REG / D1REG / HOBDB / PECERC);
 * inference, since the register header does not cover 0xf01c00-0xf01c61.
 * Poll loops: timeout_start(0x1a) 0xa2c0, timeout_expired 0xa2da, timeout_stop 0xa2ce, src/02-ec-link-i2c-2.c.
 */

/* 0x9c78 g800af = CRC-8 (polynomial 0x07) of g800af and byte b. Checked against the bitwise CRC for all
 * 65536 inputs: x = crc ^ b; crc = x ^ x << 1 ^ x << 2 (8 bit), ^ 9 when x bit 7, ^ 7 when x bit 6.
 * That is the SMBus PEC algorithm. Called by 0x9e4a (4 sites) and 0xa07e (5 sites). DONE */
void smb_pec_add(u8 b)
{
	u8 x = b ^ g800af;
	u8 x1 = (u8)(x << 1);
	g800af = ((x & 0x80) ? x ^ 9 : x) ^ x1;                  /* first store */
	g800af = (u8)(x1 << 1) ^ ((x1 & 0x80) ? g800af ^ 7 : g800af);   /* x1 bit 7 = x bit 6 */
}

/* 0x9e4a byte / word transfer on channel ch. dev bit 7 set: write, address = addr as given, command = cmd,
 * data 0 = buf[0], data 1 = buf[1] when (dev & 0x7f) == 0x0c, PEC over addr, cmd, data when pec. dev bit 7
 * clear: read, address = addr | 1, command = cmd, afterwards buf[0] (and buf[1] for 0x0c) from the data
 * registers. Control = (dev & 0x7f) | 0x40, or | 0xc0 with tA[10] = PEC when pec (in the read case the PEC
 * register gets the reset value 0). Returns 0 when not ready or on error / timeout, 1 when the status shows
 * finished without error. Callers 0x7f94, 0x7fb4, 0x7fd6, 0x7ff6 (src/18), not reachable. DONE */
int smb_xfer(u8 ch, u8 dev, u8 addr, u8 cmd, u8 *buf, u8 pec)
{
	if (!smb_ready(ch))                          /* 0x9e02, r1 = 1 */
		return 0;
	u32 *t = tA(ch);
	g800af = 0;
	if ((s8)dev < 0) {
		if (pec) smb_pec_add(addr);
		*(u8 *)t[1] = addr;
		if (pec) smb_pec_add(cmd);
		dev &= 0x7f;
		*(u8 *)t[2] = cmd;
		if (pec) smb_pec_add(buf[0]);
		*(u8 *)t[4] = buf[0];
		if (dev == 0x0c) {
			if (pec) smb_pec_add(buf[1]);
			*(u8 *)t[5] = buf[1];
		}
	} else {
		*(u8 *)t[1] = addr | 1;
		*(u8 *)t[2] = cmd;
	}
	u8 *status = (u8 *)t[3];
	*status = 0xfe;
	if (pec) {
		*(u8 *)t[10] = g800af;
		*(u8 *)t[0] = dev | 0xc0;
	} else {
		*(u8 *)t[0] = dev | 0x40;
	}
	u8 err;                                      /* fp: 0 = ok, 0xee = failed */
	timeout_start(0x1a);                         /* 0xa2c0 */
	for (;;) {
		if (timeout_expired()) { smb_reset(ch); err = 0xee; break; }   /* 0xa2da, 0x9cf2 */
		u8 s = *status;
		if (!(s & 0x7e)) continue;
		if (!(s & 0x7c)) { err = 0; break; }
		if (s & 0x18) smb_reset(ch);
		err = 0xee;
		break;
	}
	timeout_stop();                              /* 0xa2ce */
	int ok = 0;
	if (err != 0xee) {
		if (*(u8 *)t[1] & 1) {                   /* read: address register bit 0 */
			buf[0] = *(u8 *)t[4];
			if (dev == 0x0c)
				buf[1] = *(u8 *)t[5];
		}
		ok = 1;
	}
	*status = 0xfe;
	return ok;
}

/* 0x9fa6 block read: address addr | 1, command cmd, control proto | 0x40. On each byte-done status (bit 7)
 * the block data byte goes to *buf++; on the first byte the count comes from data 0 (and is passed to
 * empty_7f92); when the count reaches 1 the last-byte bit 0x20 is set in the control register. The count is
 * reloaded from data 0 whenever it is 0 at a byte. Returns 1 on finish (status bit 1 without error), 0 on
 * not ready, error or timeout; on exit control &= ~0x20 and status = 0xfe. No reference found. DONE */
int smb_block_read(u8 ch, u8 proto, u8 addr, u8 cmd, u8 *buf)
{
	if (!smb_ready(ch))
		return 0;
	u32 *t = tA(ch);
	*(u8 *)t[1] = addr | 1;
	*(u8 *)t[2] = cmd;
	u8 *ctl = (u8 *)t[0];
	u8 *status = (u8 *)t[3];
	*status = 0xfe;
	*ctl = proto | 0x40;
	timeout_start(0x1a);
	u8 n = 0;                                    /* r6: remaining count, then the result */
	for (;;) {
		if (timeout_expired()) { smb_reset(ch); n = 0; break; }
		u8 s = *status;
		if (!(s & 0xfe)) continue;
		if (s & 0x7c) {
			if (s & 0x18) smb_reset(ch);
			n = 0;
			break;
		}
		if (!(s & 0x80)) { n = 1; break; }       /* finished */
		*buf++ = *(u8 *)t[6];
		if (n == 0) {
			n = *(u8 *)t[4];
			empty_7f92(n);                       /* 0x7f92 */
		}
		n = (u8)(n - 1);
		if (n == 1)
			*ctl |= 0x20;
		*status = 0xfc;
	}
	timeout_stop();
	*ctl &= 0xdf;
	*status = 0xfe;
	return n;
}

/* 0xa07e block write: address addr, command cmd, data 0 = count, block data = buf[0], control
 * (proto & 0x7f) | 0x40, or | 0xc0 with PEC over addr, cmd, count, buf[0] (g800af reset first) when pec
 * (stack argument, sp + 0x30). On each byte-done status the count drops by 1; while it is nonzero the next
 * byte buf[k] goes to the block data register (and into the PEC), and when it reaches 1 with pec the PEC
 * value g800af is written to tA[10]. Returns 1 on finish, 0 on not ready, error or timeout; status = 0xfe on
 * exit. No reference found. DONE */
int smb_block_write(u8 ch, u8 proto, u8 addr, u8 cmd, const u8 *buf, u8 count, u8 pec)
{
	if (!smb_ready(ch))
		return 0;
	if (pec) {
		g800af = 0;
		smb_pec_add(addr);
		smb_pec_add(cmd);
		smb_pec_add(count);
		smb_pec_add(buf[0]);
	}
	u32 *t = tA(ch);
	*(u8 *)t[1] = addr;
	*(u8 *)t[2] = cmd;
	u8 *data = (u8 *)t[6];
	u8 *status = (u8 *)t[3];
	*(u8 *)t[4] = count;
	*data = buf[0];
	*status = 0xfe;
	*(u8 *)t[0] = (proto & 0x7f) | (pec ? 0xc0 : 0x40);
	timeout_start(0x1a);
	const u8 *p = buf + 1;
	u8 n = count;                                /* r6, then the result */
	for (;;) {
		if (timeout_expired()) { smb_reset(ch); n = 0; break; }
		u8 s = *status;
		if (!(s & 0xfe)) continue;
		if (s & 0x7c) {
			if (s & 0x18) smb_reset(ch);
			n = 0;
			break;
		}
		if (!(s & 0x80)) { n = 1; break; }
		n = (u8)(n - 1);
		if (n != 0) {
			if (pec) {
				*data = *p;
				smb_pec_add(*p);
				if (n == 1)
					*(u8 *)t[10] = g800af;
			} else {
				*data = *p;
			}
		}
		*status = 0xfc;
		p++;
	}
	timeout_stop();
	*status = 0xfe;
	return n;
}

/* 0xa1a0 send byte: address addr, command register = b, control 0x44. Returns 1 when the status shows
 * finished without error, 0 on not ready, error or timeout. No reference found. DONE */
int smb_send_byte(u8 ch, u8 addr, u8 b)
{
	if (!smb_ready(ch))
		return 0;
	u32 *t = tA(ch);
	*(u8 *)t[1] = addr;
	*(u8 *)t[2] = b;
	u8 *status = (u8 *)t[3];
	*status = 0xfe;
	*(u8 *)t[0] = 0x44;
	u32 err;                                     /* r6: 0 or 0xee */
	timeout_start(0x1a);
	for (;;) {
		if (timeout_expired()) { smb_reset(ch); err = 0xee; break; }
		u8 s = *status;
		if (!(s & 0x7e)) continue;
		err = s & 0x7c;
		if (err == 0) break;
		if (s & 0x18) smb_reset(ch);
		err = 0xee;
		break;
	}
	timeout_stop();
	*status = 0xfe;
	return 0 < err - 0xee;                       /* slt, unsigned: 1 when err == 0 */
}

/* 0xa212 receive byte: address addr | 1, control 0x44, then *out = data 0. Returns 1 on success, 0 on not
 * ready, error or timeout. No reference found. DONE */
int smb_receive_byte(u8 ch, u8 addr, u8 *out)
{
	if (!smb_ready(ch))
		return 0;
	u32 *t = tA(ch);
	*(u8 *)t[1] = addr | 1;
	u8 *status = (u8 *)t[3];
	*status = 0xfe;
	*(u8 *)t[0] = 0x44;
	u8 err;                                      /* r8 */
	timeout_start(0x1a);
	for (;;) {
		if (timeout_expired()) { smb_reset(ch); err = 0xee; break; }
		u8 s = *status;
		if (!(s & 0x7e)) continue;
		if (!(s & 0x7c)) { err = 0; break; }
		if (s & 0x18) smb_reset(ch);
		err = 0xee;
		break;
	}
	timeout_stop();
	int ok = 0;
	if (err != 0xee) {
		*out = *(u8 *)t[4];
		ok = 1;
	}
	*status = 0xfe;
	return ok;
}

/* 0xca64 read len bytes (u16 count) from addr into buf, with the timer-based timeout of smb_write (0xcba8)
 * instead of the poll budget. ctl2 = 0x13, address addr | 1, last-byte bit 0x20 at once when len == 1,
 * control 0x5c. Each byte-done: *buf++ = block data, len - 1; with len_prefix the first two bytes read are
 * also kept (first at sp + 0x15, second at sp + 0x14), then len = (second << 8) + first, and len - 2 when
 * that is 3 or more.
 * When len is 1 the last-byte bit is set. Same length rule as smb_write_read (0xcd7c). Returns 1 when the
 * finish bit arrives with len == 0, else 0. No reference found. DONE */
int smb_read(u8 ch, u8 addr, u16 len, u8 *buf, u8 len_prefix)
{
	if (len == 0)
		return 0;
	if (!smb_ready(ch))
		return 0;
	u8 *ctl2 = (u8 *)tB(ch)[1];                  /* kept at sp + 4 */
	u32 *t = tA(ch);
	u8 lenbuf[2];                                /* sp + 0x14 */
	u8 left = 2;                                 /* r8 */
	int ok;
	*ctl2 = 0x13;
	*(u8 *)t[1] = addr | 1;
	if (len == 1)
		*(u8 *)t[0] |= 0x20;
	u8 *ctl = (u8 *)t[0];
	*ctl = 0x5c;
	smb_timeout_start();                         /* 0xc8fc */
	for (;;) {
		if (smb_timeout_expired()) { ok = 0; break; }   /* 0xc934 */
		u8 *status = (u8 *)t[3];
		u8 s = *status;
		if (!(s & 0xfe)) continue;
		if (s & 0x7c) {
			if (s & 0x18) smb_reset(ch);
			smb_timeout_stop();                  /* 0xc92a */
			ok = 0;
			break;
		}
		if (!(s & 0x80)) {
			smb_timeout_stop();
			ok = len < 1;
			break;
		}
		if (len != 0) {
			u8 b = *(u8 *)t[6];
			len = (u16)(len - 1);
			*buf++ = b;
			if (len_prefix && left != 0) {
				left = (u8)(left - 1);
				lenbuf[left] = b;
				if (left == 0) {
					len = (u16)((lenbuf[0] << 8) + lenbuf[1]);
					if (len >= 3)
						len = (u16)(len - 2);
				} else {
					left = 1;
				}
			}
			if (len == 1)
				*ctl |= 0x20;
		}
		*status = 0xfc;
		smb_timeout_restart();                   /* 0xc942 */
	}
	if (smb_timeout_expired() == 1)
		smb_reset(ch);
	*ctl2 = 0x11;
	*(u8 *)t[3] = 0xfe;
	smb_timeout_stop();
	return ok;
}

/* ================================================================ settings and light buffers */

/* 0xaf0c load 16 bytes into g806a9..g806b8 from flash: sel 0 -> 0x3c040, 1 -> 0x3c050, 2 -> 0x3d000, read
 * with flash_read_sector (0x628a; it reads a whole 1 KiB from addr into 0x80b00, the 0x80b00 / 0x10 arguments
 * are not used there). Any other sel skips the read and copies the buffer as it is. Called by 0xb47e (0xb4d6).
 * DONE */
void load_806a9_from_flash(u8 sel)
{
	if (sel == 0)      flash_read_sector(0x3c040);
	else if (sel == 1) flash_read_sector(0x3c050);
	else if (sel == 2) flash_read_sector(0x3d000);
	memcpy(&g806a9, &g80b00, 0x10);              /* 0x3b74 */
}

/* 0xaf46 zero 16 bytes each at 0x81a00, 0x81a10, 0x81a20, 0x81b00, 0x81c00, then g81a26 / g81a16 / g81a06 =
 * g81026 / g81016 / g81006 * g80107 / 100 (signed division), as in light_colour_slot sel 6 (0x16b14).
 * No reference found. DONE */
void light_buffers_clear_rescale(void)
{
	memset(&g81a00, 0, 16);                      /* 0x3b88 */
	memset(&g81a10, 0, 16);
	memset(&g81a20, 0, 16);
	memset(&g81b00, 0, 16);
	memset(&g81c00, 0, 16);
	g81a26 = (s32)(g81026 * g80107) / 100;
	g81a16 = (s32)(g80107 * g81016) / 100;
	g81a06 = (s32)(g81006 * g80107) / 100;
}

/* 0xafc8 copy the 16-byte entry p to 0x81200 + p[0] * 16, return the destination (memcpy result). Same idea
 * as led_stage_entry (0xafe2, src/13) for the 0x81200 area. No reference found. DONE */
u8 *stage_entry_81200(const u8 *p)
{
	return memcpy(&g81200 + p[0] * 16, p, 16);
}

/* 0xb47e unit data command p: p[0] == 0: unit_data_update(p[1]) (0xb3e2). p[0] == 1 and p[1] == 1: clear
 * 0x80b00 (0x400), read sector 0x3c000, copy 16 bytes p + 2 to 0x80b50 (flash 0x3c050), write the sector
 * back (0x62ba). p[0] == 2: load_806a9_from_flash(p[1]). Others: nothing. No reference found. DONE */
void unit_data_command(const u8 *p)
{
	if (p[0] == 0) {
		unit_data_update(p[1]);                  /* 0xb3e2 */
		return;
	}
	if (p[0] == 1) {
		if (p[1] == 1) {
			memset(&g80b00, 0, 0x400);
			flash_read_sector(0x3c000);          /* r1 = 0x80b00, r2 = 0x400 unused */
			memcpy(&g80b50, p + 2, 16);
			flash_write_sector(0x3c000);         /* 0x62ba */
		}
		return;
	}
	if (p[0] == 2)
		load_806a9_from_flash(p[1]);             /* 0xaf0c */
}

/* 0xc872 USB reset sequence as in src/01-boot-2.c: 0xf02fe0 = 2, delay(1) (0xa3ae), clear bit 4 of 0xf02fe4
 * and 0xf02fe8, 0xf02fe0 = 0 (registers not in the header). No reference found. DONE */
void usb_core_reset_pulldowns_off(void)
{
	REG8(0xf02fe0) = 2;
	delay(1);                                    /* 0xa3ae */
	REG8(0xf02fe4) &= 0xef;
	REG8(0xf02fe8) &= 0xef;
	REG8(0xf02fe0) = 0;
}

/* ================================================================ light effects (phase per slot 0x81f10) */

/*
 * 0xd4d2 and 0xda2c share a shape: arg slot, phase; g80a13 = phase; draw; advance g80a13; 0x81f10[slot] =
 * g80a13. The LED loop runs i = 0..167 with g80a35 = i >> 3 (row), g80a34 = i & 7 (column) and a per-LED
 * start value from a byte table read with a running pointer (0x19e80 or 0x19ea0, lbi.bi, zero-extended).
 * Over 168 entries those pointers run through the fade curves and the tables after them (dump 0x19e60-
 * 0x19f2f), so most LEDs get large start values that the phase never reaches. Inference: these are
 * unfinished or unused effects; nothing calls them.
 */

/* 0xd4d2 three-band light wave. Bands by phase: 1-26 (lo 1, hi 26, width g80a2d = 5), 27-52 (lo 27, hi 52,
 * width 5; at phase 52 also le32 g80a28 = 0, g80a9e = 5), 63-82 (lo 63, hi 82, width 10, g80a9e = 5); other
 * phases: lo = hi = 0 and table pointer 0. Phase 1 also sets 0xf01808 = 0xff (as effect_request0_start).
 * Phase 1-52 (fade in): needs g800e4 bit 1 and lo <= phase <= hi (unsigned); for each LED with
 * d = phase - lo - tbl[i] >= 0 (signed): for k < width: if d >= width: led_set_81a_if_mode(0, row, col, 0,
 * 0, 0) (repeated width times), else if d == k: colour = (g80a9d, g80a9c, g80a9b) * 0x19e80[k] / 255.
 * Phase 53-90 (fade out, reached only for 63-82): same test, d > width skips, d == k uses
 * 0x19e80[width - 1 - k]; no off call. Phase 0 and >= 91 draw nothing.
 * End: phase 0x61 with g80a3d != 0 -> g8012e = 0xff, g80a13 = 0, g8012f = 1; phase 0x61 with g80a3d == 0
 * stays; else g80a13 + 1.
 * The inventory body ends at 0xd67f; the listing continues to 0xd740 (fade-out loop and the end), which the
 * src/17 seeds 0xd680 and 0xd70a point into. No reference found. DONE */
void light_wave_81f10(u8 slot, u8 phase)
{
	const u8 *tbl;                               /* r6 */
	u32 hi, lo;                                  /* r0, r9 */
	g80a13 = phase;
	if ((u32)(phase - 1) < 0x1a) {
		g80a2d = 5; tbl = (const u8 *)0x19e80; hi = 0x1a; lo = 1;
	} else if ((u32)(phase - 27) < 0x1a) {
		g80a2d = 5;
		if (g80a13 == 0x34) { le32_store(&g80a28, 0); g80a9e = 5; }
		tbl = (const u8 *)0x19e80; hi = 0x34; lo = 0x1b;
	} else if ((u32)(phase - 63) < 0x14) {
		g80a2d = 10; g80a9e = 5; tbl = (const u8 *)0x19e80; hi = 0x52; lo = 0x3f;
	} else {
		tbl = 0; hi = 0; lo = 0;
	}
	u8 ph = g80a13;
	if (ph < 0x35) {
		if (ph < 2) {
			if (ph != 1) goto advance;
			REG8(0xf01808) = 0xff;
		}
		if (!(g800e4 & 2) || ph < lo || hi < ph) goto advance;
		for (u8 i = 0; ; ) {
			g80a35 = i >> 3; g80a34 = i & 7;
			u8 start = *tbl++;
			if ((s32)(g80a13 - lo) >= (s32)start) {
				for (u8 k = 0; k < g80a2d; k++) {
					s32 d = g80a13 - lo - tbl[-1];
					if (!(d < (s32)g80a2d))
						led_set_81a_if_mode(0, g80a35, g80a34, 0, 0, 0);       /* 0x17bf4 */
					else if (d == k) {
						u8 f = ((const u8 *)0x19e80)[k];
						led_set_81a_if_mode(0, g80a35, g80a34, (u8)((s32)(g80a9d * f) / 255),
						                    (u8)((s32)(g80a9c * f) / 255), (u8)((s32)(g80a9b * f) / 255));
					}
				}
			}
			i++;
			if (i == 0xa8) break;
		}
	} else if (ph < 0x5b) {
		if (!(g800e4 & 2) || ph < lo || hi < ph) goto advance;
		for (u8 i = 0; ; ) {                     /* 0xd666 */
			g80a35 = i >> 3; g80a34 = i & 7;
			u8 start = *tbl++;
			if ((s32)(g80a13 - lo) >= (s32)start) {
				for (u8 k = 0; k < g80a2d; k++) {
					s32 d = g80a13 - lo - tbl[-1];
					if ((s32)g80a2d < d || d != k)
						continue;
					u8 f = ((const u8 *)0x19e80)[g80a2d - k - 1];
					led_set_81a_if_mode(0, g80a35, g80a34, (u8)((s32)(g80a9d * f) / 255),
					                    (u8)((s32)(g80a9c * f) / 255), (u8)((s32)(g80a9b * f) / 255));
				}
			}
			i++;
			if (i == 0xa8) break;
		}
	}
advance:                                         /* 0xd702 */
	if (g80a13 == 0x61) {
		if (g80a3d) {
			g8012e = 0xff;
			g80a13 = 0;
			g8012f = 1;
		}
	} else {
		g80a13++;
	}
	(&g81f10)[slot] = g80a13;
}

/* 0xda2c single fade-in wave for phase 1-37 using 0x19ea0. With g800e4 bit 6: side colour
 * light_colour_slot(0xff, (g80a9b, g80a9c, g80a9d) * 0x19ea0[phase] / 255). With g800e4 bit 7: for each
 * LED with phase >= tbl[i] (unsigned, tbl = 0x19ea0 running), g80a2d = 0x11 and for k < 0x11: when
 * phase - tbl[i] == k, led_set_81a_if_mode(1, row, col, (g80a9d, g80a9c, g80a9b) * 0x19ea0[k] / 255).
 * Phase 0 or > 37 draws nothing. Phase >= 37 then ends the effect: light_colour_slot(0xff, 0, 0, 0),
 * 0xf01808 = 0, light_fill_81a(0, 0, 0), g80a9e = 5, le32 g80a28 = 0, 0x879c (ret5), g80a13 = 0,
 * g80112 = 1 (power-off request, src/09 effect2_step); else g80a13 + 1. Then 0x81f10[slot] = g80a13.
 * No reference found. DONE */
void light_fade_81f10(u8 slot, u8 phase)
{
	g80a13 = phase;
	if (!((u32)(phase - 1) > 0x24)) {
		if (g800e4 & 0x40) {
			u8 f = ((const u8 *)0x19ea0)[phase];
			light_colour_slot(0xff, (u8)((s32)(g80a9b * f) / 255), (u8)((s32)(g80a9c * f) / 255),
			                  (u8)((s32)(f * g80a9d) / 255));                         /* 0x16b14 */
		}
		if ((s8)g800e4 < 0) {
			const u8 *tbl = (const u8 *)0x19ea0;
			for (u8 i = 0; ; ) {
				g80a35 = i >> 3; g80a34 = i & 7;
				u8 start = *tbl++;
				if (!(g80a13 < start)) {
					g80a2d = 0x11;
					for (u8 k = 0; k < g80a2d; k++) {
						if ((u32)(g80a13 - tbl[-1]) != k)
							continue;
						u8 f = ((const u8 *)0x19ea0)[k];
						led_set_81a_if_mode(1, g80a35, g80a34, (u8)((s32)(g80a9d * f) / 255),
						                    (u8)((s32)(g80a9c * f) / 255), (u8)((s32)(f * g80a9b) / 255));
					}
				}
				i++;
				if (i == 0xa8) break;
			}
		}
	}
	if (g80a13 >= 0x25) {
		light_colour_slot(0xff, 0, 0, 0);
		REG8(0xf01808) = 0;
		light_fill_81a(0, 0, 0);                 /* 0x16ac6 */
		g80a9e = 5;
		le32_store(&g80a28, 0);
		empty_879c();                            /* 0x879c, ret5 */
		g80a13 = 0;
		g80112 = 1;
	} else {
		g80a13++;
	}
	(&g81f10)[slot] = g80a13;
}
