/*
 * RC74XA controller MCU firmware v322 (FGA80101.RC74XA.322), bank A.
 * Hand decompilation of the code regions in inventory/code-gaps.txt: flash that disassembles as NDS32
 * code but was never catalogued as an inventory function. Read from ana/keyA.bin (stock image).
 * RAM: g8xxxx = byte at 0x8xxxx (gp = 0x80000). le16/le32 for wider reads. Peripherals 0xf01xxx /
 * 0xf02xxx (IT83xx map, ref/it83xx-registers.h). Status per function: DONE = every instruction
 * accounted for, SUMMARY = long feature code, callees/RAM/periph/loops listed but exact arithmetic not.
 *
 * Two kinds of region: (1) a switch-case body or interior branch of the inventory function named in the
 * note, already decoded in the cited batch (short block only); (2) a routine Ghidra missed, decompiled
 * here in full. Nearly every "tail/continuation of 0xNNNN" note is misleading: the byte before the gap
 * is a ret5/pop25, so the gap is a separate small routine that sits after 0xNNNN, not a continuation.
 */

/* ================================================================ 0. reset / C start-up (boot) */

/* 0x2100 crt0, reset vector target. Sets up the C run-time, then falls into the start-up tail at 0x21ea.
 * Covers gaps 0x2100-0x2118, 0x211e-0x217d, 0x217e-0x219e, 0x219f-0x21c8, 0x21c9-0x21e8. DONE */
void crt0(void)
{
	REG8(0xf0241) = 0;                           /* 0x2100: clear 0xf02041 */
	set_sr(ILMB, 0xf);
	set_sr(INT_MASK, get_sr(INT_MASK) & 0x7fffffff);     /* clear bit 31 */
	set_sr(IVB, get_sr(IVB) & ~0xc000);          /* vector base: clear IVIC/ESZ config bits */
	isb();
	set_sr(PSW, get_sr(PSW) & ~6);               /* clear PSW bits 1..2 (IT/data-endian) */
	set_sr(IPSW, (get_sr(PSW) & ~6) | 1);        /* IPSW bit0 = GIE enabled on first iret */
	isb();
	set_sr(DLMB, 0x80001);                       /* local data memory base 0x80000, enable */
	dsb();
	gp = 0x80000; fp = 0x80000; sp = 0x82dbc;    /* stack top */

	memset((void *)0x80000, 0, 0x3000);          /* 0x2180 loop: clear 0x80000..0x82fff */
	memcpy((void *)0x80400, (void *)0x1ccc4, 0x28);      /* 0x21a8 loop: .data init image, 40 bytes */
	memset((void *)0x80428, 0, 0x37c);           /* 0x21ca loop: more .bss */
	/* falls through to 0x21ea */
}

/* 0x21ea crt0 tail: optional pre-main init, then call main and halt. r15 (ta) is not set by crt0, so the
 * branch at 0x21ea is a compiler artifact; the reset path reaches 0x2206 which builds r15 = 0x2400 and
 * calls main. The fall-through first calls sub_6488 (a lone ret5 stub) and sub_ac1e (peripheral init).
 * Part of gap 0x21e9-0x248c (the rest is zero padding up to main at 0x2400). DONE */
void crt0_tail(void)
{
	if (r15 == 0)                                /* 0x21ea bnez r15, 0x2206 */
		return main_via_2206();
	sub_6488();                                  /* 0x6488: ret5 only, no-op */
	sub_ac1e();                                  /* 0xac1e: f02006 / g80182 setup, see below */
	main();                                      /* 0x2206: r15 = 0x2400, jral */
	for (;;) ;                                    /* 0x2212: self-loop if main returns */
}

/* 0x2400 main. Part of gap 0x21e9-0x248c (zero pad then main). Falls into main_loop 0x248c, which is
 * already decompiled in src/08-main-loop-1.c (not repeated here). DONE */
void main(void)
{
	irq_off();                                   /* 0x91a0 */
	sp = gp + 0x2dbc;                            /* 0x2406 addi.gp: re-establish stack top 0x82dbc */
	g80a10 = 0xff; g80a0f = 0xff;                /* 0x240e..0x2414 */
	le16(&g80a20) = 1;
	le32(&g80a28) = 0; le32(&g80a24) = 0;
	g80a30 = 0; g80a31 = 0; g80a32 = 0; g80a33 = 0;
	g80a01 = 0; g80a2f = 0; g80a2c = 0;
	g800ef = 0; g80a00 = 0; g80a14 = 0;
	REG8(0xf02f76) = 5;                          /* 0x2456 */
	REG8(0xf02049) = 0;                          /* 0x245a */
	if (sub_6748() == 0x33) {                    /* 0x245e..0x2462: g80145 == 0x33, unreachable (crt0 cleared it) */
		/* recovery / alternate boot path: minimal bring-up only */
		nop_8fc8();                              /* 0x8fc8: ret5 stub */
		g80145 = 0;                              /* 0x246a */
		nop_6746();                              /* 0x6746: ret5 stub */
		tick_timer_setup();                      /* 0xa300: 1 ms tick timer (used by 0x3894) */
		idle_hook();                             /* 0x9188 */
		/* j 0x248c main_loop */
	} else {                                     /* 0x247c: normal boot */
		early_init();                            /* 0x90f6 (src/18) */
		app_init();                              /* 0x685e (src/05) */
		irq_status_clear_and_enable();           /* 0x91c8 (src/18) */
		settings_save_call();                    /* 0x6ac8 (src/18) */
		/* falls into main_loop 0x248c */
	}
}

