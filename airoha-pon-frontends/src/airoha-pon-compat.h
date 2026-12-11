/* SPDX-License-Identifier: GPL-2.0-only */
#ifndef _AIROHA_PON_COMPAT_H
#define _AIROHA_PON_COMPAT_H

#ifdef __KERNEL__
#include <linux/version.h>
#include <linux/workqueue.h>
#endif

static inline struct workqueue_struct *airoha_pon_system_wq(void)
{
#if LINUX_VERSION_CODE >= KERNEL_VERSION(6, 19, 0)
	return system_percpu_wq;
#else
	return system_wq;
#endif
}

#endif /* _AIROHA_PON_COMPAT_H */
