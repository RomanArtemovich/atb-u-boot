.ONESHELL: # Applies to every targets in the file!

################################################################################
TARGETS += atb_rk3568_mpc_r2
TARGETS += atb_rk3568_smc_r2
TARGETS += atb_rk3568_smc_r3
TARGETS += atb_rk3568_smc_r2_uspd20k
TARGETS += atb_rk3568_smc_r2_a35cpu
TARGETS += atb_rk3588_smc_r0
TARGETS += atb_rk3588_smc_r1

################################################################################

# timestamp of current commit (for fixed CRC of binaries)
# compiler
define EXPORT_VARIABLES
	export SOURCE_DATE_EPOCH=$(shell git show -s --format=%ct)
	export CROSS_COMPILE=aarch64-linux-gnu-
	$(eval TMP := build_tmp)
	export BL31=$(TMP)/bl31.elf
	export ROCKCHIP_TPL=$(TMP)/tpl.bin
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
	@printf "    make -f atb/Makefile %s\n" $(TARGETS)
	@echo ""
	@echo "    make -f atb/Makefile burn_sd_card"

.PHONY:	$(TARGETS) \
	burn_sd_card

################################################################################
burn_sd_card:
	@sudo python3 atb/scripts/burn_sd_card.py

################################################################################
atb_rk3568_mpc_r2:
	$(EXPORT_VARIABLES)

	$(eval RK_BIN := atb/rkbin/rk356x-linux5.10_release_v1.4.0a)
	rm -rf $(TMP); mkdir $(TMP)
	cp $(RK_BIN)/rk3568_bl31_v1.44.elf $(TMP)/bl31.elf
	cp $(RK_BIN)/rk3568_ddr_1560MHz_v1.19.bin $(TMP)/tpl.bin

	./$(RK_BIN)/ddrbin_tool rk3568 -g $(TMP)/tpl.conf $(TMP)/tpl.bin
	sed -i 's/uart baudrate=1500000/uart baudrate=115200/g' $(TMP)/tpl.conf
	./$(RK_BIN)/ddrbin_tool rk3568 $(TMP)/tpl.conf $(TMP)/tpl.bin

	$(BUILD_COMMAND)


################################################################################
atb_rk3568_smc_r2:
	$(EXPORT_VARIABLES)

	$(eval RK_BIN := atb/rkbin/rk356x-linux5.10_release_v1.4.0a)
	rm -rf $(TMP); mkdir $(TMP)
	cp $(RK_BIN)/rk3568_bl31_v1.44.elf $(TMP)/bl31.elf
	cp $(RK_BIN)/rk3568_ddr_1560MHz_v1.19.bin $(TMP)/tpl.bin

	./$(RK_BIN)/ddrbin_tool rk3568 -g $(TMP)/tpl.conf $(TMP)/tpl.bin
	sed -i 's/uart baudrate=1500000/uart baudrate=115200/g' $(TMP)/tpl.conf
	./$(RK_BIN)/ddrbin_tool rk3568 $(TMP)/tpl.conf $(TMP)/tpl.bin

	$(BUILD_COMMAND)

################################################################################
atb_rk3568_smc_r3:
	$(EXPORT_VARIABLES)

	$(eval RK_BIN := atb/rkbin/rk356x-linux5.10_release_v1.4.0a)
	rm -rf $(TMP); mkdir $(TMP)
	cp $(RK_BIN)/rk3568_bl31_v1.44.elf $(TMP)/bl31.elf
	cp $(RK_BIN)/rk3568_ddr_1560MHz_v1.19.bin $(TMP)/tpl.bin

	./$(RK_BIN)/ddrbin_tool rk3568 -g $(TMP)/tpl.conf $(TMP)/tpl.bin
	sed -i 's/uart baudrate=1500000/uart baudrate=115200/g' $(TMP)/tpl.conf
	./$(RK_BIN)/ddrbin_tool rk3568 $(TMP)/tpl.conf $(TMP)/tpl.bin

	$(BUILD_COMMAND)

