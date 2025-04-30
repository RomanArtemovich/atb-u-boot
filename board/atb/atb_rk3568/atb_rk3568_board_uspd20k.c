#include "atb_rk3568_board.h"

#define ETH3_PWR_ENABLE	"ETH3_PWR_ENABLE"
#define ETH4_PWR_ENABLE	"ETH4_PWR_ENABLE"
#define SUCAP_CH_DIS	"SUCAP_CH_DIS"
#define LED_STATUS_RED	"LED_STATUS_RED"
#define LED_STATUS_GRN	"LED_STATUS_GRN"
#define AI_PWR_ENABLE	"AI_PWR_ENABLE"
#define EXT_PWR_BAD_RK	"EXT_PWR_BAD_RK#"


void init_atb_rk3568_uspd20k(void)
{
	do
	{
		int ret;
		struct gpio_desc sucap_ch_dis, eth3_pwr_enable, eth4_pwr_enable, led_status_red, led_status_grn, ai_pwr_enable, ext_pwr_bad_rk;

		ret = gpio_request_by_line_name(NULL, SUCAP_CH_DIS, &sucap_ch_dis, GPIOD_IS_OUT);
		if(ret != 0) {
			log_err("could not find GPIO with label %s\n", SUCAP_CH_DIS);
			break;
		}

		ret = gpio_request_by_line_name(NULL, ETH3_PWR_ENABLE, &eth3_pwr_enable, GPIOD_IS_OUT);
		if(ret != 0) {
			log_err("could not find GPIO with label %s\n", ETH3_PWR_ENABLE);
			break;
		}

		ret = gpio_request_by_line_name(NULL, ETH4_PWR_ENABLE, &eth4_pwr_enable, GPIOD_IS_OUT);
		if(ret != 0) {
			log_err("could not find GPIO with label %s\n", ETH4_PWR_ENABLE);
			break;
		}

		ret = gpio_request_by_line_name(NULL, LED_STATUS_RED, &led_status_red, GPIOD_IS_OUT);
		if(ret != 0) {
			log_err("could not find GPIO with label %s\n", LED_STATUS_RED);
			break;
		}

		ret = gpio_request_by_line_name(NULL, LED_STATUS_GRN, &led_status_grn, GPIOD_IS_OUT);
		if(ret != 0) {
			log_err("could not find GPIO with label %s\n", LED_STATUS_GRN);
			break;
		}
		
		ret = gpio_request_by_line_name(NULL, AI_PWR_ENABLE, &ai_pwr_enable, GPIOD_IS_OUT);
		if(ret != 0) {
			log_err("could not find GPIO with label %s\n", AI_PWR_ENABLE);
			break;
		}

		ret = gpio_request_by_line_name(NULL, EXT_PWR_BAD_RK, &ext_pwr_bad_rk, GPIOD_IS_IN);
		if(ret != 0) {
			log_err("could not find GPIO with label %s\n", EXT_PWR_BAD_RK);
			break;
		}


		dm_gpio_set_value(&sucap_ch_dis, 1);
		dm_gpio_set_value(&eth3_pwr_enable, 1);
		dm_gpio_set_value(&eth4_pwr_enable, 1);
		dm_gpio_set_value(&led_status_red, 1);
		dm_gpio_set_value(&led_status_grn, 0);
		dm_gpio_set_value(&ai_pwr_enable, 1);

		log_info("Init ATB-RK3568-USPD20K SUCCESS\n");
		return;
	} while (false);
	log_err("Init ATB-RK3568-USPD20K FAIL\n");
}
