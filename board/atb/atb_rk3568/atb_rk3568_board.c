#include "atb_rk3568_board.h"


int rk_board_late_init(void)
{
	log_info("ATB RK3568 board late init ...\n");

#if defined(CONFIG_TARGET_ATB_RK3568_MPC)
	init_atb_rk3568_mpc();
#endif

#if defined(CONFIG_TARGET_ATB_RK3568_USPD20K)
     init_atb_rk3568_uspd20k();
#endif

	return 0;
}
