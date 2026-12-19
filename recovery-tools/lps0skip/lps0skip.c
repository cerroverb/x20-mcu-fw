// SPDX-License-Identifier: GPL-2.0
/*
 * Recovery test tool for the X20 controller. On s2idle resume the kernel tells the EC "standby exit"
 * and "screen on", after which the EC starts the controller sticks. This probe can drop those two
 * notifications so the freshly powered controller stays in its idle state.
 *
 * Probe layout follows linux/samples/kprobes/kprobe_example.c. Skipping a function by moving the
 * instruction pointer to an empty function follows arch/x86/lib/error-inject.c (just_return_func).
 */
#include <linux/kprobes.h>
#include <linux/module.h>

#define MS_GUID_FIRST_DWORD 0x11e00d56
#define LPS0_SCREEN_ON 4
#define LPS0_MS_EXIT 8

static bool skip;
module_param(skip, bool, 0644);
MODULE_PARM_DESC(skip, "Drop the Microsoft standby exit and screen on notifications");

static unsigned long skipped;
module_param(skipped, ulong, 0444);

static noinline notrace void lps0skip_return(void)
{
}

/* acpi_sleep_run_lps0_dsm(unsigned int func, unsigned int func_mask, guid_t dsm_guid): di, si, dx:cx */
static int lps0skip_pre(struct kprobe *probe, struct pt_regs *regs)
{
	unsigned int func = regs->di;
	bool is_exit = (u32)regs->dx == MS_GUID_FIRST_DWORD &&
		       (func == LPS0_SCREEN_ON || func == LPS0_MS_EXIT);

	pr_info("lps0skip: func %u mask 0x%lx guid %016lx %016lx%s\n", func, regs->si, regs->dx,
		regs->cx, is_exit && skip ? " dropped" : "");
	if (!is_exit || !skip)
		return 0;
	skipped++;
	instruction_pointer_set(regs, (unsigned long)lps0skip_return);
	return 1;
}

static struct kprobe lps0skip_probe = {
	.symbol_name = "acpi_sleep_run_lps0_dsm",
	.pre_handler = lps0skip_pre,
};

static int __init lps0skip_init(void)
{
	return register_kprobe(&lps0skip_probe);
}

static void __exit lps0skip_exit(void)
{
	unregister_kprobe(&lps0skip_probe);
}

module_init(lps0skip_init);
module_exit(lps0skip_exit);
MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("Drop s2idle exit notifications (X20 controller recovery test)");
