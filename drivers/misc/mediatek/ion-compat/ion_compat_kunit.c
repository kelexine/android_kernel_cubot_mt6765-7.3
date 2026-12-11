// SPDX-License-Identifier: GPL-2.0
/*
 * KUnit test suite for MediaTek ION compatibility layer over DMA-BUF heaps.
 *
 * Author: kelexine <https://github.com/kelexine>
 */

#include <kunit/test.h>
#include <linux/dma-buf.h>
#include <linux/err.h>
#include <linux/module.h>
#include <linux/string.h>

#include "include/ion_priv.h"
#include "include/mtk_ion.h"

static void ion_compat_test_alloc_map_free(struct kunit *test)
{
	struct ion_client *client;
	struct ion_handle *handle;
	u32 *vaddr, *vaddr2;
	size_t before;

	KUNIT_ASSERT_NOT_NULL(test, g_ion_device);
	before = ion_mm_heap_total_memory();

	client = ion_client_create(g_ion_device, "kunit-basic");
	KUNIT_ASSERT_FALSE(test, IS_ERR_OR_NULL(client));

	handle = ion_alloc(client, PAGE_SIZE * 2, PAGE_SIZE,
			   ION_HEAP_MULTIMEDIA_MASK, ION_FLAG_CACHED);
	KUNIT_ASSERT_FALSE(test, IS_ERR_OR_NULL(handle));
	KUNIT_EXPECT_EQ(test, handle->buffer->size, (size_t)(PAGE_SIZE * 2));
	KUNIT_EXPECT_EQ(test, (unsigned int)handle->buffer->heap->type,
			(unsigned int)ION_HEAP_TYPE_MULTIMEDIA);
	KUNIT_EXPECT_EQ(test, ion_mm_heap_total_memory(),
			before + PAGE_SIZE * 2);

	vaddr = ion_map_kernel(client, handle);
	KUNIT_ASSERT_FALSE(test, IS_ERR_OR_NULL(vaddr));
	vaddr[0] = 0xdeadbeef;
	vaddr[1024] = 0xcafebabe;

	/* Second kmap should increment refcount and return the same vaddr */
	vaddr2 = ion_map_kernel(client, handle);
	KUNIT_EXPECT_PTR_EQ(test, vaddr2, vaddr);
	KUNIT_EXPECT_EQ(test, vaddr2[0], 0xdeadbeefU);
	KUNIT_EXPECT_EQ(test, vaddr2[1024], 0xcafebabeU);

	ion_unmap_kernel(client, handle);
	ion_unmap_kernel(client, handle);

	ion_free(client, handle);
	KUNIT_EXPECT_EQ(test, ion_mm_heap_total_memory(), before);

	ion_client_destroy(client);
}

