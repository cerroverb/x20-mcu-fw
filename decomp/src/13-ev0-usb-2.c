/*
 * RC74XA controller MCU firmware v322 (FGA80101.RC74XA.322), bank A.
 * Hand decompilation, batch 13-ev0-usb-2 (event 0 USB path, part 2), read from decomp/all/fn_<addr>.dis.
 * RAM: g8xxxx = byte at 0x8xxxx (gp = 0x80000). Peripherals 0xf01xxx / 0xf02xxx (IT83xx map).
 * Status per function: DONE = every instruction accounted for, SUMMARY = long feature code (callees, RAM,
 * peripherals and loops listed, exact arithmetic not). Conventions: decomp/CONVENTIONS.md.
 *
 * struct usbctl at *(gp+0x4b8): see the header of src/12-ev0-usb-1.c. This file continues the USB service
 * path: bus reset, the setup dispatcher, GET/SET_REPORT routing, and the report builders.
 * Shared callees already decompiled elsewhere are called by name:
 *   usb_fifo_read 0x4a3c, ep0_type_is 0x4b9a, ep0_send_zlp 0x4c30, ep0_out_start 0x4d04, setup_read 0x4d36,
 *   ep0_in_next 0x4d7c, std_request 0x50fe, req_ms_os_ext_properties 0x5182, usb_reset_once 0x51d8,
 *   memcpy 0x3b74, memset 0x3b88 (all src/12-ev0-usb-1.c and 02/03/04 batches).
 *   report_for 0x4950 and ep0_out sink 0x548c live outside these two batches.
 */

/* 0x521e USB bus reset service (usb_service: "if 0xf02f52 & 4 { usb_bus_reset(); }"). When bit 2 of the USB
 * status 0xf02f52 is set, run usb_reset_once (0x51d8), write 4 back to 0xf02f52 (write-one-to-clear the reset
 * bit, inference) and call 0xd380 (device re-init, not in these batches). DONE */
void usb_bus_reset(void)
{
	if (REG8(0xf02f52) & 4) {
		usb_reset_once();                            /* 0x51d8 */
		REG8(0xf02f52) = 4;
		sub_d380();
	}
}

/* ---------------------------------------------------------------- SET_REPORT handlers */

/* 0x53e2 interface 2 SET_REPORT / OUT report handler (caller 0x5474). id = report ID (r0), r1 = packet type
 * from usb_fifo_read (1 for the first/only packet), buf = r2.
 * Report IDs 1 and 9 ((id & 0xf7) == 1), or any report while g80404 == 0, carry one LED/notification byte:
 *   value = buf[0] when r1 == 1, else buf[1]; stored to g806a0. While g8010e != 0xc3 it is passed to the
 *   LED hooks 0x6ad0 with bits reordered (bit2->bit0, bit0->bit1, bit1->bit2). Bit 0 of g80025 is then set
 *   from bit 1 of the word g80024.
 * Report 0xc1 -> 0xd12c(buf+1), 0xc2 -> 0xd246(buf+1), 0xa5 -> debug_set_report(buf) (0x3bb8),
 * anything else -> 0xbde2 (usb_activity_check, 12-small-events). Returns 0. DONE */
int if2_set_report(u8 id, int r1, u8 *buf)
{
	if ((id & 0xf7) == 1 || g80404 == 0) {
		u8 v = (r1 == 1) ? buf[0] : buf[1];
		g806a0 = v;
		if (g8010e != 0xc3) {
			u8 b = g806a0;
			sub_6ad0(((b & 4) >> 2) | ((b & 2) << 1) | ((b & 1) << 1));   /* 0x6ad0 */
		}
		g80025 = (g80025 & 0xfe) | ((le32(&g80024) >> 1) & 1);
		return 0;
	}
	if (id == 0xc1) { sub_d12c(buf + 1); return 0; }
	if (id == 0xc2) { sub_d246(buf + 1); return 0; }
	if (id == 0xa5) { debug_set_report(buf); return 0; }    /* 0x3bb8 */
	usb_activity_check(buf);                                 /* 0xbde2, 12-small-events */
	return 0;
}

/* 0x5474 SET_REPORT dispatch by interface (caller 0x54e8). intf (r3): 1-5 -> if2_set_report (unsigned
 * intf - 1 < 5), 0 -> lighting_set_report (0x6c90), others -> nothing. Returns 0. DONE */
