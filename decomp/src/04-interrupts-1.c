/*
 * RC74XA controller MCU firmware v322 (FGA80101.RC74XA.322), bank A.
 * Hand decompilation of batch 04-interrupts-1: interrupt area 0x3000-0x3b70 and the routines it calls.
 * RAM: g8xxxx = byte at 0x8xxxx (gp = 0x80000). Peripherals 0xf01xxx / 0xf02xxx (IT83xx map).
 * Event flags: g800NN = 1 raises event NN (per_tick.c convention).
 * Status per function: DONE = every instruction accounted for.
 */

/* ---------------------------------------------------------------- dispatch and vector table */

/* Dispatcher 0x2d00 (reached from 0x2a3a, not in this batch) reads AIVCT 0xf01110 and calls
 * table[AIVCT - 0x10], then sub_3b72(). AIVCT = IRQ number + 0x10, so the word table at 0x3300
 * (240 little-endian words, 0x3300-0x36bf) is indexed by IRQ number.
 * INTC: ISR group n acknowledges by writing 1 to the bit, IER group n enables (it83xx-registers.h):
 * ISR0/IER0 0xf01100/0xf01104 (IRQ 0-7), ISR1/IER1 0xf01101/0xf01105 (8-15), ISR2/IER2 0xf01102/0xf01106
 * (16-23), ISR6 0xf0111c (48-55), ISR7 0xf01120 (56-63), ISR10/IER10 0xf0112c/0xf0112d (80-87),
 * ISR12 0xf01134 (96-103).
 * Source names in the IT83xx header do not match this chip (USB is IRQ 22 here, 23 there), so sources
 * are named after what the handler does.
 *
 * IRQ      handler  action
 * 0        0x36c0   empty
 * 1-2      0x3712   empty (default)
 * 3        0x3714   empty (calls 0x3ae2, empty)
 * 4        0x371c   EC I2C slave: mask, ack, raise event 3
 * 5        0x3742   I2C/SMBus host status: mask, ack, error flag g8201d
 * 6        0x375a   empty (calls 0x3b42, empty)
 * 7        0x3712   empty
 * 8        0x36c2   empty
 * 9        0x3762   EC request line: mask, ack, raise event 8 or 7, or answer at once
 * 10-15    0x3712   empty
 * 16       0x37de   empty (calls 0x3b48, empty)
 * 17-19    0x3712   empty
 * 20       0x37e6   ack, raise event 13
 * 21       0x37f8   mask only (calls 0x3b56, empty)
 * 22       0x3810   USB interrupt: 0x18f8e -> 0x59f4 (USB, see usb_service in per_tick.c)
 * 23       0x381c   empty (calls 0x3b5a, empty)
 * 24       0x3824   empty (calls 0x3b5c, empty)
 * 25       0x3712   empty
 * 26       0x382c   empty (calls 0x3b5e, empty)
 * 27-30    0x3712   empty
 * 31       0x3834   empty (calls 0x3b60, empty)
 * 32-47    0x36c4..0x36e2 (one per IRQ, step 2)  empty
 * 48       0x36e4   ack WUC 0xf01b06 bit 0 and ISR6 bit 0
 * 49       0x36f4   ack WUC 0xf01b06 bit 1 and ISR6 bit 1
 * 50-53    0x3704, 0x3706, 0x3708, 0x370a  empty
 * 54       0x37b6   USB remote wakeup flag (no ack)
 * 55       0x370c   empty
 * 56-63    0x383c, 0x3844, 0x384c, 0x3854, 0x385c, 0x3864, 0x386c, 0x3874  ack all of WUC 0xf01b07 and ISR7
 * 64-79    0x3ada   empty (calls 0x3b6e, empty)
 * 80, 81   0x370e, 0x3710  empty
 * 82       0x387c   wake pin A: mask and ack ISR10 bit 6, remote wakeup request
 * 83       0x3888   wake pin B: mask and ack ISR10 bit 7
 * 84-95    0x3712   empty
 * 96       0x3894   1 ms tick (per_tick.c tick_isr)
 * 97       0x3aae   ack ISR12 bit 1 only
 * 98       0x3ac0   ack ISR12 bit 2 only
 * 99       0x3ad2   empty (calls 0x3b6c, empty)
 * 100-107  0x3712   empty
 * 108      0x37ca   USB remote wakeup flag (no ack)
 * 109-239  0x3712   empty
 *
 * IRQ 82 and 83 acknowledge bits 6 and 7 of ISR10, which are IRQ 86 and 87 by the bit numbering used
 * for every other handler. The code is quoted as is; why the vector number and the acknowledged bit
 * differ is not explained by this firmware alone.
 */