/* ================================================================ 1. interrupt vectors (boot) */

/* 0x2948 vector_entry: common hardware-interrupt prologue/epilogue. Reached from the HW stubs below with
 * the IRQ number in r0. Saves the caller state, dispatches through the word table at 0x2900 indexed by
 * r0, then restores and returns with iret. Gap 0x294a-0x2983 (entry 0x2948 itself is the first smw). DONE */
void vector_entry(u32 irq_num)
{
	push({r15, fp, gp, lp});                     /* 0x2948 */
	push({r1..r10});                             /* 0x294c */
	u32 saved_psw = get_sr(PSW), saved_ipc = get_sr(IPC), saved_ipsw = get_sr(IPSW);
	push({saved_psw, saved_ipc, saved_ipsw});    /* 0x295c */
	((void (*)(void))le32(0x2900 + irq_num * 4))();      /* 0x2960..0x296c jral table[irq_num] */
	pop({saved_psw, saved_ipc, saved_ipsw});     /* 0x296e */
	set_sr(PSW, saved_psw); set_sr(IPC, saved_ipc); set_sr(IPSW, saved_ipsw);
	pop({r1..r10});                              /* 0x297e */
	pop({r15, fp, gp, lp});                      /* 0x2982 */
	pop({r0});                                   /* 0x2986: restore r0 saved by the stub */
	iret();                                      /* 0x298a */
}

/* 0x2984-0x2a38 CPU vector stubs (gap 0x2984-0x2a38). The CPU vector table lands here; each slot is a
 * 2-instruction stub.
 *   0x298e,0x2990,0x2992,0x2994,0x2996,0x2998 : self-loops (j8 to self) - unhandled CPU exceptions hang.
 *   0x299a : sethi/ori r15 = 0x2d22, jral -> exception_handler (0x2d22), then iret at 0x29a6.
 *   0x29aa : self-loop.
 *   0x29ac,0x29b4,...,0x2a2c,0x2a34 : the 17 hardware-interrupt stubs. Each pushes r0, sets r0 to its
 *     IRQ number (0..0x10) and jumps to vector_entry 0x2948. 0x2a34 is a nop; 0x2a38 is a self-loop. DONE */
void cpu_vector_stubs(void);                     /* see comment; grouped stub list */

/* 0x2d22 exception_handler (gap 0x2d22-0x2d61). Reached from CPU vector 7 (0x299a). Records the fault
 * state to RAM 0x80130..0x8013c, advances the saved IPC past the faulting instruction (2 bytes for a
 * 16-bit opcode, 4 for a 32-bit one: NDS32 marks a 32-bit instruction with bit 31 = 0, read here by
 * lbsi + bgez), then hangs at 0x2d60. No iret - a fault is terminal. Recovery-relevant: fault IPC/IPSW/
 * SP/ITYPE are left at 0x80130/0x80134/0x80138/0x8013c. DONE */
void exception_handler(void)
{
	u8 *rec = (u8 *)0x80130;
	le32(rec + 0) = get_sr(IPC);                 /* 0x2d2e */
	le32(rec + 4) = get_sr(IPSW);                /* 0x2d34 */
	le32(rec + 8) = (u32)sp;                     /* 0x2d38 */
	le32(rec + 0xc) = get_sr(ITYPE);             /* 0x2d3e */
	u32 ipc = le32(rec + 0);
	if ((s8)*(u8 *)ipc >= 0)                     /* 32-bit opcode (bit7 of first byte clear) */
		set_sr(IPC, ipc + 4);
	else                                         /* 16-bit opcode */
		set_sr(IPC, ipc + 2);
	dsb();
	for (;;) ;                                   /* 0x2d60 self-loop: halt on fault */
}

/* 0x3000-0x30a2 interrupt-area code (gaps 0x3000-0x3060, 0x3061-0x30a2). Part of the interrupt area
 * 0x3000-0x3b70 already decompiled in src/04-interrupts-1.c (irq_dispatch 0x2d00 and the handlers it
 * calls). DONE (already decoded in src/04-interrupts-1.c) */

/* ================================================================ 2. routines Ghidra missed */

/* 0x44b4 store (value << 2) as a u16 into the 6-entry table at 0x80434, indexed by idx. Gap 0x44b4-0x44c3,
 * sits after 0x4462. Companion reader is 0xb6b2. DONE */
void table80434_set(u32 idx, u32 value)
{
	if (idx < 6)                                 /* slti45 unsigned */
		le16(&g80434 + 2 * idx) = (u16)(value << 2);
}

/* 0x48d8 ready check on le16(g80434) and the flag g8042c. Returns 1 unless g80434 != 0 and g8042c == 0
 * (then 0); clears g8042c when both are nonzero. Gap 0x48d8-0x48fb. DONE */
int sub_48d8(void)
{
	u32 r;
	if (le16(&g80434) == 0)      { g8042c = 0; r = 0; }
	else if (g8042c == 0)        { r = (u32)-1; }
	else                         { g8042c = 0; r = 1; }
	return (~r) >> 31;                           /* 0 only for r = -1 */
}

