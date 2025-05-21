################################################################################
MEMORY+=('QSPI_Flash')
MEMORY+=('eMMC')
MEMORY+=('SD_Card')

declare -A MEMORY_ARR
MEMORY_ARR['QSPI_Flash']="/dev/mtdblock0"
MEMORY_ARR['eMMC']="/dev/mmcblk0"
MEMORY_ARR['SD_Card']="/dev/mmcblk1"

################################################################################
clear
echo "Burn ATB U-Boot"

if [[ ${EUID} != 0 ]]; then
    echo 'run this script with sudo'
    exit 1
fi

#-------------------------------------------------------------------------------
printf "\n----------------------------------------\n\n"
echo "Device List:"

for i in $(seq 0 $((${#TARGETS[@]} - 1)));
do
    echo $i: ${TARGETS[$i]}
done

echo ""
read -p "Select Device (number): " SEL_TGT

# check input
if [[ "${SEL_TGT}" -ge "0" ]] && [[ "${SEL_TGT}" -lt ${#TARGETS[@]} ]]; then
    TARGET=${TARGETS[$SEL_TGT]}
else
    echo "Wrong Device"
    exit 1
fi

#-------------------------------------------------------------------------------
printf "\n----------------------------------------\n\n"
echo "Memory List:"
for i in $(seq 0 $((${#MEMORY[@]} - 1)));
do
    echo $i: ${MEMORY[$i]}
done

echo ""
read -p "Select Memory (number): " SEL_MEM

# check input
if [[ "${SEL_MEM}" -ge "0" ]] && [[ "${SEL_MEM}" -lt ${#MEMORY[@]} ]]; then
    BLKDEV=${MEMORY_ARR["${MEMORY[$SEL_MEM]}"]}
else
    echo "Wrong Memory"
    exit 1
fi

#-------------------------------------------------------------------------------
printf "\n----------------------------------------\n\n"
echo "U-Boot: ${UBOOT_VERSION}"
echo "Device: ${TARGET}"
echo "Memory: ${MEMORY[$SEL_MEM]} (${BLKDEV})"

echo ""
read -p "Do you want to continue? [y/N] " CONFIRM

CONFIRM=$(echo "${CONFIRM}" | tr a-z A-Z) # transform to uppercase

# check
if [[ "${CONFIRM}" != "Y" ]]; then
    echo "Abort."
    exit 1
fi

#-------------------------------------------------------------------------------
printf "\n----------------------------------------\n\n"

modprobe mtdblock &> /dev/null || true

# check if block devices exist
if [[ ! -b "${BLKDEV}" ]]; then
    echo "Device \"${BLKDEV}\" not found!"
    exit 1
fi

BASE64_STR=${BASE64_ARR[$TARGET]}

ARCHIVE="tmp.tar.gz"
rm -f ${ARCHIVE}
base64 -d <<< ${BASE64_STR} > ${ARCHIVE}

SHA256_1=${SHA256_ARR[$TARGET]}
SHA256_2=($(sha256sum ${ARCHIVE}))

if [ "${SHA256_1}" != "${SHA256_2}" ]; then
    echo "The file is broken - wrong SHA256"
    exit 1
fi

IDBLOCK="idbloader.img"
UBOOT="u-boot.itb"

rm -f ${IDBLOCK} ${UBOOT}
tar -xf ${ARCHIVE}

#-------------------------------------------------------------------------------
if [[ "$BLKDEV" == "/dev/mtdblock0" ]]; then
    SEEK=768
else
    SEEK=16384
fi

# burn u-boot
echo "burning U-Boot..."
dd if=${UBOOT} bs=512 seek=${SEEK} of=${BLKDEV} status=none
sync

F_SIZE=$(stat -c %s $UBOOT)

# check u-boot
echo "checking U-Boot..."
SHA256_1=($(dd if=${UBOOT} status=none bs=512 | sha256sum))
SHA256_2=($(dd if=${BLKDEV} status=none bs=512 skip=${SEEK} count=$((F_SIZE/512)) | sha256sum))

if [ "${SHA256_1}" != "${SHA256_2}" ]; then
    echo "Check U-Boot FAIL: wrong SHA256"
    exit 1
fi

#-------------------------------------------------------------------------------
# burn idbloader
F_SIZE=$(stat -c %s $IDBLOCK)

echo "burning idbloader..."
dd if=${IDBLOCK} bs=512 seek=64 of=${BLKDEV} status=none
sync

# check idbloader
echo "checking idbloader..."
SHA256_1=($(dd if=${IDBLOCK} status=none bs=512 | sha256sum))
SHA256_2=($(dd if=${BLKDEV} status=none bs=512 skip=64 count=$((F_SIZE/512)) | sha256sum))

if [ "${SHA256_1}" != "${SHA256_2}" ]; then
    echo "Check idbloader FAIL: wrong SHA256"
    exit 1
fi

#-------------------------------------------------------------------------------
rm -f ${ARCHIVE} ${UBOOT} ${IDBLOCK}
printf "\n----------------------------------------\n\n"
echo "###########"
echo "# SUCCESS #"
echo "###########"
echo ""
