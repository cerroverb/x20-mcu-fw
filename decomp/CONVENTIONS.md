Conventions for the hand decompilation of the RC74XA controller firmware v322 (stock bank A, ana/keyA.bin).

Inputs
- decomp/all/fn_<addr>.dis: exact nds32 objdump listing of each function body (from the Ghidra inventory
  decomp/inventory/functions-raw.txt, which also lists callers, callees, RAM and peripheral addresses).
- decomp/per_tick.c: the finished per-tick path (120 routines). Reuse its names when calling those routines.
- ref/it83xx-registers.h: peripheral register map (0xf01xxx, 0xf02xxx).
- /home/builder/projects/rog-xbox-ally-x-controller-latency/BOOT-AND-EC.md and ana/recovery/*.dis: boot code,
  loader entry and EC link notes.
- To disassemble data or code outside a listing: tools/build/binutils/objdump -D -b binary -m n1h_v3
  --start-address=0x.. --stop-address=0x.. ana/keyA.bin (run from /home/builder/projects/x20-mcu-fw).

Output format (one C file per batch, decomp/src/<batch>.c)
- One block per function: a comment line "/* 0x<addr> <what it does>. DONE */" (or SUMMARY, see below), then
  C-like pseudocode. Function name after what it does. Keep the file header as in per_tick.c.
- RAM: gXXXXX = byte at 0xXXXXX (gp = 0x80000, so lbi.gp [+#0x52a] is g8052a). Use le16(&g...) / le32 for wider
  reads when the code reads them as such. Peripherals: REG8(0xf01xxx) etc. plus the register name from the header
  file in a comment when known.
- DONE = every instruction accounted for. SUMMARY = only allowed for long feature code whose exact arithmetic
  does not matter for timing, boot or the EC link; must still list every callee, every RAM and peripheral
  address written, and every loop. Boot, loader, interrupts, EC link, flash and init must be DONE.
- Unknown callees: call them sub_<addr>() and say "see <batch>" only if known.
- Switch tables: decode the table (halfword or word offsets) and write the cases.
- Comments only where the reason is not obvious. No restating the code.

NDS32 facts that caused errors before
- slt, slti, slt45, slti45 are UNSIGNED compares. slts, sltsi, slts45, sltsi45 are signed.
- lbi/lhi/lb/lh zero-extend. lbsi/lhsi/lbs/lhs sign-extend. seb/seh sign-extend, zeb/zeh zero-extend.
- divr unsigned, divsr signed (quotient and remainder).
- push25 Re, #imm: stores r6..Re, fp, gp, lp; sp -= imm. When Re >= r8 it also sets r8 = pc & ~3 (used for
  pc-relative data). pop25 Re, #imm: sp += imm, reloads, returns.
- ret5 / ret = return. jral = indirect call. jr = indirect jump (switch or tail call).
- beqzs8 / bnezs8 test r15 (ta). slts45 / slt45 write r15.
- sethi rX, #imm sets rX = imm << 12.
- fexti33 rX, #n = andi rX, (1 << (n+1)) - 1 (keeps bits 0..n). bmski33 rX, #n = andi rX, 1 << n.
  Source: binutils-2_40 bfd/elf32-nds32.c, 16-to-32-bit conversion.
- Angles in the stick code are half degrees. Do not guess units elsewhere; say "unit unknown".

Checking
- Cross-check every RAM address against the inventory line of the function.
- If an instruction cannot be explained, write it out as a quoted instruction in a comment and mark the block
  PARTIAL. Never invent behavior.
