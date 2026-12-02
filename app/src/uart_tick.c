/*
 * Copyright (c) 2026, JiChiRen Info. Tech.
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the conditions of the BSD-3
 * license referenced in the project LICENSE file are met.
 *
 * This file is part of the Quilla.ZP appliance.
 */

#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>

/*
 * This board has no LED, so the periodic heart-beat goes to the console
 * instead: one "[tick]" line per interval. Counting lines against a wall
 * clock verifies the declared CONFIG_SYS_CLOCK_HW_CYCLES_PER_SEC against the
 * real crystal/PLL rate (the baud rate derives from live registers and would
 * not expose a wrong declared frequency; the tick does).
 *
 * The interval is scheduled with absolute deadlines computed from the
 * SysTick-derived uptime, so the period carries no cumulative drift. printk
 * shares the console UART with the shell backend; interleaving with shell
 * output is harmless for this demo appliance.
 */

#if defined(CONFIG_QUILLA_ZP_UART_TICK)

static void uart_tick_thread(void *unused1, void *unused2, void *unused3)
{
	ARG_UNUSED(unused1);
	ARG_UNUSED(unused2);
	ARG_UNUSED(unused3);

	uint32_t next_ms = k_uptime_get_32() + CONFIG_QUILLA_ZP_UART_TICK_MS;

	while (true) {
		k_sleep(K_TIMEOUT_ABS_MS(next_ms));
		printk("[tick] uptime=%u s\n",
		       (unsigned int)(k_uptime_get_32() / 1000U));
		next_ms += CONFIG_QUILLA_ZP_UART_TICK_MS;
	}
}

K_THREAD_DEFINE(quilla_zp_uart_tick_tid, 512, uart_tick_thread,
		NULL, NULL, NULL, K_LOWEST_APPLICATION_THREAD_PRIO, 0, 0);

#endif /* CONFIG_QUILLA_ZP_UART_TICK */
