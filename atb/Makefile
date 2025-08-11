.ONESHELL: # Applies to every targets in the file!

################################################################################
TARGETS += atb_rk3568_mpc_r2

TARGETS += atb_rk3568_smc_r2
TARGETS += atb_rk3568_smc_r2_a35cpu
TARGETS += atb_rk3568_smc_r2_uspd20k

TARGETS += atb_rk3568_smc_r3
TARGETS += atb_rk3568_smc_r3_a35cpu
TARGETS += atb_rk3568_smc_r3_uspd20k

TARGETS += atb_rk3588_smc_r0

TARGETS += atb_rk3588_smc_r1

################################################################################
define EXIT_ON_ERROR
	@set -e
endef

define PRINT_SUCCESS
	@echo '\033[0;32m' # green color
	@echo '╔═════════╗'
	@echo '║ SUCCESS ║'
	@echo '╚═════════╝'
	@echo '\033[0m' # reset color
endef

################################################################################
RK_BIN = atb/rkbin/bin/rk35
DDRBIN_TOOL = python3 atb/rkbin/tools/ddrbin_tool.py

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
	$(EXIT_ON_ERROR)
	openssl genrsa -out private_key.pem 2048
	openssl rsa -in private_key.pem -pubout -out public_key.pem
	python3 tools/key2dtsi.py -c -s public_key.pem dts/upstream/src/arm64/atb/public-key.dtsi
	cp private_key.pem private_key.key # for binman
	
	$(MAKE) clean mrproper distclean
	ln -s configs/$@_defconfig defconfig
	make $@_defconfig
	$(MAKE) -j $(shell nproc)
	$(PRINT_SUCCESS)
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
release:
	@bash atb/scripts/build_all.sh $(TARGETS)
	@python3 atb/scripts/generate_burn_file.py $(TARGETS)

################################################################################
atb_rk3568_mpc_r2:
	$(EXPORT_VARIABLES)

	rm -rf $(TMP); mkdir $(TMP)
	cp $(RK_BIN)/rk3568_bl31_v1.44.elf $(TMP)/bl31.elf
	cp $(RK_BIN)/rk3568_ddr_1560MHz_v1.23.bin $(TMP)/tpl.bin

	$(DDRBIN_TOOL) rk3568 -g $(TMP)/tpl.conf $(TMP)/tpl.bin
	sed -i 's/uart baudrate=1500000/uart baudrate=115200/g' $(TMP)/tpl.conf
	$(DDRBIN_TOOL) rk3568 $(TMP)/tpl.conf $(TMP)/tpl.bin

	$(BUILD_COMMAND)


################################################################################
atb_rk3568_smc_r2:
	$(EXPORT_VARIABLES)

	rm -rf $(TMP); mkdir $(TMP)
	cp $(RK_BIN)/rk3568_bl31_v1.44.elf $(TMP)/bl31.elf
	cp $(RK_BIN)/rk3568_ddr_1560MHz_v1.23.bin $(TMP)/tpl.bin

	$(DDRBIN_TOOL) rk3568 -g $(TMP)/tpl.conf $(TMP)/tpl.bin
	sed -i 's/uart baudrate=1500000/uart baudrate=115200/g' $(TMP)/tpl.conf
	$(DDRBIN_TOOL) rk3568 $(TMP)/tpl.conf $(TMP)/tpl.bin

	$(BUILD_COMMAND)

################################################################################
atb_rk3568_smc_r3:
	$(EXPORT_VARIABLES)

	rm -rf $(TMP); mkdir $(TMP)
	cp $(RK_BIN)/rk3568_bl31_v1.44.elf $(TMP)/bl31.elf
	cp $(RK_BIN)/rk3568_ddr_1560MHz_v1.23.bin $(TMP)/tpl.bin

	$(DDRBIN_TOOL) rk3568 -g $(TMP)/tpl.conf $(TMP)/tpl.bin
	sed -i 's/uart baudrate=1500000/uart baudrate=115200/g' $(TMP)/tpl.conf
	$(DDRBIN_TOOL) rk3568 $(TMP)/tpl.conf $(TMP)/tpl.bin

	$(BUILD_COMMAND)