int set_report_by_interface(u8 id, int r1, u8 *buf, u32 intf)
{
	if (intf - 1 < 5)
		if2_set_report(id, r1, buf);                 /* 0x53e2 */
	else if (intf == 0)
		lighting_set_report(id, r1, buf);            /* 0x6c90 */
	return 0;
}

/* 0x6ad0 store r0 to the word g80024 and call the LED/attention hooks by its bits 1 and 2. All four hooks
 * (0x879a/0x879c when bit 1, 0x879e/0x87a0 when bit 2) are empty "ret" stubs in this image. DONE */
void sub_6ad0(u32 v)
{
	g80024 = v;
	if (v & 2) nop_879a(); else nop_879c();          /* both ret */
	if (v & 4) nop_879e(); else nop_87a0();          /* both ret */
}

/* 0x879a empty hook. ret. DONE */
void nop_879a(void) { }
/* 0x879e empty hook. ret. DONE */
void nop_879e(void) { }

/* 0x6c90 lighting interface SET_REPORT dispatch (caller 0x5474). Report ID in r0, r1 and buf (r2) saved.
 * Switch on id - 2 (unsigned id - 2 < 6), byte table at 0x6cac (targets inside the function):
 *   id 2 -> 0x6b00(buf, r1); id 3 -> nothing; id 4 -> clear g827c2, g82060, 0x6b34(buf, r1);
 *   id 5 -> clear g827c2, g82060, 0x6b92(buf, r1); id 6 -> 0x6c08(buf, r1); id 7 -> 0x6c52(buf, r1).
 * Other IDs return without acting. Callees 0x6b00/0x6b34/0x6b92/0x6c08/0x6c52 are lighting handlers outside
 * these batches. DONE */
void lighting_set_report(u8 id, int r1, u8 *buf)
{
	switch (id) {
	case 2: sub_6b00(buf, r1); break;
	case 3: break;
	case 4: g827c2 = 0; g82060 = 0; sub_6b34(buf, r1); break;
	case 5: g827c2 = 0; g82060 = 0; sub_6b92(buf, r1); break;
	case 6: sub_6c08(buf, r1); break;
	case 7: sub_6c52(buf, r1); break;
	default: break;
	}
}

/* ---------------------------------------------------------------- GET/SET_REPORT routing */

/* 0x54e8 GET/SET_REPORT router (callers 0x5538 OUT data, 0x55d8 class request). dir selects the direction:
 *   dir == 1 GET_REPORT: report type = wValue >> 8. Only type 3 (feature) is served, by interface
 *     (get_report_by_interface 0x484c, with report ID = wValue low, wLength, buf, wIndex). Other types fall
 *     through to report_for(id=buf-low, buf=r1?, type) at 0x4950.
 *   dir == 9 OUT/SET_REPORT: set_report_by_interface 0x5474.
 *   dir == 2 OUT data for interface 0: 0x548c (not in these batches).
 *   any other dir: report_for 0x4950.
 * Arguments r2 (wLength), r3 (buf), r4, r5 (wIndex) are saved on entry and shuffled into the callee ABI. DONE */
int get_set_report_router(u32 dir, u16 wvalue, u16 wlen, u8 *buf, int r4, u32 windex)
{
	u8 id = (u8)wvalue;
	if (dir == 1) {
		if ((wvalue >> 8) == 3)
			return get_report_by_interface(id, wlen, buf, windex);   /* 0x484c */
	} else if (dir == 9) {
		return set_report_by_interface(id, (int)wlen, buf, windex);  /* 0x5474 */
	} else if (dir == 2) {
		return sub_548c(id, (int)wlen, buf, windex);                 /* 0x548c, outside these batches */
	}
	return report_for(id, buf, r4);                          /* 0x4950, outside these batches */
}

/* 0x5538 EP0 OUT data stage, also used to start a SET_REPORT data stage (callers 0x55d8, usb_service 0x58ec).
 * start (r2) != 0: begin a transfer (u->p8 = dst, u->h12 = len). start == 0: continue on each OUT packet.
 * While bytes remain and setup_read (0x4d36) reports ready, read the next chunk with usb_fifo_read into u->p8;
 * a short read (fewer than u->b14) is an error (u->type = 2, return 0x100a7). Advance p8/h12 by the chunk.
 * When done: if more buffer space remains, arm the next OUT (ep0_out_start). Otherwise, when the transfer
 * carried a class SET_REPORT (buf[0] & 0x60 == 0x20) dispatch it through get_set_report_router(dir from
 * buf[1], wValue buf[2..3], wLength buf[6..7], gp+0x5a0, 0, wIndex buf[4..5]); then send the zero-length
 * status (ep0_send_zlp), returning 0x100a6 if that failed. Returns 0, 0x100a5, 0x100a6 or 0x100a7. DONE */
