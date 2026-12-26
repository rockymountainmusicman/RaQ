# RaQ by Umberfield Audio

RaQ is a rack of outboard equalizers in one VST3 plugin: twelve units, each with its own panel, knobs, lettering and
behaviour, and four slots to run them in, top to bottom.

The same engine (`Source/dsp/RaqEngine.h`) and face (`Source/RaqFace.h`) also run inside The Workshop, so a setting
sounds the same in both.

The names are Umberfield Audio originals. The units are modelled on the published behaviour of kinds of hardware EQ (bands,
frequencies, ranges and curve types), not measured from the hardware, and no manufacturer's names, logos or faceplates
are used.

![RaQ](docs/RaQ-presets-1.png)

## The units

| # | Unit | What it is | In the spirit of |
|---|------|------------|------------------|
| 1 | Marlow Inductor | 80 Hz HPF; low shelf/peak 35 to 220 Hz; proportional mid 200 Hz to 6 kHz with Hi Q; high shelf/peak 8k/16k; +/-15 dB | A British class A console EQ |
| 2 | Bluebell Tube | Low boost and atten together, high boost with bandwidth, high atten; tube colour | A 50s passive program EQ |
| 3 | Ivory Passive | The same layout, cleaner, with deeper cuts | A budget remake of the same |
| 4 | Snapline Dual 31 | Two channels of 31 bands, 6 or 12 dB, link | A two-channel third-octave graphic |
| 5 | Snapline Dual 15 | Two channels of 15 bands, 6 or 12 dB, link | A two-channel constant-Q graphic |
| 6 | Roadcase 31 | 31 bands, 6 or 12 dB | A live sound graphic |
| 7 | Ridgeline Step | Three bands of seven frequencies, stepped 2/4/6/9/12 dB, reciprocal, proportional Q; 50 Hz to 15 kHz filter | A US discrete console EQ |
| 8 | Skylark Air | Sub, 40, 160, 650, 2.5k and an air shelf from 2.5k to 40k | A transparent air-band EQ |
| 9 | Voltaic Four | Sweepable HPF, 90 Hz shelf, two proportional sweeps, sweepable high shelf | A modern class A EQ |
| 10 | Snapline Notch | Three parametric bands, each with a 70 dB notch | A clean parametric |
| 11 | Halden Desk | Four bands, 0.1 to 2 octaves, gentle shelves or bells | A British live console EQ |
| 12 | Atelier Colour | Three semi-parametric bands and a tube-colour switch | A discrete op-amp EQ |

## Using the rack

- Click a unit's name (or an empty slot) to choose what goes there. The arrows on the left move a unit up or down.
- Each unit exists once and keeps its settings when it leaves the rack. Picking one that is in another slot swaps the two.
- Drag a knob to turn it, double-click to reset. On a pair of knobs, the outer ring is frequency and the inner knob is gain.
- **IN** bypasses a unit, **DRIVE** adds its colour (0 is perfectly clean), **TRIM** sets its level.
- **RACKS** loads a starting rack.
- The **PRESETS** button on each unit's name plate has six presets for that unit, and **Reset this EQ**. A preset changes
  only its own unit. The menu that picks a unit also says which jobs it is best for.

## The monitor

- The white line is the whole rack's response and the coloured lines are the units, drawn from the running filters, with
  a dot at each band in use. The peak and dip of the whole rack are written at the top right. When the two channels of a
  dual graphic differ, a dashed line shows the whole rack for channel B.
- Behind them is the spectrum going in and coming out (**SPECTRUM** chooses). It runs three transform lengths at once:
  a long one below about 160 Hz, where two bass notes a semitone apart show as two peaks, and shorter ones above, where
  things move faster. The lows therefore settle over about a second. It is tilted 1.5 dB per octave about 1 kHz.
- Point at it to read the frequency, the note, every curve and both levels.
- The range button sets the scale: 6, 12, 18 or 30 dB.

## How the presets were chosen

`tests/CharacterSweep.cpp` runs a sweep and test tones through each of the twelve units, measures their harmonics, reach
and bell widths, then fits every unit to 40 common jobs (kick, lead vocal, de-mud, mix bus and so on) and scores how
close its curve and colour get. Each unit's six presets are jobs it scored well on, shared out so that the units do not
all do the same thing. The full tables are in `docs/CHARACTER.md`. It measures RaQ's own units, not the hardware, and the
job targets are written by hand, so treat the presets as starting points. To run it again:

```
cmake --build build --config Release --target CharacterSweep
CharacterSweep report.md presets.inc
```

## The sound

- The bands are fitted to their analogue curves at any sample rate, so a 16 kHz bell or a 40 kHz air shelf keeps its
  shape at 44.1 kHz. No oversampling, no latency. The engine test measures every band to within 1 dB up to 18 kHz (2 dB
  for the notch unit's skirts).
- The colour stages use the Umberfield anti-aliasing (`Adaa.h`).
- Switches cross-fade and rack changes dip for a few milliseconds, so nothing clicks.

## Build

You need CMake 3.22 or later and a C++20 compiler (Visual Studio 2022 on Windows). JUCE 8.0.12 is downloaded during
configure.

```
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --parallel
ctest --test-dir build -C Release --output-on-failure
```

The plugin is built to `build/RaQ_artefacts/Release/VST3/RaQ.vst3`. On Windows, copy it to
`C:\Program Files\Common Files\VST3\Umberfield Audio`, or run the installer.

## GitHub build and installer

`.github/workflows/build.yml` builds on Windows and Linux on every push and runs the tests. On Windows it also builds
`RaQ-<version>-Setup.exe` with Inno Setup (`installer/RaQ.iss`), which puts RaQ.vst3 into the shared VST3 folder.
Download it from the run's **RaQ-Setup** artifact.

The lettering is open fonts, see `FONTS-LICENSE.txt`.

## Installing (Windows, Mac and Linux)

Every push builds all three on GitHub. Open the run under **Actions** and download from its artifacts:

- **RaQ-Windows** (from *Build*): run `RaQ-Setup.exe`. The VST3 goes to `C:\Program Files\Common Files\VST3\Umberfield Audio`.
  A copy from before the Umberfield Audio folder is removed. The bare VST3 is in the download too.
- **RaQ-Mac** (from *Build Mac*): open `RaQ-Mac.pkg`, for Intel and Apple Silicon, macOS 11 or later. It installs the VST3, the Audio
  Unit (Logic, GarageBand). It is not signed with an Apple developer account, so the first time macOS
  blocks it: open *System Settings > Privacy & Security* and click *Open Anyway*.
- **RaQ-Linux** (from *Build*): unpack `RaQ-Linux.tar.gz` and run `./install.sh`. The VST3 goes to `~/.vst3/Umberfield Audio`.
  `./install.sh --uninstall` removes it. Built on Ubuntu 24.04 (needs glibc 2.39 or later).

## Bookends

The strip along the bottom puts the two amplifiers of Umberto's hand-built pedal around the whole plugin: a MOSFET booster with a
fixed 5k resistor in front and a Fetzer Valve JFET stage behind, with a volume knob ahead of the JFET. It is off by default and then a plain wire, so songs
saved before it sound the same. **Volume** at 0 dB is as loud as without Bookends; higher is louder and warmer. Switched on, the
two stages add about one sample of delay (0.02 ms), which is not reported to the host. Factory presets leave the strip as it is.
