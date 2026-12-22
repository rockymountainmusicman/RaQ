// The virtual sweep behind RaQ's unit presets. Not a pass/fail test: it measures the twelve units as they run, matches
// each one against a list of mixing jobs, and writes what it found.
//   CharacterSweep <report.md> <presets.inc>
//
// 1. Character: sines through the running unit give its harmonics (DRIVE at 100%, -12 dBFS); its curves give the reach at
//    each part of the spectrum and the narrowest and widest bell.
// 2. Jobs: each job is a target curve plus how much colour it wants. For every unit the controls are searched for the
//    closest curve, then rounded to settings a person would dial, and DRIVE is set from the measured harmonics.
// 3. Fit: 100 less 14 per dB (RMS) the curve misses by, less up to 25 for the wrong colour. A unit's presets are the jobs it does
//    well where it also beats the other units by the most, so a graphic doesn't win everything just for having 31 bands.
#include "dsp/RaqEngine.h"
#include <cstdio>
#include <map>
#include <mutex>
#include <thread>
using namespace raq;

enum class Want { clean, touch, warm, hot };
struct Job { const char* name; std::vector<std::pair<double, double>> curve; Want colour; double notchHz = 0; };
static const std::vector<Job>& jobs()
{
    // (Hz, dB) points, joined by straight lines on a log scale; -12 and below just means "out of the way"
    static const std::vector<Job> j {
        { "Kick, weight and click",   { { 30, 2 }, { 60, 5 }, { 120, 1 }, { 350, -5 }, { 900, -1 }, { 3500, 3.5 }, { 7000, 2 }, { 16000, 0 } }, Want::warm },
        { "Kick, deep and scooped",   { { 25, 4 }, { 50, 4.5 }, { 100, 1.5 }, { 200, -2 }, { 400, -3 }, { 900, -1.5 }, { 2500, 0 }, { 16000, 0 } }, Want::warm },
        { "Snare, body and crack",    { { 40, -12 }, { 80, -3 }, { 200, 3.5 }, { 500, -1 }, { 1500, 1 }, { 5000, 4.5 }, { 10000, 2 }, { 18000, 0.5 } }, Want::warm },
        { "Toms, less box",           { { 50, 1 }, { 100, 3.5 }, { 200, 0 }, { 420, -5 }, { 900, -1 }, { 4500, 3.5 }, { 12000, 1 } }, Want::touch },
        { "Overheads, clean air",     { { 40, 0 }, { 100, -1 }, { 170, -2 }, { 500, -1.8 }, { 1500, -0.3 }, { 5000, 1 }, { 12000, 3 }, { 20000, 4.5 } }, Want::clean },
        { "Drum bus punch",           { { 30, 1 }, { 60, 2 }, { 100, 1.5 }, { 350, -2 }, { 1000, 0 }, { 5000, 1.5 }, { 10000, 2.5 }, { 18000, 3 } }, Want::warm },
        { "Parallel drum dirt",       { { 40, 2 }, { 90, 5 }, { 200, 1 }, { 500, -4 }, { 1500, 0 }, { 5000, 3 }, { 10000, 4 }, { 18000, 4 } }, Want::hot },
        { "Bass, round",              { { 40, 4 }, { 80, 4 }, { 160, 2 }, { 400, 0 }, { 2000, -1 }, { 5000, -3 }, { 12000, -5 } }, Want::warm },
        { "Bass, growl and definition",{ { 40, 1 }, { 80, 2 }, { 250, -3 }, { 500, 0.5 }, { 900, 3.5 }, { 2000, 1 }, { 6000, 0 } }, Want::hot },
        { "Electric guitar bite",     { { 40, -12 }, { 80, -3 }, { 160, -1 }, { 800, 0 }, { 1500, 2 }, { 3000, 4 }, { 6000, 1 }, { 12000, 0 } }, Want::warm },
        { "Heavy guitar, band-limited",{ { 30, -9 }, { 60, -2 }, { 200, 0 }, { 800, 0.5 }, { 1600, 3 }, { 4000, 1.5 }, { 8000, 0 }, { 14000, -3 }, { 18000, -6 } }, Want::warm },
        { "Acoustic guitar sparkle",  { { 40, -12 }, { 80, -3 }, { 200, -3 }, { 500, -1 }, { 2000, 0 }, { 6000, 1.5 }, { 12000, 3 }, { 18000, 3.5 } }, Want::clean },
        { "Acoustic guitar DI fix",   { { 40, -4 }, { 100, 0 }, { 160, 1 }, { 400, -2 }, { 800, -1 }, { 1600, -3 }, { 2600, -4 }, { 5000, -0.5 }, { 8000, 2 }, { 14000, 3 } }, Want::clean },
        { "Lead vocal, warm",         { { 40, -12 }, { 80, -3 }, { 220, 2 }, { 600, 0 }, { 3000, 2.5 }, { 8000, 2 }, { 16000, 2.5 } }, Want::touch },
        { "Lead vocal, open and clear",{ { 45, -12 }, { 90, -3 }, { 300, -3 }, { 800, 0 }, { 3200, 2 }, { 8000, 2.5 }, { 16000, 4 } }, Want::touch },
        { "Vocal air",                { { 40, 0 }, { 160, -1 }, { 600, 0 }, { 2500, 0.3 }, { 5000, 1.2 }, { 10000, 3 }, { 20000, 5.5 } }, Want::clean },
        { "Tube vocal, silky top",    { { 40, 0 }, { 150, 1 }, { 500, 0.3 }, { 2000, 0.8 }, { 5000, 2.5 }, { 11000, 4 }, { 18000, 3 } }, Want::warm },
        { "Vocal, less honk",         { { 40, 0 }, { 300, -0.5 }, { 550, -2.5 }, { 850, -5 }, { 1300, -2.5 }, { 2500, -0.3 }, { 10000, 0 } }, Want::clean },
        { "Tame harsh top",           { { 40, 0 }, { 1200, -0.5 }, { 2200, -2 }, { 3300, -3.5 }, { 5000, -2.5 }, { 8000, -2 }, { 16000, -1.5 } }, Want::clean },
        { "Backing vocals, tucked in",{ { 50, -12 }, { 110, -3 }, { 220, -1 }, { 1000, 0 }, { 3000, -3 }, { 7000, 0 }, { 14000, 2 } }, Want::touch },
        { "Piano, less mud",          { { 40, 0.5 }, { 120, 0 }, { 260, -3.5 }, { 600, -1 }, { 2800, 1.5 }, { 8000, 1.5 }, { 16000, 2 } }, Want::clean },
        { "Synth lead edge",          { { 50, -12 }, { 120, -3 }, { 300, 0 }, { 1200, 2 }, { 2300, 4 }, { 5000, 3 }, { 10000, 3 }, { 18000, 3 } }, Want::hot },
        { "Strings, warm and wide",   { { 40, 1 }, { 180, 2 }, { 500, 0.5 }, { 2500, -2 }, { 6000, 0 }, { 14000, 2 } }, Want::warm },
        { "Dark and vintage",         { { 40, 1 }, { 100, 2 }, { 300, 1 }, { 1000, 0 }, { 3000, -1.5 }, { 6000, -3.5 }, { 12000, -6 }, { 18000, -7.5 } }, Want::hot },
        { "Mix bus smile",            { { 30, 2 }, { 60, 1.6 }, { 150, 0.7 }, { 600, 0 }, { 3000, 0.4 }, { 8000, 1.4 }, { 18000, 2.2 } }, Want::touch },
        { "Mastering polish",         { { 25, 0.8 }, { 60, 0.5 }, { 300, 0 }, { 700, -0.5 }, { 2500, 0 }, { 8000, 0.8 }, { 20000, 2 } }, Want::clean },
        { "Desk glue",                { { 40, 1.5 }, { 100, 0.9 }, { 300, 0.2 }, { 1000, 0 }, { 4000, 0.6 }, { 10000, 1.3 }, { 18000, 1.7 } }, Want::warm },
        { "Low end trick",            { { 20, 3.5 }, { 40, 3 }, { 80, 0.8 }, { 180, -1.8 }, { 400, -2 }, { 1000, -0.7 }, { 3000, 0 }, { 16000, 0 } }, Want::touch },
        { "Sub lift",                 { { 20, 5 }, { 35, 4 }, { 60, 2 }, { 120, 0.3 }, { 300, 0 }, { 16000, 0 } }, Want::clean },
        { "De-mud",                   { { 60, 0 }, { 130, -1 }, { 200, -3 }, { 280, -4 }, { 400, -3 }, { 700, -0.7 }, { 1500, 0 } }, Want::clean },
        { "Podcast voice",            { { 40, -12 }, { 80, -3 }, { 130, 2 }, { 300, -2.5 }, { 700, -1 }, { 3000, 3 }, { 7000, 0 }, { 14000, 0.5 } }, Want::touch },
        { "PA, warm start",           { { 25, 0 }, { 40, 2 }, { 63, 3 }, { 100, 2 }, { 250, -1.5 }, { 500, -0.5 }, { 1000, 0 }, { 2500, -2 }, { 4000, -2 }, { 8000, 0 }, { 14000, 1 } }, Want::clean },
        { "Wedge, before feedback",   { { 40, -12 }, { 100, -4 }, { 200, -2 }, { 315, -3.5 }, { 630, 0 }, { 1600, 1 }, { 2500, -2.5 }, { 4000, 0 }, { 6300, -2.5 }, { 10000, 0 }, { 16000, -3 } }, Want::clean },
        { "Boxy room",                { { 40, -2 }, { 63, 1 }, { 100, -3 }, { 160, 0 }, { 315, -4.5 }, { 500, -1 }, { 1000, 0 }, { 3000, -1 }, { 10000, 1 } }, Want::clean },
        { "Boomy hall",               { { 40, -5 }, { 63, -1 }, { 100, -5 }, { 160, -4 }, { 250, -1 }, { 400, -2 }, { 1000, 0 }, { 2500, 1 }, { 8000, 0.5 } }, Want::clean },
        { "Quiet listening",          { { 25, 6 }, { 50, 4.5 }, { 100, 3 }, { 200, 1 }, { 500, 0 }, { 3000, 0 }, { 5000, 1 }, { 8000, 2.5 }, { 14000, 4 } }, Want::clean },
        { "Telephone",                { { 100, -14 }, { 250, -8 }, { 400, 0 }, { 800, 4 }, { 1600, 5 }, { 2500, 3 }, { 4000, -6 }, { 8000, -14 } }, Want::clean },
        { "Mains hum, 60 Hz",         {}, Want::clean, 60 }, { "Mains hum, 50 Hz", {}, Want::clean, 50 }, { "Feedback at 2.5 kHz", {}, Want::clean, 2500 },
    };
    return j;
}
struct Grid { std::vector<double> hz, want, weight; };
static Grid gridOf (const Job& j)
{
    Grid g;
    if (j.notchHz > 0)
    {
        for (double o : { -4.0, -3.0, -2.0, -1.0, -0.5, -0.3, 0.0, 0.3, 0.5, 1.0, 2.0, 3.0 }) { const double f = j.notchHz * std::pow (2.0, o); if (f < 20 || f > 18000) continue; g.hz.push_back (f); g.want.push_back (o == 0 ? -40 : 0); g.weight.push_back (1); }
        return g;
    }
    for (int i = 0; i < 48; ++i)
    {
        const double f = 20 * std::pow (18000.0 / 20, i / 47.0); double v = j.curve.front().second;
        for (size_t k = 0; k + 1 < j.curve.size(); ++k) { const auto [f0, d0] = j.curve[k]; const auto [f1, d1] = j.curve[k + 1]; if (f >= f0) v = f >= f1 ? d1 : d0 + (d1 - d0) * std::log (f / f0) / std::log (f1 / f0); }
        g.hz.push_back (f); g.want.push_back (v); g.weight.push_back (1);
    }
    return g;
}
using Vals = std::array<float, 80>;
static Vals defaultsOf (int u) { Vals v {}; for (int i = 0; i < table().count (u); ++i) v[(size_t) i] = table().c[(size_t) param (u, i)].def; return v; }
static const Control& ctl (int u, int i) { return table().c[(size_t) param (u, i)]; }
static double curveAt (int u, const Vals& v, double hz)
{
    Protos p; const int n = bands (u, v.data(), 0, p); double m = 1;
    for (int i = 0; i < n; ++i) if (p[(size_t) i].hz > 0) m *= protoMag2 (p[(size_t) i], hz);
    return 10 * std::log10 (std::max (m, 1e-12));
}
static double miss (int u, const Vals& v, const Grid& g)
{
    Protos p; const int n = bands (u, v.data(), 0, p); double e = 0, w = 0;
    for (size_t k = 0; k < g.hz.size(); ++k)
    {
        double m = 1; for (int i = 0; i < n; ++i) if (p[(size_t) i].hz > 0) m *= protoMag2 (p[(size_t) i], g.hz[k]);
        const double floor = g.want[k] < -20 ? -40 : -14, d = std::max (floor, 10 * std::log10 (std::max (m, 1e-12))) - std::max (floor, g.want[k]);
        e += d * d * g.weight[k]; w += g.weight[k];
    }
    return std::sqrt (e / w);
}
static bool isGraphic (int u) { return u == uSnapDual31 || u == uSnapDual15 || u == uRoadcase; }
static float tidy (const Control& c, float x)
{
    if (c.kind == Kind::step || c.kind == Kind::toggle) return std::round (x);
    if (c.unit == "Hz") { const double m = std::pow (10.0, std::floor (std::log10 (x)) - 1); return std::clamp ((float) (std::round (x / m) * m), c.lo, c.hi); }
    const float q = c.unit == "oct" || c.unit == "Q" ? 0.1f : 0.5f; return std::clamp (std::round (x / q) * q, c.lo, c.hi);
}
// the closest settings on unit u: a coordinate search from several starts
static std::pair<Vals, double> search (int u, const Grid& g)
{
    unsigned seed = (unsigned) u * 77 + 5; auto rnd = [&seed] { seed = seed * 1664525u + 1013904223u; return (seed >> 8) / 16777216.0; };
    const int n = table().count (u); Vals best = defaultsOf (u); double bestE = miss (u, best, g);
    // a small cost for effort, so bands don't fight each other, and for ragged faders
    auto effort = [&] (const Vals& v)
    {
        double a = 0, rough = 0; const int nb = u == uSnapDual15 ? 15 : 31, f0 = cOwn + (u == uRoadcase ? 2 : 3);
        for (int i = cOwn; i < n; ++i) if (const auto& c = ctl (u, i); c.kind != Kind::fader && (c.unit == "dB" || (c.unit.empty() && c.kind == Kind::knob && c.def == 0))) a += std::abs (v[(size_t) i]);
        if (! isGraphic (u)) return 0.02 * a;
        for (int i = f0; i < f0 + nb; ++i) { a += std::abs (v[(size_t) i]); if (i > f0) { const double d = v[(size_t) i] - v[(size_t) i - 1]; rough += d * d; } }
        return 0.0015 * a + 0.0012 * rough;
    };
    for (int start = 0; start < (isGraphic (u) ? 4 : 14); ++start)
    {
        Vals v = defaultsOf (u);
        if (isGraphic (u)) { v[cOwn + 1] = (float) (start & 1); v[cOwn] = 0; }
        else if (start > 0) for (int i = cOwn; i < n; ++i) { const auto& c = ctl (u, i); const double x = rnd(); if (c.log) v[(size_t) i] = (float) (c.lo * std::pow (c.hi / c.lo, x)); else if (c.kind == Kind::step) v[(size_t) i] = (float) std::floor (x * (c.hi + 0.999)); else if (c.kind == Kind::toggle) v[(size_t) i] = x > 0.5; }
        double e = miss (u, v, g) + effort (v);
        for (double size = 0.25; size > 0.004; size *= 0.6) for (int pass = 0; pass < 2; ++pass)
            for (int i = cOwn; i < n; ++i)
            {
                const auto& c = ctl (u, i); if (isGraphic (u) && c.kind == Kind::toggle) continue;
                if (ctl (u, i).kind == Kind::fader && i >= n - (u == uSnapDual31 ? 31 : u == uSnapDual15 ? 15 : 0)) continue;    // B follows A
                auto trial = [&] (float x) { Vals t = v; t[(size_t) i] = std::clamp (x, c.lo, c.hi); const double k = miss (u, t, g) + effort (t); if (k < e - 1e-7) { e = k; v = t; return true; } return false; };
                if (c.kind == Kind::step || c.kind == Kind::toggle) for (int k = 0; k <= (int) c.hi; ++k) trial ((float) k);
                else for (int s : { 1, -1 }) while (trial (c.log ? (float) (v[(size_t) i] * std::pow (c.hi / c.lo, s * size)) : v[(size_t) i] + (float) (s * size * (c.hi - c.lo)))) {}
            }
        // to settings a person would dial, one more look around from there, then drop whatever makes no difference
        const int last = u == uSnapDual31 ? n - 31 : u == uSnapDual15 ? n - 15 : n;
        for (int i = cOwn; i < n; ++i) v[(size_t) i] = tidy (ctl (u, i), v[(size_t) i]);
        auto cost = [&] (const Vals& t) { return miss (u, t, g) + effort (t); };
        for (int pass = 0; pass < 6; ++pass) for (int i = cOwn; i < last; ++i)
        {
            const auto& c = ctl (u, i); if (c.kind == Kind::toggle) continue;
            const double q = c.kind == Kind::step ? 1 : c.unit == "Hz" ? std::pow (10.0, std::floor (std::log10 (v[(size_t) i])) - 1) : c.unit == "oct" || c.unit == "Q" ? 0.1 : 0.5;
            for (double s : { q, -q }) { Vals t = v; t[(size_t) i] = tidy (c, std::clamp ((float) (v[(size_t) i] + s), c.lo, c.hi)); if (cost (t) < cost (v) - 1e-7) v = t; }
        }
        for (int pass = 0; pass < 2; ++pass) for (int i = cOwn; i < last; ++i) { Vals t = v; t[(size_t) i] = ctl (u, i).def; if (cost (t) < cost (v) + 0.01) v = t; }
        if (const double k = cost (v); k < bestE) { bestE = k; best = v; }
    }
    return { best, miss (u, best, g) };
}

