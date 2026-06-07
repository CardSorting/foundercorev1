# FOUNDERCORE — OpenAI Pilot (9:16)

Tech history museum terminal. **Arcade velocity**, editorial clarity, ~80 seconds at 1.0× tempo.

## Format

| Property | Value |
|----------|-------|
| Aspect ratio | **9:16 vertical** |
| Output | 1080×1920 |
| Virtual canvas | 270×480 (nearest-neighbor upscale) |
| Runtime | ~60–90s (default ~80s + transitions) |

## Build & Run

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
./build/airace_pilot
```

## Controls

| Key | Action |
|-----|--------|
| `0`–`8` | Jump to scene (0 = cold open) |
| `Space` | Toggle PNG export |
| `S` | Screenshot |
| `R` | Restart |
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

**Start with consequence, then rewind.**

| # | Scene | Duration | Question answered |
|---|-------|----------|-------------------|
| 0 | Cold Open — Panic | 5s | Why does this matter now? |
| 1 | 2015: AI Behind Walls | 9s | Why did OpenAI appear? |
| 2 | OpenAI Forms | 9s | Who started it? |
| 3 | The Original Mission | 8s | What problem were they solving? |
| 4 | Compute Becomes Gravity | 11s | Why did compute change everything? |
| 5 | Microsoft Alliance | 9s | Why did Microsoft matter? |
| 6 | ChatGPT Launch | 11s | Why was ChatGPT the rupture? |
| 7 | Industry Panic | 9s | Why did everyone panic? |
| 8 | The AI Race Begins | 9s | What new era began? |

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
src/systems/    PrimitiveIcon, AnimatedNode, AnimatedEdge, Timeline, Placard
src/scenes/     9 beat-driven scenes
```

### Systems

- **BeatTimeline** — `beat("founder_reveal", 2.0f)` triggers visual events
- **VisualEvent** — shockwaves, capital flow, alerts, camera push, timeline jump
- **StoryState** — `tensionLevel`, `adoptionLevel`, `capitalIntensity`, `computeIntensity`
- **TempoController** — global speed; export stays deterministic at 1.0×
- **CompositionGuard** — max 3 labels/scene, clustered spawns, spacing checks
- **TransitionEffect** — rewind smash, timeline whip, data wipe, node zoom, alert interrupt, terminal boot

Narration script and beat timings: `src/core/NarrationBeats.hpp`

Future episodes swap scene data (companies, founders, events) — keep the systems.