################################################################################
atb_rk3568_smc_r2_uspd20k:
	$(EXPORT_VARIABLES)

	rm -rf $(TMP); mkdir $(TMP)
	cp $(RK_BIN)/rk3568_bl31_v1.44.elf $(TMP)/bl31.elf
	cp $(RK_BIN)/rk3568_ddr_1560MHz_v1.23.bin $(TMP)/tpl.bin

	$(DDRBIN_TOOL) rk3568 -g $(TMP)/tpl.conf $(TMP)/tpl.bin
	sed -i 's/uart baudrate=1500000/uart baudrate=115200/g' $(TMP)/tpl.conf
	$(DDRBIN_TOOL) rk3568 $(TMP)/tpl.conf $(TMP)/tpl.bin

	$(BUILD_COMMAND)

################################################################################
atb_rk3568_smc_r3_uspd20k:
	$(EXPORT_VARIABLES)

	rm -rf $(TMP); mkdir $(TMP)
	cp $(RK_BIN)/rk3568_bl31_v1.44.elf $(TMP)/bl31.elf
	cp $(RK_BIN)/rk3568_ddr_1560MHz_v1.23.bin $(TMP)/tpl.bin

	$(DDRBIN_TOOL) rk3568 -g $(TMP)/tpl.conf $(TMP)/tpl.bin
	sed -i 's/uart baudrate=1500000/uart baudrate=115200/g' $(TMP)/tpl.conf
	$(DDRBIN_TOOL) rk3568 $(TMP)/tpl.conf $(TMP)/tpl.bin

	$(BUILD_COMMAND)

################################################################################
atb_rk3568_smc_r2_a35cpu:
	$(EXPORT_VARIABLES)

	rm -rf $(TMP); mkdir $(TMP)
	cp $(RK_BIN)/rk3568_bl31_v1.44.elf $(TMP)/bl31.elf
	cp $(RK_BIN)/rk3568_ddr_1560MHz_v1.23.bin $(TMP)/tpl.bin

	$(DDRBIN_TOOL) rk3568 -g $(TMP)/tpl.conf $(TMP)/tpl.bin
	sed -i 's/uart baudrate=1500000/uart baudrate=115200/g' $(TMP)/tpl.conf
	$(DDRBIN_TOOL) rk3568 $(TMP)/tpl.conf $(TMP)/tpl.bin

	$(BUILD_COMMAND)

################################################################################
atb_rk3568_smc_r3_a35cpu:
	$(EXPORT_VARIABLES)

	rm -rf $(TMP); mkdir $(TMP)
	cp $(RK_BIN)/rk3568_bl31_v1.44.elf $(TMP)/bl31.elf
	cp $(RK_BIN)/rk3568_ddr_1560MHz_v1.23.bin $(TMP)/tpl.bin

	$(DDRBIN_TOOL) rk3568 -g $(TMP)/tpl.conf $(TMP)/tpl.bin
	sed -i 's/uart baudrate=1500000/uart baudrate=115200/g' $(TMP)/tpl.conf
	$(DDRBIN_TOOL) rk3568 $(TMP)/tpl.conf $(TMP)/tpl.bin

	$(BUILD_COMMAND)

################################################################################
atb_rk3588_smc_r0:
	$(EXPORT_VARIABLES)

	rm -rf $(TMP); mkdir $(TMP)
	cp $(RK_BIN)/rk3588_bl31_v1.48.elf $(TMP)/bl31.elf
	cp $(RK_BIN)/rk3588_ddr_lp4_2112MHz_lp5_2400MHz_v1.18.bin $(TMP)/tpl.bin

	$(DDRBIN_TOOL) rk3588 -g $(TMP)/tpl.conf $(TMP)/tpl.bin
	sed -i 's/uart baudrate=1500000/uart baudrate=115200/g' $(TMP)/tpl.conf
	sed -i 's/lp4_freq=2112/lp4_freq=1560/g' $(TMP)/tpl.conf
	$(DDRBIN_TOOL) rk3588 $(TMP)/tpl.conf $(TMP)/tpl.bin

	$(BUILD_COMMAND)

################################################################################
atb_rk3588_smc_r1:
	$(EXPORT_VARIABLES)

	rm -rf $(TMP); mkdir $(TMP)
	cp $(RK_BIN)/rk3588_bl31_v1.48.elf $(TMP)/bl31.elf
	cp $(RK_BIN)/rk3588_ddr_lp4_2112MHz_lp5_2400MHz_v1.18.bin $(TMP)/tpl.bin

	$(DDRBIN_TOOL) rk3588 -g $(TMP)/tpl.conf $(TMP)/tpl.bin
	sed -i 's/uart baudrate=1500000/uart baudrate=115200/g' $(TMP)/tpl.conf
	$(DDRBIN_TOOL) rk3588 $(TMP)/tpl.conf $(TMP)/tpl.bin

	$(BUILD_COMMAND)

################################################################################
