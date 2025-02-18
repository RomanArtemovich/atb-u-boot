#include "atb_rk3568_board.h"

#define GPIO_STATUS_RED				GPIO_TO_PIN(RK_GPIO2, RK_PD1)
#define GPIO_STATUS_GREEN			GPIO_TO_PIN(RK_GPIO2, RK_PD2)
#define GPIO_SUCAP_CH_DIS			GPIO_TO_PIN(RK_GPIO4, RK_PD2)

void init_atb_rk3568_uspd20k(void)
{
	do
	{
		int ret;

		//--------------------------------------------------------------
		ret = gpio_request(GPIO_STATUS_GREEN, "GPIO_STATUS_GREEN");
		if(ret != 0)
			break;

		ret = gpio_direction_output(GPIO_STATUS_GREEN, 1);
		if(ret != 0)
			break;

		gpio_free(GPIO_STATUS_GREEN);
		//--------------------------------------------------------------
		ret = gpio_request(GPIO_STATUS_RED, "GPIO_STATUS_RED");
		if(ret != 0)
			break;

		ret = gpio_direction_output(GPIO_STATUS_RED, 0);
		if(ret != 0)
			break;

		gpio_free(GPIO_STATUS_RED);
		//--------------------------------------------------------------
		ret = gpio_request(GPIO_SUCAP_CH_DIS, "GPIO_SUCAP_CH_DIS");
		if(ret != 0)
			break;

		ret = gpio_direction_output(GPIO_SUCAP_CH_DIS, 1);
		if(ret != 0)
			break;

		gpio_free(GPIO_SUCAP_CH_DIS);
		//--------------------------------------------------------------

		log_info("Init ATB-RK3568-USPD20K SUCCESS\n");
		return;

	} while (false);

	log_err("Init ATB-RK3568-USPD20K FAIL\n");
}