int ep0_out_data(u32 dst, u16 len, int start)
{
	struct usbctl *u = *(void **)(gp + 0x4b8);
	if (start) {
		u->p8 = (void *)dst;
		u->h12 = len;
	} else if (u->h12 != 0 && setup_read()) {        /* 0x4d36 */
		u8 want = u->b14;
		u8 got = usb_fifo_read((u8 *)u->p8, want, 1); /* 0x4a3c, FIFO select 1 */
		if (got != want) {
			u->type = 2;
			return 0x100a7;
		}
		u->p8 += u->b14;
		u->h12 -= u->b14;
	}
	if (u->h12 != 0)
		return ep0_out_start(u->p8, u->h12) ? 0 : 0x100a5;       /* 0x4d04 */
	u8 *setup = (u8 *)(gp + 0x598);                  /* saved setup packet, see 0x569e */
	if ((setup[0] & 0x60) == 0x20)
		get_set_report_router(setup[1], le16(setup + 2), le16(setup + 6),
		                      (u8 *)(gp + 0x5a0), 0, le16(setup + 4));   /* 0x54e8 */
	if (ep0_type_is(2, NULL))                        /* 0x4b9a */
		return ep0_send_zlp() ? 0 : 0x100a6;         /* 0x4c30 */
	u->b1 = 0;
	return 0;
}

/* 0x55d8 HID class request on EP0 (caller 0x569e). bRequest = setup[1]; switch on bRequest - 1,
 * unsigned < 0xb, byte table at 0x55f4:
 *   1 GET_REPORT   (0x5642): route feature/input read through get_set_report_router(1, wValue, wLength,
 *                  gp+0x5a0, 0, wIndex), then ep0_in_next of the returned length (0x1009e if 0).
 *   2 GET_IDLE     (0x5600): interface (setup[4]) must be 3; reply 1 byte le16(g8043a) >> 2.
 *   3 GET_PROTOCOL (0x561a): interface must be 0; reply 1 byte g80404.
 *   9 SET_REPORT   (0x5666): wIndex (setup[6..7]) < 0xc1; start the OUT data stage (ep0_out_data).
 *   0xa SET_IDLE   (0x567a): interface must be 3; store setup[5] (idle rate) to g80662 and (rate << 2) to
 *                  the u16 g8043a, then ep0_send_zlp.
 *   0xb SET_PROTOCOL (0x5636): apply setup[2] through set_protocol (0xb6ca).
 *   bRequest 4-8 and out of range: 0x10086 (unsupported).
 * Returns 0 on success, or an error code (0x10086 / 0x1009e). DONE */
int hid_class_request(const u8 *setup)
{
	switch (setup[1]) {
	case 1: {                                        /* GET_REPORT */
		int n = get_set_report_router(1, le16(setup + 2), le16(setup + 6),
		                              (u8 *)(gp + 0x5a0), 0, le16(setup + 4));
		if ((u16)n == 0) return 0x1009e;
		ep0_in_next((u8 *)(gp + 0x5a0), (u16)n, 1);  /* 0x4d7c */
		return 0;
	}
	case 2:                                          /* GET_IDLE */
		if (setup[4] != 3) return 0x10086;
		*(u8 *)(gp + 0x5a0) = le16(&g8043a) >> 2;
		ep0_in_next((u8 *)(gp + 0x5a0), 1, 1);
		return 0;
	case 3:                                          /* GET_PROTOCOL */
		if (setup[4] != 0) return 0x10086;
		*(u8 *)(gp + 0x5a0) = g80404;
		ep0_in_next((u8 *)(gp + 0x5a0), 1, 1);
		return 0;
	case 9:                                          /* SET_REPORT */
		if (!(le16(setup + 6) < 0xc1)) return 0x10086;
		ep0_out_data((u32)(gp + 0x5a0), 1, 1);       /* 0x5538 */
		return 0;
	case 0xa:                                        /* SET_IDLE */
		if (setup[4] != 0) return 0x10086;
		g80662 = setup[5];
		*(u16 *)&g8043a = setup[5] << 2;
		ep0_send_zlp();
		return 0;
	case 0xb:                                        /* SET_PROTOCOL */
		set_protocol(setup[2]);                      /* 0xb6ca */
		return 0;
	default:
		return 0x10086;
	}
}

