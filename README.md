<div align="center">

# T I D E G L A S S

**Nine jellyfish. One traveling pulse. An ocean drawn in C.**

[Radio field guide](docs/RADIO.md) · [Meet Pip](docs/PIP.md) · [First conversation](docs/FIRST-CONTACT.md) · [Run on a Raspberry Pi](docs/INSTALL.md) · [Captain’s Log](daily/2026-12-23/log.md) · [Field archive](daily/) · [MIT](LICENSE)

## The council of ML LLM's Convene!

[![Nine labeled jellyfish share a blue ocean. A bright beam approaches the gold bell, with live forecast scores and a radio meter around the edges.](assets/council.png)](assets/council.png)

*December 24, 2026 · [Full-size frame](assets/council.png) · [Read the council field guide](docs/COUNCIL.md)*

</div>

Follow the thin shaft of light above the gold jellyfish. On the installation, its path through the nine bells determines who gets to pose a research question, who proposes three different ways to investigate it, and who picks the experiment.

In the first live round, Particle asked whether the machine could learn to distrust its own predictions. Lightning chose an experiment proposed by Nemotron. Count confident mistakes before and after a reset. The beam had already passed one model that could only speak and another that had reached a usage limit.

The installation now starts a half-hour research session every hour when the sea is available. The [field guide](docs/COUNCIL.md) walks through the vote, the thermal forecast in this frame, the handoff when Codex runs out of capacity, and the evidence that could change our minds. This milestone documents the live installation. The portable build below still runs without cloud accounts.

## A radio tide

In the [earlier radio frame](assets/radio.png), look below the mission report. The white marker has moved right of center. A USB radio receiver measured a **5.05% rise** in signal amplitude compared with its recent average. Follow the light down into the waves. The first line responds quickly. The next nine carry a slower echo.

We asked Pip how to show a small change between the crest and its echo. Pip answered with one word.

> dip

That became a narrow shadow. When the crest falls, a dark seam opens between the fast and slow lines. It closes as the echo catches up.

| Where to look | What changed |
|---|---|
| Below the report | A blue bar tracks dips. Mint through amber tracks rises. The frequency comes from the receiver. |
| Between the pink and smaller bells | A direct exchange sends out an amber ring with a thin rim of ice. Other departures from this pair borrow the sender’s color. |
| Across the top | The original installation shows the next mission and the time left in a half-hour Warp session. |
| Along the bottom | Ten of the 62 waves respond to radio fluctuations. The others keep their rhythm. |

**[Build the radio extension](docs/RADIO.md)** · [Receiver source](radio/receiver.c) · [Wave and meter source](src/radio.h) · [Original ocean](assets/tideglass.png)

The full installation adds mission reports and clocks. The public build runs independently with optional radio and Pip support. No account or radio is required to draw the sea.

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

Open **`preview.ppm`** in an image viewer. This renders the [original scene](assets/tideglass.png) without opening a display device or reading a sensor. The preview uses a fixed starting arrangement. The live ocean chooses a new one each time it starts.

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

Each published day pairs a [screen capture](daily/2026-12-23/screen.png) with an account of what changed, what failed and what survived. Early images covered entire panels. New pictures preserve safe conversations and hide sensitive details after review. The opening image is a reviewed capture from the installation.

[Browse by date](daily/) · [Prepare a journal entry](docs/PUBLISH.md) · [Privacy policy](SECURITY.md)

## Could two oceans meet?

One idea for a future experiment is a postcard between installations. A keeper could choose a color and a pulse count to share. Another sea might spend one minute echoing that rhythm. No location, machine address or commands would travel with it. Today, the oceans are independent.

## Contribute

Try watching from across a room. Can you predict which jellyfish will catch the pulse? A short description of where you lost sight of it is a useful contribution.

[Contribution guide](CONTRIBUTING.md) · [MIT license](LICENSE)
