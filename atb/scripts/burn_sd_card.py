#!/bin/python3

import os
import subprocess
import json

IDBLOCK = "idbloader.img"
UBOOT = "u-boot.itb"

try:

    if os.geteuid() != 0:
        print("\nRoot privileges required")
        exit(1)

    print("----------------------------------------")
    print("Storage list:")

    args = "lsblk -O --nodeps -e7 -A --json".split(' ')
    result = subprocess.run(args=args, stdout=subprocess.PIPE)

    lsblk = json.loads(result.stdout.decode("utf-8"))

    devices = []

    devices.append(None)  # 0 item

    for i in range(0, len(lsblk['blockdevices'])):
        path = lsblk['blockdevices'][i]['path']
        tran = lsblk['blockdevices'][i]['tran']
        size = lsblk['blockdevices'][i]['size']
        model = lsblk['blockdevices'][i]['model']

        if lsblk['blockdevices'][i]['hotplug']:
            devices.append([path, tran, size, model])

    for i in range(1, len(devices)):
        print('{:>3}: {:<10} {:<10} {:<10} {:<10}'.format(i, *devices[i]))

    sel = input('\nSelect storage (number): ')

    if not sel.isnumeric():
        print("\nerror: input is not a number!")
        exit(1)

    if not 1 <= int(sel) < len(devices):
        print("\nerror: input number out of range!")
        exit(1)

    STORAGE = devices[int(sel)][0]

    print("----------------------------------------")
    print("Burning...")

    args = f"dd if={IDBLOCK} of={STORAGE} bs=512 seek=64".split(' ')
    result = subprocess.run(args=args, stdout=subprocess.PIPE)
    os.system("sync")

    if result.returncode != 0:
        print("\nBurn fail!")
        exit(1)

    args = f"dd if={UBOOT} of={STORAGE} bs=512 seek=16384".split(' ')
    result = subprocess.run(args=args, stdout=subprocess.PIPE)
    os.system("sync")

    if result.returncode != 0:
        print("\nBurn fail!")
        exit(1)

    print("----------------------------------------")
    print("COMPLETE")

except:
    print("\nAbort.")
    exit(1)