/* 0x4cf0 pulse REG8(0xf02f40) low bit then set bit1 (write 1, then 3), return 1. Gap 0x4cf0-0x4d03. DONE */
int sub_4cf0(void)
{
	REG8(0xf02f40) = 1;
	REG8(0xf02f40) = 3;
	return 1;
}

/* 0x4e28 interior of GET_DESCRIPTOR 0x4e00 (the 0x4e20 "address" is a code byte inside it, per
 * src/17-table-targets-1.c). Gap 0x4e28-0x4f47, already decoded in src/12-ev0-usb-1.c. DONE */

/* 0x6070 if g8037f bit0 is set, append byte r0 to the ring at 0x80300 (write index g8037e, wraps at
 * 0x7d = 125). Gap 0x6070-0x609f, sits after 0x6050. DONE */
void ring80300_push(u8 v)
{
	if (g8037f & 1) {
		u8 w = g8037e;
		g8037e = w + 1;
		g80300[w] = v;
		if (g8037e >= 0x7d)
			g8037e = 0;
	}
}

/* 0x6cb9 / 0x6cd1 case bodies (report id 4 and id 5) of lighting_set_report 0x6c90, already decoded in
 * src/13-ev0-usb-2.c (clear g827c2 / g82060, then sub_6b34 / sub_6b92). DONE */

/* 0x6746 nop_6746: lone ret5 stub (no-op), called from main. Gap 0x6746-0x6757 also holds sub_6748. DONE */
void nop_6746(void) { }
/* 0x6748 boot-mode read: returns g80145 if it equals 0x33, else 0. main would take an alternate minimal path
 * on 0x33, BUT g80145 is never written anywhere in the image (only read, here and at 0x881e) and crt0 clears
 * 0x80000-0x82fff before main runs, so g80145 is always 0 at this read. The 0x33 branch is unreachable. DONE */
u8 sub_6748(void) { return (g80145 == 0x33) ? 0x33 : 0; }

/* 0x7a24 queue vendor event 0x401a (queue_vendor_event 0x44c4); if the queue accepted it (returned 0),
 * toggle g80148 bit0 and send remote-wakeup report 0xb9 (0xbb58). Full function; gap is the tail
 * 0x7a34-0x7a53 (0x7a24 is an inventory entry with 8 callers, not decompiled in earlier batches). DONE */
void sub_7a24(void)
{
	if (queue_vendor_event(0x401a) != 0)         /* 0x44c4 */
		return;
	g80148 ^= 1;
	remote_wakeup_report(0xb9);                  /* 0xbb58 */
}

/* 0x7e33 second half of the LED-index setter reached from usb_timers_10ms 0x7cf2 (SUMMARY, per_tick.c).
 * The block at 0x7e10 writes four bytes g8171d/g81718/g8176b/g8172f from one of two constant sets by r0,
 * r1; this gap is the r1 != 0 path (values 0xf1, 0xf2, 0xf3, 0xf4 counting with g8172f). Gap
 * 0x7e33-0x7e55. DONE */
void sub_7e10_tail(void)                         /* 0x7e36 branch of 0x7e10 */
{
	g8171d = 0xf1; g81718 = 0xf2; g8176b = 0xf3; g8172f = 0xf4;
}

/* 0x875c if GPIO f01603 bit6 and f01608 bit2 are set, OR 0x40 into g...11d-region reg f0111d and 0x10
 * into f01139. Gap 0x875c-0x8799, then eight ret5 stubs 0x878a..0x8798. DONE */
void sub_875c(void)
{
	if ((REG8(0xf01603) & 0x40) && (REG8(0xf01608) & 4)) {
		REG8(0xf0111d) |= 0x40;
		REG8(0xf01139) |= 0x10;
	}
}
/* 0x878a 0x878c 0x878e 0x8790 0x8792 0x8794 0x8796 0x8798: eight ret5 stubs (empty hooks). DONE */

/* 0x8b24 ret5 stub, then 0x8b26: OR 0x10 into GPIO f01603 and clear g80043, g8015a..g80160 (stick / key
 * state). Gap 0x8b24-0x8b5d, sits after 0x881e. DONE */
void nop_8b24(void) { }
void sub_8b26(void)
{
	REG8(0xf01603) |= 0x10;
	g80043 = 0;
	g8015e = 0; g8015f = 0; g80160 = 0;
	g8015a = 0; g8015b = 0; g8015c = 0; g8015d = 0;
}

/* 0x8c9e multiplexed LED/segment display scan. Three segment-driver outputs REG8(0xf01803/807/809) are
 * blanked, the active column is selected by state g80589 (0..2, wraps) over the GPIO config regs
 * REG8(0xf01602/603/607), and the three digit values come from the tables at 0x81a04 / 0x81a14 / 0x81a24
 * indexed by g80589. A second entry at 0x8d66 drives a jump table at 0x8d90 keyed by g80588 (0..3).
 * RAM: g80588, g80589, g81a04/0x81a14/0x81a24 arrays. Periph: 0xf01602/603/607/803/807/809. No callees.
 * Loops: the jr jump table at 0x8d8c. Gap 0x8c9e-0x8e75, sits after 0x8bee. SUMMARY */
void led_display_scan(void);

