/* SPDX-License-Identifier: GPL-2.0-only */
#ifndef _AIROHA_XPON_PROTO_H_
#define _AIROHA_XPON_PROTO_H_

#ifdef __KERNEL__
#include <linux/jiffies.h>
#include <linux/limits.h>
#include <linux/types.h>
#else
#include <limits.h>
#include <stdbool.h>
#include <stdint.h>

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;

#ifndef U32_MAX
#define U32_MAX UINT32_MAX
#endif
#endif

/*
 * Ranging_Time counts EqD in 2.48832 Gbit/s bit periods. The MAC register
 * counts upstream bits, four per period at the XGS-PON 9.95328 Gbit/s rate,
 * so values above U32_MAX >> 2 clamp before shifting left by two.
 */
#define AIROHA_XGPON_EQD_XGSPON_MAX (U32_MAX >> 2)

static inline u32 airoha_xpon_eqd_to_reg(u32 eqd, bool is_xgspon)
{
	if (is_xgspon) {
		u32 clamped = eqd > AIROHA_XGPON_EQD_XGSPON_MAX ?
		                      AIROHA_XGPON_EQD_XGSPON_MAX :
		                      eqd;

		return clamped << 2;
	}

	return eqd;
}

static inline void airoha_xpon_compute_eqd(u32 cur_eqd, u32 eqd, bool absolute,
                                           bool positive, bool is_xgspon,
                                           u32 *out_eqd, u64 *out_step)
{
	u32 new_eqd;
	u64 step;

	if (absolute) {
		new_eqd = eqd;
	} else if (positive) {
		new_eqd = eqd > U32_MAX - cur_eqd ? U32_MAX : cur_eqd + eqd;
	} else {
		new_eqd = eqd > cur_eqd ? 0 : cur_eqd - eqd;
	}

	step = new_eqd > cur_eqd ? new_eqd - cur_eqd : cur_eqd - new_eqd;
	if (is_xgspon)
		step <<= 2;

	if (out_eqd)
		*out_eqd = new_eqd;
	if (out_step)
		*out_step = step;
}

static inline bool airoha_xpon_should_ack_ranging(bool directed, bool absolute,
                                                  u32 eqd)
{
	return directed && (absolute || eqd);
}

static inline bool airoha_xpon_alloc_id_type_valid(u8 type)
{
	return type == 1 || type == 0xff;
}

static inline bool airoha_xpon_o7_ignore_ploamd(u8 onu_state, u8 o7_state,
                                                u8 msg_id, u8 disable_sn_id)
{
	return onu_state == o7_state && msg_id != disable_sn_id;
}

static inline u8 airoha_xpon_cur_kidx_to_pik(u32 cur_kidx, u32 pik_mask)
{
	return !!(cur_kidx & pik_mask);
}

/*
 * Compare a single jiffies snapshot against a deadline and clamp *out_delay
 * to the remaining interval without re-reading jiffies.
 */
static inline bool airoha_xpon_debounce_remaining(unsigned long now,
                                                  unsigned long deadline,
                                                  unsigned long cur_delay,
                                                  unsigned long *out_delay)
{
	unsigned long remaining;

#ifdef __KERNEL__
	if (!time_before(now, deadline))
		return false;
#else
	if ((long)(now - deadline) >= 0)
		return false;
#endif
	remaining = deadline - now;
	if (out_delay)
		*out_delay = remaining < cur_delay ? remaining : cur_delay;
	return true;
}

#endif
