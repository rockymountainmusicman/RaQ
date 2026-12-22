// Draws RaQ's faces to PNG and drives the plugin end to end: state round trip, mono, every unit in a slot, presets.
//   FaceShots <folder>
#include "PluginProcessor.h"
#include "RaqFace.h"
#include <cstdio>

static int fails = 0;
#define CHECK(c, m) do { if (! (c)) { std::printf ("FAIL: %s\n", m); ++fails; } } while (0)

static void shoot (juce::Component& c, const juce::File& f, float scale)
{
    const auto img = c.createComponentSnapshot (c.getLocalBounds(), true, scale);
    f.deleteFile(); juce::FileOutputStream o (f); juce::PNGImageFormat().writeImageToStream (img, o);
}

int main (int argc, char** argv)
{
    juce::ScopedJuceInitialiser_GUI gui;
    const juce::File dir (argc > 1 ? juce::String (argv[1]) : juce::File::getCurrentWorkingDirectory().getFullPathName()); dir.createDirectory();
    using namespace raq;
    {
        Processor e; DirectControls c (e); RaqFace f (e, c);
        // something to look at: pink-ish noise with a few notes, through the rack
        juce::Random rnd (3); float pink = 0; int t = 0;
        auto play = [&]
        {
            for (int b = 0; b < 120; ++b)
            {
                float l[800], r[800];
                for (int i = 0; i < 800; ++i, ++t) { pink = 0.97f * pink + 0.03f * (rnd.nextFloat() * 2 - 1); const double s = 6.2831853 * t / 48000; l[i] = r[i] = 0.8f * pink + 0.03f * (rnd.nextFloat() * 2 - 1) + 0.1f * (float) (std::sin (110 * s) + 0.5 * std::sin (440 * s) + 0.25 * std::sin (2640 * s)); }
                e.process (l, r, 800); f.curveMonitor().refreshSpectrum();
            }
        };
        // each rack of four shows different units, with something dialled in
        auto put = [&] (std::array<int, 4> us) { for (int s = 0; s < 4; ++s) c.set (pSlot1 + s, 0); for (int s = 0; s < 4; ++s) c.set (pSlot1 + s, (float) us[(size_t) s] + 1); };
        auto set = [&] (const char* id, float v) { const int i = findParam (id); CHECK (i >= 0, id); c.set (i, v); };
        for (auto [id, v] : std::initializer_list<std::pair<const char*, float>> { { "marlow_lg", 4 }, { "marlow_mg", -3 }, { "marlow_hg", 5 }, { "marlow_hpf", 1 }, { "marlow_hf", 1 }, { "bluebell_lb", 5 }, { "bluebell_la", 4 }, { "bluebell_hb", 4 },
                 { "ivory_lb", 3 }, { "ivory_hb", 5 }, { "ridge_lg", 7 }, { "ridge_mg", 3 }, { "ridge_hg", 8 }, { "ridge_hsh", 1 }, { "skylark_b160", -2 }, { "skylark_b2k5", 3 }, { "skylark_airg", 6 },
                 { "voltaic_lg", 3 }, { "voltaic_lmg", -4 }, { "voltaic_hmg", 2 }, { "voltaic_hg", 5 }, { "voltaic_hpf", 60 }, { "snapp3_lg", 4 }, { "snapp3_mn", 1 }, { "snapp3_mf", 2200 }, { "snapp3_hg", -5 }, { "snapp3_hs", 1 },
                 { "halden_bg", 5 }, { "halden_lmg", -4 }, { "halden_hmg", 3 }, { "halden_tg", 4 }, { "halden_bb", 1 }, { "atelier_lg", 4 }, { "atelier_mg", -3 }, { "atelier_hg", 6 }, { "atelier_col", 1 }, { "snap31_link", 0 } }) set (id, v);
        for (int i = 0; i < 31; ++i) { const float x = (float) i / 30; c.set (findParam (("snap31_a" + std::to_string (i))), 7 * std::cos (x * 6.0f)); c.set (findParam ("snap31_b" + std::to_string (i)), -5 * std::sin (x * 5.0f)); c.set (findParam ("road31_g" + std::to_string (i)), 6 * std::sin (x * 9.0f)); }
        for (int i = 0; i < 15; ++i) c.set (findParam ("snap15_a" + std::to_string (i)), 6 - (float) (std::abs (i - 7)));
        const std::array<std::array<int, 4>, 3> racks { { { uRidgeline, uMarlow, uBluebell, uSkylark }, { uVoltaic, uHalden, uAtelier, uSnapParam }, { uIvory, uSnapDual31, uSnapDual15, uRoadcase } } };
        for (size_t r = 0; r < racks.size(); ++r) { put (racks[r]); f.refresh(); play(); shoot (f, dir.getChildFile ("RaQ-rack-" + juce::String ((int) r + 1) + ".png"), 1.6f); }
        for (int i = 0; i < (int) presets().size(); ++i) { f.applyPreset (i); for (int s = 0; s < 4; ++s) { const auto n = (int) std::lround (c.get (pSlot1 + s)); CHECK (n >= 0 && n <= kUnits, "preset slots"); } }
        // a preset on each unit: its panel names it
        for (size_t r = 0; r < racks.size(); ++r)
        {
            put (racks[r]);
            for (int u : racks[r]) for (auto& p : unitPresets()) if (p.unit == u) { const auto v = presetValues (p); for (int i = cDrive; i < (int) v.size(); ++i) c.set (param (u, i), v[(size_t) i]); break; }
            f.refresh(); play(); shoot (f, dir.getChildFile ("RaQ-presets-" + juce::String ((int) r + 1) + ".png"), 1.6f);
        }
        {   // what a frame costs, at twice the size
            const auto t0 = juce::Time::getMillisecondCounterHiRes(); for (int i = 0; i < 20; ++i) { float l[800] = { 0.1f }, q[800] = { 0.1f }; e.process (l, q, 800); f.curveMonitor().refreshSpectrum(); }
            const auto t1 = juce::Time::getMillisecondCounterHiRes(); for (int i = 0; i < 10; ++i) f.curveMonitor().createComponentSnapshot (f.curveMonitor().getLocalBounds(), true, 1.0f);
            const auto t2 = juce::Time::getMillisecondCounterHiRes(); for (int i = 0; i < 5; ++i) f.curveMonitor().refreshCurves();
            std::printf ("per frame: spectrum %.1f ms, drawing %.1f ms; curves after a move %.1f ms\n", (t1 - t0) / 20, (t2 - t1) / 10, (juce::Time::getMillisecondCounterHiRes() - t2) / 5);
            play(); play();
        }
        // the monitor's crosshair reads what is there: the 440 Hz note stands out of the noise around it
        CHECK (f.curveMonitor().levelIn (440) > f.curveMonitor().levelIn (600) + 10, "the spectrum finds the note");
        {   // resolution: two bass notes a semitone apart (E1 and F1) are two peaks, and a note reads its true level
            Processor q; for (int s = 0; s < 4; ++s) q.set (pSlot1 + s, 0); q.prepare (48000); const Typefaces tf; Monitor m (q, tf);
            for (int b = 0, k = 0; b < 300; ++b) { float l[480], x[480]; for (int i = 0; i < 480; ++i, ++k) l[i] = x[i] = 0.1f * (float) (std::sin (41.203 * 6.2831853 * k / 48000) + std::sin (43.654 * 6.2831853 * k / 48000) + std::sin (3000 * 6.2831853 * k / 48000)); q.process (l, x, 480); if (b % 3 == 0) m.refreshSpectrum(); }
            std::printf ("E1 %.1f, between %.1f, F1 %.1f; 3 kHz %.1f dB (true level -20)\n", m.levelIn (41.2), m.levelIn (42.4), m.levelIn (43.7), m.levelIn (3000) - 1.5 * std::log2 (3.0));
            CHECK (m.levelIn (42.4) < std::min (m.levelIn (41.2), m.levelIn (43.7)) - 3, "E1 and F1 are told apart"); CHECK (std::abs (m.levelIn (3000) - 1.5 * std::log2 (3.0) + 20) < 1, "a note reads its level");
        }
        f.applyPreset (2); play();
        auto& mon = f.curveMonitor(); const auto src = juce::Desktop::getInstance().getMainMouseSource(); const juce::Point<float> at (300, 110);
        mon.mouseMove (juce::MouseEvent (src, at, {}, 0, 0, 0, 0, 0, &mon, &mon, {}, at, {}, 1, false));
        shoot (f, dir.getChildFile ("RaQ-kick.png"), 1.6f);
    }
    {   // the plugin itself: a state saved from one opens the same in another
        RaqProcessor a, b; a.params[(size_t) findParam ("halden_hmf")]->setValueNotifyingHost (0.7f); a.params[(size_t) pSlot1]->setValueNotifyingHost (a.params[(size_t) pSlot1]->convertTo0to1 (11)); a.pull();
        juce::MemoryBlock m; a.getStateInformation (m); b.setStateInformation (m.getData(), (int) m.getSize()); b.pull();
        for (int i = 0; i < kParamsTotal(); ++i) CHECK (std::abs (a.engine.get (i) - b.engine.get (i)) < 1e-3f * std::max (1.0f, std::abs (a.engine.get (i))), table().c[(size_t) i].id.c_str());
        CHECK (b.engine.slotUnit (0) == uHalden, "the slot comes back");
        b.prepareToPlay (48000, 64); juce::AudioBuffer<float> mono (1, 512); for (int i = 0; i < 512; ++i) mono.setSample (0, i, 0.2f); juce::MidiBuffer midi; b.processBlock (mono, midi);
        CHECK (std::isfinite (mono.getSample (0, 511)), "mono, blocks longer than promised");
        std::unique_ptr<juce::AudioProcessorEditor> ed (b.createEditor()); CHECK (ed != nullptr && ed->getWidth() > 400, "editor opens");
    }
    std::printf (fails == 0 ? "FaceShots passed\n" : "FaceShots: %d failures\n", fails);
    return fails == 0 ? 0 : 1;
}
