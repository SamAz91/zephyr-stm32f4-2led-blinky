
#include <Zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/kernel/thread_stack.h>

#include "led_api.h"

#define SLEEP_TIME_1000MS   1000
#define SLEEP_TIME_100MS    100

#define STACKSIZE      1024
#define PRIORITYG      5
#define PRIORITYR      6

#define LEDGREENNODE DT_ALIAS(userled0)
#define LEDREDNODE DT_ALIAS(userled1)

static const struct gpio_dt_spec greenLed = GPIO_DT_SPEC_GET(LEDGREENNODE,gpios);
static const struct gpio_dt_spec redLed = GPIO_DT_SPEC_GET(LEDREDNODE,gpios);

static struct k_thread thread_green_data;
static struct k_thread thread_red_data;

K_THREAD_STACK_DEFINE(thread_green_stack,STACKSIZE);
K_THREAD_STACK_DEFINE(thread_red_stack,STACKSIZE);

void thread1func(void *a , void *b , void *c)
{
    int ret;

    if(!gpio_is_ready_dt(&greenLed)){
        printk("green led is not ready!\n");
    }

    ret= gpio_pin_configure_dt(&greenLed,GPIO_OUTPUT_ACTIVE);
    if(ret<0){
        printk("failed to configure green led!\n");
    }

    while (1)
    {
        ret = gpio_pin_toggle_dt(&greenLed);
        if(ret<1){
            printk("Failed to toggle green led!\n");
        }
        printk("toggle green led!\n");
        k_msleep(SLEEP_TIME_1000MS);
    }
    
}


void thread2func(void *a , void *b , void *c)
{
    int ret;

    if(!gpio_is_ready_dt(&redLed)){
        printk("red led is not ready!\n");
    }

    ret= gpio_pin_configure_dt(&redLed,GPIO_OUTPUT_ACTIVE);
    if(ret<0){
        printk("failed to configure red led!\n");
    }

    while (1)
    {
        ret = gpio_pin_toggle_dt(&redLed);
        if(ret<1){
            printk("Failed to toggle red led!\n");
        }
        printk("toggle red led!\n");
        k_msleep(SLEEP_TIME_100MS);
    }
    
}


void start_thread(void)
{
    k_tid_t greentid = k_thread_create(&thread_green_data,thread_green_stack,STACKSIZE,thread1func,NULL,NULL,NULL,PRIORITYG,0,K_NO_WAIT);
    if(!greentid){
        printk("failed to create green thread!\n");
    }

    k_tid_t redtid = k_thread_create(&thread_red_data,thread_red_stack,STACKSIZE,thread2func,NULL,NULL,NULL,PRIORITYG,0,K_NO_WAIT);
    if(!redtid){
        printk("failed to create red thread!\n");
    }

}