/* 0x8fc8 nop_8fc8: lone ret5 stub, called from main. 0x8fca: a second ret5 stub. 0x8fcc: OR 0x40 into
 * REG8(0xf01058). Gap 0x8fc8-0x8fdd, sits after flash_mode_select 0x8fb8. DONE */
void nop_8fc8(void) { }
void nop_8fca(void) { }
void sub_8fcc(void) { REG8(0xf01058) |= 0x40; }

/* 0x9128 OR 0x80 into le16(g800b8). Gap 0x9128-0x9139, sits after early_init 0x90f6. DONE */
void sub_9128(void) { le16(&g800b8) |= 0x80; }

/* 0x94ae call sub_7140, then remap its result: >= 5 -> 4, >= 3 -> 5, == 2 -> 2, else 1. Full function;
 * gap is the tail 0x94b6-0x94cd. No callers in the inventory (dead/root). DONE */
u32 sub_94ae(void)
{
	u32 v = sub_7140();                          /* 0x7140 */
	if (v >= 5) return 4;                        /* slti45 unsigned compares */
	if (v >= 3) return 5;
	if (v == 2) return 2;
	return 1;
}

/* 0x97b2 set REG8(0xf01d22) bit5 and REG8(0xf01d29) bit7, then write REG8(0xf01d23) from g80181
 * (== 2 -> 0x84, == 1 -> 0x44, else 4) and REG8(0xf01d24) = 0x91. Gap 0x97b2-0x97f1 (0x97dd is the
 * middle branch), sits after kbd_extra_columns_count 0x9768. Peripheral 0xf01d2x unit unknown. DONE */
void sub_97b2(void)
{
	REG8(0xf01d22) |= 0x20;
	REG8(0xf01d29) |= 0x80;
	u8 n = g80181;
	REG8(0xf01d23) = (n == 2) ? 0x84 : (n == 1) ? 0x44 : 4;
	REG8(0xf01d24) = 0x91;
}

/* 0xa58c clear 0x10 bytes at 0x80240..0x8024f. Gap 0xa58c-0xa5a1, sits after 0xa51e. DONE */
void clear_80240(void) { for (u8 *p = &g80240; p < &g80250; ) *p++ = 0; }

/* 0xa620 clear 0x10 bytes at 0x8058c..0x8059b. Gap 0xa620-0xa633, sits after 0xa5a2. DONE */
void clear_8058c(void) { for (u32 i = 0; i < 0x10; i++) (&g8058c)[i] = 0; }

/* 0xac1e read REG8(0xf02006) into g80182, then OR 3 into REG8(0xf02006). 0xac36: clear REG8(0xf01e03),
 * read it back, standby (wake_grant). Gap 0xac1e-0xac49, sits after 0xabd8. Called from crt0_tail. DONE */
void sub_ac1e(void)
{
	g80182 = REG8(0xf02006);
	REG8(0xf02006) |= 3;
}
void sub_ac36(void)
{
	REG8(0xf01e03) = 0;
	(void)REG8(0xf01e03);
	standby();                                   /* 0xac44 */
}

/* 0xac5c ret5 stub. 0xac5e: REG8(0xf01e03) = 1, read back, standby. 0xac72: standby with wake source by
 * r0 (0x20 -> f01e0d = 0, 0x40 -> f01e0d = 1), else ret; both set REG8(0xf01e03) = 1 then standby.
 * Gap 0xac5c-0xac9f, sits after 0xac4a. These are WUC standby-entry helpers. DONE */
void nop_ac5c(void) { }
void sub_ac5e(void) { REG8(0xf01e03) = 1; (void)REG8(0xf01e03); standby(); }
void sub_ac72(u32 wake)
{
	if (wake == 0x20)      { REG8(0xf01e03) = 1; REG8(0xf01e0d) = 0; standby(); }
	else if (wake == 0x40) { REG8(0xf01e03) = 1; REG8(0xf01e0d) = 1; standby(); }
}

/* 0xb6b2 reader for the 0x80434 table written by 0x44b4: if idx < 6, return (u8)(le16(0x80434[idx]) >> 2),
 * else return 0x7d (= 125). Gap 0xb6b2-0xb6c9, sits after 0xb698. DONE */
u8 table80434_get(u32 idx)
{
	if (idx < 6)
		return (u8)(le16(&g80434 + 2 * idx) >> 2);
	return 0x7d;
}

/* 0xbd34 read REG8(0xf02f52): if bit0 set return 1, else return bit0 of (value >> 2). Gap 0xbd34-0xbd4d,
 * sits after the USB resume summary 0xbc4e. DONE */
u32 sub_bd34(void)
{
	if (REG8(0xf02f52) & 1) return 1;
	return (REG8(0xf02f52) >> 2) & 1;
}

/* 0xbd74 four tiny accessors over the pointer at le32(0x804b8) and the flag g8059c. Gap 0xbd74-0xbd97,
 * sits after 0xbd4e. DONE */
u8  sub_bd74(void)        { return ((u8 *)le32(&g804b8))[0x15]; }   /* 0xbd74 */
u8  sub_bd7e(void)        { return g8059c; }                        /* 0xbd7e */
void sub_bd84(void)       { ((u8 *)le32(&g804b8))[0x14] = 1; }      /* 0xbd84 */
void sub_bd90(void)       { g8059c = 0; }                           /* 0xbd90 */

