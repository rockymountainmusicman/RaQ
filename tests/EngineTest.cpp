// RaQ engine checks: every unit's bands measured against their analogue targets, plus the rack itself
#include "dsp/RaqEngine.h"
#include <cstdio>

static int fails = 0;
#define CHECK(c, ...) do { if (! (c)) { std::printf ("FAIL: "); std::printf (__VA_ARGS__); std::printf ("\n"); ++fails; } } while (0)
using namespace raq;

static std::array<float, 80> defaults (int u)
{
    std::array<float, 80> v {};
    for (int i = 0; i < table().count (u); ++i) v[(size_t) i] = table().c[(size_t) param (u, i)].def;
    return v;
}
static void only (Processor& p, int u) { p.set (pSlot1, (float) u + 1); for (int s = 1; s < kSlots; ++s) p.set (pSlot1 + s, 0); }
static void set (Processor& p, const char* id, float v) { const int i = findParam (id); CHECK (i >= 0, "no control called %s", id); if (i >= 0) p.set (i, v); }

// gain in dB of a quiet sine through the running rack
static double measure (Processor& p, double hz, double sr, double amp = 0.01, int ch = 0)
{
    const int n = (int) sr;
    std::vector<float> l ((size_t) n), r;
    for (int i = 0; i < n; ++i) l[(size_t) i] = (float) (amp * std::sin (2 * kPi * hz * i / sr));
    r = l; p.prepare (sr);
    for (int i = 0; i < n; i += 100) p.process (l.data() + i, r.data() + i, std::min (100, n - i));
    double a = 0, b = 0; const auto& x = ch == 0 ? l : r;
    for (int i = n / 2; i < n; ++i) { a += x[(size_t) i] * std::cos (2 * kPi * hz * i / sr); b += x[(size_t) i] * std::sin (2 * kPi * hz * i / sr); }
    return gainToDb (2 * std::hypot (a, b) / (n - n / 2) / amp);
}

