// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2026 The LineageOS Project
 *
 * /dev/oplus_display with the panel ioctls of newer OPLUS kernels,
 * backed by the oppo_display_private_api state.
 */

#include <linux/compat.h>
#include <linux/fs.h>
#include <linux/miscdevice.h>
#include <linux/module.h>
#include <linux/uaccess.h>

#include "oppo_display_private_api.h"

#define OPLUS_PANEL_IOCTL_BASE 'o'

#define PANEL_IOCTL_SET_HBM _IOW(OPLUS_PANEL_IOCTL_BASE, 0x0F, unsigned int)
#define PANEL_IOCTL_GET_HBM _IOWR(OPLUS_PANEL_IOCTL_BASE, 0x10, unsigned int)
#define PANEL_IOCTL_SET_DIMLAYER_BL_EN _IOW(OPLUS_PANEL_IOCTL_BASE, 0x21, unsigned int)
#define PANEL_IOCTL_GET_DIMLAYER_BL_EN _IOWR(OPLUS_PANEL_IOCTL_BASE, 0x22, unsigned int)

static long oplus_display_panel_ioctl(struct file *file, unsigned int cmd,
				      unsigned long arg)
{
	unsigned int __user *argp = (unsigned int __user *)arg;
	unsigned int value;

	switch (cmd) {
	case PANEL_IOCTL_SET_HBM:
		if (get_user(value, argp))
			return -EFAULT;
		return oppo_display_panel_set_hbm(value);
	case PANEL_IOCTL_GET_HBM:
		return put_user(oppo_display_get_hbm_mode(), argp);
	case PANEL_IOCTL_SET_DIMLAYER_BL_EN:
		if (get_user(value, argp))
			return -EFAULT;
		oppo_dimlayer_bl_enable = value;
		return 0;
	case PANEL_IOCTL_GET_DIMLAYER_BL_EN:
		return put_user(oppo_dimlayer_bl_enable, argp);
	default:
		return -ENOTTY;
	}
}

#ifdef CONFIG_COMPAT
static long oplus_display_panel_compat_ioctl(struct file *file,
					     unsigned int cmd,
					     unsigned long arg)
{
	return oplus_display_panel_ioctl(file, cmd,
					 (unsigned long)compat_ptr(arg));
}
#endif

static const struct file_operations oplus_display_panel_fops = {
	.owner = THIS_MODULE,
	.unlocked_ioctl = oplus_display_panel_ioctl,
#ifdef CONFIG_COMPAT
	.compat_ioctl = oplus_display_panel_compat_ioctl,
#endif
};

static struct miscdevice oplus_display_panel_misc = {
	.minor = MISC_DYNAMIC_MINOR,
	.name = "oplus_display",
	.fops = &oplus_display_panel_fops,
};

static int __init oplus_display_panel_init(void)
{
	return misc_register(&oplus_display_panel_misc);
}

static void __exit oplus_display_panel_exit(void)
{
	misc_deregister(&oplus_display_panel_misc);
}

module_init(oplus_display_panel_init);
module_exit(oplus_display_panel_exit);
MODULE_LICENSE("GPL v2");