/* 0x569e setup packet dispatcher (per_tick.c: setup_dispatch(0), called from usb_service). Reads the 8-byte
 * setup packet with usb_fifo_read into gp+0x5a0; a read of fewer than 8 bytes stalls (u->b4 = 2). Copies the
 * 8 bytes to gp+0x598 (the saved copy ep0_out_data reads) and stores the pointer at gp+0x4c4. Routes by
 * bmRequestType (setup[0]) & 0x60: 0 standard (std_request 0x50fe), 0x20 HID class (hid_class_request 0x55d8),
 * 0x40 vendor (req_ms_os_ext_properties 0x5182). A nonzero return from any handler, or a short read, sets
 * u->b4 = 2 (stall); success sets u->b4 = 1. DONE */
void setup_dispatch(int unused)
{
	u8 n = usb_fifo_read((u8 *)(gp + 0x5a0), 0x40, 1);   /* 0x4a3c */
	struct usbctl *u = *(void **)(gp + 0x4b8);
	if (n < 8) {
		u->b4 = 2;
		return;
	}
	u8 *setup = memcpy((u8 *)(gp + 0x598), (u8 *)(gp + 0x5a0), 8);   /* 0x3b74 */
	*(u8 **)(gp + 0x4c4) = setup;
	int err;
	switch (setup[0] & 0x60) {
	case 0x00: err = std_request(setup); break;          /* 0x50fe */
	case 0x20: err = hid_class_request(setup); break;    /* 0x55d8 */
	case 0x40: err = req_ms_os_ext_properties(setup); break; /* 0x5182 */
	default:   err = 2; goto stall;                      /* r1 defaults to 2 */
	}
	if (err) {
stall:
		u->b4 = 2;
		return;
	}
	u->b4 = 1;
}

/* 0x59e0 USB service entry (per_tick.c ev0_usb and 0x3dca call this). Runs usb_service (0x58ec) then clears
 * the one-shot flag g8059d if set. DONE */
void usb_service_entry(void)
{
	usb_service();                                   /* 0x58ec, per_tick.c */
	if (g8059d)
		g8059d = 0;
}

/* ---------------------------------------------------------------- interface 0 (lighting) report builders */

/* 0x6d02 build the 0x17-byte lighting status report (report ID 1) at out, from the 16-byte structure at
 * gp+0x578. out[0] = 1, out[1..0xd] = little-endian fields copied from gp+0x578, out[0xe] = (gp+0x578)[0xf],
 * out[0xf] = 3, out[0x10..0x12] = 0, out[0x13] = 0xd0, out[0x14] = 7, out[0x15..0x16] = 0. DONE */
void lighting_status_report(u8 *out)
{
	const u8 *s = (u8 *)(gp + 0x578);
	out[0] = 1;
	out[1] = le16(s);        out[2] = le16(s) >> 8;
	out[3] = le32(s + 4);    out[4] = le32(s + 4) >> 8;
	out[5] = le16(s + 6);    out[6] = s[7];
	out[7] = le32(s + 8);    out[8] = le32(s + 8) >> 8;
	out[9] = le16(s + 0xa);  out[0xa] = s[0xb];
	out[0xb] = le32(s + 0xc); out[0xc] = le32(s + 0xc) >> 8;
	out[0xd] = le16(s + 0xe); out[0xe] = s[0xf];
	out[0xf] = 3;
	out[0x10] = out[0x11] = out[0x12] = 0;
	out[0x13] = 0xd0;
	out[0x14] = 7;
	out[0x15] = out[0x16] = 0;
}

/* 0x6d88 build the 0x1d-byte lighting effect report (report ID 3) at out. Reads one 16-byte entry from the
 * table at 0x827c3 indexed by the u16 g8050e (entry base 0x827c3 + (g8050e << 4)). out[0] = 3, out[1] =
 * entry[8+4], out[2] = entry[0xd], out[3..0xd] = entry[0..0xb], out[0xe] = entry[0xc], out[0x13] = out[0x1b] = 1,
 * out[0xf] = 0xd0, out[0x10] = 7, out[0x11..0x12] and out[0x14..0x16] = 0, out[0x17..0x1a] = 0xff,
 * out[0x1c] = entry[0xe]. DONE */