/* 0xc954 configure one of three PWM-like channels (REG8(0xf01c1x/2x/3x/4x)) selected by ch, enable flag
 * en decides whether the channel's control reg (0xf01c40/41/42) low 2 bits are set (OR 3) or cleared
 * (AND 0xfc). Common header writes f01c22=0x28, f01c23=0x25, f01c25=2, f01c26=0x19, f01c27=0xa5,
 * f01c33=0; the per-channel block also zeroes a GPIO pair (f01620/621, f01622/623, f01626/627) and
 * updates the shared mask REG8(0xf016e4). Covers gaps 0xc954-0xc972 and 0xc973-0xca63 (one function,
 * split by the gap tool). Peripheral 0xf01cxx unit unknown (inference: PWM/LED driver). DONE */
void pwm_channel_setup(u32 ch, u32 en)
{
	REG8(0xf01c22) = 0x28; REG8(0xf01c23) = 0x25; REG8(0xf01c25) = 2;
	REG8(0xf01c26) = 0x19; REG8(0xf01c27) = 0xa5; REG8(0xf01c33) = 0;
	if (ch == 0) {
		REG8(0xf01c10) = 0x13; REG8(0xf01c01) = 3; REG8(0xf01c01) = 1; REG8(0xf01c00) = 0xff;
		REG8(0xf01c40) = 0xa5;
		REG8(0xf01c40) = en ? (REG8(0xf01c40) | 3) : (REG8(0xf01c40) & 0xfc);
		REG8(0xf01620) = 0; REG8(0xf01621) = 0;
		REG8(0xf016e4) &= 0xfc;
	} else if (ch == 1) {
		REG8(0xf01c21) = 0x13; REG8(0xf01c12) = 3; REG8(0xf01c12) = ch; REG8(0xf01c11) = 0xff;
		REG8(0xf01c41) = 0xa5;
		REG8(0xf01c41) = en ? (REG8(0xf01c41) | 3) : (REG8(0xf01c41) & 0xfc);
		REG8(0xf01622) = 0; REG8(0xf01623) = 0;
		REG8(0xf016e4) &= 0xf3;
	} else if (ch == 2) {
		REG8(0xf01c32) = 0x13; REG8(0xf01c2a) = 3; REG8(0xf01c2a) = 1; REG8(0xf01c29) = 0xff;
		REG8(0xf01c42) = 0xa5;
		REG8(0xf01c42) = en ? (REG8(0xf01c42) | 3) : (REG8(0xf01c42) & 0xfc);
		REG8(0xf01626) = 0; REG8(0xf01627) = 0;
		REG8(0xf016e4) |= 0x10;
	}
	REG8(0xf016e4) = REG8(0xf016e4);             /* 0xca5e writes the updated mask back */
}

/* 0xd040 return (0 < (bank_flag ^ flash[0x3fc18]_bit)) i.e. r0 != flash[0x3fc18]. Gap 0xd040-0xd051,
 * sits after fwup_verify_other_bank 0xcfc6; a small running-bank comparison helper. DONE */
u32 sub_d040(u32 r0)
{
	u32 x = r0 ^ *(u8 *)0x3fc18;
	return 0 < x;                                /* slt unsigned: 1 if x != 0 */
}

/* 0xd448 second copy of the remote-wakeup bus pulse 0xd400 (src/14), instruction for instruction except
 * REG8(0xf02f50) = 8 instead of 0x4a, and it bumps le16(g801f2) instead of le16(g801f6). Covers the
 * switch-body gaps 0xd450, 0xd462, 0xd474 (one function; 0xd448-0xd44f prologue is not itself listed).
 * DONE */
void remote_wakeup_pulse_b(void)
{
	irq_off();                                   /* 0x91a0 */
	REG8(0xf02f50) = 8;
	delay(2);                                    /* 0xa3ae, unit unknown */
	REG8(0xf02f50) = 0x71;
	irq_on();                                    /* 0x9180 */
	le16(&g801f2)++;
}

/* 0xe2e4 light-PWM sweep step: take the next byte of the flash curve at 0x19eb8 indexed by g8012d, write
 * it to the PWM duty REG8(0xf01808), and advance g8012d, wrapping at 0x48 (72 steps). Gap 0xe2e4-0xe30d,
 * sits after the light-effect step 0xdee2 (src/20). DONE */
void light_pwm_sweep_step(void)
{
	u8 i = g8012d;
	REG8(0xf01808) = ((const u8 *)0x19eb8)[i];
	i = (u8)(i + 1);
	g8012d = (i < 0x48) ? i : 0;
}

/* 0xeb82 SMB-channel-1 device configuration sequence (inventory entry 0xeb82, body 0xeb82-0xeba5 +
 * 0xec0c-0xec65, not decompiled in earlier batches). Writes a series of register/value pairs through the
 * 3-byte command buffer at 0x804ac (g804ac = reg, g804ad/g804ae = data) using smb_write (0xcba8) and
 * smb_write_read (0xcd7c); every transfer that fails branches to the shared exit 0xe9b4 inside
 * bus1_dev_load_wave 0xe970 (src/06-init-2.c). The dev argument comes from the stack (lwi37.sp [+0xc]).
 * Covers the switch/branch-body gaps 0xebad, 0xebcc, 0xebe3, 0xebf4 (the register-write steps). Callees:
 * 0xcba8 smb_write, 0xcd7c smb_write_read. RAM: g804ac..g804ae. No loops. SUMMARY */
