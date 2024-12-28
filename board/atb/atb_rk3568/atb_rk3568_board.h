#ifndef __ATB_RK3568_BOARD_H
#define __ATB_RK3568_BOARD_H

#include <linux/delay.h>
#include <dt-bindings/pinctrl/rockchip.h>
#include <config.h>
#include <init.h>
#include <env.h>
#include <log.h>
#include <asm/gpio.h>

#define GPIO_TO_PIN(bank, gpio)		(32 * (bank) + (gpio))

#if defined(CONFIG_TARGET_ATB_RK3568_MPC)
void init_atb_rk3568_mpc(void);
#endif

#if defined(CONFIG_TARGET_ATB_RK3568_USPD20K)
void init_atb_rk3568_uspd20k(void);
#endif

#endif