void lighting_effect_report(u8 *out)
{
	u8 *base = (u8 *)0x827c3 + (le16(&g8050e) << 4);
	out[0] = 3;
	out[1] = base[0xc];                              /* entry+8 then +4 */
	out[2] = base[0xd];
	out[3] = base[0]; out[4] = base[1]; out[5] = base[2]; out[6] = base[3]; out[7] = base[4];
	out[8] = base[5]; out[9] = base[6]; out[0xa] = base[7];
	out[0xb] = base[8]; out[0xc] = base[9]; out[0xd] = base[0xa];
	out[0xe] = base[0xb];
	out[0x13] = 1;
	out[0xf] = 0xd0;
	out[0x10] = 7;
	out[0x11] = out[0x12] = 0;
	out[0x14] = out[0x15] = out[0x16] = 0;
	out[0x17] = out[0x18] = out[0x19] = out[0x1a] = 0xff;
	out[0x1b] = 1;
	out[0x1c] = base[0xe];
}

/* 0x6f4e interface 0 GET_REPORT builder (caller 0x484c with intf 0). Report ID 1 -> lighting_status_report,
 * return 0x17. Report ID 3 -> lighting_effect_report, then g8050e = (g8050e + 1) & 0xffff, return 0x1d.
 * Other IDs -> 0. DONE */
int sub_6f4e(u8 id, u16 wlen, u8 *buf, u32 intf)
{
	if (id == 1) {
		lighting_status_report(buf);                 /* 0x6d02 */
		return 0x17;
	}
	if (id == 3) {
		lighting_effect_report(buf);                 /* 0x6d88 */
		g8050e = (u16)(le16(&g8050e) + 1);
		return 0x1d;
	}
	return 0;
}

/* ---------------------------------------------------------------- keyboard / macro report builders */

/* 0x8f30 fill n bytes (r2) of value r1 at r0, counting progress by the 16-bit pointer difference (unsigned
 * slt45). Equivalent to memset; distinct from 0x3b88. 6 callers. DONE */
void fill_bytes(u8 *dst, u8 val, u16 n)
{
	u8 *p = dst;
	while ((u16)(p - dst) < n)
		*p++ = val;
}

/* 0xa912 classify a HID key code (r6) into 0, 1 or 2. Returns 0 when 0x98be reports true (a gate, not in
 * this batch). Otherwise 1 for codes 0x70-0x72, 0x75-0x76, 0x69, 0x7d, 0x7a, 0x74-0x75; 2 for 0x4a; else 0.
 * Used by the keyboard report emitter to pick the modifier handling. DONE */
int key_class(u8 code)
{
	if (sub_98be())                                  /* 0x98be */
		return 0;
	if (code - 0x70 < 3) return 1;
	if (code - 0x75 < 2) return 1;
	if (code == 0x69 || code == 0x7d || code == 0x7a) return 1;
	if (code - 0x74 < 2) return 1;
	if (code == 0x4a) return 2;
	return 0;
}

/* 0xa952 emit a keyboard HID key event (code r0, press/flag r1). SUMMARY: long feature code.
 * Callees: key_class (0xa912), 0x98be (gate), 0x9626 (enqueue one output byte). RAM: reads g80025 (bits
 * select which modifier prefixes to send). No loops. It enqueues sequences of marker bytes (0xe0, 0xf0, 0x12,
 * 0x59) and the key code through 0x9626 depending on key_class, 0x98be, the flag r1 (1 = with 0xf0 prefix),
 * and bits 0-2 of g80025 (modifier/combo state), implementing the N-key / media key output. Exact byte order
 * is per code; it affects the HID output stream only, not boot, the EC link or timing. SUMMARY */
void kbd_emit(u8 code, int flag);

/* 0x7b8a flush held combo keys: for g803c1 bits 6..0, if set, enqueue the matching release through
 * kbd_emit (0xa952) or 0xa3f4 (both preceded by 0x9626(0xf0)) and clear the bit. Also folds g803c1 with the
 * toggle byte g803ca / g806de at entry. Callees 0x9626, 0xa3f4, 0xa952; RAM g803c1, g803ca, g806de; no loop
 * (bits handled one by one). DONE (treated as straight-line per-bit code) */
void combo_release_all(void);

/* 0xb6ca SET_PROTOCOL: g80404 = r0; when r0 == 0 also clear the u16 g800f6. DONE */
void set_protocol(u8 proto)
{
	g80404 = proto;
	if (proto == 0)
		*(u16 *)&g800f6 = 0;
}

