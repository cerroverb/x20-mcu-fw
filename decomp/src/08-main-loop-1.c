/*
 * RC74XA controller MCU firmware v322 (FGA80101.RC74XA.322), bank A.
 * Hand decompilation, batch 08-main-loop-1, read from decomp/all/fn_<addr>.dis (stock image).
 * RAM: g8xxxx = byte at 0x8xxxx (gp = 0x80000). Peripherals 0xf01xxx / 0xf02xxx (IT83xx map).
 * Status per function: DONE = every instruction accounted for.
 */

/* 0x3b70 empty (ret5). Only caller: idle hook 0x9188 (call at 0x918a), see main loop 0x248c in per_tick.c.
 * The idle hook therefore does no work beyond 0x9170 (int_mask = 0x40010002). DONE */
void idle_hook_part1(void) {}

/* 0x73cc returns 0xff. Only caller: main loop 0x248c (call at 0x2490). DONE */
u8 main_loop_query_73cc(void)
{
	return 0xff;
}