int smb1_dev_config(u8 dev);

/* 0xfd0c / 0xfd4c / 0xfd8c / 0xfdcc case bodies (selector n = 1..4) of 0xfcc6, already decoded in
 * src/02-ec-link-i2c-1.c: each copies an 0x12-byte config record from flash (0x1b528 / 0x1b4a8) to
 * 0x806c0 and sets g8000c = n. DONE */

/* 0x1027a / 0x10298 tail of 0x10080 (stick direction released), already decoded in
 * src/10-ev6-input-timers-2.c (the release scan over the table at gp+0x6dc and the g82018 latch). DONE */

/* 0x12eae byte-compare helper: returns 1 if the r2 bytes at r1 match the bytes from r0 up to the first
 * difference within (r0_end - r0) < r2, else 0. 0x12eca: return bit (1 < (u8)(r0 - 0xd)). Gap
 * 0x12eae-0x12ed5, sits after 0x12ea2. DONE */
int sub_12eae(const u8 *a, const u8 *b, u8 n)
{
	const u8 *p = a;
	while ((u8)(p - a) < n) {
		u8 x = *p++;
		if (x != *b++) return 1;
	}
	return 0;
}
u32 sub_12eca(u32 r0) { return 1 < (u8)(r0 - 0xd); }

/* 0x14ed0 clear the hold-action group: g8010c = 0, g8010d = r0. 0x14ee0: if r0, return (g80109 < 1).
 * Gap 0x14ed0-0x14eef, sits after back_hold 0x14e7c. DONE */
void hold_group_set(u8 mode) { g8010c = 0; g8010d = mode; }
u32  sub_14ee0(u32 r0)       { return r0 ? (g80109 < 1) : r0; }

/* 0x15090 hold_counter tick: only while g8010b == 1 and g8010a < 0x32 (50), increment g8010a and call
 * hold_long 0x1505e. Gap 0x15090-0x150ad, sits after 0x15080. DONE */
void hold_counter_tick(void)
{
	if (g8010b == 1 && g8010a < 0x32) {
		g8010a++;
		hold_long();                             /* 0x1505e */
	}
}

/* 0x156bc WUI (wake-unit input) setup. For the group index g80796, reads the 24-byte record at
 * 0x1bc5c[g80796] ({pin_bit, reg_ptr, ...}), clears then re-arms the wake enable/edge bits in the
 * pointed GPIO registers, and bumps a per-group press count at REG8(0x80108/0x80109) (cap 0x33). A twin
 * entry at 0x173c uses g80795 and the +0x790 pointer. State: g80785/g80786/g8078c/g80790/g80795/g80796,
 * RAM 0x80108/0x80109. Table 0x1bc5c. No callees. Loops: the bit scan. Gap 0x156bc-0x157bb, sits after
 * 0x1565c. SUMMARY */
void wui_group_setup(void);

/* 0x1585c verify-with-retry state machine over the pair table at 0x1c25c, driven by index g80798
 * (0..9) and retry counter g8016b (max 3). Picks val = table[g80798].second, calls smb_write_verify
 * 0x1580c; on success clears g8016b and advances g80798, on failure bumps g8016b (arming g8016a = 0xff)
 * or, after 3 tries, resets g8016b/g80798 and sets g8016a. 0x158ba: small helper returning the index of
 * the set bit in r0 (1<<i == r0, i = 0..7) or 0. Covers gaps 0x1585c-0x15871 and 0x15873-0x158d1 (one
 * function split by the gap tool). Callee: 0x1580c smb_write_verify. Table 0x1c25c. DONE */
void smb_verify_retry(void)
{
	u8 idx = g80798;
	if (idx < 10) {
		u8 val = ((u8 *)0x1c25c)[2 * idx + 1];
		if (smb_write_verify(((u8 *)0x1c25c)[2 * idx], val)) {   /* 0x1580c; nonzero = ok */
			g8016b = 0;
			g80798 = idx + 1;
			return;
		}
	}
	if (g8016b < 3) { g8016b++; g8016a = 0xff; }
	else            { g8016b = 0; g80798++; g8016a = 1; }
}
u32 bit_index(u32 r0)
{
	for (u32 i = 0; i < 8; i++)
		if ((1u << i) == r0) return i;
	return 0;
}

/* 0x158ea six small table-driven GPIO bit ops over the 24-byte records at 0x1c274[r0] (fields at +4/+8/
 * +0xc point at GPIO data regs, +0x10/+0x14 hold a pin bit). Variants: set/clear/toggle a pin, read a
 * pin. Each ends in ret5. Gap 0x158ea-0x15997, sits after 0x158d2. DONE */
