# Run Tideglass on a dedicated Raspberry Pi

The original screen uses a Raspberry Pi 4, Debian 13 on ARM64, systemd, a physical HDMI monitor and a text console. Use a spare Linux installation. Keep an SSH session open during setup. The installer switches the monitor to tty8 and expects tty1 for return. Check tty8 is unused and that no desktop owns the framebuffer.

## 1. Get the source

Clone the public project or use a fork you trust.

```bash
sudo apt update
sudo apt install git gcc make libc6-dev python3 kbd
git clone https://github.com/ciphersson/TIDEGLASS.git
cd TIDEGLASS
cat /sys/class/graphics/fb0/{virtual_size,bits_per_pixel,stride}
ls -l /dev/fb0
systemctl is-active getty@tty8.service
```

Expect 1920,1080 then 16 then 3840. The framebuffer must be RGB565 and tty8 unused. The last check should say inactive. If any prerequisite differs, stop and correct the display setup first. The installer reads the machine’s existing 8×16 Linux console font. A different font requires console reconfiguration.

## 2. Inspect, build and start

```bash
less tools/install.sh
less tools/tideglass.service
make check
sudo bash tools/install.sh
systemctl status tideglass --no-pager
```

Review the code before granting administrator rights. The installer refuses an existing /opt/tideglass. Do not run it on an existing installation. It builds locally, reads the console font and enables a service at boot. The renderer runs under a temporary service identity with access to the video device and a private network namespace. The system service switches consoles. It leaves system sleep policy unchanged.

## 3. Operate and recover

```bash
sudo systemctl stop tideglass
sudo systemctl start tideglass
journalctl -u tideglass -n 25 --no-pager
```

If the monitor goes blank, check the geometry, font, file permissions and journal from SSH. To remove startup and return to the first console, run the following. Keep the installation directory for recovery.

```bash
sudo systemctl disable --now tideglass.service
sudo chvt 1
```

To restore it run `sudo systemctl enable --now /opt/tideglass/tideglass.service`.

## Add Pip

After testing the display, follow the [Pip guide](PIP.md) for the optional local model, dedicated bells, dialogue panel and timer. No Codex account is required.

## Optional Codex development

The sea runs without an AI account. To try code changes on a development computer with Node.js and npm, follow the [Codex CLI guide](https://developers.openai.com/codex/cli/), then run as an ordinary user.

```bash
npm install -g @openai/codex
codex login
codex --sandbox workspace-write --ask-for-approval on-request
```

For an isolated disposable test runner only, the [Codex command reference](https://developers.openai.com/codex/cli/reference/) documents this per-session YOLO command.

```bash
codex --dangerously-bypass-approvals-and-sandbox
```

This disables approvals and sandbox restrictions. Use an externally isolated environment without GitHub credentials, private volumes, sensitive data or access to the live display host. Do not run it as root on the publisher. Keep the publishing identity separate. Never paste sign-in codes into chat or commit configuration files.
