// SPDX-License-Identifier: GPL-2.0-only
#include <limits.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include "airoha-xpon-proto.h"

static unsigned int tests_run;

#define CHECK_EQ_U32(actual, expected)                                      \
	do {                                                                \
		u32 _a = (actual);                                          \
		u32 _e = (expected);                                        \
		tests_run++;                                                \
		if (_a != _e) {                                             \
			fprintf(stderr,                                     \
			        "%s:%d: FAIL: %s == 0x%x, expected 0x%x\n", \
			        __FILE__, __LINE__, #actual, _a, _e);       \
			exit(1);                                            \
		}                                                           \
	} while (0)

#define CHECK_EQ_U64(actual, expected)                                          \
	do {                                                                    \
		u64 _a = (actual);                                              \
		u64 _e = (expected);                                            \
		tests_run++;                                                    \
		if (_a != _e) {                                                 \
			fprintf(stderr,                                         \
			        "%s:%d: FAIL: %s == 0x%llx, expected 0x%llx\n", \
			        __FILE__, __LINE__, #actual,                    \
			        (unsigned long long)_a,                         \
			        (unsigned long long)_e);                        \
			exit(1);                                                \
		}                                                               \
	} while (0)

#define CHECK_EQ_UL(actual, expected)                                         \
	do {                                                                  \
		unsigned long _a = (actual);                                  \
		unsigned long _e = (expected);                                \
		tests_run++;                                                  \
		if (_a != _e) {                                               \
			fprintf(stderr,                                       \
			        "%s:%d: FAIL: %s == 0x%lx, expected 0x%lx\n", \
			        __FILE__, __LINE__, #actual, _a, _e);         \
			exit(1);                                              \
		}                                                             \
	} while (0)

#define CHECK_BOOL(actual, expected)                                    \
	do {                                                            \
		bool _a = (actual);                                     \
		bool _e = (expected);                                   \
		tests_run++;                                            \
		if (_a != _e) {                                         \
			fprintf(stderr,                                 \
			        "%s:%d: FAIL: %s == %d, expected %d\n", \
			        __FILE__, __LINE__, #actual, (int)_a,   \
			        (int)_e);                               \
			exit(1);                                        \
		}                                                       \
	} while (0)

static void test_eqd_compute_and_clamp(void)
{
	u32 out_eqd = 0;
	u64 out_step = 0;

	/* Absolute EqD in XG-PON mode */
	airoha_xpon_compute_eqd(0x100, 0x500, true, false, false, &out_eqd,
	                        &out_step);
	CHECK_EQ_U32(out_eqd, 0x500);
	CHECK_EQ_U64(out_step, 0x400);

	/* Absolute EqD to zero */
	airoha_xpon_compute_eqd(0x1234, 0, true, true, false, &out_eqd,
	                        &out_step);
	CHECK_EQ_U32(out_eqd, 0);
	CHECK_EQ_U64(out_step, 0x1234);

	/* Absolute EqD unchanged in XGS-PON mode */
	airoha_xpon_compute_eqd(0x200, 0x200, true, true, true, &out_eqd,
	                        &out_step);
	CHECK_EQ_U32(out_eqd, 0x200);
	CHECK_EQ_U64(out_step, 0);

	/* XGS-PON step scales by 4 (register bit units); threshold 0x100 */
	airoha_xpon_compute_eqd(0x100, 0x13f, true, true, true, &out_eqd,
	                        &out_step);
	CHECK_EQ_U32(out_eqd, 0x13f);
	CHECK_EQ_U64(out_step, 0xfc);

	airoha_xpon_compute_eqd(0x100, 0x140, true, true, true, &out_eqd,
	                        &out_step);
	CHECK_EQ_U32(out_eqd, 0x140);
	CHECK_EQ_U64(out_step, 0x100);

	/* Large XGS-PON step must stay in u64 without wrapping a 32-bit shift */
	airoha_xpon_compute_eqd(0, 0x40000000U, true, true, true, &out_eqd,
	                        &out_step);
	CHECK_EQ_U32(out_eqd, 0x40000000U);
	CHECK_EQ_U64(out_step, 0x100000000ULL);

	airoha_xpon_compute_eqd(0, U32_MAX, true, true, true, &out_eqd,
	                        &out_step);
	CHECK_EQ_U32(out_eqd, U32_MAX);
	CHECK_EQ_U64(out_step, (u64)U32_MAX << 2);

	/* Relative positive addition */
	airoha_xpon_compute_eqd(1000, 250, false, true, false, &out_eqd,
	                        &out_step);
	CHECK_EQ_U32(out_eqd, 1250);
	CHECK_EQ_U64(out_step, 250);

	/* Relative positive zero delta */
	airoha_xpon_compute_eqd(1000, 0, false, true, true, &out_eqd,
	                        &out_step);
	CHECK_EQ_U32(out_eqd, 1000);
	CHECK_EQ_U64(out_step, 0);

	/* Relative positive exact U32_MAX boundary */
	airoha_xpon_compute_eqd(U32_MAX - 10, 10, false, true, false, &out_eqd,
	                        &out_step);
	CHECK_EQ_U32(out_eqd, U32_MAX);
	CHECK_EQ_U64(out_step, 10);

	/* Relative positive overflow clamps to U32_MAX */
	airoha_xpon_compute_eqd(U32_MAX - 10, 11, false, true, false, &out_eqd,
	                        &out_step);
	CHECK_EQ_U32(out_eqd, U32_MAX);
	CHECK_EQ_U64(out_step, 10);

	airoha_xpon_compute_eqd(U32_MAX, U32_MAX, false, true, true, &out_eqd,
	                        &out_step);
	CHECK_EQ_U32(out_eqd, U32_MAX);
	CHECK_EQ_U64(out_step, 0);

	airoha_xpon_compute_eqd(0x80000000U, 0x90000000U, false, true, true,
	                        &out_eqd, &out_step);
	CHECK_EQ_U32(out_eqd, U32_MAX);
	CHECK_EQ_U64(out_step, (u64)0x7fffffffU << 2);

	/* Relative negative subtraction */
	airoha_xpon_compute_eqd(1000, 250, false, false, false, &out_eqd,
	                        &out_step);
	CHECK_EQ_U32(out_eqd, 750);
	CHECK_EQ_U64(out_step, 250);

	/* Relative negative exact zero boundary */
	airoha_xpon_compute_eqd(250, 250, false, false, true, &out_eqd,
	                        &out_step);
	CHECK_EQ_U32(out_eqd, 0);
	CHECK_EQ_U64(out_step, 1000);

	/* Relative negative underflow clamps to 0 */
	airoha_xpon_compute_eqd(250, 1000, false, false, false, &out_eqd,
	                        &out_step);
	CHECK_EQ_U32(out_eqd, 0);
	CHECK_EQ_U64(out_step, 250);

	airoha_xpon_compute_eqd(0, U32_MAX, false, false, true, &out_eqd,
	                        &out_step);
	CHECK_EQ_U32(out_eqd, 0);
	CHECK_EQ_U64(out_step, 0);

	/* Optional output pointers may be NULL */
	airoha_xpon_compute_eqd(10, 5, false, true, false, NULL, NULL);

	/* Register scaling and XGS-PON vs XG-PON max clamp */
	CHECK_EQ_U32(AIROHA_XGPON_EQD_XGSPON_MAX, 0x3fffffffU);
	CHECK_EQ_U32(airoha_xpon_eqd_to_reg(0, false), 0);
	CHECK_EQ_U32(airoha_xpon_eqd_to_reg(0x12345678U, false), 0x12345678U);
	CHECK_EQ_U32(airoha_xpon_eqd_to_reg(0x40000000U, false), 0x40000000U);
	CHECK_EQ_U32(airoha_xpon_eqd_to_reg(U32_MAX, false), U32_MAX);

	CHECK_EQ_U32(airoha_xpon_eqd_to_reg(0, true), 0);
	CHECK_EQ_U32(airoha_xpon_eqd_to_reg(1, true), 4);
	CHECK_EQ_U32(airoha_xpon_eqd_to_reg(0x1000U, true), 0x4000U);
	CHECK_EQ_U32(airoha_xpon_eqd_to_reg(AIROHA_XGPON_EQD_XGSPON_MAX, true),
	             0xfffffffcU);
	CHECK_EQ_U32(airoha_xpon_eqd_to_reg(AIROHA_XGPON_EQD_XGSPON_MAX + 1,
	                                    true),
	             0xfffffffcU);
	CHECK_EQ_U32(airoha_xpon_eqd_to_reg(U32_MAX, true), 0xfffffffcU);
}

static void test_should_ack_ranging(void)
{
	/* Directed messages */
	CHECK_BOOL(airoha_xpon_should_ack_ranging(true, true, 0), true);
	CHECK_BOOL(airoha_xpon_should_ack_ranging(true, true, 0x1234), true);
	CHECK_BOOL(airoha_xpon_should_ack_ranging(true, false, 0), false);
	CHECK_BOOL(airoha_xpon_should_ack_ranging(true, false, 1), true);
	CHECK_BOOL(airoha_xpon_should_ack_ranging(true, false, U32_MAX), true);

	/* Broadcast messages never send Acknowledge */
	CHECK_BOOL(airoha_xpon_should_ack_ranging(false, true, 0), false);
	CHECK_BOOL(airoha_xpon_should_ack_ranging(false, true, 0x1234), false);
	CHECK_BOOL(airoha_xpon_should_ack_ranging(false, false, 0), false);
	CHECK_BOOL(airoha_xpon_should_ack_ranging(false, false, 0x1234), false);
}

static void test_alloc_id_type_valid(void)
{
	unsigned int t;

	CHECK_BOOL(airoha_xpon_alloc_id_type_valid(0x01), true);
	CHECK_BOOL(airoha_xpon_alloc_id_type_valid(0xff), true);
	CHECK_BOOL(airoha_xpon_alloc_id_type_valid(0x00), false);
	CHECK_BOOL(airoha_xpon_alloc_id_type_valid(0x02), false);

	for (t = 0; t < 256; t++) {
		bool expected = (t == 0x01 || t == 0xff);

		CHECK_BOOL(airoha_xpon_alloc_id_type_valid((u8)t), expected);
	}
}

static void test_o7_ignore_ploamd(void)
{
	static const u8 non_o7_states[] = { 1, 2, 4, 5 };
	const u8 o7 = 7;
	const u8 disable_sn = 0x06;
	unsigned int i, msg;

	/* In O7, only Disable_Serial_Number (0x06) passes */
	CHECK_BOOL(airoha_xpon_o7_ignore_ploamd(o7, o7, disable_sn, disable_sn),
	           false);
	for (msg = 0; msg < 256; msg++) {
		bool expected = msg != disable_sn;

		CHECK_BOOL(airoha_xpon_o7_ignore_ploamd(o7, o7, (u8)msg,
		                                        disable_sn),
		           expected);
	}

	/* Outside O7, no message is filtered by the O7 rule */
	for (i = 0; i < sizeof(non_o7_states) / sizeof(non_o7_states[0]); i++) {
		CHECK_BOOL(airoha_xpon_o7_ignore_ploamd(non_o7_states[i], o7,
		                                        0x01, disable_sn),
		           false);
		CHECK_BOOL(airoha_xpon_o7_ignore_ploamd(non_o7_states[i], o7,
		                                        0x04, disable_sn),
		           false);
		CHECK_BOOL(airoha_xpon_o7_ignore_ploamd(non_o7_states[i], o7,
		                                        disable_sn, disable_sn),
		           false);
		CHECK_BOOL(airoha_xpon_o7_ignore_ploamd(non_o7_states[i], o7,
		                                        0x0d, disable_sn),
		           false);
	}
}

static void test_cur_kidx_to_pik(void)
{
	const u32 pik_mask = 1U << 0;
	const u32 high_mask = 1U << 16;

	CHECK_EQ_U32(airoha_xpon_cur_kidx_to_pik(0x00000000U, pik_mask), 0);
	CHECK_EQ_U32(airoha_xpon_cur_kidx_to_pik(0x00000001U, pik_mask), 1);
	CHECK_EQ_U32(airoha_xpon_cur_kidx_to_pik(0x00010000U, pik_mask), 0);
	CHECK_EQ_U32(airoha_xpon_cur_kidx_to_pik(0x00010001U, pik_mask), 1);
	CHECK_EQ_U32(airoha_xpon_cur_kidx_to_pik(0xfffffffeU, pik_mask), 0);
	CHECK_EQ_U32(airoha_xpon_cur_kidx_to_pik(0xffffffffU, pik_mask), 1);

	/* Higher bit positions normalize strictly to 0 or 1 in u8 */
	CHECK_EQ_U32(airoha_xpon_cur_kidx_to_pik(0x00000000U, high_mask), 0);
	CHECK_EQ_U32(airoha_xpon_cur_kidx_to_pik(0x00010000U, high_mask), 1);
	CHECK_EQ_U32(airoha_xpon_cur_kidx_to_pik(0xfffeffffU, high_mask), 0);
}

static void test_debounce_remaining(void)
{
	unsigned long delay;

	/* Before deadline: remaining smaller than cur_delay shortens delay */
	delay = 250;
	CHECK_BOOL(airoha_xpon_debounce_remaining(1000, 1050, delay, &delay),
	           true);
	CHECK_EQ_UL(delay, 50);

	/* Before deadline: remaining larger than cur_delay keeps cur_delay */
	delay = 250;
	CHECK_BOOL(airoha_xpon_debounce_remaining(1000, 1500, delay, &delay),
	           true);
	CHECK_EQ_UL(delay, 250);

	/* Before deadline: remaining equal to cur_delay */
	delay = 250;
	CHECK_BOOL(airoha_xpon_debounce_remaining(1000, 1250, delay, &delay),
	           true);
	CHECK_EQ_UL(delay, 250);

	/* Before deadline by 1 jiffy */
	delay = 250;
	CHECK_BOOL(airoha_xpon_debounce_remaining(1000, 1001, delay, &delay),
	           true);
	CHECK_EQ_UL(delay, 1);

	/* Exact deadline: expired, delay untouched */
	delay = 250;
	CHECK_BOOL(airoha_xpon_debounce_remaining(1000, 1000, delay, &delay),
	           false);
	CHECK_EQ_UL(delay, 250);

	/* Past deadline by 1 jiffy: expired, no ULONG_MAX underflow */
	delay = 250;
	CHECK_BOOL(airoha_xpon_debounce_remaining(1001, 1000, delay, &delay),
	           false);
	CHECK_EQ_UL(delay, 250);

	/* Far past deadline: expired, delay untouched */
	delay = 250;
	CHECK_BOOL(airoha_xpon_debounce_remaining(50000, 1000, delay, &delay),
	           false);
	CHECK_EQ_UL(delay, 250);

	/* Wrap-around across ULONG_MAX -> 0: before deadline, remaining < delay */
	delay = 250;
	CHECK_BOOL(airoha_xpon_debounce_remaining(ULONG_MAX - 5UL, 4UL, delay,
	                                          &delay),
	           true);
	CHECK_EQ_UL(delay, 10);

	/* Wrap-around across ULONG_MAX -> 0: before deadline, remaining > delay */
	delay = 250;
	CHECK_BOOL(airoha_xpon_debounce_remaining(ULONG_MAX - 5UL, 494UL, delay,
	                                          &delay),
	           true);
	CHECK_EQ_UL(delay, 250);

	/* Wrap-around at exact ULONG_MAX -> 0 boundary (1 tick left) */
	delay = 250;
	CHECK_BOOL(airoha_xpon_debounce_remaining(ULONG_MAX, 0UL, delay,
	                                          &delay),
	           true);
	CHECK_EQ_UL(delay, 1);

	/* Wrap-around: exact deadline at 0 and ULONG_MAX */
	delay = 250;
	CHECK_BOOL(airoha_xpon_debounce_remaining(0UL, 0UL, delay, &delay),
	           false);
	CHECK_EQ_UL(delay, 250);

	delay = 250;
	CHECK_BOOL(airoha_xpon_debounce_remaining(ULONG_MAX, ULONG_MAX, delay,
	                                          &delay),
	           false);
	CHECK_EQ_UL(delay, 250);

	/* Wrap-around: past deadline across ULONG_MAX -> 0 (1 tick past) */
	delay = 250;
	CHECK_BOOL(airoha_xpon_debounce_remaining(0UL, ULONG_MAX, delay,
	                                          &delay),
	           false);
	CHECK_EQ_UL(delay, 250);

	/* Wrap-around: past deadline across ULONG_MAX -> 0 (10 ticks past) */
	delay = 250;
	CHECK_BOOL(airoha_xpon_debounce_remaining(4UL, ULONG_MAX - 5UL, delay,
	                                          &delay),
	           false);
	CHECK_EQ_UL(delay, 250);

	/* Signed half-range boundary (LONG_MAX before and after deadline) */
	delay = 250;
	CHECK_BOOL(airoha_xpon_debounce_remaining(
			   100UL, 100UL + (unsigned long)LONG_MAX, delay,
			   &delay),
	           true);
	CHECK_EQ_UL(delay, 250);

	delay = 250;
	CHECK_BOOL(
		airoha_xpon_debounce_remaining(100UL + (unsigned long)LONG_MAX,
		                               100UL, delay, &delay),
		false);
	CHECK_EQ_UL(delay, 250);

	/* NULL out_delay pointer is permitted */
	CHECK_BOOL(airoha_xpon_debounce_remaining(100, 150, 250, NULL), true);
}

int main(void)
{
	test_eqd_compute_and_clamp();
	test_should_ack_ranging();
	test_alloc_id_type_valid();
	test_o7_ignore_ploamd();
	test_cur_kidx_to_pik();
	test_debounce_remaining();

	printf("test_xpon_proto: %u checks passed\n", tests_run);
	return 0;
}
