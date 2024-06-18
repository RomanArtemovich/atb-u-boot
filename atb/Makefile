.ONESHELL: # Applies to every targets in the file!

################################################################################

# timestamp of current commit (for fixed CRC of binaries)
# compiler
define EXPORT_VARIABLES
	export SOURCE_DATE_EPOCH=$(shell git show -s --format=%ct)
	export CROSS_COMPILE=aarch64-linux-gnu-
endef

define BUILD_COMMAND
	$(MAKE) clean mrproper distclean
	ln -s configs/$@_defconfig defconfig
	make $@_defconfig
	$(MAKE) -j $(shell nproc)
endef

################################################################################
# default make goal
all:
	@echo "usage:"
	@echo ""
	@echo "make -f atb/Makefile atb_rk3568_mpc_r2"
	@echo "make -f atb/Makefile atb_rk3568_smc_r2"


.PHONY: atb_rk3568_mpc_r2 \
		atb_rk3568_smc_r2

################################################################################
atb_rk3568_mpc_r2:
	$(EXPORT_VARIABLES)

	$(eval RK_BIN := atb/rkbin/rk3568)
	export BL31=$(RK_BIN)/rk3568_bl31_v1.44.elf
	export ROCKCHIP_TPL=$(RK_BIN)/rk3568_ddr_1560MHz_v1.19.bin

	$(BUILD_COMMAND)


################################################################################
atb_rk3568_smc_r2:
	$(EXPORT_VARIABLES)

	$(eval RK_BIN := atb/rkbin/rk3568)
	export BL31=$(RK_BIN)/rk3568_bl31_v1.44.elf
	export ROCKCHIP_TPL=$(RK_BIN)/rk3568_ddr_1560MHz_v1.19.bin

	$(BUILD_COMMAND)

################################################################################