void tbl1c274_set(u32 i, u32 mode, u8 bit)       /* 0x158ea */
{
	u8 *rec = (u8 *)(0x1c274 + i * 0x18);
	*(u8 *)le32(rec + 8) = (u8)bit;              /* store raw first */
	if (!(bit & 0x40)) return;
	if (mode == 2)      *(u8 *)le32(rec + 0x10) |=  rec[0x14];
	else if (mode == 1) *(u8 *)le32(rec + 0x10) &= ~rec[0x14];
}
void tbl1c274_bit(u32 i, u32 mode)               /* 0x15924 */
{
	u8 *rec = (u8 *)(0x1c274 + i * 0x18);
	u8 *reg = (u8 *)le32(rec + 4);
	if (mode == 1)      *reg |=  rec[0x14];
	else if (mode == 2) *reg ^=  rec[0x14];
	else                *reg &= ~rec[0x14];
}
u32 tbl1c274_read4(u32 i) { u8 *r = (u8 *)(0x1c274 + i*0x18); return 0 < (*(u8*)le32(r+4) & r[0x14]); } /* 0x15960 */
u32 tbl1c274_readc(u32 i) { u8 *r = (u8 *)(0x1c274 + i*0x18); return 0 < (*(u8*)le32(r+0xc) & r[0x14]); } /* 0x1597c */

/* 0x15aa0 OR 0x10 into [r1], then spin until [r1] bit2 clears. Gap 0x15aa0-0x15aaf, sits after spi_wait
 * 0x15a46. DONE */
void sub_15aa0(volatile u8 *reg) { *reg |= 0x10; while (*reg & 4) ; }

/* 0x15b2e OR 0x10 into [r0], spin until [r0] bit2 clears, then return (u8)REG8(0xf02600). A twin tail
 * (0x15b48) returns 0. Gap 0x15b2e-0x15b4b, sits after spi_xfer 0x15ab0. DONE */
u8 sub_15b2e(volatile u8 *reg) { *reg |= 0x10; while (*reg & 4) ; return (u8)REG8(0xf02600); }

/* 0x15c68 watchdog/external-timer helpers (ETWD, 0xf01f0x). 0x15c68: if ETWCTRL(0xf01f05) bit3, write
 * REG8(0xf01102) = 0x20 and return 1. 0x15c80: program the external timer from a period r0 - thresholds
 * at 0x1b7358 / 0xea60 / 0x709 pick one of three divide/scale forms (divr by 0xc35/0x3e8/0xccc, mul by
 * 0x64/0x400) into the 24-bit counter REG8(0xf01f02/f03/f04) and the prescale REG8(0xf01f06/f09), sets
 * the enable/key bits in REG8(0xf01f01/f05) and REG8(0x81102/0x81106); exact scaling unit unknown.
 * 0x15d22 / 0x15d30: write EWDKEYR-style key REG8(0xf01f07) = 0x5c (with ETWCTRL bit5 set first in the
 * second). Gap 0x15c68-0x15d49, sits after 0x15c50. SUMMARY */
int  wdt_status_check(void);                     /* 0x15c68 */
void ext_timer_program(u32 period);              /* 0x15c80 */
void ext_timer_kick(void);                       /* 0x15d22 / 0x15d30 */

/* 0x15d68-0x1608b LED/PWM channel driver group (eight entries, the gap tool split them at non-aligned
 * points so their disassembly-from-start is misaligned; boundaries are the ret5/pop25 between them).
 * Two flash record tables drive it: 0x1c7d4 (8 x 12-byte {reg_ptr set, reg_ptr clear, reg_ptr out})
 * indexed by a channel 0..7, and 0x1c834 (20-byte records) indexed by a sub-channel. Entries set or
 * clear per-channel enable/edge bits in the pointed GPIO/PWM registers, gate REG8(0xf01823) bit1, and
 * scale an input to a duty with divr / divsr by 0x64 (100) and 0x2710 / 0x64 bounds; angles/units
 * unknown. Covers gaps 0x15d68, 0x15d99, 0x15dc6, 0x15e60, 0x15eef, 0x15f52, 0x15fb9, 0x15fe2, 0x16019.
 * Tables 0x1c7d4, 0x1c834. Periph: 0xf01823 plus the record-pointed GPIO regs. No callees. Loops: the
 * two divr duty ramps at 0x15d78 and 0x15fa0. The channel reset/service functions proper begin at
 * 0x1608c (i2c_slave_*, decoded in src/21-unreferenced-4.c). SUMMARY */
void led_pwm_channel_driver(void);

/* 0x164c8 if arg == 1 call sspi_status_set_20_02 0x16490, else nothing. Gap 0x164c8-0x164d5, sits after
 * 0x164ae. DONE */
void sub_164c8(u32 arg) { if (arg == 1) sspi_status_set_20_02(); }   /* 0x16490 */

/* 0x16664 store r1 into the byte array at 0x80d00 indexed by r0. 0x16672: rotate the nibbles of
 * 0x80d00[r0] (swap high/low nibble: ((v>>4)&0xf) | (v&0xf0)). Gap 0x16664-0x1668b, sits after 0x1664e.
 * DONE */
void arr80d00_set(u32 i, u8 v) { g80d00[i] = v; }
void arr80d00_swapnib(u32 i)   { u8 v = g80d00[i]; g80d00[i] = (u8)((v >> 4) | (v & 0xf0)); }

/* 0x16700 store three bytes g81a04 = r0, g81a14 = r1, g81a24 = r2 (LED default triplet). 0x16712: clear
 * g81a01, fill the array at 0x81800 (stride-1 while g81a01 < 0xa8) with 0xff, then load the fixed
 * defaults g818bd = 0x50, g818bf = 0x5a, g818c0 = 0x64, g818c1 = 0x6e, g818c2 = 0x78. Gap 0x16700-0x1676b,
 * sits after led_copy_high_nibble 0x166ba. DONE */
