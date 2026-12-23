# The radio tide

[See the live installation](../assets/radio.png) · [Back to Tideglass](../README.md)

A small USB receiver gives the ocean a second physical input. The Pi’s temperature sets the drift speed. The radio changes the light on the water. You can unplug the receiver and the creatures keep swimming.

## Read the instrument

| Display | Meaning |
|---|---|
| 99.500 MHz | The single center frequency read back from the tuner. The receiver stays on this broadcast frequency. |
| White mark | The moving end of the bar. The fixed center line is the recent average. |
| Blue to the left | Amplitude fell below that average. |
| Mint through amber to the right | Amplitude rose above it. |
| RMS CHANGE | Percentage change in root mean square amplitude. The bar stops at ±15%. The number can go farther. |
| IDLE | Meter readings stopped or became invalid. In a fresh standalone installation the panel stays hidden until the first timestamp arrives. |

The meter and the water work at different speeds. The [receiver](../radio/receiver.c) subtracts the average of each sample channel before measuring variation. Every two blocks it compares the amplitude with a moving reference. Every sixteen blocks it updates a slower measure for the [waves](../src/radio.h). A brief glint catches small changes. The crest moves before its echo. During a fall the difference darkens the middle of the band.

Gain, antenna position and interference all affect the reading. It cannot identify what caused a change. This is an uncalibrated visual instrument. The process reads samples in memory, discards them and replaces two small status files in the runtime directory. It never demodulates audio, records a broadcast or sends samples anywhere.

## Try it

Run `make check` on Linux to compile the receiver and replay synthetic readings without hardware. The checks cover a dip, a rise, missing and stale readings, invalid amplitude and the fading echo.

For live use, start with the [display installation](INSTALL.md) from this revision. The [Pip extension](PIP.md) is optional. The original receiver uses the Linux **rtl2832_sdr** driver with complex unsigned 8-bit samples. Check the device with the following command from the v4l-utils package.

```sh
v4l2-ctl -d /dev/swradio0 --all
```

Look for rtl2832_sdr, SDR Capture and CU08. If the device is missing or another program owns it, resolve that first. This version expects the first SDR device. It does not need a replacement USB driver.

On a fresh installation, run these commands from the project root after checking that the target files are unused.

```sh
make radio/receiver
sudo install -m 755 radio/receiver /opt/tideglass/radio
sudo install -m 644 radio/tideglass-radio.service /etc/systemd/system/
sudo systemctl daemon-reload
sudo systemctl enable --now tideglass-radio.service
sudo systemctl status tideglass-radio.service
```

Allow a few seconds for the tuner to settle. Look on the right for LIVE. If the panel stays hidden, check the service journal and confirm the renderer includes radio support. The first two numbers in `/run/tideglass-radio/meter` are a timestamp and the center frequency in hertz. The third is the change in hundredths of a percent. A quiet reception can still produce a moving bar.

To release the receiver and disable startup, run `sudo systemctl disable --now tideglass-radio.service`. The last wave response fades. To remove the extension, remove only the two files you installed above and run `sudo systemctl daemon-reload`.

## What a Warp session changed

On the original Pi, five-hour reviews aim for one substantial improvement. One randomly timed daily Warp and optional manual sessions make room for smaller experiments. Each half hour has six possible starts, five minutes apart. Work never overlaps within the session. These maintenance jobs, personal archives and operator panels are separate from the public installer.

The first radio experiment hit the bottom of its scale. The next tests separated a brief glint from the slower wave motion. Pip suggested a dip. That led to the dark seam, tested by replaying the same fall through both renderers. An installation attempt lost the executable mode. Restoring the working copy and preserving its permissions on retry brought the new version online.

In the [captured exchange](../assets/radio.png), Pip also suggested making quiet radio waves glow. A trial kept a faint light under a valid low signal and let it disappear on signal loss. That passed a replay and remains an experiment. The published waves use the verified live behavior.