/* ---------------------------------------------------------------- empty stubs */

/* 0x36c0 (IRQ 0), 0x36c2 (IRQ 8), 0x36c4 0x36c6 0x36c8 0x36ca 0x36cc 0x36ce 0x36d0 0x36d2 0x36d4 0x36d6
 * 0x36d8 0x36da 0x36dc 0x36de 0x36e0 0x36e2 (IRQ 32-47), 0x3704 0x3706 0x3708 0x370a (IRQ 50-53),
 * 0x370c (IRQ 55), 0x370e (IRQ 80), 0x3710 (IRQ 81), 0x3712 (default for every other IRQ),
 * 0x3ae2, 0x3ae4, 0x3b42, 0x3b46, 0x3b48, 0x3b56, 0x3b58, 0x3b5a, 0x3b5c, 0x3b5e, 0x3b60, 0x3b62, 0x3b64,
 * 0x3b68, 0x3b6a, 0x3b6c, 0x3b6e (per-IRQ hooks called by the handlers), 0x9226 (tick hook).
 * Each is a single "ret5 $lp". DONE */
void empty_hook(void)
{
}

/* 0x3714 (IRQ 3 -> 0x3ae2), 0x375a (IRQ 6 -> 0x3b42), 0x37de (IRQ 16 -> 0x3b48), 0x381c (IRQ 23 -> 0x3b5a),
 * 0x3824 (IRQ 24 -> 0x3b5c), 0x382c (IRQ 26 -> 0x3b5e), 0x3834 (IRQ 31 -> 0x3b60), 0x3ad2 (IRQ 99 -> 0x3b6c),
 * 0x3ada (IRQ 64-79 -> 0x3b6e): push25 $r6, jal to the hook, pop25. No acknowledge. DONE */
void irq_hook_only(void)
{
	empty_hook();
}

/* 0x73c8 returns 0 (tick_isr tests it for 1). DONE */
int tick_skip_check(void)
{
	return 0;
}

/* ---------------------------------------------------------------- real handlers */

/* 0x371c IRQ 4, EC I2C slave. Masked until event 3 (ev3_i2c, per_tick.c) has served the transfer
 * and sets IER0 bit 4 again. 0x3ae4 is empty. DONE */
void irq4_ec_i2c_slave(void)
{
	REG8(0xf01104) &= ~0x10;                 /* IER0 bit 4 */
	REG8(0xf01100) = 0x10;                   /* ISR0 bit 4, acknowledge */
	g80003 = 1;                              /* raise event 3 */
	empty_hook();                            /* 0x3ae4 */
}

/* 0x3742 IRQ 5. Masks IER0 bit 5 (nothing in this batch unmasks it), then 0x3ae6. DONE */
void irq5_bus_status(void)
{
	REG8(0xf01104) &= ~0x20;                 /* IER0 bit 5 */
	irq5_service();                          /* 0x3ae6 */
}

/* 0x3ae6 IRQ 5 service. 0xf01c11 is CHSEF in the IT83xx header; the bits used here match the SMBus
 * host status layout (0x02 finished, 0x08 bus error, 0x10 failed, 0x7c any error), inference only. DONE */
void irq5_service(void)
{
	REG8(0xf01100) = 0x20;                   /* ISR0 bit 5, acknowledge */
	u8 st = REG8(0xf01c11);
	if (st & 0x7c) {
		if (st & 0x10) g8201d = 1;
		if (st & 0x08) g8201d = 1;
	}
	if (st & 0x02)
		REG8(0xf01c47) &= 0x08;              /* keep bit 3 only */
	REG8(0xf01c11) = 0xfe;                   /* write-1-to-clear every bit except bit 0 */
	(void)REG8(0xf01c1c);                    /* read, value discarded */
	REG8(0xf01c1c) = 0x26;
}

/* 0x3762 IRQ 9, request from the EC. 0xf01d33 is the GPIO line set by event 8 too (attention, inference).
 * 0x3b46 is empty. DONE */
void irq9_ec_request(void)
{
	REG8(0xf01105) &= ~0x02;                 /* IER1 bit 1 */
	REG8(0xf01101) = 0x02;                   /* ISR1 bit 1, acknowledge */
	if (g80111 == 1) {
		g80008 = 1;                          /* raise event 8 (status reply 0xd0) */
	} else if (g80161 == 0) {
		g80007 = 1;                          /* raise event 7 */
	} else {
		REG8(0xf01d33) = 1;
		irq9_ack_unmask();                   /* 0x97fa */
	}
	empty_hook();                            /* 0x3b46 */
	if (usb_suspended_wake_armed())          /* 0xbaec */
		g80adf = 1;
}

