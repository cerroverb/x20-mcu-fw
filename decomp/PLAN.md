Plan for a faster RC74XA controller firmware, based on decomp/per_tick.c (verified, see REVIEW.md).
Nothing here has been built or flashed. Each step needs the owner's go.

Safety line (from the code)
- Safe zone: code that runs only inside the input pass, i.e. the calls at 0x7070-0x7084 in 0x7054. These run
  only after gamepad processing is on, the EC has sent S0 and the 300-tick start-up countdown (0x82042) is over.
  A fault there happens at the earliest 300 ms after the EC starts talking to the controller, so the proven
  recovery (EC RAM commands 0x92 / 0x93, power cycle with command 0x86, queue flood with command 15, then the
  ASUS image from the loader) still reaches the chip before it. The v2 patch changes only safe-zone code
  (its scan wrapper at 0x1d000 is called from 0x7070).
- Unsafe zone: everything that runs from start-up on: boot code, init 0x6758, the tick interrupt 0x3894, the
  main loop and dispatcher, events 0, 1, 3, 5, 8, USB, the I2C parser and the soft timers in event 6. A fault
  there can stop the chip before it answers the EC, which no known software path recovers.
- Other rules kept: only instructions and registers the stock firmware already uses, one change per build,
  recovery module and ASUS image staged on the X20 and the recovery checked to still reach 048d:89dc before
  any flash.

Where the time goes (v2, from the earlier timing builds and the code)
- One input pass with v2: about 1.7 ms, so about 594 passes per second.
- Without stick and trigger work the same firmware reached 973 passes per second: the work outside the
  sticks and triggers, including the per-tick parts in the unsafe zone, already fills almost the whole 1 ms.
- Sticks: about 0.24 ms each. Per stick: 2 signed divisions in calibration, 1 division plus a linear table
  search of up to 53 steps in the angle routine, about 10 divisions in shaping and the curve.
- Button scan every tick (v2): about 0.12 ms. Triggers: about 0.02 ms.
- Not separately measured: the tick interrupt (17 hardware divisions every tick), event 0 (USB endpoint
  checks), event 1 (scheduler and suspend tracking), the 8 SPI reads with busy-waits.

What this means for 1000 reports per second
- Safe-zone changes can shorten the input pass by up to about 0.7 ms. They cannot remove the time spent
  outside it. With the 973 figure, the best a safe-zone-only firmware can reach is close to that, not 1000.
- Reaching a steady 1000 also needs the per-tick work in the unsafe zone cut (first candidate: the 17
  divisions in the tick interrupt, which only decide which soft timers fire). Under the safety line this
  is not allowed without a way to test it that cannot brick the chip.

Steps
1. Measurement build, safe zone only. Goal: per-part times for the input pass. Method as the earlier timing
   builds (skip one routine per build, measure the report rate), using only NOPs or jumps over existing
   calls. Gives the real share of angle search, shaping, calibration and the ADC reads.
2. Safe-zone speed-ups, one per build, each measured and verified on hardware:
   a. Angle: replace the linear table search (0x1039a) with a binary search over the same 90-entry table
      (same result for every input, checkable offline for all 256 ratios).
   b. Calibration and shaping: replace divisions by the constant 100 with multiply and shift where the
      result is provably identical for the value ranges the code can produce (checkable offline).
   c. Skip shaping when the averaged ADC values of a stick are unchanged since the last pass (keep the
      previous outputs). Saves most of a stick's time at rest and in slow movement.
3. Offline check before any of 2a-2c: run the old and the new routine side by side in a host-side model
   built from per_tick.c over all reachable inputs and require identical outputs.
4. Unsafe zone (tick interrupt): only if an instruction-level simulator for this NDS32 core can run the
   changed tick interrupt and init offline first. No such simulator has been set up or verified here.
   Until then: not planned.

Emulated counts (COST-MAP.md, end) for the v2 pass of 2650 instructions. Remaining divisions 34, of which 22 are
in shaping 0x107aa. Largest blocks are the button scan (431), angle plus root (523) and the 0x10326 calls (332).
Step 2a (binary search) can save at most part of the 253 angle instructions. Step 2b targets the 22 shaping
divisions. Step 2c would skip about 1360 instructions per pass at rest.

Expected outcome (inference, to be replaced by step 1 measurements): safe-zone work could raise the rate
from about 594 toward the 900s. A steady 1000 likely needs step 4.
