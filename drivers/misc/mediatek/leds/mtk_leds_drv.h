/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2018 MediaTek Inc.
 *
 */

#include <linux/leds.h>
#include <mtk_leds_hal.h>

/****************************************************************************
 * LED DRV functions
 ***************************************************************************/

int setMaxbrightness(int max_level, int enable);

extern int mt65xx_leds_brightness_set(enum mt65xx_led_type type,
		enum led_brightness level);
#ifdef CONFIG_MTK_LEDS
extern int backlight_brightness_set(int level);
#else
#define backlight_brightness_set(level) do { } while (0)
#endif
void disp_aal_notify_backlight_changed(int bl_1024);
bool disp_aal_is_support(void);
int disp_bls_set_backlight(int level_1024);
int mtkfb_set_backlight_level(unsigned int level);
void disp_pq_notify_backlight_changed(int bl_1024);
extern int disp_bls_set_max_backlight(unsigned int level);