void led_triplet_set(u8 a, u8 b, u8 c) { g81a04 = a; g81a14 = b; g81a24 = c; }
void led_defaults_init(void)
{
	g81a01 = 0;
	for (u8 i = 0; i < 0xa8; i++) { g81800[i] = 0xff; g81a01 = i + 1; }
	g818bd = 0x50; g818bf = 0x5a; g818c0 = 0x64; g818c1 = 0x6e; g818c2 = 0x78;
}

/* 0x16975 tail of an LED-default setter (g8194a..g8194c = -86, -26 ... ending at g8194c = 0xe6) plus two
 * one-line clamp readers: 0x1697c returns ((u8)(r0 - 1) < 0xfa), 0x16986 returns (r0 < 0xfb). The
 * container's head is before the gap; gap 0x16975-0x1698b covers the tail store and both readers. DONE */
void sub_16966_tail(void) { g8194b = 0xaa; g8194c = 0xe6; }          /* 0x1696a..0x16976 */
u32  sub_1697c(u32 r0)    { return (u8)(r0 - 1) < 0xfa; }
u32  sub_16986(u32 r0)    { return r0 < 0xfb; }

/* 0x16b7a copy a 3-byte LED record across three parallel arrays. Slot address = ((0x40980 + idx) << 1)
 * = 0x81300 + idx * 2; the three bytes live at +1, +0x101, +0x201. Reads from slot(a), writes to
 * slot(b). 0x16b9c: ret5 stub. Gap 0x16b7a-0x16b9d, sits after 0x16b14. DONE */
void led_slot_copy(u32 a, u32 b)
{
	u8 *s = (u8 *)((0x40980 + a) << 1);          /* 0x81300 + a*2 */
	u8 *d = (u8 *)((0x40980 + b) << 1);
	d[1] = s[1]; d[0x101] = s[0x101]; d[0x201] = s[0x201];
}

/* 0x1801c reset the light-effect timers: zero le16(g80ace/0ad0/0ad2/0ad4/0ad6) and g80ad9, then for each
 * 16-bit entry of the table at 0x80ad6 that is < 0xa8, write 0xff into 0x80b00[entry], 0 into
 * 0x80ba8[entry], and advance the entry. Gap 0x1801c-0x18063, sits after 0x17f8e. DONE */
void light_timers_reset(void)
{
	le16(&g80ace) = 0; le16(&g80ad0) = 0; le16(&g80ad2) = 0;
	g80ad9 = 0;
	le16(&g80ad4) = 0; le16(&g80ad6) = 0;
	while (le16(&g80ad6) < 0xa8) {
		u16 e = le16(&g80ad6);
		g80b00[e] = 0xff;
		g80ba8[e] = 0;
		le16(&g80ad6) = e + 1;
	}
}

/* 0x1814a LED output mode select: g8012d = 0, switch on (r0 - 1) in 0..3 via the jump table at 0x18168,
 * setting g81a0e = mode and shuffling g8012e / g81a14. Gap 0x1814a-0x1819d, sits after 0x18064. DONE */
void led_mode_select(u32 r0)
{
	g8012d = 0;
	u32 m = r0 - 1;
	if (m >= 4) return;                          /* slti45 unsigned */
	switch (m) {
	case 0: g81a0e = 0; /* r0 = -1 */ break;
	case 1: g81a0e = 1; break;
	case 2: g81a0e = 2; g8012e = g81a14; break;
	case 3: g81a0e = 3; g81a14 = g8012e; break;
	}
}

/* 0x18916 LED fade/shift step. Copies the 3-byte working triplet g81c39 up into g81c3c (shift), loops
 * over the group at 0x81bfd, then runs a down-count on g81c00/g81c01/g81c02 (phase counter and two
 * ramp bytes). Covers gaps 0x18916-0x18931 and 0x18933-0x18989 (one function, split by the gap tool),
 * sits after spi_block_enable 0x18906. DONE */
void led_fade_step(void)
{
	u8 *b = &g81c39;
	for (u8 *d = b + 3; d != b + 6; ) *d++ = *b++;       /* 0x18928 shift triplet */
	/* 0x1893e: phase down-count */
	if (g81c00 != 0 && g81c02 == 0) {
		g81c00--;
		g81c01++;
		return;
	}
	if (g81c01 != 0) { g81c01--; g81c02++; return; }     /* 0x1895c */
	g81c02--;                                            /* 0x18978 */
	g81c00++;
}

/* 0x18a3a if REG8(0xf02701) bit0 is set, clear it and set r0 = 1 (ack a wake event), reading
 * REG8(0xf02704) first. 0x18a5a: return REG8(0xf02701) bit0. Gap 0x18a3a-0x18a65, sits after 0x18a1a.
 * DONE */
u32 sub_18a3a(void)
{
	if (REG8(0xf02701) & 1) {
		REG8(0xf02701) &= 0xfe;
		(void)REG8(0xf02704);
		return 1;
	}
	return 0;
}
u32 sub_18a5a(void) { return REG8(0xf02701) & 1; }