/* 0x97fa acknowledge and re-enable IRQ 9. Also called from event 8 (0x8704). DONE */
void irq9_ack_unmask(void)
{
	REG8(0xf01101) = 0x02;                   /* ISR1 bit 1 */
	REG8(0xf01105) |= 0x02;                  /* IER1 bit 1 */
}

/* 0x37b6 (IRQ 54) and 0x37ca (IRQ 108), identical bodies. No acknowledge. DONE */
void irq_usb_wake_flag(void)
{
	if (usb_suspended_wake_armed())          /* 0xbaec */
		g80adf = 1;
}

/* 0x37e6 IRQ 20. DONE */
void irq20_raise_event13(void)
{
	REG8(0xf01102) = 0x10;                   /* ISR2 bit 4, acknowledge */
	irq20_service();                         /* 0x3b4a */
}

/* 0x3b4a DONE */
void irq20_service(void)
{
	g8000d = 1;                              /* raise event 13 */
}

/* 0x37f8 IRQ 21: mask only, no acknowledge. 0x3b56 is empty. DONE */
void irq21_mask(void)
{
	REG8(0xf01106) &= ~0x20;                 /* IER2 bit 5 */
	empty_hook();                            /* 0x3b56 */
}

/* 0x3810 IRQ 22, USB. 0x3b58 is empty. DONE */
void irq22_usb(void)
{
	usb_irq();                               /* 0x18f8e */
	empty_hook();                            /* 0x3b58 */
}

/* 0x18f8e tail jump to 0x59f4 (USB interrupt body, callee 0x52be; not in this batch). DONE */
void usb_irq(void)
{
	sub_59f4();
}

/* 0x36e4 (IRQ 48, bit 0x01) and 0x36f4 (IRQ 49, bit 0x02): same body with a different bit. DONE */
void irq48_49_wake_ack(u8 bit)
{
	REG8(0xf01b06) = bit;                    /* WUC base 0xf01b00 + 6 (WUESR3 in the IT83xx header) */
	REG8(0xf0111c) = bit;                    /* ISR6, acknowledge */
}

/* 0x383c 0x3844 0x384c 0x3854 0x385c 0x3864 0x386c 0x3874 (IRQ 56-63): each calls 0x7492 only. DONE */
void irq56_63(void)
{
	wake_group7_ack_all();                   /* 0x7492 */
}

/* 0x7492 DONE */
void wake_group7_ack_all(void)
{
	REG8(0xf01b07) = 0xff;                   /* WUC + 7 (WUESR4 in the IT83xx header) */
	REG8(0xf01120) = 0xff;                   /* ISR7, all eight bits */
}

/* 0x387c IRQ 82. 0x3b62 is empty. DONE */
void irq82_wake_a(void)
{
	empty_hook();                            /* 0x3b62 */
	wake_a_service();                        /* 0x18f2c */
}

/* 0x18f2c. remote_wake_request(1) always returns 1, so the unmask at 0x18f5c is never reached
 * and IER10 bit 6 stays masked after the first interrupt. DONE */
void wake_a_service(void)
{
	REG8(0xf0112d) &= ~0x40;                 /* IER10 bit 6 */
	REG8(0xf01b15) = 0x04;                   /* WUC + 0x15 */
	REG8(0xf0112c) = 0x40;                   /* ISR10 bit 6, acknowledge */
	if (usb_suspended_wake_armed()) {        /* 0xbaec */
		if (remote_wake_request(1) == 0)     /* 0xbd4e */
			REG8(0xf0112d) |= 0x40;
	}
}

/* 0x3888 IRQ 83. 0x3b64 is empty. DONE */
void irq83_wake_b(void)
{
	empty_hook();                            /* 0x3b64 */
	wake_b_service();                        /* 0x18f6e */
}

/* 0x18f6e. Ends with a tail jump to 0xbaec; the result is ignored by 0x3888 and 0xbaec only reads
 * RAM, so the call has no effect. DONE */
int wake_b_service(void)
{
	REG8(0xf0112d) &= 0x7f;                  /* fexti33 #6: IER10 bit 7 cleared */
	REG8(0xf01b15) = 0x08;                   /* WUC + 0x15 */
	REG8(0xf0112c) = 0x80;                   /* ISR10 bit 7, acknowledge */
	return usb_suspended_wake_armed();       /* 0xbaec */
}

/* 0xbd4e request a USB remote wakeup with reason r0. Reason 2 is dropped while a request is pending. DONE */
int remote_wake_request(u8 reason)
{
	if (reason == 2 && g80663)
		return 0;
	g80664 = reason;
	g80663 = 1;                              /* request pending (usb_service runs 0xbc4e) */
	g8059d = 1;
	raise_event0();                          /* 0xd3bc */
	return 1;
}