struct Colouring { double h2 = -140, h3 = -140, thd = 0; };
static Colouring harmonics (int u, double hz, double amp, float drive)
{
    Processor p; p.set (pSlot1, (float) u + 1); for (int s = 1; s < kSlots; ++s) p.set (pSlot1 + s, 0);
    p.set (param (u, cDrive), drive); if (u == uAtelier) p.set (findParam ("atelier_col"), 1);
    p.prepare (48000); const int n = 48000; std::vector<float> l ((size_t) n), r;
    for (int i = 0; i < n; ++i) l[(size_t) i] = (float) (amp * std::sin (2 * kPi * hz * i / 48000));
    r = l; p.process (l.data(), r.data(), n);
    auto level = [&] (double f) { double a = 0, b = 0; for (int i = n / 2; i < n; ++i) { a += l[(size_t) i] * std::cos (2 * kPi * f * i / 48000); b += l[(size_t) i] * std::sin (2 * kPi * f * i / 48000); } return 4 * std::hypot (a, b) / n; };
    const double f1 = level (hz), a2 = level (2 * hz), a3 = level (3 * hz), a4 = level (4 * hz), a5 = level (5 * hz);
    return { gainToDb (a2 / f1), gainToDb (a3 / f1), 100 * std::sqrt (a2 * a2 + a3 * a3 + a4 * a4 + a5 * a5) / f1 };
}

