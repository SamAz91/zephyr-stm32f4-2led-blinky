/*
 * Copyright (c) 2016 Intel Corporation
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include <stdio.h>
#include <zephyr/kernel.h>
#include <zephyr/drivers/gpio.h>


#include "led_api.h"


int main(void)
{

	start_thread();


	while (1) {
		
		printk("failed to create green thread!\n");
		k_msleep(2000);
	}
	return 0;
}