static void ion_compat_test_share_import_refcount(struct kunit *test)
{
	struct ion_client *c1, *c2;
	struct ion_handle *h1, *h1_dup, *h2;
	struct dma_buf *dmabuf;
	struct ion_mm_data mm_set, mm_get;
	int ret;

	KUNIT_ASSERT_NOT_NULL(test, g_ion_device);

	c1 = ion_client_create(g_ion_device, "kunit-c1");
	c2 = ion_client_create(g_ion_device, "kunit-c2");
	KUNIT_ASSERT_FALSE(test, IS_ERR_OR_NULL(c1));
	KUNIT_ASSERT_FALSE(test, IS_ERR_OR_NULL(c2));

	h1 = ion_alloc(c1, PAGE_SIZE, PAGE_SIZE, ION_HEAP_MULTIMEDIA_MASK,
		       ION_FLAG_CACHED);
	KUNIT_ASSERT_FALSE(test, IS_ERR_OR_NULL(h1));

	/* Attach MTK debug & SF metadata to the buffer via c1 */
	memset(&mm_set, 0, sizeof(mm_set));
	mm_set.mm_cmd = ION_MM_SET_DEBUG_INFO;
	mm_set.buf_debug_info_param.kernel_handle = h1;
	strscpy(mm_set.buf_debug_info_param.dbg_name, "kunit-buf",
		sizeof(mm_set.buf_debug_info_param.dbg_name));
	mm_set.buf_debug_info_param.value1 = 0x11;
	mm_set.buf_debug_info_param.value4 = 0x44;
	ret = ion_kernel_ioctl(c1, ION_CMD_MULTIMEDIA, (unsigned long)&mm_set);
	KUNIT_EXPECT_EQ(test, ret, 0);

	dmabuf = ion_share_dma_buf(c1, h1);
	KUNIT_ASSERT_FALSE(test, IS_ERR_OR_NULL(dmabuf));

	/* Importing into same client deduplicates handle and bumps kref */
	h1_dup = ion_import_dma_buf(c1, dmabuf);
	KUNIT_EXPECT_PTR_EQ(test, h1_dup, h1);

	/* Importing into second client creates distinct handle on same buffer */
	h2 = ion_import_dma_buf(c2, dmabuf);
	KUNIT_ASSERT_FALSE(test, IS_ERR_OR_NULL(h2));
	KUNIT_EXPECT_PTR_NE(test, h2, h1);
	KUNIT_EXPECT_PTR_EQ(test, h2->buffer, h1->buffer);

	/* Verify metadata survives cross-client import */
	memset(&mm_get, 0, sizeof(mm_get));
	mm_get.mm_cmd = ION_MM_GET_DEBUG_INFO;
	mm_get.buf_debug_info_param.kernel_handle = h2;
	ret = ion_kernel_ioctl(c2, ION_CMD_MULTIMEDIA, (unsigned long)&mm_get);
	KUNIT_EXPECT_EQ(test, ret, 0);
	KUNIT_EXPECT_STREQ(test, mm_get.buf_debug_info_param.dbg_name,
			   "kunit-buf");
	KUNIT_EXPECT_EQ(test, mm_get.buf_debug_info_param.value1, 0x11U);
	KUNIT_EXPECT_EQ(test, mm_get.buf_debug_info_param.value4, 0x44U);

	/* Drop c1 handles & dmabuf; buffer must remain alive via c2 */
	ion_free(c1, h1_dup);
	ion_free(c1, h1);
	dma_buf_put(dmabuf);

	memset(&mm_get, 0, sizeof(mm_get));
	mm_get.mm_cmd = ION_MM_GET_DEBUG_INFO;
	mm_get.buf_debug_info_param.kernel_handle = h2;
	ret = ion_kernel_ioctl(c2, ION_CMD_MULTIMEDIA, (unsigned long)&mm_get);
	KUNIT_EXPECT_EQ(test, ret, 0);
	KUNIT_EXPECT_EQ(test, mm_get.buf_debug_info_param.value4, 0x44U);

	ion_free(c2, h2);
	ion_client_destroy(c1);
	ion_client_destroy(c2);
}

static void ion_compat_test_mm_config_and_sf_info(struct kunit *test)
{
	struct ion_client *client;
	struct ion_handle *handle;
	struct ion_mm_data data;
	int ret;

	KUNIT_ASSERT_NOT_NULL(test, g_ion_device);
	client = ion_client_create(g_ion_device, "kunit-mm");
	KUNIT_ASSERT_FALSE(test, IS_ERR_OR_NULL(client));

	handle = ion_alloc(client, PAGE_SIZE, PAGE_SIZE,
			   ION_HEAP_MULTIMEDIA_MASK, ION_FLAG_CACHED);
	KUNIT_ASSERT_FALSE(test, IS_ERR_OR_NULL(handle));

	/* First config succeeds */
	memset(&data, 0, sizeof(data));
	data.mm_cmd = ION_MM_CONFIG_BUFFER;
	data.config_buffer_param.kernel_handle = handle;
	data.config_buffer_param.module_id = 1;
	data.config_buffer_param.security = 0;
	data.config_buffer_param.coherent = 1;
	ret = ion_kernel_ioctl(client, ION_CMD_MULTIMEDIA,
			       (unsigned long)&data);
	KUNIT_EXPECT_EQ(test, ret, 0);

	/* Identical re-config is idempotent */
	ret = ion_kernel_ioctl(client, ION_CMD_MULTIMEDIA,
			       (unsigned long)&data);
	KUNIT_EXPECT_EQ(test, ret, 0);

	/* Conflicting re-config returns ION_ERROR_CONFIG_LOCKED */
	data.config_buffer_param.module_id = 2;
	ret = ion_kernel_ioctl(client, ION_CMD_MULTIMEDIA,
			       (unsigned long)&data);
	KUNIT_EXPECT_EQ(test, ret, (int)ION_ERROR_CONFIG_LOCKED);

	/* SurfaceFlinger buf info round-trip */
	memset(&data, 0, sizeof(data));
	data.mm_cmd = ION_MM_SET_SF_BUF_INFO;
	data.sf_buf_info_param.kernel_handle = handle;
	data.sf_buf_info_param.info[0] = 0x12345678;
	data.sf_buf_info_param.info[15] = 0x87654321;
	ret = ion_kernel_ioctl(client, ION_CMD_MULTIMEDIA,
			       (unsigned long)&data);
	KUNIT_EXPECT_EQ(test, ret, 0);

	memset(&data, 0, sizeof(data));
	data.mm_cmd = ION_MM_GET_SF_BUF_INFO;
	data.sf_buf_info_param.kernel_handle = handle;
	ret = ion_kernel_ioctl(client, ION_CMD_MULTIMEDIA,
			       (unsigned long)&data);
	KUNIT_EXPECT_EQ(test, ret, 0);
	KUNIT_EXPECT_EQ(test, data.sf_buf_info_param.info[0], 0x12345678U);
	KUNIT_EXPECT_EQ(test, data.sf_buf_info_param.info[15], 0x87654321U);

	ion_free(client, handle);
	ion_client_destroy(client);
}

