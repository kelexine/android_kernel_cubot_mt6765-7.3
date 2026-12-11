// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (c) 2019 MediaTek Inc.
 */

#include <linux/slab.h>
#include "compat_mtk_disp_mgr.h"
#include "disp_drv_log.h"
#include "debug.h"
#include "primary_display.h"
#include "display_recorder.h"
#include "mtkfb_fence.h"
#include "disp_drv_platform.h"

#ifdef CONFIG_COMPAT

static void compat_to_disp_input_config(
	const struct compat_disp_input_config *src,
	struct disp_input_config *dst)
{
	dst->src_base_addr = compat_ptr(src->src_base_addr);
	dst->src_phy_addr = compat_ptr(src->src_phy_addr);
	dst->buffer_source = src->buffer_source;
	dst->security = src->security;
	dst->src_fmt = src->src_fmt;
	dst->src_alpha = src->src_alpha;
	dst->dst_alpha = src->dst_alpha;
	dst->yuv_range = src->yuv_range;
	dst->dataspace = src->dataspace;

	dst->layer_rotation = src->layer_rotation;
	dst->layer_type = src->layer_type;
	dst->video_rotation = src->video_rotation;

	dst->next_buff_idx = src->next_buff_idx;
	dst->src_fence_fd = src->src_fence_fd;
	dst->src_fence_struct = compat_ptr(src->src_fence_struct);

	dst->src_color_key = src->src_color_key;
	dst->frm_sequence = src->frm_sequence;
	dst->dim_color = src->dim_color;

	dst->dirty_roi_addr = compat_ptr(src->dirty_roi_addr);
	dst->dirty_roi_num = src->dirty_roi_num;

	dst->src_v_pitch = src->src_v_pitch;
	dst->src_pitch = src->src_pitch;
	dst->src_offset_x = src->src_offset_x;
	dst->src_offset_y = src->src_offset_y;
	dst->src_width = src->src_width;
	dst->src_height = src->src_height;
	dst->tgt_offset_x = src->tgt_offset_x;
	dst->tgt_offset_y = src->tgt_offset_y;
	dst->tgt_width = src->tgt_width;
	dst->tgt_height = src->tgt_height;

	dst->alpha_enable = src->alpha_enable;
	dst->alpha = src->alpha;
	dst->sur_aen = src->sur_aen;
	dst->src_use_color_key = src->src_use_color_key;
	dst->layer_id = src->layer_id;
	dst->layer_enable = src->layer_enable;

	dst->src_direct_link = src->src_direct_link;
	dst->isTdshp = src->isTdshp;
	dst->identity = src->identity;
	dst->connected_type = src->connected_type;
	dst->ext_sel_layer = src->ext_sel_layer;
	dst->compress = src->compress;
}

static void compat_to_disp_output_config(
	const struct compat_disp_output_config *src,
	struct disp_output_config *dst)
{
	dst->va = compat_ptr(src->va);
	dst->pa = compat_ptr(src->pa);
	dst->fmt = src->fmt;
	dst->x = src->x;
	dst->y = src->y;
	dst->width = src->width;
	dst->height = src->height;
	dst->pitch = src->pitch;
	dst->pitchUV = src->pitchUV;
	dst->security = src->security;
	dst->buff_idx = src->buff_idx;
	dst->interface_idx = src->interface_idx;
	dst->src_fence_fd = src->src_fence_fd;
	dst->src_fence_struct = compat_ptr(src->src_fence_struct);
	dst->frm_sequence = src->frm_sequence;
}

static void compat_to_disp_ccorr_config(
	const struct compat_disp_ccorr_config *src,
	struct disp_ccorr_config *dst)
{
	dst->is_dirty = src->is_dirty;
	dst->mode = src->mode;
	memcpy(dst->color_matrix, src->color_matrix,
	       sizeof(dst->color_matrix));
}

int _compat_ioctl_create_session(struct file *file, unsigned long arg)
{
	return file->f_op->unlocked_ioctl(file, DISP_IOCTL_CREATE_SESSION,
					  (unsigned long)compat_ptr(arg));
}

