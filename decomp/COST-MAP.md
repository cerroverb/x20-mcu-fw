Per-millisecond work of the RC74XA controller firmware v322 (stock bank A), from decomp/per_tick.c.
Timing figures are from the earlier timing builds (x20-fixes/measurements), everything else from the code.

What runs every 1 ms tick
- Tick interrupt 0x3894: raises events 1 and 6, then 17 hardware divisions of the tick counter to pick which soft timers fire (5, 10, 30, 50, 100, 500, 1000, 60000 ms with phases).
- Event 0 (USB interrupt, 0xd3c6): masks the USB interrupt, 0x58ec service, 0x5708 offers a report on each free IN endpoint (5 endpoints). The gamepad report (16 bytes, byte by byte into the FIFO) goes out only when the send flag gp+0x519 is set.
- Event 1 (0x95c4 -> 0x18ffc): USB idle and suspend tracking (0xbb9a), report scheduler 0x3dfe (6 counters), remote wakeup check 0xbaec.
- Event 6 (0x9302): the input pass 0x7054, then the soft timer jobs flagged by the tick interrupt.
- Main loop 0x248c: polls the 32 event bytes, never sleeps. The dispatcher restarts at event 0 after every handler.

The input pass 0x7054 (only when gamepad processing is on and the 300-tick start-up is done)
- 8 ADC reads over SPI, each with busy-waits on the SPI status (sticks 4, triggers 2, two more channels in 0x12e1e).
- Per stick (2x): two 16-entry ring sums, calibration with two signed divisions, angle 0x103be (one division plus a linear table search of up to 53 steps), square root 0x104a2 (stock: up to 16 rounds with two signed divisions each; v2 patch: shifts), shaping 0x107aa (about 9 divisions, curve 0x10740 with one more), sine table, clamp.
- Per trigger (2x): ring sum, up to 4 signed divisions.
- Report update 0x1464a, digital triggers 0x14276, full-scale flags 0x13a9a, right-stick-as-buttons 0x13da4 (early exit in the default profile).
- Measured (timing builds, patched firmware): about 0.24 ms per stick, 0.02 ms for the triggers, 0.12 ms for the 1 ms button scan variant.

Periodic jobs that land on some ticks
- 5 ms: button scan (event 5, 19 table entries), light effects 0x185ee (only with effects active), light PWM 0x149ba (one division when breathing), counter 0x7eaa.
- 10 ms: one-shot timers 0x12ef2, light colours 0x6f7e (lights on: 6 divisions per LED), light effect state machine 0x1698c, power state 0x86de, USB timers 0x7cf2, brightness ramp 0x87ca, turbo 0x11f48 (17 table lookups).
- 50 ms: back button hold timing 0x14e7c, settings save 0x63ba when settings changed (flash access with interrupts off).

Why the patched firmware reaches about 594 passes per second and not 1000
- Measured: without any stick or trigger work the firmware still makes only 973 passes per second, so the fixed per-tick work (tick interrupt divisions, events 0 and 1, the rest of event 6, the main loop) already takes about 1.03 ms. Each stick adds about 0.24 ms. Tick requests that arrive while a pass is running merge, so one pass takes about 1.7 ms.
- Not yet measured per part: the share of the 17 tick-interrupt divisions, the 8 SPI reads with busy-waits, and event 0 / event 1. Earlier inference (timing builds): code fetch from flash is slow compared with a tight loop.

Status of the decompilation behind this map
- per_tick.c: 73 routines DONE (every instruction accounted for), 33 SUMMARY (feature code: lights, turbo helpers, back-button macros, keyboard and mouse reports, flash save, USB EP0 request handlers, standby sleep). No PARTIAL routine is left on the per-tick path.
- Covered: tick interrupt, main loop and dispatcher, events 0, 1, 3, 5, 6 and 8, the whole input pass (ADC, rings, calibration, angle, root, shaping, curve, triggers, report update, digital triggers, sticks as buttons), button scan and press / release handlers with all output codes, every soft timer job, the EC I2C parser and the power state transitions, USB endpoint fill and the gamepad report builder.
- Listings used: decomp/fnx (exact per-function disassembly). ana/keyA.dis decodes some areas misaligned (0xf850 was one); use fnx.

Emulated instruction counts per input pass (Ghidra 12.2 emulator, decomp/scripts/EmuSession.java, session
decomp/emu/profile*.session, 24 passes after init with this unit's calibration, summed with decomp/scripts/profsum.py)
- Harness fixes needed. Ghidra's NDS32 pop25 and push25 are wrong (push25 overwrites r8 whenever r6 >= 1). Both are executed
  by the harness instead. SPI status always reads ready, so the busy-waits cost nothing here. Counts are instructions,
  not time (flash fetch is slower than RAM).
- Whole pass 0x7054. Stock 3037 instructions and 81 divisions. v2 2650 instructions and 34 divisions, of which 431 are
  the 1 ms button scan 0x881e that v2 adds (stock runs it every 5 ms outside the pass).
- Sticks 0x104e2, both sticks together. Stock 1677 (angle 0x103be 331, root 0x104a2 256 with 49 divisions, the four
  0x10326 calls 872). v2 1074 (angle 253, root 270 with 2 divisions, 0x10326 calls 332).
- Shaping 0x107aa, both sticks. Stock 270 with 21 divisions, v2 290 with 22.
- Triggers 0x1095c, both. Stock 530, v2 260.
- Rest of the pass. 0x12e1e 139, report update 0x1464a 113 (v2 144), digital triggers 0x14276 44, sticks as buttons
  0x13da4 43, full-scale flags 0x13a9a about 20.
