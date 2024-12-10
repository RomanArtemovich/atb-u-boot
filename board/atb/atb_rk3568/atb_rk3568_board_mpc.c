#include "atb_rk3568_board.h"

#define GPIO_GNSS_POWER			GPIO_TO_PIN(RK_GPIO0, RK_PC4)
#define GPIO_GNSS_PRTRG			GPIO_TO_PIN(RK_GPIO0, RK_PC2)
#define GPIO_GNSS_PRRSTX		GPIO_TO_PIN(RK_GPIO3, RK_PA3)

void init_atb_rk3568_mpc(void)
{
	do
	{
		int ret;

		//--------------------------------------------------------------
		ret = gpio_request(GPIO_GNSS_POWER, "GPIO_GNSS_POWER");
		if(ret != 0)
			break;

		ret = gpio_direction_output(GPIO_GNSS_POWER, 1);
		if(ret != 0)
			break;

		gpio_free(GPIO_GNSS_POWER);
		//--------------------------------------------------------------

		log_info("Init ATB-RK3568-MPC SUCCESS\n");
		return;

	} while (false);

	log_err("Init ATB-RK3568-MPC FAIL\n");
}
