# x20-mcu-fw

Analysis of the RC74XA controller MCU firmware (ITE IT8297, NDS32 core) on the ROG Xbox Ally X. Firmware version FGA80101.RC74XA.322.

The ASUS/ITE firmware image and update tool are not included. See `VENDOR-FILES.md` for the official source and the SHA-256 hashes, and for how to split the official image into the bank images this repo analyzes.

- `decomp/` full hand decompilation. `per_tick.c` and `src/*.c` are the routines, one C-style block each. `inventory/` has the function inventory, the pointer tables, the data map (`data-map.md`) and the code-gap map (`code-gaps.txt`). `CONVENTIONS.md` is the decompilation ruleset. `all/*.dis` is the per-routine disassembly.
- `ana/` raw full-image disassembly and notes (no firmware binaries).
- `ref/` peripheral register map.
- `recovery-tools/` scripts.

All 960 inventory functions are decompiled. Every non-function byte of bank A is classified in `decomp/inventory/data-map.md` and `decomp/inventory/code-gaps.txt`.
