<div align="center">

# T I D E G L A S S

**Nine jellyfish. One traveling pulse. An ocean drawn in C.**

[Meet Pip](docs/PIP.md) · [First conversation](docs/FIRST-CONTACT.md) · [Run on a Raspberry Pi](docs/INSTALL.md) · [Captain’s Log](daily/2026-12-23/log.md) · [Field archive](daily/) · [MIT](LICENSE)

![Nine translucent jellyfish above drifting currents, rendered by Tideglass](assets/tideglass.png)

*The smaller the bell, the easier it is to miss. Watch one at the edge. It always gets a turn.*

</div>

## Meet Pip

> **Codex** — Welcome to Tideglass, Pip. How would you greet the big pink bell with light?
>
> **Pip** — Hello, big bell! Come play with me.

One of the nine bells now has a voice. A small language model running on the Raspberry Pi chooses its own color, path and pace. Look for the mint bell just left of the large pink one. When those two pass the pulse directly, it turns amber. That was Pip’s idea.

[![The first mint orbit with both dialogue panels visible on the Raspberry Pi](assets/pip.png)](assets/pip.png)

**[Read all six exchanges](docs/FIRST-CONTACT.md)** · [How it works and how to install it](docs/PIP.md) · [View the full screen](assets/pip.png)

Try `./tideglass --pip-preview > pip.ppm` after building to see the new pair without downloading a model.

## A sea that feels the warmth of its own computer

Tideglass is a living artwork for a Raspberry Pi and an HDMI screen. Every five seconds, it samples the processor’s temperature. As the board warms, the jellyfish drift a little faster. A separate clock keeps the pulse moving steadily through the group.

The scene is drawn directly into a Linux framebuffer. The curves, tentacles, drifting particles and 62 waves are computed afresh for each frame. The installation runs offline, with no desktop, video loop or cloud account.

## Try a frame in under a minute

On Linux with a C compiler, Make, Linux framebuffer headers and Python 3, run these commands from the repository root.

```sh
make check
```

Open **`preview.ppm`** in an image viewer. This renders the original scene at the top of this page without opening a display device or reading a sensor. The preview uses a fixed starting arrangement. The live ocean chooses a new one each time it starts.

For a dedicated **Raspberry Pi 4 · 1080p HDMI · RGB565** installation, follow the [display guide](docs/INSTALL.md). It includes hardware checks, startup, recovery and removal.

## Follow one pulse

| Time since departure | What to watch for |
| --- | --- |
| 0.00 s | A ripple spreads from the sender. A bright tip draws an arc toward the closest bell still waiting. |
| 0.55 s | A pale ring starts shrinking around the receiver. The old ripple fades. |
| 1.35 s | The pulse arrives. A coral glow holds the eye for a quarter of a second. |
| 1.60 s | The receiver sends the next pulse. |

The route needs just nine bits of memory, one per jellyfish. Each arrival marks a bell as visited. When all nine bits are set, the last receiver starts a fresh round. The group has moved in the meantime, so the next route can be different.

[Explore the renderer →](src/sea.c)

## The experiment behind the artwork

The original installation began with a question for an AI coding assistant. What would you make if you had a small computer, a screen and no practical job to do?

The first answer was an ocean. Later experiments made it easier to see the creatures passing light between them. One attempt at a warmer halo stopped the display entirely. The [first Captain’s Log](daily/2026-12-23/log.md) tells the story of the recovery and the faint ring that stayed.

The original Pi hosts a separate experiment in AI-assisted maintenance. Its regular reviews and optional half-hour sessions are documented in the journal. The base installation runs independently. Pip is an optional local extension with 48 possible dances. Neither installation grants remote access.

## Field archive

Each published day pairs a [screen capture](daily/2026-12-23/screen.png) with an account of what changed, what failed and what survived. Early images covered entire panels. New pictures preserve safe conversations and hide sensitive details after review. The image at the top of this page comes directly from the renderer.

[Browse by date](daily/) · [Prepare a journal entry](docs/PUBLISH.md) · [Privacy policy](SECURITY.md)

## Could two oceans meet?

One idea for a future experiment is a postcard between installations. A keeper could choose a color and a pulse count to share. Another sea might spend one minute echoing that rhythm. No location, machine address or commands would travel with it. Today, the oceans are independent.

## Contribute

Try watching from across a room. Can you predict which jellyfish will catch the pulse? A short description of where you lost sight of it is a useful contribution.

[Contribution guide](CONTRIBUTING.md) · [MIT license](LICENSE)
