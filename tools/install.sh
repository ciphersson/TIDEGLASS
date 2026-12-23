#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")/.."
test "$(id -u)" -eq 0 || { echo "Run with sudo"; exit 1; }
target=/opt/tideglass
if test -e "$target" || test -e /etc/systemd/system/tideglass.service; then
 echo "Existing installation detected. Refusing to replace it."; exit 1
fi
test "$(cat /sys/class/graphics/fb0/virtual_size)" = 1920,1080
test "$(cat /sys/class/graphics/fb0/bits_per_pixel)" = 16
test "$(cat /sys/class/graphics/fb0/stride)" = 3840
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
gcc -O3 -ffast-math -Wall -Werror src/sea.c -lm -o "$work/sea"
python3 -I tools/font.py > "$work/font"
install -d -m755 "$target"
install -m755 "$work/sea" "$target/sea"
install -m644 "$work/font" tools/tideglass.service "$target/"
echo 'WATCH  /  FOLLOW THE WARM TIP TO THE NEXT BELL' > "$target/caption"
chmod 644 "$target/caption"
systemctl enable --now "$target/tideglass.service"
sleep 2
systemctl is-active tideglass.service
