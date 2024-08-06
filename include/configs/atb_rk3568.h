#ifndef __ATB_RK3568_H
#define __ATB_RK3568_H

#include <linux/sizes.h>

#define CFG_SYS_UBOOT_BASE		CONFIG_SYS_SPI_U_BOOT_OFFS

#define CFG_CPUID_OFFSET		0xa

#define CFG_IRAM_BASE			0xfdcc0000

#define CFG_SYS_SDRAM_BASE		0
#define SDRAM_MAX_SIZE			0xf0000000

#define ENV_MEM_LAYOUT_SETTINGS			\
	"scriptaddr=0x00c00000\0"			\
	"script_offset_f=0xffe000\0"		\
	"script_size_f=0x2000\0"			\
	"pxefile_addr_r=0x00e00000\0"		\
	"fdt_addr_r=0x0a100000\0"			\
	"fdtoverlay_addr_r=0x02000000\0"	\
	"kernel_addr_r=0x02080000\0"		\
	"ramdisk_addr_r=0x0a200000\0"		\
	"kernel_comp_addr_r=0x08000000\0"	\
	"kernel_comp_size=0x2000000\0"

#define ROCKCHIP_DEVICE_SETTINGS		\
	"stdout=serial,vidconsole\0"		\
	"stderr=serial,vidconsole\0"

#define BOOT_TARGETS "mmc0 mmc1 nvme scsi usb pxe"

#define CUSTOM_ENV_VARIABLES			\
	"bootmenu_0=AUTO=bootflow scan -lb\0" \
	"bootmenu_1=EMMC=setenv boot_targets mmc0; bootflow scan -lGb\0" \
	"bootmenu_2=SD CARD=setenv boot_targets mmc1; bootflow scan -lGb\0" \
	"bootmenu_3=NVME=setenv boot_targets nvme; bootflow scan -lGb\0" \
	"bootmenu_4=SATA=setenv boot_targets scsi; bootflow scan -lGb\0" \
	"bootmenu_5=USB=setenv boot_targets usb; bootflow scan -lGb\0" \
	"bootmenu_6=PXE=setenv boot_targets pxe; bootflow scan -lGb\0"

#define CFG_EXTRA_ENV_SETTINGS			\
	ENV_MEM_LAYOUT_SETTINGS				\
	ROCKCHIP_DEVICE_SETTINGS			\
	"boot_targets=" BOOT_TARGETS "\0"	\
	CUSTOM_ENV_VARIABLES

#endif // __ATB_RK3568_H