/* 0xd3bc DONE */
void raise_event0(void)
{
	g80000 = 1;                              /* raise event 0 (USB service) */
}

/* 0x3aae (IRQ 97, bit 0x02, then 0x3b68) and 0x3ac0 (IRQ 98, bit 0x04, then 0x3b6a): acknowledge only,
 * the hook is empty. DONE */
void irq97_98_ack(u8 bit)
{
	REG8(0xf01134) = bit;                    /* ISR12 */
	empty_hook();
}

/* ---------------------------------------------------------------- flash access in the same area */

/* SMFI EC-indirect access (it83xx-registers.h): ECINDAR3..0 = 0xf0103e..0xf0103b, ECINDDR = 0xf0103f.
 * Both routines set ECINDAR3:2 = 0x7f:0xff, ECINDAR0 = 0xff, then switch ECINDAR1 between 0xfd and 0xfe.
 * Writing ECINDDR with ECINDAR1 = 0xfd sends a byte on the SPI flash bus, reading it clocks a byte in;
 * writing it with ECINDAR1 = 0xfe ends the command (chip select high). This is the IT83xx follow mode
 * (inference from the access pattern). Opcodes are standard SPI flash: 0x06 write enable, 0x05 read
 * status, 0x04 write disable, 0x0b fast read, 0xad auto address increment word program.
 * No callers were found by the inventory (callers=0); they are reached indirectly or unused. */

#define FL_SEND()  (REG8(0xf0103c) = 0xfd)       /* ECINDAR1 */
#define FL_END()   do { REG8(0xf0103c) = 0xfe; REG8(0xf0103f) = 0; } while (0)
#define FL_DATA    REG8(0xf0103f)                /* ECINDDR */

/* 0x30a2 program len bytes from RAM 0x80b00 to flash address a2:a1:a0 (r0 sent first), two bytes per
 * AAI step. len (r3) is compared for equality with an index that grows by 2, so an odd len never ends. DONE */
void flash_aai_program(u8 a_hi, u8 a_mid, u8 a_lo, u32 len)
{
	REG8(0xf0103e) = 0x7f;                       /* ECINDAR3 */
	REG8(0xf0103d) = 0xff;                       /* ECINDAR2 */
	REG8(0xf0103c) = 0xfe;
	REG8(0xf0103b) = 0xff;                       /* ECINDAR0 */
	FL_SEND(); FL_DATA = 0x06;                   /* write enable */
	FL_END();
	u8 st;
	do {                                         /* wait for WEL (status bit 1) */
		FL_SEND(); FL_DATA = 0x05;
		st = FL_DATA;
		FL_END();
	} while (!(st & 0x02));

	int first = 1;                               /* fp */
	for (u16 i = 0; i != len; i += 2) {
		FL_SEND(); FL_DATA = 0xad;
		if (first) { FL_DATA = a_hi; FL_DATA = a_mid; FL_DATA = a_lo; }
		FL_DATA = g80b00[i];
		FL_DATA = g80b00[(u16)(i + 1)];
		FL_END();
		do {                                     /* wait while busy (status bit 0) */
			FL_SEND(); FL_DATA = 0x05;
			st = FL_DATA;
			first = 0;
			FL_END();
		} while (st & 0x01);
	}

	FL_SEND(); FL_DATA = 0x04;                   /* write disable, ends AAI */
	FL_END();
	REG8(0xf0103e) = 0;
	REG8(0xf0103d) = 0;
}

/* 0x3190 fast read len bytes from flash address a2:a1:a0 into RAM 0x80b00. DONE */
void flash_fast_read(u8 a_hi, u8 a_mid, u8 a_lo, u32 len)
{
	REG8(0xf0103e) = 0x7f;
	REG8(0xf0103d) = 0xff;
	REG8(0xf0103c) = 0xfe;
	REG8(0xf0103b) = 0xff;
	u8 st;
	do {                                         /* wait while busy */
		FL_SEND(); FL_DATA = 0x05;
		st = FL_DATA;
		FL_END();
	} while (st & 0x01);
	FL_SEND();
	FL_DATA = 0x0b;
	FL_DATA = a_hi; FL_DATA = a_mid; FL_DATA = a_lo;
	FL_DATA = 0;                                 /* dummy byte (st is 0 here) */
	for (u8 *p = &g80b00; (u16)(p - &g80b00) < len; p++) {   /* slt45: unsigned */
		*p = FL_DATA;
		nop(); nop(); nop();
	}
	FL_END();
	REG8(0xf0103e) = 0;
	REG8(0xf0103d) = 0;
}