static void ion_compat_test_error_paths(struct kunit *test)
{
	struct ion_client *client;
	struct ion_handle *handle;

	KUNIT_ASSERT_NOT_NULL(test, g_ion_device);
	client = ion_client_create(g_ion_device, "kunit-err");
	KUNIT_ASSERT_FALSE(test, IS_ERR_OR_NULL(client));

	/* Zero length rejected */
	handle = ion_alloc(client, 0, PAGE_SIZE, ION_HEAP_MULTIMEDIA_MASK, 0);
	KUNIT_EXPECT_TRUE(test, IS_ERR(handle));

	/* Overflow length rejected */
	handle = ion_alloc(client, SIZE_MAX, PAGE_SIZE,
			   ION_HEAP_MULTIMEDIA_MASK, 0);
	KUNIT_EXPECT_TRUE(test, IS_ERR(handle));

	/* Non-existent heap mask rejected */
	handle = ion_alloc(client, PAGE_SIZE, PAGE_SIZE, BIT(31), 0);
	KUNIT_EXPECT_TRUE(test, IS_ERR(handle));

	/* Invalid fd import rejected */
	handle = ion_import_dma_buf_fd(client, -1);
	KUNIT_EXPECT_TRUE(test, IS_ERR(handle));

	ion_client_destroy(client);
}

static void ion_compat_test_abi_sizes(struct kunit *test)
{
	/* Verify 4.19 ABI struct sizes match userspace expectations */
	KUNIT_EXPECT_EQ(test, sizeof(struct ion_mm_buf_debug_info),
			sizeof(struct ion_mm_sf_buf_info));
	KUNIT_EXPECT_EQ(test, sizeof(struct ion_fd_data), (size_t)8);
	KUNIT_EXPECT_EQ(test, sizeof(struct ion_handle_data), (size_t)4);
}

static struct kunit_case ion_compat_test_cases[] = {
	KUNIT_CASE(ion_compat_test_alloc_map_free),
	KUNIT_CASE(ion_compat_test_share_import_refcount),
	KUNIT_CASE(ion_compat_test_mm_config_and_sf_info),
	KUNIT_CASE(ion_compat_test_error_paths),
	KUNIT_CASE(ion_compat_test_abi_sizes),
	{}
};

static struct kunit_suite ion_compat_test_suite = {
	.name = "mtk-ion-compat",
	.test_cases = ion_compat_test_cases,
};

kunit_test_suite(ion_compat_test_suite);

MODULE_DESCRIPTION("KUnit tests for MediaTek ION Compatibility Layer");
MODULE_AUTHOR("kelexine <https://github.com/kelexine>");
MODULE_LICENSE("GPL");
MODULE_IMPORT_NS("DMA_BUF");
