/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (c) 2026 kelexine
 *
 * Minimal Linux 7.3 compatibility helpers for MediaTek MT6765 forward-ported
 * drivers. Prefer direct Linux 7.3 APIs in newly touched code; keep only
 * well-typed shared helpers here.
 */

#ifndef _MTK_COMPAT_H_
#define _MTK_COMPAT_H_

#include <linux/version.h>
#include <linux/types.h>
#include <linux/time64.h>
#include <linux/ktime.h>
#include <linux/device.h>
#include <linux/pm_wakeup.h>
#include <linux/proc_fs.h>
#include <linux/timer.h>
#include <linux/sched/clock.h>
#include <linux/topology.h>
#include <linux/arch_topology.h>

static inline int mtk_arch_cpu_cluster_id(int cpu)
{
	int id = topology_physical_package_id(cpu);

	return id >= 0 ? id : 0;
}

static inline int mtk_arch_nr_clusters(void)
{
	int cpu, max_id = 0;

	for_each_possible_cpu(cpu) {
		int id = mtk_arch_cpu_cluster_id(cpu);

		if (id > max_id)
			max_id = id;
	}
	return max_id + 1;
}

/* timeval / do_gettimeofday replacement using ktime_get_real_ts64 */
static inline void mtk_get_real_time(s64 *sec, long *usec)
{
	struct timespec64 ts;

	ktime_get_real_ts64(&ts);
	if (sec)
		*sec = ts.tv_sec;
	if (usec)
		*usec = ts.tv_nsec / NSEC_PER_USEC;
}

/* monotonic raw time helper */
static inline void mtk_get_mono_time(s64 *sec, long *nsec)
{
	struct timespec64 ts;

	ktime_get_ts64(&ts);
	if (sec)
		*sec = ts.tv_sec;
	if (nsec)
		*nsec = ts.tv_nsec;
}

/* Safe wrapper for legacy wakeup_source registration */
static inline struct wakeup_source *mtk_wakeup_source_create(struct device *dev,
							     const char *name)
{
	return wakeup_source_register(dev, name);
}

static inline void mtk_wakeup_source_destroy(struct wakeup_source *ws)
{
	if (ws)
		wakeup_source_unregister(ws);
}

#endif /* _MTK_COMPAT_H_ */
