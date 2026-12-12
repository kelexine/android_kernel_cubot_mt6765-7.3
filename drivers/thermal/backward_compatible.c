// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (c) 2019 MediaTek Inc.
 */

#define pr_fmt(fmt) KBUILD_MODNAME ": " fmt

#include <linux/module.h>
#include <linux/thermal.h>

#include "thermal_core.h"

static void backward_compatible_set_target(struct thermal_instance *instance,
					   unsigned int target)
{
	instance->target = target;
	instance->initialized = true;
	thermal_cdev_update_nocheck(instance->cdev);
}

/**
 * backward_compatible_trip_crossed - update cooler state on trip crossing
 * @tz: thermal_zone_device
 * @trip: the trip point
 * @upward: whether the trip was crossed upward
 */
static void backward_compatible_trip_crossed(struct thermal_zone_device *tz,
					     const struct thermal_trip *trip,
					     bool upward)
{
	const struct thermal_trip_desc *td = trip_to_trip_desc(trip);
	struct thermal_instance *instance;

	lockdep_assert_held(&tz->lock);

	list_for_each_entry(instance, &td->thermal_instances, trip_node)
		backward_compatible_set_target(instance, upward ? 1 : 0);
}

static void backward_compatible_manage(struct thermal_zone_device *tz)
{
	const struct thermal_trip_desc *td;
	struct thermal_instance *instance;

	lockdep_assert_held(&tz->lock);

	for_each_trip_desc(tz, td) {
		const struct thermal_trip *trip = &td->trip;
		unsigned int target;

		if (trip->temperature == THERMAL_TEMP_INVALID)
			continue;

		target = (tz->temperature >= trip->temperature) ? 1 : 0;
		list_for_each_entry(instance, &td->thermal_instances, trip_node)
			backward_compatible_set_target(instance, target);
	}
}

static struct thermal_governor thermal_gov_backward_compatible = {
	.name = "backward_compatible",
	.trip_crossed = backward_compatible_trip_crossed,
	.manage = backward_compatible_manage,
};
THERMAL_GOVERNOR_DECLARE(thermal_gov_backward_compatible);
