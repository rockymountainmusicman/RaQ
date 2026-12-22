# What the sweep found

Made by `tests/CharacterSweep.cpp` from RaQ's own units as they run, not from the hardware.

## Character

Harmonics are for DRIVE at 100% and a -12 dBFS sine. Reach is the most boost / cut at that frequency.

| Unit | 2nd / 3rd at 100 Hz | 2nd / 3rd at 1 kHz | Distortion 100 Hz / 1 kHz | Reach 50 Hz | 300 Hz | 1 kHz | 3 kHz | 12 kHz | Bell width, octaves |
|---|---|---|---|---|---|---|---|---|---|
| Marlow Inductor | -39 / -36 dB | -39 / -69 dB | 1.95% / 1.10% | +15 / -15 | +11 / -11 | +5 / -5 | +15 / -15 | +11 / -11 | 0.4 to 1.5 |
| Bluebell Tube | -30 / -58 dB | -30 / -58 dB | 3.14% / 3.15% | +13 / -17 | +13 / -17 | +10 / -17 | +15 / -15 | +15 / -13 | 0.7 to 3.2 |
| Ivory Passive | -30 / -58 dB | -30 / -58 dB | 3.14% / 3.15% | +12 / -24 | +11 / -24 | +8 / -24 | +11 / -21 | +11 / -14 | 0.6 to 2.8 |
| Snapline Dual 31 | -180 / -46 dB | -180 / -46 dB | 0.49% / 0.49% | +12 / -12 | +11 / -11 | +12 / -12 | +11 / -11 | +12 / -12 | 0.7 |
| Snapline Dual 15 | -180 / -46 dB | -180 / -46 dB | 0.49% / 0.49% | +9 / -9 | +10 / -10 | +12 / -12 | +10 / -10 | +10 / -10 | 1.3 |
| Roadcase 31 | -180 / -46 dB | -180 / -46 dB | 0.49% / 0.49% | +12 / -12 | +11 / -11 | +12 / -12 | +11 / -11 | +12 / -12 | 0.7 |
| Ridgeline Step | -44 / -42 dB | -44 / -42 dB | 1.04% / 1.04% | +12 / -12 | +12 / -12 | +7 / -7 | +12 / -12 | +12 / -12 | 0.8 to 1.8 |
| Skylark Air | -180 / -46 dB | -180 / -46 dB | 0.49% / 0.49% | +14 / -4 | +9 / -3 | +11 / -3 | +9 / -3 | +15 / -4 | 2.2 |
| Voltaic Four | -30 / -58 dB | -30 / -58 dB | 3.14% / 3.15% | +12 / -12 | +12 / -12 | +12 / -12 | +12 / -12 | +11 / -11 | 0.8 to 2.0 |
| Snapline Notch | -180 / -46 dB | -180 / -46 dB | 0.49% / 0.49% | +15 / -15 | +15 / -15 | +15 / -15 | +15 / -15 | +15 / -15 | 0.3 to 3.7 |
| Halden Desk | -39 / -36 dB | -39 / -69 dB | 1.95% / 1.10% | +15 / -15 | +15 / -15 | +15 / -15 | +15 / -15 | +15 / -15 | 0.1 to 2.0 |
| Atelier Colour | -30 / -58 dB | -30 / -58 dB | 3.14% / 3.15% | +14 / -14 | +14 / -14 | +14 / -14 | +14 / -14 | +14 / -14 | 1.5 |

## Fit

100 is a perfect match of curve and colour. The best unit for each job is in bold.