/* 0xb73e macro / combo key output builder (caller report_for 0x4950, interface 3). SUMMARY: long feature code.
 * Reads one entry from the 10-byte circular queue at 0x803d6 (read index g803d2, wraps at 10) with lb (sign
 * extended): bit 7 = release, low 7 bits - 1 index a 12-case halfword switch at table 0xb77c. Each case sets
 * or clears a modifier bit in g803c1 and emits the matching usage through kbd_emit (0xa952, press) or
 * 0xa6d8 (0xa6d8, release) or 0xa3f4, then calls combo_release_all (0x7b8a) on the release-all path and
 * returns a HID usage/length (default 0x21). At the end, when g803d2 wrapped to 0, g803d0 is cleared.
 * Switch table 0xb77c (index = (code & 0x7f) - 1): 0 0x7f, 1 0x4d, 2 0x7f, 3 0x1b/0x34, 4 and 5 none,
 * 6 0xc3, 7 0x44, 8 0x76, 9 0x0d, 10 0x23, 11 0x1c (usages produced per case; press and release variants).
 * Callees 0x7b8a, 0xa3f4, 0xa6d8, 0xa952. RAM g803c1, g803d0, g803d1, g803d2, queue g803d6..0x803df.
 * Loop: the queue read index advances by one per call and wraps at 10. SUMMARY */
int macro_key_report(void);

/* ---------------------------------------------------------------- feature-report helpers (0x806a4 report) */

/* 0xaef2 set up and perform a peripheral read for feature command 0x9d (caller feature_get_report 0x3f2c).
 * Writes the 0x806a4 header g806a6 = 0, g806a7 = 0x20, g806a8 = 0xf0, g806a9 = count (r0), then
 * periph_read_to_806aa (0x3e48) reads count bytes from 0xf02000 + ... into 0x806aa. DONE */
void feature_read_f02000(u8 count)
{
	g806a6 = 0;
	g806a7 = 0x20;
	g806a8 = 0xf0;
	g806a9 = count;
	periph_read_to_806aa();                          /* 0x3e48 */
}

/* 0xb35e feature command 0x9e: return a mode code. When bit 9 of the u16 g80a20 is set the code is 9,
 * otherwise it is the low byte of 0x158d2() (a mode query not in these batches). Traces 0xab and the code
 * (trace 0x6050) and returns it. DONE */
u8 query_mode_9e(void)
{
	u8 mode = 9;
	if (!(le16(&g80a20) & 0x200))
		mode = (u8)sub_158d2();                      /* 0x158d2 */
	trace(0xab);                                     /* 0x6050 */
	trace(mode);
	return mode;
}

/* 0xb388 vendor mode command, magic bytes p[2]==0xc5 and p[3]==0xc4 (caller 0xbde2). When p[0]==0x5a and
 * p[4]==0 it only arms g8203b = 1. Otherwise it clears g8203b and g8203e, applies p[4] through set_80a15
 * (0x87a2), traces 0xb2 and p[4], and when bit 9 of g80a20 is set writes g80a00 = 9. DONE */
void vendor_mode_command(const u8 *p)
{
	if (p[2] != 0xc5 || p[3] != 0xc4)
		return;
	if (p[0] == 0x5a && p[4] == 0) {
		g8203b = 1;
		return;
	}
	g8203b = 0;
	g8203e = 0;
	set_80a15(p[4]);                                 /* 0x87a2 */
	trace(0xb2);
	trace(p[4]);
	if (le16(&g80a20) & 0x200)
		g80a00 = 9;
}

/* ---------------------------------------------------------------- flash-backed unit data */

/* 0x633c read len bytes (r1) from flash address addr (r0) into out (r2), without crossing the 1 KB page the
 * address falls in. Reads the whole 0x400-byte page containing addr into the buffer at 0x80b00 (flash read
 * 0x628a), then memcpy(out, 0x80b00 + (addr & 0x3ff), min(len, 0x400 - (addr & 0x3ff))). The page buffer is
 * zeroed first. DONE */
void flash_read_region(u32 addr, u32 len, u8 *out)
{
	u32 page = addr & ~0x3ffu;
	u32 avail = 0x400 - (addr - page);
	u32 n = (len < avail) ? len : avail;
	memset((u8 *)0x80b00, 0, 0x400);                 /* 0x3b88 */
	flash_read_page(page, (u8 *)0x80b00, 0x400);     /* 0x628a */
	memcpy(out, (u8 *)0x80b00 + (addr - page), n);   /* 0x3b74 */
}

