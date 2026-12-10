/*
 * Copyright (c) 2026 Paulo Santos (@wkhadgar)
 * SPDX-License-Identifier: Apache-2.0
 *
 * A thread that works for a while, then returns from its entry function.
 */

#include <stdint.h>

#include <zephyr/kernel.h>

#include "bench.h"
#include "dynamic.h"

#define ONESHOT_STACK   512
#define ONESHOT_LIFE_MS 20000
#define ONESHOT_TICK_MS 100

static void oneshot_thread(void *p1, void *p2, void *p3)
{
	ARG_UNUSED(p1);
	ARG_UNUSED(p2);
	ARG_UNUSED(p3);

	force_stack_watermark(1);

	for (uint32_t lived = 0; lived < ONESHOT_LIFE_MS; lived += ONESHOT_TICK_MS) {
		k_busy_wait(10 * 1000U);
		k_msleep(ONESHOT_TICK_MS);
	}
}

K_THREAD_DEFINE(oneshot_id, ONESHOT_STACK, oneshot_thread, NULL, NULL, NULL, WORKER_PRIO, 0,
		BENCH_START_DELAY_MS);