| Job | Marlow Inductor | Bluebell Tube | Ivory Passive | Snapline Dual 31 | Snapline Dual 15 | Roadcase 31 | Ridgeline Step | Skylark Air | Voltaic Four | Snapline Notch | Halden Desk | Atelier Colour |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| Kick, weight and click | 84 | 84 | 86 | 83 | 82 | 83 | 87 | 66 | 89 | 78 | 95 | **96** |
| Kick, deep and scooped | 91 | 92 | 92 | 84 | 82 | 84 | 92 | 80 | **96** | 84 | 95 | 95 |
| Snare, body and crack | 85 | 64 | 64 | 84 | 79 | 84 | 81 | 48 | 88 | 72 | **89** | 87 |
| Toms, less box | 85 | 83 | 83 | 91 | 90 | 91 | 91 | 75 | 87 | 89 | **95** | 94 |
| Overheads, clean air | 91 | 89 | 89 | **99** | 97 | **99** | 88 | 98 | 92 | 98 | 93 | 92 |
| Drum bus punch | 92 | 92 | 92 | 84 | 83 | 84 | 90 | 79 | **97** | 83 | 96 | 96 |
| Parallel drum dirt | 78 | 86 | 85 | 77 | 76 | 77 | 78 | 69 | **97** | 75 | 89 | 94 |
| Bass, round | 92 | 96 | 96 | 84 | 82 | 84 | 91 | 79 | **98** | 84 | 95 | 98 |
| Bass, growl and definition | 79 | 84 | 83 | 78 | 77 | 78 | 75 | 66 | **94** | 67 | 91 | 89 |
| Electric guitar bite | 88 | 75 | 75 | 84 | 81 | 84 | 88 | 50 | 91 | 80 | 91 | **94** |
| Heavy guitar, band-limited | 81 | 80 | 80 | 84 | 80 | 84 | 88 | 60 | **95** | 82 | 90 | 94 |
| Acoustic guitar sparkle | 84 | 73 | 73 | **98** | 94 | **98** | 82 | 68 | 85 | 94 | 87 | 86 |
| Acoustic guitar DI fix | 82 | 75 | 75 | **98** | 96 | **98** | 82 | 87 | 86 | 93 | 87 | 85 |
| Lead vocal, warm | 87 | 66 | 66 | 90 | 87 | 90 | 86 | 58 | 88 | 87 | **91** | 91 |
| Lead vocal, open and clear | 86 | 77 | 77 | **90** | 87 | **90** | 82 | 59 | 88 | 86 | 89 | 90 |
| Vocal air | 91 | 90 | 91 | 98 | 97 | 98 | 88 | **99** | 92 | 98 | 93 | 92 |
| Tube vocal, silky top | 94 | 96 | 96 | 84 | 84 | 84 | 92 | 84 | 98 | 84 | 96 | **98** |
| Vocal, less honk | 88 | 85 | 86 | 98 | 97 | 98 | 91 | 93 | 92 | **99** | 92 | 92 |
| Tame harsh top | 90 | 90 | 89 | **98** | 98 | **98** | 90 | 96 | 92 | 97 | 92 | 92 |
| Backing vocals, tucked in | 87 | 76 | 75 | 90 | 87 | 90 | 88 | 54 | 87 | 88 | 91 | **93** |
| Piano, less mud | 86 | 87 | 85 | 98 | **98** | 98 | 87 | 91 | 91 | 98 | 92 | 91 |
| Synth lead edge | 79 | 78 | 77 | 77 | 74 | 77 | 79 | 41 | 89 | 75 | 87 | **95** |
| Strings, warm and wide | 91 | 95 | 93 | 84 | 84 | 84 | 91 | 80 | **99** | 83 | 95 | 95 |
| Dark and vintage | 88 | 96 | 96 | 77 | 76 | 77 | 83 | 68 | **98** | 76 | 92 | 94 |
| Mix bus smile | 96 | 97 | 96 | 91 | 90 | 91 | 95 | 92 | 96 | 92 | **97** | 96 |
| Mastering polish | 92 | 92 | 92 | **98** | 98 | **98** | 90 | 98 | 92 | 98 | 93 | 92 |
| Desk glue | 96 | 98 | **98** | 84 | 84 | 84 | 94 | 85 | 98 | 85 | 97 | 98 |
| Low end trick | 93 | 92 | 93 | 91 | 90 | 91 | 93 | 90 | **96** | 92 | 96 | 94 |
| Sub lift | 92 | 93 | 92 | **99** | 96 | **99** | 89 | 98 | 93 | 98 | 93 | 93 |
| De-mud | 92 | 88 | 84 | 98 | 98 | 98 | 92 | 91 | 92 | **99** | 92 | 92 |
| Podcast voice | 82 | 66 | 66 | 90 | 87 | 90 | 82 | 56 | 86 | 82 | **90** | 86 |
| PA, warm start | 87 | 82 | 83 | 98 | **98** | 98 | 85 | 91 | 87 | 93 | 91 | 88 |
| Wedge, before feedback | 80 | 75 | 74 | **97** | 94 | **97** | 78 | 66 | 80 | 88 | 84 | 84 |
| Boxy room | 84 | 81 | 81 | **98** | 95 | **98** | 82 | 87 | 84 | 90 | 86 | 84 |
| Boomy hall | 83 | 83 | 83 | **97** | 96 | **97** | 81 | 90 | 84 | 90 | 88 | 84 |
| Quiet listening | 91 | 91 | 92 | **98** | 96 | **98** | 84 | 95 | 92 | 97 | 92 | 90 |
| Telephone | 58 | 46 | 53 | **97** | 97 | **97** | 71 | 9 | 74 | 94 | 86 | 81 |
| Mains hum, 60 Hz | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | **92** | 0 | 0 |
| Mains hum, 50 Hz | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | **92** | 0 | 0 |
| Feedback at 2.5 kHz | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | **99** | 51 | 0 |

## What each unit is best at

Its presets, best first: jobs it fits well (70 or more) and where it leads the average unit by the most. A job goes to
at most two units (then three), so units that measure alike get different work: the Roadcase and the Dual 31 are the same
filters, and the live jobs lean to the Roadcase.

