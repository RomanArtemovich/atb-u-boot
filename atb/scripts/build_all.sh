#!/bin/bash

set -e

MAINLINE_VERSION='2025.04'
OUTPUT_DIR='atb/release'

TARGETS=()
for arg in "$@"; do TARGETS+=($arg); done

################################################################################

# Get release version
export CROSS_COMPILE=aarch64-linux-gnu-
make clean mrproper distclean
make ${TARGETS[0]}_defconfig
RELEASE_VERSION=$(make ubootrelease | grep "$MAINLINE_VERSION")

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