int _compat_ioctl_destroy_session(struct file *file, unsigned long arg)
{
	return file->f_op->unlocked_ioctl(file, DISP_IOCTL_DESTROY_SESSION,
					  (unsigned long)compat_ptr(arg));
}

int _compat_ioctl_trigger_session(struct file *file, unsigned long arg)
{
	return file->f_op->unlocked_ioctl(file, DISP_IOCTL_TRIGGER_SESSION,
					  (unsigned long)compat_ptr(arg));
}

int _compat_ioctl_prepare_present_fence(struct file *file, unsigned long arg)
{
	return file->f_op->unlocked_ioctl(file, DISP_IOCTL_GET_PRESENT_FENCE,
					  (unsigned long)compat_ptr(arg));
}

int _compat_ioctl_query_valid_layer(struct file *file, unsigned long arg)
{
	struct _compat_disp_layer_info data32;
	struct disp_layer_info data;
	long ret;
	int i;

	if (copy_from_user(&data32, compat_ptr(arg), sizeof(data32)))
		return -EFAULT;

	memset(&data, 0, sizeof(data));
	for (i = 0; i < 2; i++) {
		data.input_config[i] = data32.input_config[i] ?
			compat_ptr(data32.input_config[i]) : NULL;
		data.disp_mode[i] = data32.disp_mode[i];
		data.layer_num[i] = data32.layer_num[i];
		data.gles_head[i] = data32.gles_head[i];
		data.gles_tail[i] = data32.gles_tail[i];
		data.active_config_id[i] = data32.active_config_id[i];
	}
	data.hrt_num = data32.hrt_num;
	data.res_idx = data32.res_idx;
	data.hrt_weight = data32.hrt_weight;
	data.hrt_idx = data32.hrt_idx;

	ret = disp_mgr_query_valid_layer_kern(&data);

	for (i = 0; i < 2; i++) {
		data32.disp_mode[i] = data.disp_mode[i];
		data32.layer_num[i] = data.layer_num[i];
		data32.gles_head[i] = data.gles_head[i];
		data32.gles_tail[i] = data.gles_tail[i];
		data32.active_config_id[i] = data.active_config_id[i];
	}
	data32.hrt_num = data.hrt_num;
	data32.res_idx = data.res_idx;
	data32.hrt_weight = data.hrt_weight;
	data32.hrt_idx = data.hrt_idx;

	if (copy_to_user(compat_ptr(arg), &data32, sizeof(data32)))
		return -EFAULT;

	return ret;
}

int _compat_ioctl_get_info(struct file *file, unsigned long arg)
{
	return file->f_op->unlocked_ioctl(file, DISP_IOCTL_GET_SESSION_INFO,
					  (unsigned long)compat_ptr(arg));
}

int _compat_ioctl_prepare_buffer(struct file *file,
	unsigned long arg, enum PREPARE_FENCE_TYPE type)
{
	unsigned int cmd = (type == PREPARE_INPUT_FENCE) ?
		DISP_IOCTL_PREPARE_INPUT_BUFFER :
		DISP_IOCTL_PREPARE_OUTPUT_BUFFER;

	return file->f_op->unlocked_ioctl(file, cmd,
					  (unsigned long)compat_ptr(arg));
}

int _compat_ioctl_wait_vsync(struct file *file, unsigned long arg)
{
	return file->f_op->unlocked_ioctl(file, DISP_IOCTL_WAIT_FOR_VSYNC,
					  (unsigned long)compat_ptr(arg));
}

int _compat_ioctl_set_scenario(struct file *file, unsigned long arg)
{
	return file->f_op->unlocked_ioctl(file, DISP_IOCTL_SET_SCENARIO,
					  (unsigned long)compat_ptr(arg));
}

int _compat_ioctl_set_input_buffer(struct file *file, unsigned long arg)
{
	return -ENOIOCTLCMD;
}