- **Marlow Inductor**: Desk glue (96, average 92, misses by 0.1 dB); Snare, body and crack (85, average 77, misses by 0.9 dB); Mix bus smile (96, average 94, misses by 0.1 dB); Lead vocal, warm (87, average 82, misses by 0.8 dB); Low end trick (93, average 93, misses by 0.3 dB); Lead vocal, open and clear (86, average 84, misses by 0.8 dB)
- **Bluebell Tube**: Dark and vintage (96, average 85, misses by 0.3 dB); Bass, round (96, average 90, misses by 0.3 dB); Tube vocal, silky top (96, average 91, misses by 0.3 dB); Strings, warm and wide (95, average 90, misses by 0.4 dB); Mix bus smile (97, average 94, misses by 0.1 dB); Sub lift (93, average 95, misses by 0.1 dB)
- **Ivory Passive**: Dark and vintage (96, average 85, misses by 0.3 dB); Desk glue (98, average 92, misses by 0.1 dB); Bass, round (96, average 90, misses by 0.3 dB); Tube vocal, silky top (96, average 91, misses by 0.3 dB); Kick, deep and scooped (92, average 89, misses by 0.6 dB); Quiet listening (92, average 93, misses by 0.2 dB)
- **Snapline Dual 31**: Telephone (97, average 72, misses by 0.2 dB); Acoustic guitar sparkle (98, average 85, misses by 0.2 dB); Acoustic guitar DI fix (98, average 87, misses by 0.2 dB); Boxy room (98, average 88, misses by 0.2 dB); Boomy hall (97, average 88, misses by 0.2 dB); Piano, less mud (98, average 92, misses by 0.1 dB)
- **Snapline Dual 15**: Wedge, before feedback (94, average 83, misses by 0.4 dB); PA, warm start (98, average 90, misses by 0.1 dB); Acoustic guitar DI fix (96, average 87, misses by 0.3 dB); Acoustic guitar sparkle (94, average 85, misses by 0.4 dB); Piano, less mud (98, average 92, misses by 0.1 dB); De-mud (98, average 93, misses by 0.1 dB)
- **Roadcase 31**: Telephone (97, average 72, misses by 0.2 dB); Wedge, before feedback (97, average 83, misses by 0.2 dB); Boomy hall (97, average 88, misses by 0.2 dB); PA, warm start (98, average 90, misses by 0.2 dB); Boxy room (98, average 88, misses by 0.2 dB); Podcast voice (90, average 80, misses by 0.2 dB)
- **Ridgeline Step**: Electric guitar bite (88, average 82, misses by 0.7 dB); Kick, deep and scooped (92, average 89, misses by 0.4 dB); Heavy guitar, band-limited (88, average 83, misses by 0.7 dB); Toms, less box (91, average 88, misses by 0.5 dB); Backing vocals, tucked in (88, average 84, misses by 0.7 dB); Lead vocal, warm (86, average 82, misses by 0.9 dB)
- **Skylark Air**: Vocal air (99, average 94, misses by 0.1 dB); Sub lift (98, average 95, misses by 0.1 dB); Overheads, clean air (98, average 94, misses by 0.2 dB); Mastering polish (98, average 95, misses by 0.1 dB); Tame harsh top (96, average 94, misses by 0.3 dB); Quiet listening (95, average 93, misses by 0.4 dB)
- **Voltaic Four**: Parallel drum dirt (97, average 82, misses by 0.2 dB); Bass, growl and definition (94, average 80, misses by 0.4 dB); Heavy guitar, band-limited (95, average 83, misses by 0.4 dB); Strings, warm and wide (99, average 90, misses by 0.1 dB); Synth lead edge (89, average 77, misses by 0.8 dB); Low end trick (96, average 93, misses by 0.1 dB)
- **Snapline Notch**: Feedback at 2.5 kHz (99, average 13, misses by 0.1 dB); Mains hum, 50 Hz (92, average 8, misses by 0.5 dB); Mains hum, 60 Hz (92, average 8, misses by 0.5 dB); Vocal, less honk (99, average 93, misses by 0.1 dB); De-mud (99, average 93, misses by 0.1 dB); Vocal air (98, average 94, misses by 0.1 dB)
- **Halden Desk**: Kick, weight and click (95, average 84, misses by 0.2 dB); Bass, growl and definition (91, average 80, misses by 0.2 dB); Snare, body and crack (89, average 77, misses by 0.6 dB); Podcast voice (90, average 80, misses by 0.5 dB); Drum bus punch (96, average 89, misses by 0.1 dB); Toms, less box (95, average 88, misses by 0.2 dB)
- **Atelier Colour**: Synth lead edge (95, average 77, misses by 0.4 dB); Electric guitar bite (94, average 82, misses by 0.4 dB); Kick, weight and click (96, average 84, misses by 0.3 dB); Parallel drum dirt (94, average 82, misses by 0.4 dB); Drum bus punch (96, average 89, misses by 0.3 dB); Backing vocals, tucked in (93, average 84, misses by 0.4 dB)