################################################################################
atb_rk3568_smc_r2_uspd20k:
	$(EXPORT_VARIABLES)

	$(eval RK_BIN := atb/rkbin/rk356x-linux5.10_release_v1.4.0a)
	rm -rf $(TMP); mkdir $(TMP)
	cp $(RK_BIN)/rk3568_bl31_v1.44.elf $(TMP)/bl31.elf
	cp $(RK_BIN)/rk3568_ddr_1560MHz_v1.19.bin $(TMP)/tpl.bin

	./$(RK_BIN)/ddrbin_tool rk3568 -g $(TMP)/tpl.conf $(TMP)/tpl.bin
	sed -i 's/uart baudrate=1500000/uart baudrate=115200/g' $(TMP)/tpl.conf
	./$(RK_BIN)/ddrbin_tool rk3568 $(TMP)/tpl.conf $(TMP)/tpl.bin

	$(BUILD_COMMAND)

################################################################################
atb_rk3568_smc_r2_a35cpu:
	$(EXPORT_VARIABLES)

	$(eval RK_BIN := atb/rkbin/rk356x-linux5.10_release_v1.4.0a)
	rm -rf $(TMP); mkdir $(TMP)
	cp $(RK_BIN)/rk3568_bl31_v1.44.elf $(TMP)/bl31.elf
	cp $(RK_BIN)/rk3568_ddr_1560MHz_v1.19.bin $(TMP)/tpl.bin

	./$(RK_BIN)/ddrbin_tool rk3568 -g $(TMP)/tpl.conf $(TMP)/tpl.bin
	sed -i 's/uart baudrate=1500000/uart baudrate=115200/g' $(TMP)/tpl.conf
	./$(RK_BIN)/ddrbin_tool rk3568 $(TMP)/tpl.conf $(TMP)/tpl.bin

	$(BUILD_COMMAND)

################################################################################
atb_rk3588_smc_r0:
	$(EXPORT_VARIABLES)

	$(eval RK_BIN := atb/rkbin/rk3588-linux_release_v1.4.0a)
	rm -rf $(TMP); mkdir $(TMP)
	cp $(RK_BIN)/rk3588_bl31_v1.44.elf $(TMP)/bl31.elf
	cp $(RK_BIN)/rk3588_ddr_lp4_2112MHz_lp5_2736MHz_v1.15.bin $(TMP)/tpl.bin

	./$(RK_BIN)/ddrbin_tool rk3588 -g $(TMP)/tpl.conf $(TMP)/tpl.bin
	sed -i 's/uart baudrate=1500000/uart baudrate=115200/g' $(TMP)/tpl.conf
	sed -i 's/lp4_freq=2112/lp4_freq=1560/g' $(TMP)/tpl.conf
	./$(RK_BIN)/ddrbin_tool rk3588 $(TMP)/tpl.conf $(TMP)/tpl.bin

	$(BUILD_COMMAND)

################################################################################
atb_rk3588_smc_r1:
	$(EXPORT_VARIABLES)

	$(eval RK_BIN := atb/rkbin/rk3588-linux_release_v1.4.0a)
	rm -rf $(TMP); mkdir $(TMP)
	cp $(RK_BIN)/rk3588_bl31_v1.44.elf $(TMP)/bl31.elf
	cp $(RK_BIN)/rk3588_ddr_lp4_2112MHz_lp5_2736MHz_v1.15.bin $(TMP)/tpl.bin

	./$(RK_BIN)/ddrbin_tool rk3588 -g $(TMP)/tpl.conf $(TMP)/tpl.bin
	sed -i 's/uart baudrate=1500000/uart baudrate=115200/g' $(TMP)/tpl.conf
	./$(RK_BIN)/ddrbin_tool rk3588 $(TMP)/tpl.conf $(TMP)/tpl.bin

	$(BUILD_COMMAND)

################################################################################
