#include <config.h>
#include <init.h>
#include <env.h>
#include <log.h>

//==============================================================================
static void setup_board_env(void)
{
	env_set("fdtfile", CONFIG_DEFAULT_FDT_FILE);
}

//==============================================================================
int rk_board_late_init(void)
{
	log_info("ATB RK3588 board late init ...\n");
	setup_board_env();
	return 0;
}