int main()
{
    {   // ids are unique (a clash would break host automation) and presets name real controls
        auto& c = table().c;
        for (size_t i = 0; i < c.size(); ++i) for (size_t k = 0; k < i; ++k) CHECK (c[i].id != c[k].id && c[i].name != c[k].name, "%s / %s clash", c[i].id.c_str(), c[k].name.c_str());
        for (auto& p : presets()) for (auto& s : p.set)
        {
            const int i = findParam (s.first);
            CHECK (i >= 0 && s.second >= c[(size_t) std::max (0, i)].lo && s.second <= c[(size_t) std::max (0, i)].hi, "preset %s: %s", p.name, s.first);
        }
        std::printf ("%d controls\n", kParamsTotal());
        // each unit's own presets: real controls, values in range, and a curve that does something sensible
        std::array<int, kUnits> per {};
        for (auto& p : unitPresets())
        {
            const auto& info = units()[(size_t) p.unit]; ++per[(size_t) p.unit];
            for (auto& s : p.set)
            {
                const int i = findParam (std::string (info.id) + "_" + s.first);
                CHECK (i >= 0, "%s / %s: no control %s", info.name, p.name, s.first);
                if (i < 0) continue;
                const auto& k = c[(size_t) i]; CHECK (s.second >= k.lo && s.second <= k.hi, "%s / %s: %s out of range", info.name, p.name, s.first);
                if (k.kind == Kind::step || k.kind == Kind::toggle) CHECK (s.second == std::round (s.second), "%s / %s: %s is a switch", info.name, p.name, s.first);
            }
            const size_t bandsHere = p.unit == uSnapDual15 ? 15 : p.unit == uSnapDual31 || p.unit == uRoadcase ? 31 : 0;
            CHECK (p.faders.size() == bandsHere, "%s / %s: %d faders", info.name, p.name, (int) p.faders.size());
            const auto v = presetValues (p); double top = -200, low = 200;
            for (int ch = 0; ch < 2; ++ch) for (double f = 25; f < 18000; f *= 1.03) { const double d = Processor::unitDb (p.unit, v.data(), f, 48000, ch); top = std::max (top, d); low = std::min (low, d); }
            CHECK (top < 13 && top - low > 1, "%s / %s: %.1f to %.1f dB", info.name, p.name, low, top);
            std::printf ("  %-17s %-27s %6.1f to %5.1f dB\n", info.name, p.name, low, top);
        }
        for (int u = 0; u < kUnits; ++u) CHECK (per[(size_t) u] >= 5, "%s has presets", units()[(size_t) u].name);
    }

    // every unit, 300 random settings: each band's digital response against its analogue one up to 18 kHz
    unsigned seed = 1; auto rnd = [&seed] { seed = seed * 1664525u + 1013904223u; return (seed >> 8) / 16777216.0; };
    for (double sr : { 44100.0, 48000.0, 96000.0 })
        for (int u = 0; u < kUnits; ++u)
        {
            double worst = 0, wf = 0, wh = 0;
            for (int t = 0; t < 300; ++t)
            {
                auto v = defaults (u);
                for (int i = cOwn; i < table().count (u); ++i)
                {
                    const auto& c = table().c[(size_t) param (u, i)]; const double x = rnd();
                    v[(size_t) i] = c.log ? (float) (c.lo * std::pow (c.hi / c.lo, x)) : (float) (c.lo + (c.hi - c.lo) * x);
                    if (c.kind == Kind::step || c.kind == Kind::toggle) v[(size_t) i] = std::round (v[(size_t) i]);
                }
                Protos p; const int n = bands (u, v.data(), 0, p);
                for (int k = 0; k < n; ++k) if (p[(size_t) k].hz > 0)
                {
                    const auto c = match (p[(size_t) k], sr);
                    CHECK (std::abs (c.a2) < 1 && std::abs (c.a1) < 1 + c.a2, "%s: stable", units()[(size_t) u].name);
                    const bool deep = protoMag2 (p[(size_t) k], p[(size_t) k].hz) < 1e-5;       // a notch: its skirts, not its needle
                    for (double f = 20; f < 18000; f *= 1.06)
                    {
                        if (deep && std::abs (std::log2 (f / p[(size_t) k].hz)) < 0.15) continue;
                        const double want = 10 * std::log10 (protoMag2 (p[(size_t) k], f) + 3e-3), got = 10 * std::log10 (c.mag2 (2 * kPi * f / sr) + 3e-3);
                        if (std::abs (want - got) > worst) { worst = std::abs (want - got); wf = f; wh = p[(size_t) k].hz; }
                    }
                }
            }
            std::printf ("%-17s %6.0f  worst band error %.2f dB at %.0f Hz (band %.0f)\n", units()[(size_t) u].name, sr, worst, wf, wh);
            CHECK (worst < (u == uSnapParam ? 2.0 : 1.0), "%s at %.0f: %.2f dB off its analogue curve", units()[(size_t) u].name, sr, worst);
        }

    // flat is flat, drive 0 is exact, and the running audio matches the drawn curve
    for (int u = 0; u < kUnits; ++u)
    {
        Processor p; only (p, u); p.set (param (u, cDrive), 0);
        std::vector<float> l (4800), r;
        for (size_t i = 0; i < l.size(); ++i) l[i] = (float) (rnd() - 0.5);
        const auto in = l; r = l; p.prepare (48000); p.process (l.data(), r.data(), (int) l.size());
        double e = 0; for (size_t i = 0; i < l.size(); ++i) e = std::max (e, (double) std::abs (l[i] - in[i]));
        CHECK (e < 1e-6, "%s: flat settings pass the signal untouched (%g)", units()[(size_t) u].name, e);
        for (int i = cOwn; i < table().count (u); ++i) if (table().c[(size_t) param (u, i)].kind == Kind::knob || table().c[(size_t) param (u, i)].kind == Kind::fader)
        { const auto& c = table().c[(size_t) param (u, i)]; p.set (param (u, i), c.log ? c.def : (float) (c.lo + (c.hi - c.lo) * rnd())); }
        for (double f : { 60.0, 1000.0, 9000.0 })
        {
            const double m = measure (p, f, 48000), d = p.rackDb (f);
            CHECK (std::abs (m - d) < 0.1, "%s at %.0f Hz: hears %.2f dB, draws %.2f dB", units()[(size_t) u].name, f, m, d);
        }
    }

    {   // the passive trick: boost and atten together lift the lows and scoop above them
        for (int u : { uBluebell, uIvory })
        {
            Processor p; only (p, u);
            const std::string id = units()[(size_t) u].id;
            set (p, (id + "_lb").c_str(), 5); set (p, (id + "_la").c_str(), 5);
            double lo = p.rackDb (25), dip = 0; for (double f = 60; f < 2000; f *= 1.05) dip = std::min (dip, p.rackDb (f));
            std::printf ("%s boost 5 + atten 5: %.1f dB at 25 Hz, dip %.1f dB\n", id.c_str(), lo, dip);
            CHECK (dip < lo - 2.5 && dip < -2, "%s: a dip above the lift", id.c_str());
        }
    }
    {   // stepped, reciprocal: +9 and -9 cancel
        Processor p; only (p, uRidgeline); set (p, "ridge_mg", 9); const double a = p.rackDb (1300); set (p, "ridge_mg", 1); const double b = p.rackDb (1300);
        CHECK (std::abs (a + b) < 0.05, "ridgeline is reciprocal (%.2f, %.2f)", a, b);
        set (p, "ridge_mg", 9); CHECK (std::abs (p.rackDb (1500) - 9) < 0.05, "+9 at its centre (%.2f)", p.rackDb (1500));
    }
    {   // the notch goes deep
        Processor p; only (p, uSnapParam); set (p, "snapp3_mn", 1); p.set (param (uSnapParam, cDrive), 0);
        const double d = measure (p, 1000, 48000, 0.1); CHECK (d < -60, "notch %.1f dB", d);
    }
    {   // the two channels of the dual graphic: linked, then apart
        Processor p; only (p, uSnapDual31); set (p, "snap31_a17", 12);
        CHECK (std::abs (measure (p, 1000, 48000, 0.01, 1) - 12) < 0.1, "link: B follows A");
        set (p, "snap31_link", 0); CHECK (std::abs (measure (p, 1000, 48000, 0.01, 1)) < 0.1, "unlinked: B is its own");
        set (p, "snap31_rng", 1); CHECK (std::abs (measure (p, 1000, 48000) - 6) < 0.1, "6 dB range halves the faders");
    }
    {   // colour: a hot sine through a driven tube has a second harmonic, a quiet one stays clean
        auto second = [] (float amp)
        {
            Processor p; only (p, uBluebell); p.set (param (uBluebell, cDrive), 100); p.prepare (48000);
            std::vector<float> l (48000), r; for (size_t i = 0; i < l.size(); ++i) l[i] = amp * (float) std::sin (2 * kPi * 500 * (double) i / 48000);
            r = l; p.process (l.data(), r.data(), 48000);
            double a = 0, b = 0, m = 0; for (size_t i = 24000; i < l.size(); ++i) { a += l[i] * std::cos (2 * kPi * 1000 * (double) i / 48000); b += l[i] * std::sin (2 * kPi * 1000 * (double) i / 48000); m += l[i]; }
            CHECK (std::abs (m / 24000) < 1e-3, "no DC from the tube (%g)", m / 24000);
            return gainToDb (2 * std::hypot (a, b) / 24000 / amp);
        };
        const double hot = second (0.7f), quiet = second (0.01f);
        std::printf ("tube second harmonic: %.1f dB hot, %.1f dB quiet\n", hot, quiet);
        CHECK (hot > -30 && quiet < -50, "tube harmonics grow with level");
    }
    {   // turning things while audio runs: no clicks (a 100 Hz sine's sample-to-sample step stays small)
        Processor p; for (int s = 0; s < kSlots; ++s) p.set (pSlot1 + s, table().c[(size_t) s].def);
        p.prepare (48000);
        double worst = 0; float last = 0; int k = 0;
        for (int b = 0; b < 3000; ++b)
        {
            switch (b)
            {
                case 300: set (p, "marlow_lg", 6); break;   case 500: set (p, "marlow_lf", 0); break;
                case 700: set (p, "ridge_lg", 8); break;    case 900: set (p, "marlow_hpf", 1); break;
                case 1100: set (p, "marlow_in", 0); break;  case 1300: p.set (pSlot1, (float) uHalden + 1); break;
                case 1500: p.set (pOutput, -6); break;      case 1700: set (p, "bluebell_lf", 5); break;
                default: break;
            }
            float l[64], r[64]; for (int i = 0; i < 64; ++i, ++k) l[i] = r[i] = 0.1f * (float) std::sin (2 * kPi * 100 * k / 48000);
            p.process (l, r, 64);
            for (float x : l) { worst = std::max (worst, (double) std::abs (x - last)); last = x; }
        }
        std::printf ("largest step while switching: %.4f (steady sine at +6 dB: 0.0026)\n", worst);
        CHECK (worst < 0.008, "no clicks (%.4f)", worst);
    }
    {   // hostile input and extreme settings stay finite
        Processor p; for (int i = 0; i < kParamsTotal(); ++i) p.set (i, i < kGlobals ? p.get (i) : table().c[(size_t) i].hi);
        p.prepare (44100); std::vector<float> l (44100), r; for (size_t i = 0; i < l.size(); ++i) l[i] = i == 100 ? NAN : i == 200 ? INFINITY : (float) (rnd() * 4 - 2);
        r = l; p.process (l.data(), r.data(), (int) l.size()); bool ok = true; for (float x : l) ok = ok && std::isfinite (x);
        CHECK (ok, "finite output");
    }
    std::printf (fails == 0 ? "EngineTest passed\n" : "EngineTest: %d failures\n", fails);
    return fails == 0 ? 0 : 1;
}
