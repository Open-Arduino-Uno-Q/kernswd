#ifndef __KERNSWD_H
#define __KERNSWD_H

#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/platform_device.h>
#include <linux/gpio/consumer.h>
#include <linux/err.h>

#define KERNSWD_DRIVER_NAME "kernswd"

struct kernswd_dev 
{
    struct device* dev;
    //  SWIO pin for SWD
    struct gpio_desc* io;
    //  SWCLK pin for SWD
    struct gpio_desc* clk;
};

#endif //  __KERNSWD_H