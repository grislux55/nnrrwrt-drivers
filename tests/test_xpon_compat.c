// SPDX-License-Identifier: GPL-2.0-only
#include <assert.h>
#include <stdio.h>

#define KERNEL_VERSION(a, b, c) (((a) << 16) + ((b) << 8) + ((c) > 255 ? 255 : (c)))

struct workqueue_struct {
	const char *name;
};

#if TEST_LINUX_MAJOR == 6 && TEST_LINUX_MINOR == 18
#define LINUX_VERSION_CODE KERNEL_VERSION(6, 18, 60)
static struct workqueue_struct mock_system_wq = { "system_wq" };
static struct workqueue_struct *system_wq = &mock_system_wq;
#elif TEST_LINUX_MAJOR == 6 && TEST_LINUX_MINOR == 19
#define LINUX_VERSION_CODE KERNEL_VERSION(6, 19, 0)
static struct workqueue_struct mock_system_percpu_wq = { "system_percpu_wq" };
static struct workqueue_struct *system_percpu_wq = &mock_system_percpu_wq;
#elif TEST_LINUX_MAJOR == 7 && TEST_LINUX_MINOR == 3
#define LINUX_VERSION_CODE KERNEL_VERSION(7, 3, 0)
static struct workqueue_struct mock_system_percpu_wq = { "system_percpu_wq" };
static struct workqueue_struct *system_percpu_wq = &mock_system_percpu_wq;
#else
#define LINUX_VERSION_CODE KERNEL_VERSION(7, 4, 0)
static struct workqueue_struct mock_system_percpu_wq = { "system_percpu_wq" };
static struct workqueue_struct *system_percpu_wq = &mock_system_percpu_wq;
#endif

#include "../airoha-pon-frontends/src/airoha-pon-compat.h"

int main(void)
{
	struct workqueue_struct *wq = airoha_pon_system_wq();

#if LINUX_VERSION_CODE >= KERNEL_VERSION(6, 19, 0)
	assert(wq == &mock_system_percpu_wq);
#else
	assert(wq == &mock_system_wq);
#endif
	printf("test_xpon_compat (%d.%d): airoha_pon_system_wq() -> %s\n",
	       TEST_LINUX_MAJOR, TEST_LINUX_MINOR, wq->name);
	return 0;
}
