// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2019 MediaTek Inc.
 *
 * MSDC inline crypto (non-CQE path), exposed through blk_crypto_profile.
 */

#include <linux/blk-crypto.h>
#include <linux/blk-crypto-profile.h>
#include <linux/mmc/host.h>

#include "mtk_sd.h"

/* The non-CQE MSDC AES engine has exactly one key context (GP1). */
#define MSDC_CRYPTO_NUM_SLOTS		1
/* IV is built from CTR0/CTR1, i.e. a 64-bit data unit number. */
#define MSDC_CRYPTO_MAX_DUN_BYTES	8
/* AES-XTS, 512B and 4KiB data units */
#define MSDC_CRYPTO_SDUS_MASK		(512 | 4096)
#define MSDC_CRYPTO_KEY_SIZE_256	2
#define MSDC_CRYPTO_KEY_HALF		32

static inline struct msdc_host *
msdc_host_from_profile(struct blk_crypto_profile *profile)
{
	return mmc_priv(mmc_from_crypto_profile(profile));
}

static void msdc_crypto_bypass(struct msdc_host *host)
{
	void __iomem *base = host->base;

	/* disable AES path by setting the bypass bit */
	if ((readl(base + MSDC_AES_SWST) & MSDC_AES_BYPASS) == 0)
		MSDC_SET_BIT32(base + MSDC_AES_SWST, MSDC_AES_BYPASS);
}

static int msdc_crypto_keyslot_program(struct blk_crypto_profile *profile,
				       const struct blk_crypto_key *key,
				       unsigned int slot)
{
	struct msdc_host *host = msdc_host_from_profile(profile);
	void __iomem *base = host->base;
	const u8 *bytes = key->bytes;
	u32 aes_key[MSDC_CRYPTO_KEY_HALF / 4];
	u32 aes_tkey[MSDC_CRYPTO_KEY_HALF / 4];
	u32 config;
	int i;

	if (key->size != 2 * MSDC_CRYPTO_KEY_HALF)
		return -EOPNOTSUPP;

	memcpy(aes_key, bytes, MSDC_CRYPTO_KEY_HALF);
	memcpy(aes_tkey, bytes + MSDC_CRYPTO_KEY_HALF, MSDC_CRYPTO_KEY_HALF);

	/* never reconfigure the engine while it is in the data path */
	msdc_crypto_bypass(host);

	config = key->crypto_cfg.data_unit_size << 16 |
		 MSDC_CRYPTO_KEY_SIZE_256 << 8 |
		 MSDC_CRYPTO_ALG_AES_XTS;

	MSDC_WRITE32(base + MSDC_AES_CFG_GP1, 0);
	MSDC_SET_BIT32(base + MSDC_AES_CFG_GP1, config);
	if (!readl(base + MSDC_AES_CFG_GP1)) {
		pr_notice("%s: write aes config fail 0x%x\n", __func__, config);
		return -EIO;
	}

	for (i = 0; i < 4; i++)
		writel(0, base + MSDC_AES_IV0_GP1 + i * 4);
	for (i = 0; i < ARRAY_SIZE(aes_key); i++)
		writel(aes_key[i], base + MSDC_AES_KEY_GP1 + i * 4);
	for (i = 0; i < ARRAY_SIZE(aes_tkey); i++)
		writel(aes_tkey[i], base + MSDC_AES_TKEY_GP1 + i * 4);

	memzero_explicit(aes_key, sizeof(aes_key));
	memzero_explicit(aes_tkey, sizeof(aes_tkey));
	return 0;
}

static int msdc_crypto_keyslot_evict(struct blk_crypto_profile *profile,
				     const struct blk_crypto_key *key,
				     unsigned int slot)
{
	struct msdc_host *host = msdc_host_from_profile(profile);
	void __iomem *base = host->base;
	int i;

	msdc_crypto_bypass(host);
	MSDC_WRITE32(base + MSDC_AES_CFG_GP1, 0);
	for (i = 0; i < MSDC_CRYPTO_KEY_HALF / 4; i++) {
		writel(0, base + MSDC_AES_KEY_GP1 + i * 4);
		writel(0, base + MSDC_AES_TKEY_GP1 + i * 4);
	}
	return 0;
}

static const struct blk_crypto_ll_ops msdc_crypto_ops = {
	.keyslot_program	= msdc_crypto_keyslot_program,
	.keyslot_evict		= msdc_crypto_keyslot_evict,
};