/* 0x60f2 reprogram the flash page at 0x3d000 from the staging area (callers 0xbde2, 0x1555c). Sets g800ef = 1
 * (busy, inference), zeroes the 0x400-byte buffer at 0x80b00, copies 0x200 bytes from 0x80f00 into it, copies
 * three control bytes (g800e5 -> g80bf0, g800e4 -> g80bf1, g800e9 -> g80bf5), then flash erase 0x3d000 (0x100)
 * and program (0x238), with interrupts masked around them (irq_off 0x91a0 / irq_on 0x9180). Clears g800ef,
 * zeroes 0x300 bytes at 0x81800 and the 0x400-byte 0x80b00 buffer. DONE */
void flash_program_3d000(void)
{
	g800ef = 1;
	memset((u8 *)0x80b00, 0, 0x400);
	memcpy((u8 *)0x80b00, (u8 *)0x80f00, 0x200);
	g80bf0 = g800e5;
	g80bf1 = g800e4;
	g80bf5 = g800e9;
	irq_off();                                       /* 0x91a0 */
	flash_erase(0x3d000);                            /* 0x100 */
	flash_program(0x3d000, 0x400, (u8 *)0x80b00);    /* 0x238 */
	irq_on();                                        /* 0x9180 */
	g800ef = 0;
	memset((u8 *)0x81800, 0, 0x300);
	memset((u8 *)0x80b00, 0, 0x400);
}

/* 0xb3e2 update the flash page at 0x3d000 (callers 0xb47e, 0xbde2). Reads the page into 0x80b00 (0x628a).
 * r7 == 0: copy 16 bytes from 0x3c040 into 0x80b00, and set g80bd0 = g80bd1 = g80bd3 = g80bd4 = 0,
 *   g80bd2 = 0xff. r7 == 1: build a record at 0x80b00 from 0x3c050 (g80b00 = 0, 4 bytes 0x3c050->0x80b01,
 *   g80b05 = 0xeb, g80b06 = g80b07 = 0, 8 zero bytes at 0x80b08, g80bd0 = 0, 4 bytes 0x3c054->0x80bd1).
 * Then write the page back with 0x62ba. DONE */
void unit_data_update(u32 sel)
{
	memset((u8 *)0x80b00, 0, 0x400);                 /* 0x3b88 */
	flash_read_page(0x3d000, (u8 *)0x80b00, 0x400);  /* 0x628a */
	if (sel == 0) {
		memcpy((u8 *)0x80b00, (u8 *)0x3c040, 0x10);  /* 0x3b74 */
		g80bd0 = 0; g80bd1 = 0; g80bd2 = 0xff; g80bd3 = 0; g80bd4 = 0;
	} else if (sel == 1) {
		g80b00 = 0;
		memcpy((u8 *)0x80b01, (u8 *)0x3c050, 4);
		g80b05 = 0xeb;
		g80b06 = 0; g80b07 = 0;
		memset((u8 *)0x80b08, 0, 8);
		g80bd0 = 0;
		memcpy((u8 *)0x80bd1, (u8 *)0x3c054, 4);
	}
	flash_write_page(0x3d000);                        /* 0x62ba */
}

/* 0xb4dc build a fixed 0x10-byte record at 0x3d000 (caller 0xfbdc). Loads 4 bytes of 0x3d000 to the stack,
 * then writes: out[0] = 4, out[1] = 0x26, out[2] = 8, out[3..6] = stack bytes 1..4, out[7] = low byte of the
 * first halfword, out[8] = that halfword >> 8, out[9] = stack byte 2, out[0xa] = 0xf, out[0xb] = 0xa,
 * out[0xc..0xd] = stack bytes 5..6, out[0xe] = g80a15, out[0xf] = g800e9. r0 is the destination (0x3d000). DONE */
void build_record_b4dc(u8 *out)
{
	u8 s[4];
	memcpy(s, (u8 *)0x3d000, 4);                      /* lmw of 2 words -> stack */
	u16 hw = le16((u8 *)0x3d000);
	out[0] = 4;
	out[1] = 0x26;
	out[2] = 8;
	out[3] = s[1]; out[4] = s[2]; out[5] = s[3];
	out[6] = *((u8 *)0x3d000 + 6);
	out[7] = (u8)hw;
	out[8] = hw >> 8;
	out[9] = *((u8 *)0x3d000 + 2);
	out[0xa] = 0xf;
	out[0xb] = 0xa;
	out[0xc] = *((u8 *)0x3d000 + 0xc);
	out[0xd] = *((u8 *)0x3d000 + 0xd);
	out[0xe] = g80a15;
	out[0xf] = g800e9;
}

