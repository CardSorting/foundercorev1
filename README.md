# FOUNDERCORE — OpenAI Pilot (9:16)

Tech history museum terminal. **Arcade velocity**, editorial clarity, ~84 seconds at 1.0× tempo.

## Format

| Property | Value |
|----------|-------|
| Aspect ratio | **9:16 vertical** |
| Output | 1080×1920 |
| Virtual canvas | 270×480 (nearest-neighbor upscale) |
| Runtime | ~60–90s (default ~84s + transitions) |

## Build & Run

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
./build/airace_pilot
```

## Controls

| Key | Action |
|-----|--------|
| `0`–`9` | Jump to scene (0 = cold open) |
| `Space` | Toggle PNG export |
| `S` | Screenshot |
| `R` | Restart |
| `P` | Pause (reveals micro detail layer) |
| `+` / `-` | Tempo up/down |
| `←` / `→` | Prev / next scene |

## Tempo

```bash
./build/airace_pilot --tempo 1.0      # export / preview (deterministic)
./build/airace_pilot --rapid          # 2.0× prototype
./build/airace_pilot --no-loop        # stop after finale
```

## Export (Shorts / Reels)

```bash
./build/airace_pilot --export --export-dir export/frames --export-fps 30
./build/airace_pilot --tiktok --subtitles
./build/airace_pilot --shorts --subtitles
./build/airace_pilot --reels --subtitles

ffmpeg -framerate 30 -i export/frames/frame_%06d.png \
  -c:v libx264 -pix_fmt yuv420p -crf 18 openai_pilot_916.mp4
```

All export profiles render 1080×1920 from the 270×480 virtual canvas with point
filtering. `--subtitles` places narration cues in the caption-safe context zone.

## Story Structure

**Start with consequence, then rewind into historical systems.**

| # | Scene | Duration | Question answered |
|---|-------|----------|-------------------|
| 0 | Cold Open — Panic | 5s | Why does this matter now? |
| 1 | Rewind | 4s | Why is this historical? |
| 2 | 2015: AI Behind Walls | 9s | Why did OpenAI appear? |
| 3 | OpenAI Forms | 9s | Who started it? |
| 4 | The Original Mission | 8s | What problem were they solving? |
| 5 | Compute Becomes Gravity | 11s | Why did compute change everything? |
| 6 | Microsoft Alliance | 9s | Why did Microsoft matter? |
| 7 | ChatGPT Launch | 11s | Why was ChatGPT the rupture? |
| 8 | Industry Panic | 9s | Why did everyone panic? |
| 9 | The AI Race Begins | 9s | What new era began? |

## Civilization OS Pass

The renderer now treats every frame as a vertical-first information system:

- **0–14% editorial strike zone**: year, narrative headline, emotional statement
- **14–74% historical action field**: dominant nodes, towers, shockwaves, pipelines, maps
- **74–90% systems context field**: metadata, state gauges, timeline, terminal labels
- **90–100% platform-safe band**: no critical story objects

The shared `CivilizationOS` layer provides editorial headers, payoff ticks,
state gauges, rewind spines, impact flashes, signal rain, and center reticles.
Scenes compose through that layer instead of drawing independent chrome.

## Divine Pixel Pass

The sprite layer favors authored editorial silhouettes over plain primitives:

- **Identity-aware institutional towers** — Google (colorful data routing), Microsoft
  (modular cloud architecture), Meta (social-node lattice), Amazon (warehouse bands),
  NVIDIA (GPU rack megastructure with green energy veins), OpenAI (research node → nexus)
- **OpenAI evolution phases** — Research → Compute → ChatGPT → Nexus via `drawOpenAINode`
- **Symbolic founder bust icons** — posture variants per founder, constellation labels
- **Industrial GPU racks** — server blades, heat shimmer, sync waves, cable systems, LEDs
- **Sacred ChatGPT terminal** — terminal-white interface, token streams, phosphor glow
- **Editorial dithering** — gradient dither, atmospheric glow, edge highlights, pixel bloom
- **MachineLife layer** — continuous packet traffic, scanline drift, diagnostic flicker,
  infrastructure breath; full micro detail when paused (`P`)
- **CRT phosphor overlay** — modulated scanlines, drift beam, platform-safe vignette

Press `P` during playback to pause the timeline while machine-life systems keep the frame awake.

## Visual Language

Frames are composed as top headline, center visual object, and bottom context.
The center vertical band carries the dominant motion so the story reads on a
phone in under one second.

| Symbol | Meaning |
|--------|---------|
| Blue node | Research |
| Gold line | Capital / money |
| Violet pipe | Cloud partnership |
| Red pulse | Panic / alert |
| White shockwave | Public adoption |
| Green grid / signal | Infrastructure |

## Architecture

```
src/core/       BeatTimeline, VisualEvent, StoryState, TempoController,
                CompositionGuard, TransitionEffect, SceneDirector
src/render/     PixelCanvas (270×480), Palette, CameraRig, CRTOverlay
src/systems/    PrimitiveIcon, AnimatedNode, AnimatedEdge, Timeline, Placard,
                CivilizationOS, MachineLife
src/scenes/     10 beat-driven scenes
```

### Systems

- **BeatTimeline** — `beat("founder_reveal", 2.0f)` triggers visual events
- **VisualEvent** — shockwaves, capital flow, alerts, camera push, timeline jump
- **StoryState** — `tensionLevel`, `adoptionLevel`, `capitalIntensity`, `computeIntensity`
- **TempoController** — global speed; export stays deterministic at 1.0×
- **CompositionGuard** — max 3 labels/scene, clustered spawns, spacing checks
- **TransitionEffect** — rewind smash, timeline whip, data wipe, node zoom, alert interrupt, terminal boot
- **CivilizationOS** — vertical editorial frame, payoff meter, context footer,
  signal texture, rewind spine, impact flashes
- **MachineLife** — ambient packet traffic, scanline drift, LED rhythm, diagnostic
  hex codes; intensifies on pause
- **PrimitiveIcon** — authored pixel sprites for institutions, terminals,
  founders, GPU racks, OpenAI evolution phases, dither, and pixel bloom

Narration script and beat timings: `src/core/NarrationBeats.hpp`

Future episodes swap scene data (companies, founders, events) — keep the systems.
