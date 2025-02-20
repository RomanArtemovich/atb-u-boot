import os
import sys
import base64
import hashlib

MAINLINE_VERSION="2024.10"

OUTPUT_DIR="atb/release"
OUTPUT_FILE = f"{OUTPUT_DIR}/burn-atb-uboot.sh"
TEMPLATE_FILE = "atb/burn_file.sh"

def write_line(line: str):
    with open(OUTPUT_FILE, "a", encoding="utf-8") as file:
        file.write(line)


################################################################################
targets = []

for i in range(1, len(sys.argv)):
    targets.append(sys.argv[i])

cmd = f"make ubootrelease CROSS_COMPILE=aarch64-linux-gnu- | grep '{MAINLINE_VERSION}'"
version = os.popen(cmd).read().rstrip('\n')
os.system(f"rm -f {OUTPUT_FILE}")

target_files = []
for target in targets:
        target_files.append(f"{OUTPUT_DIR}/{target}-{version}.tar.gz")

################################################################################


write_line("#!/bin/bash\n\n")
write_line("set -e\n\n")
write_line(f"UBOOT_VERSION={version}\n\n")
write_line(
    "################################################################################")

write_line("\n")
# ------------------------------------------------------------------------------

for target in targets:
    write_line(f"TARGETS+=('{target}')\n")

write_line("\n")
# ------------------------------------------------------------------------------

write_line("declare -A BASE64_ARR\n")

for target in target_files:
    with open(target, "rb") as file:
        binary_data = file.read()

    base64_string = base64.b64encode(binary_data).decode("utf-8")
    write_line(f"BASE64_ARR['{target}']='{base64_string}'\n")

write_line("\n")
# ------------------------------------------------------------------------------

write_line("declare -A SHA256_ARR\n")

for target in target_files:
    with open(target, "rb") as file:
        binary_data = file.read()

    sha256_string = hashlib.sha256(binary_data).hexdigest()
    write_line(f"SHA256_ARR['{target}']='{sha256_string}'\n")

write_line("\n")
# ------------------------------------------------------------------------------

with open(TEMPLATE_FILE, "r") as file:
    for line in file:
        write_line(line)
