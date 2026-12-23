#!/bin/bash
# Install the optional, local inference service on a fresh 64-bit ARM Pi.
set -euo pipefail
cd "$(dirname "$0")"
[[ $EUID == 0 && $(uname -m) == aarch64 ]] || { echo "Requires sudo and Linux ARM64"; exit 1; }
test -x /opt/tideglass/sea || { echo "Install the display first"; exit 1; }
for path in /opt/tidepool /var/lib/tidepool /var/lib/tidepool-display /var/backups/tidepool /etc/systemd/system/tideglass-pip*; do
    [[ ! -e "$path" && ! -L "$path" ]] || { echo "Already present: $path"; exit 1; }
done
umask 022
work=$(mktemp -d /opt/tidepool-install.XXXXXX)
trap 'rm -rf -- "$work"' EXIT
mkdir "$work/bin" "$work/gguf"
model=Huihui-Qwen3.5-0.8B-abliterated.Q5_K_M.gguf
curl --fail --location --proto '=https' --retry 3 -o "$work/runtime.tgz" \
    https://github.com/ggml-org/llama.cpp/releases/download/b13665/llama-b13665-bin-ubuntu-arm64.tar.gz
curl --fail --location --proto '=https' --retry 3 -o "$work/gguf/$model" \
    "https://huggingface.co/mradermacher/Huihui-Qwen3.5-0.8B-abliterated-GGUF/resolve/a8afb4737641a05ee0d02b0cef43ac3b6404db28/$model"
echo "aa9e7530260006892eace86dabbd4b881f402108525eebbd0729190b499edba7  $work/runtime.tgz" | sha256sum -c -
echo "f20fe2718de7d7414ae4121b35a5943c8e3cdd0af6355025d0fe0f24b2a1db38  $work/gguf/$model" | sha256sum -c -
tar -xzf "$work/runtime.tgz" -C "$work/bin" --strip-components=1 --no-same-owner
chmod 755 "$work/bin" "$work/gguf" "$work/bin/llama-server"
chmod a+r "$work/bin/"*.so* "$work/gguf/$model"
install -d -m755 /opt/tidepool /var/lib/tidepool-display
install -d -m700 /var/lib/tidepool /var/backups/tidepool
mv "$work/bin" "$work/gguf" /opt/tidepool/
install -m700 talk /opt/tidepool/talk
install -m644 tideglass-pip*.service tideglass-pip-watch.timer /etc/systemd/system/
systemctl daemon-reload
systemctl enable --now tideglass-pip.service
for attempt in {1..60}; do
    if curl --silent --fail --max-time 2 --unix-socket /run/tideglass-pip/model.sock http://localhost/health >/dev/null; then
        systemctl enable --now tideglass-pip-watch.timer
        echo "Pip is ready. The first scheduled reply may take a minute."
        exit 0
    fi
    sleep 2
done
echo "Check journalctl -u tideglass-pip.service. The automatic watch was not enabled."
exit 1
