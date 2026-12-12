# SPDX-License-Identifier: GPL-2.0
#
# MediaTek SoC drivers Makefile
#

export MTK_PLATFORM := $(subst ",,$(CONFIG_MTK_PLATFORM))

subdir-ccflags-y += -I$(srctree)/drivers/misc/mediatek/include
subdir-ccflags-y += -I$(srctree)/drivers/misc/mediatek/include/mt-plat/$(MTK_PLATFORM)/include
subdir-ccflags-y += -I$(srctree)/drivers/misc/mediatek/include/mt-plat
subdir-ccflags-$(CONFIG_MTK_ION) += -I$(srctree)/drivers/misc/mediatek/ion-compat/include
subdir-ccflags-$(CONFIG_MTK_CMDQ_V3) += -I$(srctree)/drivers/misc/mediatek/cmdq/mailbox/include

obj-$(CONFIG_MTK_BOOT) += boot/
obj-$(CONFIG_MTK_BTIF) += btif/
obj-$(CONFIG_MTK_ECCCI_C2K) += c2k_usb/
obj-$(CONFIG_MTK_CCCI_DEVICES) += ccci_util/
obj-$(CONFIG_MTK_NET_CCMNI) += ccmni/
obj-$(CONFIG_MTK_CONN_MD) += conn_md/
obj-$(CONFIG_MTK_COMBO) += connectivity/
obj-$(CONFIG_MTK_ECCCI_DRIVER) += eccci/
obj-$(CONFIG_MTK_AMMS) += memory-amms/
obj-$(CONFIG_MTK_BLOCK_TAG) += blocktag/
obj-$(CONFIG_MEDIATEK_CACHE_API) += cache/
obj-$(CONFIG_MTK_ATF_LOGGER) += atf/
obj-$(CONFIG_MACH_MT6765) += mtk_port_stubs.o
CFLAGS_mtk_port_stubs.o += -I$(srctree)/drivers/misc/mediatek/thermal/$(MTK_PLATFORM)/inc -I$(srctree)/drivers/gpu/mediatek/gpufreq/include
obj-y += base/
obj-$(CONFIG_MTK_CLK_BUFFER) += clkbuf/
obj-$(CONFIG_MTK_CM_MGR) += cm_mgr/
obj-$(CONFIG_MTK_CMDQ_V3) += cmdq/
obj-$(CONFIG_MTK_CMDQ_V3) += mdp/
obj-$(CONFIG_MTK_PLAT_SRAM_FLAG) += debug_latch/
obj-$(CONFIG_MTK_DRAMC_LEGACY) += dramc/
obj-$(CONFIG_MTK_DVFSRC_LEGACY) += dvfsrc/
obj-$(CONFIG_MTK_EMI_LEGACY) += emi/
obj-$(CONFIG_MTK_FB) += ext_disp/
obj-$(CONFIG_MTK_GIC_EXT) += ext_gic/
obj-$(CONFIG_MTK_SYS_CIRQ) += cirq/
obj-$(CONFIG_MTK_FLASHLIGHT) += flashlight/
obj-$(CONFIG_RT_FLASHLIGHT) += flashlight/richtek/
obj-$(CONFIG_MTK_ION) += ion-compat/
obj-$(CONFIG_MTK_LCM) += lcm/
obj-$(CONFIG_MTK_LEDS) += leds/
obj-$(CONFIG_MTK_M4U) += m4u/
obj-$(CONFIG_MTK_SMI_EXT) += mmdvfs/
obj-$(CONFIG_MMPROFILE) += mmp/
obj-$(CONFIG_MFD_MT6370_PMU) += pmic/
obj-$(CONFIG_MTK_POWER_THROTTLING_COMMON) += power_throttling/
obj-$(CONFIG_MTK_QOS_FRAMEWORK) += qos/
obj-$(CONFIG_RT_REGMAP) += rt-regmap/
obj-$(CONFIG_MTK_SMI_EXT) += smi/
obj-$(CONFIG_MTK_TINYSYS_SSPM_SUPPORT) += sspm/
obj-$(CONFIG_MTK_SYNC) += sync/
obj-$(CONFIG_MTK_USB_TYPEC) += typec/
obj-$(CONFIG_USB_MTK_HDRC) += usb20/
obj-$(CONFIG_USB_MTK_HDRC) += usb_boost/
obj-$(CONFIG_MTK_FB) += video/
obj-y += timer/
obj-$(CONFIG_MTK_IMGSENSOR) += imgsensor/src/
obj-$(CONFIG_MTK_CAMERA_ISP) += cameraisp/
obj-$(CONFIG_MTK_LENS) += lens/
obj-$(CONFIG_MTK_CAM_CAL) += cam_cal/
obj-$(CONFIG_MTK_CCU) += ccu/src/
obj-$(CONFIG_MTK_JPEG) += jpeg/
obj-$(CONFIG_MTK_VIDEOCODEC_DRIVER) += videocodec/
obj-$(CONFIG_MTK_TINYSYS_SCP_SUPPORT) += scp/
obj-$(CONFIG_MTK_SENSOR_SUPPORT) += sensors-1.0/
obj-$(CONFIG_MTK_LEGACY_THERMAL) += thermal/
