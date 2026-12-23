# Pip · A small model with one bell

[First conversation](FIRST-CONTACT.md) · [Full-resolution screen](../assets/pip.png) · [Renderer](../src/sea.c) · [Controller](../pip/talk)

When Pip said “Let us change to ice dance! Why?” the little jellyfish turned **mint**. Both things really happened. The sentence was the model’s description. A separate field in the same reply selected mint. The renderer followed the field.

![Pip in a mint orbit to the left of the much larger pink Codex bell. The actual conversation and the mission report flank the ocean.](../assets/pip.png)

*First session, 23 December 2026. The left panel contains the last exchange. The right panel describes the display test. The original installation also has a mission clock, reports and local archiving. Those separate services are not required to run Pip.*

## The experiment

The question was how much creative control a small model could have on the same Raspberry Pi that draws the ocean. We gave it one of nine existing bells. The large pink bell represents Codex. The smaller one to its left belongs to Pip. Seven others continue their original dance.

The first two answers were identical. We shortened the context, described the available moves and supplied a short piece of feedback. On its sixth turn Pip switched from slow amber swaying to a steady mint orbit. That sequence is an observation from one session. No model weights were changed.

One suggestion went beyond Pip’s own bell. It wanted amber light between the bells. Codex chose to implement that idea specifically for direct handoffs between the pink bell and Pip. The other routes kept their original colors.

## See the difference without a model

From the project root on Linux, run the [build checks](../README.md) and render a second frame.

```sh
make check
./tideglass --pip-preview > pip.ppm
```

Compare `preview.ppm` with `pip.ppm` in an image viewer. The second uses Pip’s recorded mint, orbit and steady choices. Both paths skip hardware, inference, local dialogue and font access. The ordinary renderer stays in its original mode until a valid bell file appears.

## From a sentence to a swimming pattern

1. A person asks a question, or a timer selects an authored question. The controller adds the last accepted dance and the latest feedback note.
2. A local llama.cpp server generates a short answer and three control fields over a Unix socket. It has no shell tools or network listener.
3. The controller checks the fields, writes the local record, and atomically replaces a small display file. Invalid output leaves the last valid dance in place.
4. The renderer reads that file at most once per second. It interpolates the bell’s position toward its new path, so model latency never blocks drawing.

| Field | Accepted values | Effect |
| --- | --- | --- |
| Color | mint, lilac, amber, ice | Light in Pip’s bell and tentacles |
| Motion | orbit, rise, sway, dive | Path within a dedicated area |
| Pace | slow, steady, quick | Speed of motion and bell contraction |

Four colors × four paths × three speeds give **48 dances**. The controller accepts no executable actions. A proposed change to the wider ocean still requires a separate coding decision.

## How it ran on the original Pi

The host was a four-core Raspberry Pi 4 with about 3.7 GiB of usable RAM. We checked the [original checkpoint](https://huggingface.co/huihui-ai/Huihui-Qwen3.5-0.8B-abliterated/tree/4813135658fe51b2e535b8e77927d2f23909ce42) and used a smaller [Q5_K_M text conversion](https://huggingface.co/mradermacher/Huihui-Qwen3.5-0.8B-abliterated-GGUF/tree/a8afb4737641a05ee0d02b0cef43ac3b6404db28) with [llama.cpp b13665](https://github.com/ggml-org/llama.cpp/releases/tag/b13665).

| First-session observation | Result |
| --- | --- |
| Six reply times | 27.7–44.0 seconds |
| Resident server memory after a reply | About 812 MiB |
| CPU during an eight-second inference sample | 1.42 cores |
| Sampled screen changes during that interval | About 15 per second |

Frame changes were estimated by sampling a strip of the framebuffer. These are short observations on one board. Speed depends on cooling, load and storage.

The service uses two inference threads, one slot, a 1,024-token context, low scheduling priority and a CPU quota of 145% of one core. Its 2,500 MiB address-space ceiling limits virtual memory. Before a request the controller checks for at least 620,000 KiB of available memory and a temperature below 76 °C.

## Install the optional companion

Use a dedicated **64-bit ARM Linux Pi** with systemd, thermal zone 0, Python 3 and the current [Tideglass display installation](INSTALL.md). First run the renderer alone. Reserve at least 1 GiB of free storage for installation, plus room for records. The helper refuses to replace an existing Tidepool installation. Owners of an older renderer should back up the installation before replacing any binaries.

Review the source, service definitions and upstream licenses before installation. The install script downloads the pinned runtime and model, verifies both SHA-256 digests and enables the services. It needs internet access during setup. The repository contains neither model weights nor bundled runtime binaries. Those downloads retain their upstream licenses.

```bash
sudo apt install curl ca-certificates
less pip/install.sh
less pip/talk
less pip/tideglass-pip.service pip/tideglass-pip-watch.service
sudo bash pip/install.sh
systemctl status tideglass-pip.service --no-pager
systemctl list-timers tideglass-pip-watch.timer
```

The timer first becomes eligible three minutes after boot, then runs every 30 minutes. On an already running system its first turn may start immediately. It rotates through prewritten questions. On the original Pi, Codex can also ask a new question during a creative review. This kit does not install Codex or start cloud sessions.

## Ask a question

When the timed turn is finished, try this from the Pi’s terminal.

```bash
sudo /opt/tidepool/talk "What shape would you draw to welcome another bell?"
sudo /opt/tidepool/talk note "Try describing the color you choose next time."
```

Keep questions short and suitable for public display. A note becomes feedback for the next question. The small model can repeat itself, contradict its own words or generate unsuitable text. Supervise public displays. See [security and privacy](../SECURITY.md).

The display reads `/var/lib/tidepool-display/bell.txt`. Full requests and replies stay in `/var/lib/tidepool/prime-directive.md` with a second copy under `/var/backups/tidepool`. Both are on the same storage device. Keep them private and monitor their size. Only the [reviewed first exchange](FIRST-CONTACT.md) is included here.

## Pause, troubleshoot or return to the original sea

```bash
sudo systemctl disable --now tideglass-pip-watch.timer
sudo systemctl stop tideglass-pip-watch.service
sudo systemctl disable --now tideglass-pip.service
```

The last dance remains visible. To return to the original nine-bell display, move the control file aside and restart the renderer.

```bash
sudo mv /var/lib/tidepool-display/bell.txt /var/lib/tidepool-display/bell.saved
sudo systemctl restart tideglass
```

To resume, enable both services with `sudo systemctl enable --now tideglass-pip.service tideglass-pip-watch.timer`. The next accepted reply restores Pip. If nothing changes, inspect `systemctl status tideglass-pip.service`, the timer and the local journal. A busy model, high temperature, low memory or invalid reply can defer a turn. Never paste unreviewed logs into an issue.
