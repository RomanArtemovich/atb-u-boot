#!/bin/bash

set -e

OUTPUT_DIR='atb/release'

TARGETS=()
TARGETS+=('atb_rk3568_mpc_r2')
TARGETS+=('atb_rk3568_smc_r2')
TARGETS+=('atb_rk3568_smc_r3')
TARGETS+=('atb_rk3568_smc_r2_uspd20k')
TARGETS+=('atb_rk3568_smc_r3_uspd20k')
TARGETS+=('atb_rk3568_smc_r2_a35cpu')
TARGETS+=('atb_rk3568_smc_r3_a35cpu')
TARGETS+=('atb_rk3588_smc_r0')
TARGETS+=('atb_rk3588_smc_r1')

################################################################################

# Get release version
export CROSS_COMPILE=aarch64-linux-gnu-
make ${TARGETS[0]}_defconfig
make ubootrelease
RELEASE_VERSION=$(make ubootrelease)

# Prepare output folder
rm -rf $OUTPUT_DIR
mkdir -p $OUTPUT_DIR

################################################################################

# Build all targets
for TARGET in "${TARGETS[@]}"
do
    make -f atb/Makefile $TARGET
    tar -czf $OUTPUT_DIR/$TARGET-$RELEASE_VERSION.tar.gz idbloader.img u-boot.itb
done

cd $OUTPUT_DIR

# Calculate SHA256 for all archives
for TARGET in "${TARGETS[@]}"
do
    sha256sum $TARGET-$RELEASE_VERSION.tar.gz >> SHA256SUMS
done
