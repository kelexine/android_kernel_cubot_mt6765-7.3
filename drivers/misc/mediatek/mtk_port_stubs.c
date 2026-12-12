// SPDX-License-Identifier: GPL-2.0
/*
 * Temporary weak stubs for not-yet-ported MTK subsystems.
 * Every entry here is tracked in porting/STUBS.md and must be removed
 * when its owning subsystem is ported.
 */

#include <linux/kernel.h>
#include <linux/export.h>
#include <mt-plat/aee.h>
#include <mt-plat/cpu_ctrl.h>
#include <mach/mtk_thermal.h>
#include "performance/include/topo_ctrl.h"

/* Owned by Subsystem 18 (thermal) */
void __weak get_thermal_slope_intercept(struct TS_PTPOD *ts_info,
					enum thermal_bank_name ts_bank)
{
}
EXPORT_SYMBOL(get_thermal_slope_intercept);

int __weak get_immediate_cpuL_wrap(void)
{
	return 25000;
}
EXPORT_SYMBOL(get_immediate_cpuL_wrap);

int __weak get_immediate_cpuLL_wrap(void)
{
	return 25000;
}
EXPORT_SYMBOL(get_immediate_cpuLL_wrap);

void __weak mtkTTimer_cancel_timer(void)
{
}
EXPORT_SYMBOL(mtkTTimer_cancel_timer);

void __weak mtkTTimer_start_timer(void)
{
}
EXPORT_SYMBOL(mtkTTimer_start_timer);

/* Owned by Subsystem 19 (aee/ram_console) */
void __weak aee_sram_printk(const char *fmt, ...)
{
}
EXPORT_SYMBOL(aee_sram_printk);

/* Owned by Subsystem 19 (performance/boost_ctrl/cpu_ctrl) */
int __weak update_userlimit_cpu_freq(int kicker, int num_cluster,
				     struct cpu_ctrl_data *freq_limit)
{
	return 0;
}
EXPORT_SYMBOL(update_userlimit_cpu_freq);

/* Owned by Subsystem 19 (performance/boost_ctrl/topo_ctrl) */
int __weak topo_ctrl_get_nr_clusters(void)
{
	return 2;
}
EXPORT_SYMBOL(topo_ctrl_get_nr_clusters);