/* 0xafe2 stage a 16-byte LED entry at 0x80f00 (callers 0x15144, 0x1555c). sel = *in. sel == 0: zero 0xd0
 * bytes at 0x80f00, then copy 16 bytes from in to 0x80f00. sel != 0: zero the first 16 bytes at 0x80f00, then
 * copy 16 bytes from in to 0x80f00 + sel * 16. Returns the destination pointer. DONE */
u8 *led_stage_entry(const u8 *in)
{
	u8 sel = in[0];
	u8 *dst;
	if (sel == 0) {
		memset((u8 *)0x80f00, 0, 0xd0);
		dst = (u8 *)0x80f00;
	} else {
		memset((u8 *)0x80f00, 0, 0x10);
		dst = (u8 *)0x80f00 + (sel << 4);
	}
	memcpy(dst, in, 0x10);
	return dst;
}

/* ---------------------------------------------------------------- key-mapping tables (caller 0x4214) */

/* 0xb566 map a raw code (r0) to a HID usage byte. Returns 0 for code >= 0x85 or an unmapped code.
 * When the override g8052d == 0 the result is the table byte 0x19c70[code] (lb, signed index irrelevant here).
 * Otherwise a fixed map is used (unsigned compares): 0x71->0x4c, 0x69->0x4d, 0x6c->0x4a, 0x70->0x49,
 * 0x6b->0x50, 0x74->0x4f, 0x75->0x52, 0x77-> arms g80405 (2->1) and returns, 0x7c->0x46, 0x7d->0x4b,
 * 0x7a->0x4e, 0x5a->0x58, 0x4a->0x54, 0x2f->0x65, 0x7e-> arms g8069d when g8052e==0 and returns 0x48.
 * DONE */
u8 code_to_usage(u8 code)
{
	if (!(code < 0x85))
		return 0;
	if (g8052d == 0)
		return ((u8 *)0x19c70)[code];
	switch (code) {
	case 0x71: return 0x4c;
	case 0x69: return 0x4d;
	case 0x6c: return 0x4a;
	case 0x70: return 0x49;
	case 0x6b: return 0x50;
	case 0x74: return 0x4f;
	case 0x75: return 0x52;
	case 0x77:
		if (g80405 == 2) g80405 = 1;
		return 0;
	case 0x7c: return 0x46;
	case 0x7d: return 0x4b;
	case 0x7a: return 0x4e;
	case 0x5a: return 0x58;
	case 0x4a: return 0x54;
	case 0x2f: return 0x65;
	case 0x7e:
		if (g8052e == 0) g8069d = 1;
		return 0x48;
	default:
		return 0;
	}
}

/* 0xb64e rebuild the pressed-key bitmap (caller 0x4214). Zeroes 0x1e bytes at 0x8073f, then scans the table
 * at 0x806df one byte per iteration (index i): a zero byte stops the scan early; for i < 6 the byte is stored
 * at 0x80740 + i (the status run inside the zeroed region), otherwise bit (byte & 7) is OR-ed into the bitmap
 * byte 0x80745 + (byte >> 3). Loop runs up to 0x60 iterations. DONE */
void rebuild_key_bitmap(void)
{
	memset((u8 *)0x8073f, 0, 0x1e);                  /* 0x3b88 */
	const u8 *src = (u8 *)0x806df;
	for (u8 i = 0; i != 0x60; i++) {
		u8 b = *src++;
		if (b == 0)
			break;
		if (i < 6)
			((u8 *)0x80740)[i] = b;
		else
			((u8 *)0x80745)[b >> 3] |= 1 << (b & 7);
	}
}

/* 0xb698 return 1 when code (r0) matches the byte at offset +3 of any of the 6 entries of the table at
 * gp+0x6dc (0x806dc), else 0. The entry stride is one byte (the loop reads [table + i + 3] for i in 0..5).
 * DONE */
int code_in_table_6dc(u8 code)
{
	int found = 0;
	const u8 *t = (u8 *)(gp + 0x6dc);
	for (u8 i = 0; i != 6; i++)
		if (t[i + 3] == code)
			found = 1;
	return found;
}