static const char* const codeName[kUnits] = { "uMarlow", "uBluebell", "uIvory", "uSnapDual31", "uSnapDual15", "uRoadcase", "uRidgeline", "uSkylark", "uVoltaic", "uSnapParam", "uHalden", "uAtelier" };

int main (int argc, char** argv)
{
    std::FILE* rep = argc > 1 ? std::fopen (argv[1], "w") : stdout; std::FILE* inc = argc > 2 ? std::fopen (argv[2], "w") : nullptr;
    std::fprintf (rep, "# What the sweep found\n\nMade by `tests/CharacterSweep.cpp` from RaQ's own units as they run, not from the hardware.\n\n## Character\n\n");
    std::fprintf (rep, "Harmonics are for DRIVE at 100%% and a -12 dBFS sine. Reach is the most boost / cut at that frequency.\n\n| Unit | 2nd / 3rd at 100 Hz | 2nd / 3rd at 1 kHz | Distortion 100 Hz / 1 kHz | Reach 50 Hz | 300 Hz | 1 kHz | 3 kHz | 12 kHz | Bell width, octaves |\n|---|---|---|---|---|---|---|---|---|---|\n");
    std::array<double, kUnits> thd {};
    for (int u = 0; u < kUnits; ++u)
    {
        const auto a = harmonics (u, 100, 0.25, 100), b = harmonics (u, 1000, 0.25, 100); thd[(size_t) u] = 0.5 * (a.thd + b.thd);
        std::fprintf (rep, "| %s | %.0f / %.0f dB | %.0f / %.0f dB | %.2f%% / %.2f%% |", units()[(size_t) u].name, a.h2, a.h3, b.h2, b.h3, a.thd, b.thd);
        // reach: the best single control move at each frequency, over every frequency setting
        for (double f : { 50.0, 300.0, 1000.0, 3000.0, 12000.0 })
        {
            double up = 0, down = 0;
            for (int i = cOwn; i < table().count (u); ++i)
            {
                const auto& c = ctl (u, i); const bool gainish = c.unit == "dB" || c.kind == Kind::fader || (c.kind == Kind::step && c.steps.size() == 11) || (c.unit.empty() && c.kind == Kind::knob && c.def == 0);
                if (! gainish) continue;
                for (float x : { c.lo, c.hi }) for (int sel = 0; sel < 41; ++sel) for (int tg = 0; tg < 2; ++tg)
                {
                    Vals v = defaultsOf (u); v[(size_t) i] = x;
                    for (int k = cOwn; k < table().count (u); ++k) { const auto& q = ctl (u, k); if (q.log && q.unit == "Hz" && q.def != q.lo) v[(size_t) k] = q.lo * std::pow (q.hi / q.lo, (float) sel / 40); else if (q.kind == Kind::step && q.steps.size() < 11) v[(size_t) k] = (float) (sel % (int) q.steps.size()); else if (q.kind == Kind::toggle && (q.label == "LO PEAK" || q.label == "HI PEAK" || q.label == "BELL" || q.label == "LO BELL" || q.label == "HI BELL" || q.label == "LO SHELF" || q.label == "HI SHELF" || q.label == "SHELF")) v[(size_t) k] = (float) tg; }
                    const double d = curveAt (u, v, f); up = std::max (up, d); down = std::min (down, d);
                }
            }
            std::fprintf (rep, " +%.0f / %.0f |", up, down);
        }
        // bell widths at half gain (dB), narrowest and widest, measured on its mid band
        const std::map<int, std::vector<std::vector<std::pair<const char*, float>>>> tries {
            { uMarlow, { { { "mg", 15 }, { "mq", 1 } }, { { "mg", 3 } } } }, { uBluebell, { { { "hb", 10 }, { "bw", 0 } }, { { "hb", 10 }, { "bw", 10 } } } }, { uIvory, { { { "hb", 10 }, { "bw", 0 } }, { { "hb", 10 }, { "bw", 10 } } } },
            { uSnapDual31, { { { "a17", 12 } } } }, { uSnapDual15, { { { "a8", 12 } } } }, { uRoadcase, { { { "g17", 12 } } } }, { uRidgeline, { { { "mg", 10 } }, { { "mg", 6 } } } }, { uSkylark, { { { "b650", 10 } } } },
            { uVoltaic, { { { "hmg", 12 } }, { { "hmg", 2 } } } }, { uSnapParam, { { { "mg", 10 }, { "mq", 6 } }, { { "mg", 10 }, { "mq", 0.3f } } } }, { uHalden, { { { "hmg", 10 }, { "hmw", 0.1f } }, { { "hmg", 10 }, { "hmw", 2 } } } }, { uAtelier, { { { "mg", 10 } } } } };
        double lo = 99, hi = 0;
        for (auto& t : tries.at (u))
        {
            Vals v = defaultsOf (u); for (auto& [id, x] : t) v[(size_t) (findParam (std::string (units()[(size_t) u].id) + "_" + id) - param (u, 0))] = x;
            double pk = 0, pf = 0; for (double f = 100; f < 40000; f *= 1.005) if (const double d = curveAt (u, v, f); d > pk) { pk = d; pf = f; }
            double a = pf, b = pf; while (a > 5 && curveAt (u, v, a) > pk / 2) a /= 1.005; while (b < 200000 && curveAt (u, v, b) > pk / 2) b *= 1.005;
            lo = std::min (lo, std::log2 (b / a)); hi = std::max (hi, std::log2 (b / a));
        }
        if (hi - lo > 0.05) std::fprintf (rep, " %.1f to %.1f |\n", lo, hi); else std::fprintf (rep, " %.1f |\n", lo);
    }

    // every job on every unit
    struct Result { Vals v; double miss = 99, score = 0; };
    const auto& js = jobs(); std::vector<std::array<Result, kUnits>> all (js.size());
    std::atomic<size_t> next { 0 }; std::vector<std::thread> pool;
    for (int t = 0; t < 4; ++t) pool.emplace_back ([&]
    {
        for (size_t k; (k = next++) < js.size() * kUnits;)
        {
            const auto& j = js[k / kUnits]; const int u = (int) (k % kUnits); auto& r = all[k / kUnits][(size_t) u];
            std::tie (r.v, r.miss) = search (u, gridOf (j));
            // DRIVE for the distortion the job wants, as far as the unit goes
            const double want = j.colour == Want::clean ? 0 : j.colour == Want::touch ? 0.3 : j.colour == Want::warm ? 0.8 : 2.0;
            const double d = std::clamp (100 * want / thd[(size_t) u], 0.0, 100.0), got = thd[(size_t) u] * d / 100;
            r.v[cDrive] = (float) (std::round (d / 5) * 5);
            if (u == uAtelier) r.v[cOwn + 8] = want > 0 ? 1 : 0;
            // TRIM evens out the loudness, so the preset is judged by its tone
            if (j.notchHz == 0) { double a = 0; int c = 0; for (double f = 80; f < 9000; f *= 1.1, ++c) a += curveAt (u, r.v, f); r.v[cTrim] = std::clamp ((float) (std::round (-a / c * 2) / 2), -12.0f, 12.0f); }
            const bool tube = colourOf (u) == Colour::tube, plain = colourOf (u) == Colour::clean;
            double off = want == 0 ? (plain ? 0 : 6) : 18 * (1 - std::min (1.0, got / want)) + (plain ? 7 : tube && j.colour != Want::touch ? 0 : 2);
            r.score = std::max (0.0, 100 - 14 * r.miss - off);
        }
    });
    for (auto& t : pool) t.join();

    std::fprintf (rep, "\n## Fit\n\n100 is a perfect match of curve and colour. The best unit for each job is in bold.\n\n| Job |"); for (auto& u : units()) std::fprintf (rep, " %s |", u.name);
    std::fprintf (rep, "\n|---|"); for (int u = 0; u < kUnits; ++u) std::fprintf (rep, "---|");
    std::fprintf (rep, "\n");
    std::vector<double> mean;
    for (size_t j = 0; j < js.size(); ++j)
    {
        double m = 0, top = 0; for (const auto& r : all[j]) { m += r.score / (double) kUnits; top = std::max (top, r.score); } mean.push_back (m);
        std::fprintf (rep, "| %s |", js[j].name); for (auto& r : all[j]) std::fprintf (rep, r.score == top ? " **%.0f** |" : " %.0f |", r.score); std::fprintf (rep, "\n");
    }
    std::fprintf (rep, "\n## What each unit is best at\n\nIts presets, best first: jobs it fits well (70 or more) and where it leads the average unit by the most. A job goes to\n"
                       "at most two units (then three), so units that measure alike get different work: the Roadcase and the Dual 31 are the same\nfilters, and the live jobs lean to the Roadcase.\n\n");
    std::array<std::vector<size_t>, kUnits> picks; std::vector<int> used (js.size(), 0);
    auto worth = [&] (int u, size_t j)
    {
        const double sc = all[j][(size_t) u].score; const std::string n = js[j].name;
        const bool live = n.rfind ("PA,", 0) == 0 || n.rfind ("Wedge", 0) == 0 || n.rfind ("Boomy", 0) == 0;
        return (sc - mean[j]) + 0.5 * sc + (live && u == uRoadcase ? 6 : 0);
    };
    for (int round = 0; round < 6; ++round)
    {
        std::array<bool, kUnits> done {};
        for (int turn = 0; turn < kUnits; ++turn)      // the strongest claim goes first
        {
            int bu = -1; size_t bj = 0; double bw = -1e9;
            for (int cap = 2; cap <= 4 && bu < 0; ++cap)
                for (int u = 0; u < kUnits; ++u) if (! done[(size_t) u]) for (size_t j = 0; j < js.size(); ++j)
                    if (used[j] < cap && all[j][(size_t) u].score >= 70 && std::find (picks[(size_t) u].begin(), picks[(size_t) u].end(), j) == picks[(size_t) u].end())
                        if (const double w = worth (u, j); w > bw) { bw = w; bu = u; bj = j; }
            if (bu < 0) break;
            picks[(size_t) bu].push_back (bj); ++used[bj]; done[(size_t) bu] = true;
        }
    }
    for (int u = 0; u < kUnits; ++u)
    {
        const auto& o = picks[(size_t) u];
        std::fprintf (rep, "- **%s**: ", units()[(size_t) u].name);
        for (size_t k = 0; k < o.size(); ++k) std::fprintf (rep, "%s%s (%.0f, average %.0f, misses by %.1f dB)", k ? "; " : "", js[o[k]].name, all[o[k]][(size_t) u].score, mean[o[k]], all[o[k]][(size_t) u].miss);
        std::fprintf (rep, "\n");
        if (inc == nullptr) continue;
        for (size_t j : o)
        {
            const auto& v = all[j][(size_t) u].v; const auto def = defaultsOf (u); const int skip = (int) std::string (units()[(size_t) u].id).size() + 1;
            std::fprintf (inc, "        { %s, \"%s\", {", codeName[u], js[j].name); bool first = true; std::string f;
            const int nb = u == uSnapDual15 ? 15 : isGraphic (u) ? 31 : 0; int count = 0;
            for (int i = cDrive; i < table().count (u); ++i)
            {
                const auto& c = ctl (u, i); char b[48];
                if (c.kind == Kind::fader) { if (count++ < nb) { std::snprintf (b, sizeof b, "%s%g%s", f.empty() ? "" : ", ", v[(size_t) i] + 0.0f, v[(size_t) i] == std::floor (v[(size_t) i]) ? "" : "f"); f += b; } continue; }
                if (v[(size_t) i] == def[(size_t) i]) continue;
                std::fprintf (inc, "%s { \"%s\", %g%s }", first ? "" : ",", c.id.c_str() + skip, v[(size_t) i] + 0.0f, v[(size_t) i] == std::floor (v[(size_t) i]) ? "" : "f"); first = false;
            }
            std::fprintf (inc, "%s}%s%s%s },\n", first ? "" : " ", nb ? ", { " : "", f.c_str(), nb ? " }" : "");
        }
    }
    if (argc > 1) std::fclose (rep);
    if (inc) std::fclose (inc);
}