int _compat_ioctl_get_display_caps(struct file *file, unsigned long arg)
{
	return file->f_op->unlocked_ioctl(file, DISP_IOCTL_GET_DISPLAY_CAPS,
					  (unsigned long)compat_ptr(arg));
}

int _compat_ioctl_get_vsync(struct file *file, unsigned long arg)
{
	return file->f_op->unlocked_ioctl(file, DISP_IOCTL_GET_VSYNC_FPS, arg);
}

int _compat_ioctl_wait_all_jobs_done(struct file *file, unsigned long arg)
{
	return file->f_op->unlocked_ioctl(file,
					  DISP_IOCTL_WAIT_ALL_JOBS_DONE, arg);
}

int _compat_ioctl_set_vsync(struct file *file, unsigned long arg)
{
	unsigned int fps = (unsigned int)arg;

	if (fps < 50 || fps > 60) {
		DISPWARN("%s fps setting is out of range, fps=%d\n",
			__func__, fps);
		return -EFAULT;
	}
	return file->f_op->unlocked_ioctl(file, DISP_IOCTL_SET_VSYNC_FPS, arg);
}

int _compat_ioctl_set_session_mode(struct file *file, unsigned long arg)
{
	return file->f_op->unlocked_ioctl(file, DISP_IOCTL_SET_SESSION_MODE,
					  (unsigned long)compat_ptr(arg));
}

int _compat_ioctl_inset_session_buffer(struct file *file, unsigned long arg)
{
	return file->f_op->unlocked_ioctl(file,
					  DISP_IOCTL_INSERT_SESSION_BUFFERS,
					  (unsigned long)compat_ptr(arg));
}

int _compat_ioctl_set_output_buffer(struct file *file, unsigned long arg)
{
	return -ENOIOCTLCMD;
}

int _compat_ioctl_frame_config(struct file *file, unsigned long arg)
{
	struct compat_disp_frame_cfg_t *data32;
	struct disp_frame_cfg_t *data;
	long ret;
	int j;

	data32 = kzalloc(sizeof(*data32), GFP_KERNEL);
	if (!data32)
		return -ENOMEM;

	data = kzalloc(sizeof(*data), GFP_KERNEL);
	if (!data) {
		kfree(data32);
		return -ENOMEM;
	}

	if (copy_from_user(data32, compat_ptr(arg), sizeof(*data32))) {
		ret = -EFAULT;
		goto out;
	}

	data->setter = data32->setter;
	data->session_id = data32->session_id;
	data->input_layer_num = data32->input_layer_num;
	for (j = 0; j < ARRAY_SIZE(data32->input_cfg); j++)
		compat_to_disp_input_config(&data32->input_cfg[j],
					    &data->input_cfg[j]);
	data->overlap_layer_num = data32->overlap_layer_num;
	data->const_layer_num = data32->const_layer_num;
	for (j = 0; j < ARRAY_SIZE(data32->const_layer); j++)
		compat_to_disp_input_config(&data32->const_layer[j],
					    &data->const_layer[j]);
	data->output_en = data32->output_en;
	compat_to_disp_output_config(&data32->output_cfg, &data->output_cfg);
	data->mode = data32->mode;
	data->present_fence_idx = data32->present_fence_idx;
	data->prev_present_fence_fd = data32->prev_present_fence_fd;
	data->prev_present_fence_struct =
		compat_ptr(data32->prev_present_fence_struct);
	data->tigger_mode = data32->tigger_mode;
	data->user = data32->user;
	compat_to_disp_ccorr_config(&data32->ccorr_config,
				    &data->ccorr_config);
	data->res_idx = data32->res_idx;
	data->hrt_weight = data32->hrt_weight;
	data->hrt_idx = data32->hrt_idx;
	data->hbm_en = data32->hbm_en;
	data->active_config = data32->active_config;

	ret = disp_mgr_frame_config_kern(data);

out:
	kfree(data);
	kfree(data32);
	return ret;
}

#endif