/* Set the IV and switch the AES path on for one data request. */
static int msdc_crypto_set_iv(struct msdc_host *host, u64 dun, int ddir)
{
	void __iomem *base = host->base;
	unsigned long polling_tmo;
	u32 start = (ddir == WRITE) ? MSDC_AES_SWITCH_START_ENC :
				      MSDC_AES_SWITCH_START_DEC;

	if ((readl(base + MSDC_AES_CFG_GP1) & MSDC_AES_MODE_1) !=
	    MSDC_CRYPTO_ALG_AES_XTS) {
		pr_notice("msdc unknown aes mode 0x%x\n",
			  readl(base + MSDC_AES_CFG_GP1) & MSDC_AES_MODE_1);
		msdc_dump_info(NULL, 0, NULL, host->id);
		return -EINVAL;
	}

	/* 1. set IV */
	writel(lower_32_bits(dun), base + MSDC_AES_CTR0_GP1);
	writel(upper_32_bits(dun), base + MSDC_AES_CTR1_GP1);
	writel(0, base + MSDC_AES_CTR2_GP1);
	writel(0, base + MSDC_AES_CTR3_GP1);

	/* 2. enable AES path */
	MSDC_CLR_BIT32(base + MSDC_AES_SWST, MSDC_AES_BYPASS);

	/* 3. AES switch start (flush the configuration) */
	MSDC_SET_BIT32(base + MSDC_AES_SWST, start);
	polling_tmo = jiffies + HZ * 3;
	while (readl(base + MSDC_AES_SWST) & start) {
		if (time_after(jiffies, polling_tmo)) {
			pr_notice("msdc error: trigger AES %s timeout!\n",
				  ddir == WRITE ? "ENC" : "DEC");
			return -ETIMEDOUT;
		}
	}
	return 0;
}

/**
 * msdc_crypto_pre_req - prepare the AES path for a data request
 * @host: msdc host
 * @mrq: the request about to be started in DMA mode
 *
 * Return: 0 on success (including the non-encrypted case), -errno otherwise.
 */
int msdc_crypto_pre_req(struct msdc_host *host, struct mmc_request *mrq)
{
	int ddir;

	if (!(host->mmc->caps2 & MMC_CAP2_CRYPTO))
		return 0;

	if (!mrq->crypto_ctx || !mrq->data) {
		msdc_crypto_bypass(host);
		return 0;
	}

	ddir = (mrq->data->flags & MMC_DATA_WRITE) ? WRITE : READ;
	return msdc_crypto_set_iv(host, mrq->crypto_ctx->bc_dun[0], ddir);
}

/* Put the AES path back in bypass once the data phase is over. */
void msdc_crypto_post_req(struct msdc_host *host)
{
	if (host->mmc->caps2 & MMC_CAP2_CRYPTO)
		msdc_crypto_bypass(host);
}

/**
 * msdc_crypto_init - register the MSDC AES engine with blk-crypto
 * @mmc: the eMMC host
 *
 * On failure MMC_CAP2_CRYPTO is left clear and the host works without inline
 * encryption.
 */
void msdc_crypto_init(struct mmc_host *mmc)
{
	struct blk_crypto_profile *profile = &mmc->crypto_profile;
	struct device *dev = mmc_dev(mmc);
	struct msdc_host *host = mmc_priv(mmc);
	int err;

	if (!host->aes_clk_ctl || !host->base)
		return;

	err = devm_blk_crypto_profile_init(dev, profile,
					   MSDC_CRYPTO_NUM_SLOTS);
	if (err) {
		dev_warn(dev, "failed to init crypto profile: %d\n", err);
		return;
	}

	profile->ll_ops = msdc_crypto_ops;
	profile->dev = dev;
	profile->max_dun_bytes_supported = MSDC_CRYPTO_MAX_DUN_BYTES;
	profile->key_types_supported = BLK_CRYPTO_KEY_TYPE_RAW;
	profile->modes_supported[BLK_ENCRYPTION_MODE_AES_256_XTS] =
		MSDC_CRYPTO_SDUS_MASK;

	/* start from a known state */
	msdc_crypto_keyslot_evict(profile, NULL, 0);
	mmc->caps2 |= MMC_CAP2_CRYPTO;
}
