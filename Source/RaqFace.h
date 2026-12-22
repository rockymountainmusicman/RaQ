#pragma once

// RaQ's face: a rack of four slots. Each unit has its own panel, knobs, switches and lettering, described by a Theme and
// a list of places; the widgets themselves are shared. It talks to its controls through RaqControls, so the plugin
// routes changes through its host parameters and the Modular DAW can set the engine directly.
#include <juce_gui_basics/juce_gui_basics.h>
#include "dsp/RaqEngine.h"
#include "RaqFonts.h"

namespace raq
{
struct RaqControls
{
    virtual ~RaqControls() = default;
    virtual float get (int id) = 0;
    virtual void set (int id, float v) = 0;
    virtual void begin (int) {}
    virtual void end (int) {}
    void tap (int id, float v) { begin (id); set (id, v); end (id); }
};
// straight onto the engine (the Modular DAW unit)
struct DirectControls final : RaqControls
{
    explicit DirectControls (Processor& e) : p (e) {}
    float get (int id) override { return p.get (id); }
    void set (int id, float v) override { p.set (id, v); }
    Processor& p;
};

// ---------------------------------------------------------------- lettering
enum class Type { russo, lato, barlow, limelight, spectral, varela, stencil, archivo, righteous, audiowide, rajdhani, poppins, abril, count };
struct Typefaces
{
    std::array<juce::Typeface::Ptr, (size_t) Type::count> t;
    Typefaces()
    {
        using namespace fontdata;
        auto load = [this] (Type k, const unsigned char* d, size_t n) { t[(size_t) k] = juce::Typeface::createSystemTypefaceFor (d, n); };
        load (Type::russo, russo, sizeof russo);             load (Type::lato, lato, sizeof lato);             load (Type::barlow, barlow, sizeof barlow);
        load (Type::limelight, limelight, sizeof limelight); load (Type::spectral, spectral, sizeof spectral); load (Type::varela, varela, sizeof varela);
        load (Type::stencil, stencil, sizeof stencil);       load (Type::archivo, archivo, sizeof archivo);    load (Type::righteous, righteous, sizeof righteous);
        load (Type::audiowide, audiowide, sizeof audiowide); load (Type::rajdhani, rajdhani, sizeof rajdhani); load (Type::poppins, poppins, sizeof poppins);
        load (Type::abril, abril, sizeof abril);
    }
    juce::Font font (Type k, float h) const { return juce::Font (juce::FontOptions (t[(size_t) k]).withHeight (h)); }
};

// ---------------------------------------------------------------- how each unit looks
enum class KnobStyle { cap, pointer, bakelite, ivory, collet, chrome, slim, brass, ring };
enum class Finish { satin, enamel, brushed, crackle, gloss };
enum class SwitchStyle { push, bat, led };
struct Theme
{
    Type title; float titleSize;
    Type label;
    juce::uint32 top, bottom;      // the panel
    juce::uint32 ink, accent;      // lettering, and the unit's colour in the curve
    juce::uint32 lamp;             // lit switches
    Finish finish; SwitchStyle sw;
    KnobStyle knob; juce::uint32 knobColour;
};
inline const Theme& themeOf (int u)
{
    static const std::array<Theme, kUnits> t { {
        { Type::lato, 18, Type::barlow,        0xff24262a, 0xff17181b, 0xffe9e6df, 0xffd2382f, 0xff52e07a, Finish::satin,   SwitchStyle::push, KnobStyle::cap,      0xffc22f28 },
        { Type::limelight, 20, Type::barlow,   0xff3f6fa6, 0xff2c5485, 0xfff3efe2, 0xff6fb0f5, 0xffff6a3a, Finish::enamel,  SwitchStyle::bat,  KnobStyle::bakelite, 0xff161616 },
        { Type::spectral, 20, Type::spectral,  0xfff1ede1, 0xffd9d3c3, 0xff27241f, 0xfff0e6c4, 0xffffa628, Finish::enamel,  SwitchStyle::bat,  KnobStyle::ivory,    0xff1b1b1d },
        { Type::varela, 17, Type::varela,      0xffe3e6ea, 0xffc3c8cf, 0xff22272e, 0xff9fc3e6, 0xffe5322d, Finish::brushed, SwitchStyle::led,  KnobStyle::slim,     0xff2a2e34 },
        { Type::varela, 17, Type::varela,      0xffd9dde2, 0xffb7bdc6, 0xff22272e, 0xff7fd0c8, 0xff31c45a, Finish::brushed, SwitchStyle::led,  KnobStyle::slim,     0xff2a2e34 },
        { Type::stencil, 21, Type::barlow,     0xff1d1d1e, 0xff101011, 0xfff4f1ea, 0xffffc52e, 0xffff3b30, Finish::crackle, SwitchStyle::led,  KnobStyle::slim,     0xff3a3a3c },
        { Type::archivo, 15, Type::archivo,    0xff1b1c1f, 0xff0f1012, 0xfff2f2f0, 0xff2f86e0, 0xffffb020, Finish::satin,   SwitchStyle::bat,  KnobStyle::ring,     0xff2478cf },
        { Type::righteous, 21, Type::poppins,  0xff2a62c4, 0xff1a469b, 0xffffffff, 0xff57e0ff, 0xff9df3ff, Finish::gloss,   SwitchStyle::led,  KnobStyle::collet,   0xffffffff },
        { Type::audiowide, 17, Type::rajdhani, 0xff121214, 0xff060607, 0xffd8dde6, 0xffb36bff, 0xffb36bff, Finish::gloss,   SwitchStyle::led,  KnobStyle::chrome,   0xffc9ced6 },
        { Type::varela, 17, Type::varela,      0xff202226, 0xff141518, 0xffeef1f4, 0xffff7a45, 0xffff4238, Finish::satin,   SwitchStyle::push, KnobStyle::slim,     0xff2c2f35 },
        { Type::poppins, 18, Type::barlow,     0xff2d4a78, 0xff1f3558, 0xffeaf0f8, 0xff8fb4ff, 0xfffff08a, Finish::satin,   SwitchStyle::push, KnobStyle::ring,     0xff9aa7b8 },
        { Type::abril, 19, Type::lato,         0xff1c1917, 0xff0f0d0c, 0xffe8d9b8, 0xffe0b050, 0xffffa52e, Finish::brushed, SwitchStyle::bat,  KnobStyle::brass,    0xffcaa04c },
    } };
    return t[(size_t) std::clamp (u, 0, kUnits - 1)];
}

// where a control sits on its panel (the panel is 1000 x 160)
struct Place
{
    int local; float x, y, d;
    KnobStyle style; juce::uint32 colour;
    bool outer = false;      // the outer ring of a dual-concentric pair (the inner knob follows it in the list)
    bool inner = false;
};
inline std::vector<Place> placesOf (int u)
{
    const auto& t = themeOf (u);
    const auto K = t.knob; const auto C = t.knobColour;
    const float y = 84;
    auto o = [] (int i) { return (int) cOwn + i; };
    std::vector<Place> p;
    switch (u)
    {
        case uMarlow:
        {
            const juce::uint32 red = C, blk = 0xff2b2d31;
            p = { { o (0), 206, y, 0, K, C }, { o (1), 270, y, 42, KnobStyle::cap, blk }, { o (2), 356, y, 50, K, red }, { o (3), 412, y, 0, K, C },
                  { o (4), 484, y, 42, KnobStyle::cap, blk }, { o (5), 574, y, 50, K, red }, { o (6), 630, y, 0, K, C },
                  { o (7), 686, y, 0, K, C }, { o (8), 752, y, 50, K, red }, { o (9), 814, y, 0, K, C } };
            break;
        }
        case uBluebell: case uIvory:
        {
            const auto P = u == uBluebell ? KnobStyle::pointer : KnobStyle::cap;
            const juce::uint32 pc = u == uBluebell ? 0xff101010 : 0xff8d1f1f;
            p = { { o (0), 226, y, 38, P, pc }, { o (1), 314, y, 50, K, C }, { o (2), 402, y, 50, K, C }, { o (3), 494, y, 38, P, pc },
                  { o (4), 580, y, 50, K, C }, { o (5), 664, y, 42, K, C }, { o (6), 746, y, 50, K, C }, { o (7), 830, y, 34, P, pc } };
            break;
        }
        case uRidgeline:
            p = { { o (0), 262, y, 74, K, 0xffb9bec6, true }, { o (1), 262, y, 40, KnobStyle::cap, C, false, true }, { o (2), 342, y, 0, K, C },
                  { o (3), 446, y, 74, K, 0xffb9bec6, true }, { o (4), 446, y, 40, KnobStyle::cap, C, false, true },
                  { o (5), 618, y, 74, K, 0xffb9bec6, true }, { o (6), 618, y, 40, KnobStyle::cap, C, false, true }, { o (7), 700, y, 0, K, C }, { o (8), 802, y, 0, K, C } };
            break;
        case uSkylark:
        {
            const juce::uint32 cols[] = { 0xff8e44d6, 0xffe23f4a, 0xfff08a2c, 0xfff2cf3a, 0xff4cc36a };
            for (int i = 0; i < 5; ++i) p.push_back ({ o (i), 222.0f + 86 * (float) i, y, 46, K, cols[i] });
            p.push_back ({ o (5), 682, y, 42, K, 0xff39424e }); p.push_back ({ o (6), 796, y, 58, K, 0xfff4f7fb });
            break;
        }
        case uVoltaic:
            for (int i = 0; i < 8; ++i) p.push_back ({ o (i), 218.0f + 85 * (float) i, y, i == 0 ? 36.0f : 46.0f, K, (i == 0 || i % 2 == 0) ? 0xff3b3f47u : 0xffd6dae1u });
            break;
        case uSnapParam:
        {
            const juce::uint32 cols[] = { 0xffd8443c, 0xfff0c23a, 0xff3f8fe0 };
            const int at[] = { 0, 5, 9 };
            for (int b = 0; b < 3; ++b)
            {
                const float x = 184 + 228 * (float) b;
                p.push_back ({ o (at[b]), x + 42, 72, 40, K, cols[b] }); p.push_back ({ o (at[b] + 1), x + 114, 72, 44, K, cols[b] }); p.push_back ({ o (at[b] + 2), x + 182, 72, 34, K, cols[b] });
                p.push_back ({ o (at[b] + 3), x + (b == 1 ? 114.0f : 78.0f), 137, 0, K, C });
                if (b != 1) p.push_back ({ o (at[b] + 4), x + 150, 137, 0, K, C });
            }
            break;
        }
        case uHalden:
        {
            const int at[] = { 0, 4, 7, 11 - 1 };
            for (int b = 0; b < 4; ++b)
            {
                const float x = 184 + 170 * (float) b;
                p.push_back ({ o (at[b]), x + 54, 82, 64, K, 0xff5a6677, true }); p.push_back ({ o (at[b] + 1), x + 54, 82, 36, KnobStyle::cap, 0xff4f86d8, false, true });
                p.push_back ({ o (at[b] + 2), x + 130, 66, 32, KnobStyle::cap, 0xff8a94a2 });
                if (b == 0 || b == 3) p.push_back ({ o (at[b] + 3), x + 130, 134, 0, K, C });
            }
            break;
        }
        case uAtelier:
            p = { { o (0), 224, y, 44, K, C }, { o (1), 310, y, 52, K, C }, { o (2), 372, y, 0, K, C }, { o (3), 442, y, 44, K, C }, { o (4), 528, y, 52, K, C },
                  { o (5), 616, y, 44, K, C }, { o (6), 702, y, 52, K, C }, { o (7), 764, y, 0, K, C }, { o (8), 826, y, 0, K, C } };
            break;
        default: break;     // the graphics place their own faders
    }
    p.push_back ({ cDrive, 893, 62, 30, KnobStyle::slim, 0xff33373d }); p.push_back ({ cTrim, 943, 62, 30, KnobStyle::slim, 0xff33373d });
    return p;
}

inline juce::String valueText (int id, float v)
{
    const auto& c = table().c[(size_t) id];
    if (c.kind == Kind::step) { juce::String s (c.steps[(size_t) std::clamp ((int) std::lround (v), 0, (int) c.steps.size() - 1)]); return s; }
    if (c.kind == Kind::toggle) return v > 0.5f ? "On" : "Off";
    if (c.unit == "Hz")
    {
        if (juce::String (c.id) == "voltaic_hpf" && v <= 25.5f) return "Off";
        return v >= 1000 ? juce::String (v / 1000, 2) + " kHz" : juce::String ((int) std::lround (v)) + " Hz";
    }
    if (c.unit == "dB") return (v > 0.04f ? "+" : "") + juce::String (std::abs (v) < 0.05f ? 0.0f : v, 1) + " dB";
    if (c.unit == "%") return juce::String ((int) std::lround (v)) + "%";
    if (c.unit == "oct") return juce::String (v, 2) + " oct";
    if (c.unit == "Q") return "Q " + juce::String (v, 2);
    return juce::String (v, 1);
}

constexpr float kSweep = 2.5133f;       // knobs turn 144 degrees each way

inline void drawKnob (juce::Graphics& g, juce::Point<float> c, float r, float a, KnobStyle st, juce::Colour col)
{
    using juce::Colour; using juce::ColourGradient; namespace Colours = juce::Colours;
    auto disc = [&] (float rad, Colour hi, Colour lo) { g.setGradientFill (ColourGradient (hi, c.x - rad * 0.5f, c.y - rad, lo, c.x + rad * 0.4f, c.y + rad, false)); g.fillEllipse (c.x - rad, c.y - rad, rad * 2, rad * 2); };
    auto line = [&] (float from, float to, float w, Colour k) { g.setColour (k); g.drawLine (c.x + std::sin (a) * r * from, c.y - std::cos (a) * r * from, c.x + std::sin (a) * r * to, c.y - std::cos (a) * r * to, w); };
    auto flutes = [&] (int n, float rad, float depth, Colour hi, Colour lo)
    {
        juce::Path p;
        for (int i = 0; i <= n * 6; ++i)
        {
            const float t = juce::MathConstants<float>::twoPi * (float) i / (float) (n * 6), q = rad - depth * std::pow (0.5f + 0.5f * std::cos (t * (float) n), 2.0f);
            const juce::Point<float> pt (c.x + std::sin (t + a) * q, c.y - std::cos (t + a) * q);
            if (i == 0) p.startNewSubPath (pt); else p.lineTo (pt);
        }
        p.closeSubPath();
        g.setGradientFill (ColourGradient (hi, c.x - rad * 0.5f, c.y - rad, lo, c.x + rad * 0.4f, c.y + rad, false)); g.fillPath (p);
    };
    g.setColour (Colours::black.withAlpha (0.38f)); g.fillEllipse (c.x - r + 1.5f, c.y - r + 3, r * 2, r * 2);
    switch (st)
    {
        case KnobStyle::cap:        // fluted body, coloured top, white line
            flutes (14, r, r * 0.09f, col.darker (0.1f), col.darker (1.1f));
            disc (r * 0.72f, col.brighter (0.35f), col.darker (0.35f)); line (0.2f, 0.95f, 2.4f, Colours::white);
            break;
        case KnobStyle::pointer:    // a long bar that points at its number
        {
            disc (r * 0.78f, Colour (0xff3a3a3a), Colour (0xff0c0c0c));
            juce::Path p; p.startNewSubPath (0, -r * 1.12f); p.lineTo (r * 0.26f, -r * 0.4f); p.lineTo (r * 0.3f, r * 0.72f); p.quadraticTo (0, r * 0.98f, -r * 0.3f, r * 0.72f); p.lineTo (-r * 0.26f, -r * 0.4f); p.closeSubPath();
            const auto tf = juce::AffineTransform::rotation (a).translated (c.x, c.y);
            g.setColour (Colours::black.withAlpha (0.4f)); g.fillPath (p, tf.translated (1.5f, 2.5f));
            g.setGradientFill (ColourGradient (Colour (0xff4c4c4c), c.x - r, c.y - r, col, c.x + r * 0.5f, c.y + r * 0.6f, false)); g.fillPath (p, tf);
            line (0.45f, 1.05f, 1.8f, Colour (0xfff5f1e6));
            break;
        }
        case KnobStyle::bakelite:   // a wide skirt and a domed black top
            disc (r, Colour (0xff3d3d3d), Colour (0xff090909)); flutes (20, r * 0.76f, r * 0.05f, Colour (0xff555555), Colour (0xff050505));
            disc (r * 0.56f, Colour (0xff606060), Colour (0xff101010)); line (0.62f, 0.98f, 2.2f, Colour (0xfff5f1e6));
            break;
        case KnobStyle::ivory:      // black with a spun-aluminium inlay
            flutes (24, r, r * 0.05f, Colour (0xff48484c), Colour (0xff08080a));
            disc (r * 0.6f, Colour (0xfff4f4f2), Colour (0xff9b9b98)); disc (r * 0.5f, Colour (0xffc9c9c6), Colour (0xffeeeeeb)); line (0.62f, 0.97f, 2.4f, Colours::white);
            break;
        case KnobStyle::collet:     // a bright plastic knob with a ribbed edge
            disc (r, Colour (0xff20252c), Colour (0xff0a0c10)); flutes (12, r * 0.92f, r * 0.08f, col.brighter (0.25f), col.darker (0.6f));
            disc (r * 0.66f, col.brighter (0.5f), col.darker (0.15f)); line (0.25f, 0.9f, 2.6f, col.getPerceivedBrightness() > 0.55f ? Colour (0xff15181d) : Colours::white);
            break;
        case KnobStyle::chrome:     // polished metal
        {
            juce::ColourGradient cg (col.brighter (0.8f), c.x - r, c.y - r, col.darker (0.8f), c.x + r, c.y + r, false);
            cg.addColour (0.42, col.darker (0.35f)); cg.addColour (0.5, col.brighter (0.9f)); cg.addColour (0.58, col.darker (0.2f));
            g.setGradientFill (cg); g.fillEllipse (c.x - r, c.y - r, r * 2, r * 2);
            disc (r * 0.78f, col.brighter (0.5f), col.darker (0.55f)); line (0.3f, 0.78f, 2.4f, col.getPerceivedBrightness() > 0.5f ? Colour (0xff101014) : Colour (0xffcf9bff));
            break;
        }
        case KnobStyle::slim:       // small and matte with a coloured pointer
            flutes (18, r, r * 0.06f, Colour (0xff4a4f57), Colour (0xff0f1013)); disc (r * 0.74f, Colour (0xff34383f), Colour (0xff1b1d21));
            if (col.getSaturation() > 0.35f) { g.setColour (col); g.drawEllipse (c.x - r * 0.6f, c.y - r * 0.6f, r * 1.2f, r * 1.2f, 2.2f); }
            line (0.3f, 0.97f, 2.4f, col.getSaturation() > 0.35f ? col.brighter (0.3f) : Colours::white);
            break;
        case KnobStyle::brass:      // turned brass, knurled
            flutes (36, r, r * 0.05f, col.brighter (0.4f), col.darker (1.2f));
            for (int i = 0; i < 5; ++i) disc (r * (0.82f - 0.13f * (float) i), i % 2 ? col.brighter (0.45f) : col.darker (0.1f), i % 2 ? col.darker (0.3f) : col.brighter (0.15f));
            line (0.3f, 0.95f, 2.4f, Colour (0xff1a120a));
            break;
        case KnobStyle::ring:       // the outer ring of a pair
            flutes (24, r, r * 0.05f, col.brighter (0.3f), col.darker (0.9f)); disc (r * 0.86f, col.darker (0.25f), col.brighter (0.05f)); line (0.62f, 0.98f, 3.0f, Colours::white);
            break;
    }
}

// ---------------------------------------------------------------- widgets
class Dial final : public juce::Slider
{
public:
    Dial (Place pl, const Control& c, const Theme& th, const Typefaces& tf) : place (pl), control (c), theme (th), faces (tf)
    {
        setSliderStyle (RotaryHorizontalVerticalDrag); setTextBoxStyle (NoTextBox, false, 0, 0);
        juce::NormalisableRange<double> r (c.lo, c.hi, c.kind == Kind::step ? 1.0 : 0.0);
        if (c.log) r.setSkewForCentre (std::sqrt ((double) c.lo * c.hi));
        setNormalisableRange (r); setDoubleClickReturnValue (true, c.def);
        setMouseDragSensitivity (c.kind == Kind::step ? 130 : 200);
    }
    static float margin (const Control& c, const Place& p) { return p.inner ? 0.0f : p.outer && c.kind == Kind::step ? 22.0f : c.kind == Kind::step || c.unit.empty() ? 19.0f : 10.0f; }
    bool hitTest (int x, int y) override
    {
        const float d = juce::Point<float> ((float) x, (float) y).getDistanceFrom (getLocalBounds().toFloat().getCentre());
        return d <= place.d * 0.5f + 4 && (! place.outer || d > place.d * 0.28f);
    }
    void paint (juce::Graphics& g) override
    {
        const auto c = getLocalBounds().toFloat().getCentre(); const float r = place.d * 0.5f;
        const juce::Colour ink (theme.ink);
        const float pos = (float) valueToProportionOfLength (getValue()), a = (pos * 2 - 1) * kSweep;
        auto at = [&] (float ang, float rad) { return juce::Point<float> (c.x + std::sin (ang) * rad, c.y - std::cos (ang) * rad); };
        if (! place.inner)
        {
            std::vector<juce::String> marks;
            if (control.kind == Kind::step) for (auto& s : control.steps) marks.push_back (s);
            else if (control.unit.empty()) for (int i = 0; i <= 10; ++i) marks.push_back (i % 2 ? "" : juce::String (i));
            g.setFont (faces.font (theme.label, 9.5f));
            const int n = marks.empty() ? 11 : (int) marks.size();
            for (int i = 0; i < n; ++i)
            {
                const float ang = ((float) i / (float) (n - 1) * 2 - 1) * kSweep;
                const bool here = control.kind == Kind::step && i == (int) std::lround (getValue());
                g.setColour (here ? juce::Colour (theme.accent).interpolatedWith (ink, theme.accent == 0xfff0e6c4 ? 1.0f : 0.25f) : ink.withAlpha (0.75f));
                g.drawLine ({ at (ang, r + 2.5f), at (ang, r + (marks.empty() ? 6.0f : 5.0f)) }, i == n / 2 && marks.empty() ? 1.8f : 1.0f);
                if (! marks.empty()) g.drawText (marks[(size_t) i], juce::Rectangle<float> (30, 11).withCentre (at (ang, r + (place.outer ? 15.0f : 12.5f))), juce::Justification::centred, false);
            }
        }
        drawKnob (g, c, r, a, place.style, juce::Colour (place.colour));
    }
    const Place place;
private:
    const Control& control; const Theme& theme; const Typefaces& faces;
};

class Fader final : public juce::Slider
{
public:
    Fader (const Control& c, const Theme& th, juce::Colour cap) : theme (th), capColour (cap)
    {
        setSliderStyle (LinearVertical); setTextBoxStyle (NoTextBox, false, 0, 0); setRange (c.lo, c.hi, 0.1); setDoubleClickReturnValue (true, 0); setSliderSnapsToMousePosition (false);
        setMouseDragSensitivity (90);
    }
    void paint (juce::Graphics& g) override
    {
        auto b = getLocalBounds().toFloat(); const float x = b.getCentreX(), cap = 11, top = cap / 2 + 1, h = b.getHeight() - cap - 2;
        const juce::Colour ink (theme.ink);
        g.setColour (ink.withAlpha (0.28f)); g.drawHorizontalLine ((int) (top + h / 2), b.getX() + 1, b.getRight() - 1);
        g.setColour (juce::Colour (0xff050506)); g.fillRoundedRectangle (x - 1.5f, top - 2, 3, h + 4, 1.5f);
        const float y = top + h * (1 - (float) valueToProportionOfLength (getValue())), w = std::min (16.0f, b.getWidth() - 4);
        const juce::Rectangle<float> r (x - w / 2, y - cap / 2, w, cap);
        g.setColour (juce::Colours::black.withAlpha (0.35f)); g.fillRoundedRectangle (r.translated (0.8f, 2), 2);
        g.setGradientFill (juce::ColourGradient (capColour.brighter (0.45f), 0, r.getY(), capColour.darker (0.6f), 0, r.getBottom(), false)); g.fillRoundedRectangle (r, 2);
        const bool moved = std::abs (getValue()) > 0.05;
        g.setColour (moved ? juce::Colour (theme.lamp) : juce::Colours::white.withAlpha (0.9f)); g.fillRect (r.getX() + 1.5f, y - 1, w - 3, 2.0f);
    }
private:
    const Theme& theme; juce::Colour capColour;
};

class Switch final : public juce::Component, public juce::SettableTooltipClient
{
public:
    Switch (SwitchStyle s, const Theme& t) : style (s), theme (t) { setMouseCursor (juce::MouseCursor::PointingHandCursor); }
    std::function<void()> onClick;
    void setOn (bool o) { if (o != on) { on = o; repaint(); } }
    void mouseUp (const juce::MouseEvent& e) override { if (getLocalBounds().contains (e.getPosition()) && onClick) onClick(); }
    void paint (juce::Graphics& g) override
    {
        const auto b = getLocalBounds().toFloat(); const auto c = b.getCentre(); const juce::Colour lamp (theme.lamp);
        auto glow = [&] (juce::Point<float> p, float r) { if (on) { g.setGradientFill (juce::ColourGradient (lamp.withAlpha (0.55f), p.x, p.y, lamp.withAlpha (0.0f), p.x + r * 2.4f, p.y, true)); g.fillEllipse (p.x - r * 2.4f, p.y - r * 2.4f, r * 4.8f, r * 4.8f); }
                                                         g.setColour (on ? lamp.brighter (0.3f) : lamp.darker (2.2f)); g.fillEllipse (p.x - r, p.y - r, r * 2, r * 2); };
        if (style == SwitchStyle::bat)
        {
            g.setColour (juce::Colour (0xff3c3f45)); g.fillEllipse (c.x - 9, c.y - 9, 18, 18);
            g.setGradientFill (juce::ColourGradient (juce::Colour (0xffe6e8ec), c.x - 7, c.y - 7, juce::Colour (0xff767b84), c.x + 7, c.y + 7, false)); g.fillEllipse (c.x - 7, c.y - 7, 14, 14);
            const float dy = on ? -11.0f : 11.0f;
            g.setColour (juce::Colours::black.withAlpha (0.4f)); g.drawLine (c.x + 1.5f, c.y + 1.5f, c.x + 1.5f, c.y + dy + 2, 7);
            g.setGradientFill (juce::ColourGradient (juce::Colour (0xfff7f8fa), c.x - 4, 0, juce::Colour (0xff8b9099), c.x + 4, 0, false));
            juce::Path p; p.addRoundedRectangle (c.x - 2.6f, std::min (c.y, c.y + dy), 5.2f, 11, 2.5f); p.addEllipse (c.x - 4, c.y + dy - 4, 8, 8); g.fillPath (p);
            if (on) { g.setColour (lamp); g.fillEllipse (c.x + 10, c.y - 13, 4.5f, 4.5f); }
        }
        else if (style == SwitchStyle::push)
        {
            const auto r = b.withSizeKeepingCentre (20, 20);
            g.setColour (juce::Colours::black.withAlpha (0.5f)); g.fillRoundedRectangle (r.expanded (1.5f), 4);
            const juce::Colour body = on ? lamp : juce::Colour (0xff6c7078);
            g.setGradientFill (juce::ColourGradient (body.brighter (0.35f), 0, r.getY(), body.darker (0.5f), 0, r.getBottom(), false)); g.fillRoundedRectangle (r, 3);
            if (on) { g.setColour (lamp.withAlpha (0.25f)); g.fillRoundedRectangle (r.expanded (4), 6); }
        }
        else
        {
            const auto r = b.withSizeKeepingCentre (26, 16).translated (0, 4);
            g.setColour (juce::Colours::black.withAlpha (0.45f)); g.fillRoundedRectangle (r.translated (0, 1.5f), 3);
            g.setGradientFill (juce::ColourGradient (juce::Colour (0xff5a5f67), 0, r.getY(), juce::Colour (0xff23262b), 0, r.getBottom(), false)); g.fillRoundedRectangle (r, 3);
            glow ({ c.x, r.getY() - 6 }, 2.8f);
        }
    }
private:
    SwitchStyle style; const Theme& theme; bool on = false;
};

// ---------------------------------------------------------------- one rack slot
class SlotFace final : public juce::Component
{
public:
    static constexpr int W = 1000, H = 160;
    SlotFace (int s, RaqControls& c, const Typefaces& f) : slot (s), controls (c), faces (f) { setSize (W, H); }
    std::function<void (int)> onPick;       // -1: the menu; -2 / +2: move the unit up or down

    void setUnit (int u)
    {
        if (u == unit) return;
        unit = u; dials.clear(); faders.clear(); switches.clear();
        if (u >= 0) build();
        repaint();
    }
    int shownUnit() const { return unit; }

    // follows the controls (automation, presets)
    void sync()
    {
        if (unit < 0) return;
        bool changed = false;
        auto follow = [&] (juce::Slider& s, int id) { const double v = controls.get (id); if (std::abs (s.getValue() - v) > 1e-4) { s.setValue (v, juce::dontSendNotification); changed = true; } };
        for (auto& d : dials) follow (*d.w, d.id);
        for (auto& f : faders) follow (*f.w, target (f.id));
        for (auto& s : switches) s.w->setOn (controls.get (s.id) > 0.5f);
        if (changed) repaint();
        const bool in = controls.get (param (unit, cIn)) > 0.5f;
        if (in != lit) { lit = in; repaint(); }
    }

    void mouseUp (const juce::MouseEvent& e) override
    {
        if (! e.mouseWasClicked() || onPick == nullptr) return;
        if (e.x < 34 && e.y > 44 && e.y < 80) onPick (-2);
        else if (e.x < 34 && e.y >= 80 && e.y < 116) onPick (2);
        else if (unit < 0 || (e.x >= 34 && e.x < 180)) onPick (-1);
    }
    void mouseMove (const juce::MouseEvent& e) override
    {
        const bool hot = unit < 0 || e.x < 180;
        setMouseCursor (hot ? juce::MouseCursor::PointingHandCursor : juce::MouseCursor::NormalCursor);
    }

    void paint (juce::Graphics& g) override
    {
        const auto b = getLocalBounds().toFloat();
        g.setColour (juce::Colour (0xff050505)); g.fillAll();
        const auto panel = b.reduced (2, 1.5f);
        if (unit < 0) { paintBlank (g, panel); return; }
        const auto& t = themeOf (unit);
        const juce::Colour ink (t.ink), accent (t.accent);
        paintPanel (g, panel, t);

        // the name plate
        juce::Rectangle<float> plate (40, 16, 138, 128);
        paintPlate (g, plate, t);

        // band separators and headings
        g.setFont (faces.font (t.label, 11));
        paintArtwork (g, t);

        for (auto& d : dials)
        {
            const auto& p = d.w->place; const auto& c = table().c[(size_t) d.id];
            const float m = Dial::margin (c, p), top = p.y - p.d / 2 - m;
            g.setColour (ink); g.setFont (faces.font (t.label, 11));
            const bool rowed = p.local == cDrive || p.local == cTrim;
            if (! p.inner)
            {
                juce::String label = p.outer ? label2 (p.local) : juce::String (c.label);
                g.drawText (label, juce::Rectangle<float> (92, 12).withCentre ({ p.x, top - 7 }), juce::Justification::centred, false);
            }
            // the reading under the knob; a concentric pair shows both, frequency then gain
            if (p.inner) continue;
            juce::String read;
            if (p.outer) { read = valueText (d.id, controls.get (d.id)); if (c.kind == Kind::step) read << (read.endsWith ("k") ? "Hz" : " Hz"); const auto gainId = d.id + 1; auto gv = valueText (gainId, controls.get (gainId)); if (! gv.contains ("dB")) gv << " dB"; read << "  " << gv; }
            else if (c.kind != Kind::step) read = valueText (d.id, controls.get (d.id));
            g.setFont (faces.font (t.label, rowed ? 10.0f : 11.0f)); g.setColour (ink.withAlpha (0.8f));
            const float ry = p.y + p.d / 2 + (c.unit.empty() ? 16.0f : p.outer && c.kind == Kind::step ? 16.0f : 11.0f);
            g.drawText (read, juce::Rectangle<float> (120, 12).withCentre ({ p.x, ry + (p.outer ? 3.0f : 0.0f) }), juce::Justification::centred, false);
        }
        g.setFont (faces.font (t.label, 10));
        for (auto& s : switches)
        {
            const auto sb = s.w->getBounds().toFloat();
            g.setColour (ink);
            const auto& c = table().c[(size_t) s.id];
            const int local = s.id - param (unit, 0);
            if (local == cIn) g.drawText ("IN", juce::Rectangle<float> (40, 12).withCentre ({ sb.getCentreX() - 26, sb.getCentreY() + 2 }), juce::Justification::centred, false);
            else if (sb.getCentreY() > 120) g.drawText (c.label, juce::Rectangle<float> (sb.getCentreX() - 60, sb.getY() - 4, 46, sb.getHeight()), juce::Justification::centredRight, false);
            else g.drawText (c.label, juce::Rectangle<float> (64, 12).withCentre ({ sb.getCentreX(), sb.getY() - 6 }), juce::Justification::centred, false);
        }
        if (! faders.empty()) paintFaderText (g, t);
        if (! lit) { g.setColour (juce::Colours::black.withAlpha (0.30f)); g.fillRect (182.0f, 3.0f, 690.0f, b.getHeight() - 6); }
        juce::ignoreUnused (accent);
    }

private:
    template <class T> struct Item { int id; std::unique_ptr<T> w; };
    int slot, unit = -1;
    RaqControls& controls; const Typefaces& faces;
    std::vector<Item<Dial>> dials; std::vector<Item<Fader>> faders; std::vector<Item<Switch>> switches;
    bool lit = true;

    bool dual() const { return unit == uSnapDual31 || unit == uSnapDual15; }
    int bandCount() const { return unit == uSnapDual15 ? 15 : 31; }
    // with LINK on, channel B's faders are channel A's
    int target (int id)
    {
        if (! dual() || controls.get (param (unit, cOwn + 2)) < 0.5f) return id;
        const int b0 = param (unit, cOwn + 3 + bandCount());
        return id >= b0 ? id - bandCount() : id;
    }
    juce::String label2 (int local) const
    {
        const auto& c = table().c[(size_t) param (unit, local + 1)]; return juce::String (c.label);
    }

    template <class S> void wire (S& s, int id)
    {
        s.setValue (controls.get (target (id)), juce::dontSendNotification);
        s.setTooltip (table().c[(size_t) id].name);
        s.onDragStart = [this, id] { controls.begin (target (id)); };
        s.onDragEnd = [this, id] { controls.end (target (id)); };
        s.onValueChange = [this, id, &s] { controls.set (target (id), (float) s.getValue()); repaint(); };
        addAndMakeVisible (s);
    }
    void addSwitch (int local, float x, float y, SwitchStyle st)
    {
        const int id = param (unit, local);
        auto w = std::make_unique<Switch> (st, themeOf (unit));
        w->setBounds (juce::Rectangle<float> (34, 36).withCentre ({ x, y }).toNearestInt());
        w->setOn (controls.get (id) > 0.5f); w->setTooltip (table().c[(size_t) id].name);
        w->onClick = [this, id] { controls.tap (id, controls.get (id) > 0.5f ? 0.0f : 1.0f); sync(); repaint(); };
        addAndMakeVisible (*w); switches.push_back ({ id, std::move (w) });
    }
    void build()
    {
        const auto& t = themeOf (unit);
        for (const auto& p : placesOf (unit))
        {
            const int id = param (unit, p.local); const auto& c = table().c[(size_t) id];
            if (c.kind == Kind::toggle) { addSwitch (p.local, p.x, p.y, t.sw); continue; }
            auto w = std::make_unique<Dial> (p, c, t, faces);
            w->setBounds (juce::Rectangle<float> (p.d + 2 * Dial::margin (c, p) + 6, p.d + 2 * Dial::margin (c, p) + 6).withCentre ({ p.x, p.y }).toNearestInt());
            wire (*w, id); dials.push_back ({ id, std::move (w) });
        }
        addSwitch (cIn, 930, 130, t.sw);
        if (unit == uSnapDual31 || unit == uSnapDual15 || unit == uRoadcase)
        {
            addSwitch (cOwn, 206, dual() ? 34.0f : 52.0f, t.sw); addSwitch (cOwn + 1, 206, dual() ? 84.0f : 112.0f, t.sw); if (dual()) addSwitch (cOwn + 2, 206, 132, t.sw);
            const int n = bandCount(), rows = dual() ? 2 : 1, own = dual() ? 3 : 2;
            const juce::Colour cap (unit == uRoadcase ? 0xffe9b62a : unit == uSnapDual15 ? 0xff30343a : 0xff24272c);
            for (int r = 0; r < rows; ++r)
                for (int i = 0; i < n; ++i)
                {
                    const int id = param (unit, cOwn + own + r * n + i);
                    auto w = std::make_unique<Fader> (table().c[(size_t) id], t, cap);
                    w->setBounds (faderBounds (r, i).toNearestInt()); wire (*w, id); faders.push_back ({ id, std::move (w) });
                }
        }
        lit = controls.get (param (unit, cIn)) > 0.5f;
    }
    juce::Rectangle<float> faderBounds (int row, int i) const
    {
        const float x0 = 250, x1 = 866, w = (x1 - x0) / (float) bandCount();
        return dual() ? juce::Rectangle<float> (x0 + w * (float) i, row == 0 ? 7.0f : 87.0f, w, 66) : juce::Rectangle<float> (x0 + w * (float) i, 18, w, 112);
    }
    void paintFaderText (juce::Graphics& g, const Theme& t)
    {
        g.setColour (juce::Colour (t.ink)); g.setFont (faces.font (t.label, bandCount() == 15 ? 10.0f : 8.5f));
        for (int i = 0; i < bandCount(); ++i)
        {
            const auto b = faderBounds (0, i); const float y = dual() ? 80.0f : 139.0f;
            g.drawText (table().c[(size_t) faders[(size_t) i].id].label, juce::Rectangle<float> (b.getWidth() + 6, 11).withCentre ({ b.getCentreX(), y }), juce::Justification::centred, false);
        }
        const juce::String full = controls.get (param (unit, cOwn)) > 0.5f ? "6" : "12";
        g.setFont (faces.font (t.label, 9));
        for (int r = 0; r < (dual() ? 2 : 1); ++r)
        {
            const auto b = faderBounds (r, 0);
            auto mark = [&] (const juce::String& s, float y) { g.drawText (s, juce::Rectangle<float> (22, 10).withCentre ({ 238, y }), juce::Justification::centredRight, false); };
            mark ("+" + full, b.getY() + 6); mark ("0", b.getCentreY()); mark ("-" + full, b.getBottom() - 6);
            if (dual()) { g.setFont (faces.font (t.label, 13)); g.drawText (r == 0 ? "A" : "B", juce::Rectangle<float> (12, 14).withCentre ({ 240, b.getCentreY() - (r == 0 ? 16.0f : -16.0f) }), juce::Justification::centred, false); g.setFont (faces.font (t.label, 9)); }
        }
    }

    static void screw (juce::Graphics& g, float x, float y, float a)
    {
        g.setGradientFill (juce::ColourGradient (juce::Colour (0xffd5d8dc), x - 5, y - 5, juce::Colour (0xff5b6068), x + 5, y + 5, false)); g.fillEllipse (x - 5.5f, y - 5.5f, 11, 11);
        g.setColour (juce::Colour (0xff222428));
        for (float k : { a, a + 1.5708f }) g.drawLine (x - std::cos (k) * 3.4f, y - std::sin (k) * 3.4f, x + std::cos (k) * 3.4f, y + std::sin (k) * 3.4f, 1.5f);
    }
    void paintPanel (juce::Graphics& g, juce::Rectangle<float> b, const Theme& t)
    {
        const juce::Colour top (t.top), bottom (t.bottom);
        g.setGradientFill (juce::ColourGradient (top, 0, b.getY(), bottom, 0, b.getBottom(), false)); g.fillRoundedRectangle (b, 3);
        juce::Random rnd (unit * 31 + 5);
        const bool light = top.getPerceivedBrightness() > 0.6f;
        if (t.finish == Finish::brushed)
            for (int i = 0; i < 150; ++i) { g.setColour ((rnd.nextBool() ? juce::Colours::white : juce::Colours::black).withAlpha (0.015f + rnd.nextFloat() * (light ? 0.05f : 0.03f))); g.drawHorizontalLine ((int) (b.getY() + rnd.nextFloat() * b.getHeight()), b.getX(), b.getRight()); }
        else if (t.finish == Finish::crackle)
            for (int i = 0; i < 1500; ++i) { g.setColour (juce::Colours::white.withAlpha (0.02f + rnd.nextFloat() * 0.05f)); g.fillRect (b.getX() + rnd.nextFloat() * b.getWidth(), b.getY() + rnd.nextFloat() * b.getHeight(), 1.4f, 1.4f); }
        else if (t.finish == Finish::gloss)
        {
            juce::Path p; p.addRectangle (b.getX(), b.getY(), b.getWidth(), b.getHeight() * 0.42f);
            g.setGradientFill (juce::ColourGradient (juce::Colours::white.withAlpha (0.10f), 0, b.getY(), juce::Colours::white.withAlpha (0.01f), 0, b.getY() + b.getHeight() * 0.42f, false)); g.fillPath (p);
        }
        else if (t.finish == Finish::enamel)
        {
            g.setGradientFill (juce::ColourGradient (juce::Colours::white.withAlpha (0.10f), b.getCentreX(), b.getY() - 40, juce::Colours::transparentWhite, b.getCentreX() + 480, b.getY() + 60, true)); g.fillRoundedRectangle (b, 3);
        }
        g.setColour (juce::Colours::white.withAlpha (light ? 0.6f : 0.14f)); g.drawHorizontalLine ((int) b.getY() + 1, b.getX() + 2, b.getRight() - 2);
        g.setColour (juce::Colours::black.withAlpha (0.45f)); g.drawHorizontalLine ((int) b.getBottom() - 1, b.getX() + 2, b.getRight() - 2);
        for (float x : { 18.0f, 982.0f }) for (float y : { 18.0f, 142.0f }) screw (g, x, y, x * 0.7f + y + (float) unit);
        // the move arrows in the left ear
        g.setColour (juce::Colour (t.ink).withAlpha (0.55f));
        juce::Path up, down; up.addTriangle (12, 70, 24, 70, 18, 61); down.addTriangle (12, 90, 24, 90, 18, 99); g.fillPath (up); g.fillPath (down);
    }
    void paintPlate (juce::Graphics& g, juce::Rectangle<float> r, const Theme& t)
    {
        const juce::Colour ink (t.ink), accent (t.accent); const auto& info = units()[(size_t) unit];
        const juce::String name (info.name);
        // the name in one or two lines, in the unit's own lettering
        const auto first = name.upToFirstOccurrenceOf (" ", false, false), rest = name.fromFirstOccurrenceOf (" ", false, false);
        const bool light = juce::Colour (t.top).getPerceivedBrightness() > 0.6f;
        switch (unit)
        {
            case uMarlow:   g.setColour (accent); g.fillRect (r.getX(), 30.0f, 4.0f, 58.0f); break;
            case uBluebell: g.setColour (ink.withAlpha (0.8f)); g.drawRoundedRectangle (r.getX(), 24, 134, 72, 8, 1.4f); g.drawRoundedRectangle (r.getX() + 3, 27, 128, 66, 6, 0.6f); break;
            case uIvory:    g.setColour (juce::Colour (0xff8d1f1f)); g.fillRect (r.getX() + 8, 90.0f, 118.0f, 2.0f); break;
            case uRoadcase: { g.setColour (accent); for (int i = 0; i < 9; ++i) { juce::Path p; const float x = r.getX() + 6 + 14.0f * (float) i; p.addQuadrilateral (x, 102, x + 7, 102, x + 1, 110, x - 6, 110); g.fillPath (p); } break; }
            case uRidgeline: { juce::Path p; p.startNewSubPath (r.getX() + 6, 34); for (int i = 0; i < 6; ++i) { p.lineTo (r.getX() + 6 + 20.0f * (float) i, 34 - (i % 2 ? 8.0f : 0.0f)); p.lineTo (r.getX() + 26 + 20.0f * (float) i, 34 - (i % 2 ? 8.0f : 0.0f)); } g.setColour (accent); g.strokePath (p, juce::PathStrokeType (2.2f)); break; }
            case uSkylark:  { for (int i = 0; i < 3; ++i) { juce::Path p; const float x = r.getX() + 88, y = 40; p.addCentredArc (x, y, 10.0f + 7 * (float) i, 10.0f + 7 * (float) i, 0, 0.2f, 1.5f, true); g.setColour (accent.withAlpha (0.9f - 0.25f * (float) i)); g.strokePath (p, juce::PathStrokeType (2.4f)); } break; }
            case uVoltaic:  { juce::Path p; p.startNewSubPath (r.getX() + 112, 24); p.lineTo (r.getX() + 98, 50); p.lineTo (r.getX() + 108, 50); p.lineTo (r.getX() + 100, 74); p.lineTo (r.getX() + 122, 42); p.lineTo (r.getX() + 111, 42); p.lineTo (r.getX() + 120, 24); p.closeSubPath(); g.setColour (accent); g.fillPath (p); break; }
            case uHalden:   g.setColour (accent); g.drawHorizontalLine (92, r.getX() + 6, r.getX() + 128); g.drawHorizontalLine (94, r.getX() + 6, r.getX() + 128); break;
            case uAtelier:  g.setColour (accent); g.drawEllipse (r.getX() + 102, 26, 24, 24, 1.4f); g.drawEllipse (r.getX() + 108, 32, 12, 12, 1.4f); break;
            default:        g.setColour (juce::Colour (t.lamp)); g.fillRoundedRectangle (r.getX() + 6, 94, 40, 3, 1.5f); break;
        }
        const auto just = unit == uBluebell || unit == uIvory ? juce::Justification::centred : juce::Justification::centredLeft;
        const float ix = just == juce::Justification::centred ? 0.0f : 10.0f;
        g.setColour (ink); g.setFont (faces.font (t.title, t.titleSize + 3));
        g.drawText (first, juce::Rectangle<float> (r.getX() + ix, 34, 134 - ix, 26), just, false);
        g.setColour (light || unit == uBluebell ? ink : accent.interpolatedWith (ink, 0.35f)); g.setFont (faces.font (t.title, t.titleSize - 1));
        g.drawText (rest, juce::Rectangle<float> (r.getX() + ix, 60, 134 - ix, 24), just, false);
        g.setColour (ink.withAlpha (0.8f)); g.setFont (faces.font (t.label, 10));
        g.drawFittedText (info.type, juce::Rectangle<float> (r.getX() + ix, 112, 134 - ix, 14).toNearestInt(), just, 1, 0.7f);
        g.setColour (ink.withAlpha (0.55f)); g.setFont (faces.font (t.label, 9));
        g.drawText ("uFx Audio", juce::Rectangle<float> (r.getX() + ix, 127, 100, 12), juce::Justification::centredLeft, false);
        juce::Path tri; tri.addTriangle (r.getX() + 118, 131, r.getX() + 128, 131, r.getX() + 123, 137); g.fillPath (tri);
    }
    void paintArtwork (juce::Graphics& g, const Theme& t)
    {
        const juce::Colour ink (t.ink), accent (t.accent);
        auto rule = [&] (float x) { g.setColour (ink.withAlpha (0.22f)); g.drawLine (x, 18, x, 142, 1); };
        rule (868);
        switch (unit)
        {
            case uMarlow: rule (444); rule (658); break;
            case uBluebell: case uIvory:
                rule (448); g.setColour (ink); g.setFont (faces.font (t.label, 12));
                g.drawText ("LOW FREQUENCY", 186, 8, 260, 13, juce::Justification::centred); g.drawText ("HIGH FREQUENCY", 452, 8, 412, 13, juce::Justification::centred);
                break;
            case uRidgeline: rule (382); rule (532); rule (738); break;
            case uSkylark:
            {
                juce::Path p; p.addRoundedRectangle (640, 10, 220, 140, 10); g.setColour (juce::Colours::white.withAlpha (0.10f)); g.fillPath (p); g.setColour (accent.withAlpha (0.7f)); g.strokePath (p, juce::PathStrokeType (1.4f));
                break;
            }
            case uVoltaic:
                g.setColour (accent.withAlpha (0.55f)); g.fillRect (186.0f, 148.0f, 674.0f, 1.5f); g.fillRect (186.0f, 10.0f, 674.0f, 1.5f);
                break;
            case uSnapParam: rule (412); rule (640); break;
            case uHalden: rule (354); rule (524); rule (694); break;
            case uAtelier: rule (398); rule (572); rule (794); break;
            default: break;
        }
    }
    void paintBlank (juce::Graphics& g, juce::Rectangle<float> b)
    {
        g.setGradientFill (juce::ColourGradient (juce::Colour (0xff202225), 0, b.getY(), juce::Colour (0xff141517), 0, b.getBottom(), false)); g.fillRoundedRectangle (b, 3);
        for (int r = 0; r < 3; ++r) for (int i = 0; i < 30; ++i)
        {
            const juce::Rectangle<float> v (66 + 29.4f * (float) i, 24 + 44.0f * (float) r, 18, 24);
            g.setColour (juce::Colour (0xff08090a)); g.fillRoundedRectangle (v, 5); g.setColour (juce::Colours::white.withAlpha (0.06f)); g.drawRoundedRectangle (v.translated (0, 1), 5, 1);
        }
        for (float x : { 18.0f, 982.0f }) for (float y : { 18.0f, 142.0f }) screw (g, x, y, x + y);
        const auto lab = b.withSizeKeepingCentre (270, 34); g.setColour (juce::Colour (0xff2a2d31)); g.fillRoundedRectangle (lab, 5);
        g.setColour (juce::Colour (0xffd8dbe0)); g.setFont (faces.font (Type::russo, 14)); g.drawText ("Slot " + juce::String (slot + 1) + ": click to add an EQ", lab, juce::Justification::centred, false);
    }
};

// ---------------------------------------------------------------- the whole rack
class RaqFace final : public juce::Component, private juce::Timer
{
public:
    static constexpr int W = 1000, header = 92, H = header + kSlots * SlotFace::H;

    RaqFace (Processor& e, RaqControls& c) : engine (e), controls (c)
    {
        setLookAndFeel (&look);
        for (int s = 0; s < kSlots; ++s)
        {
            auto f = std::make_unique<SlotFace> (s, controls, faces);
            f->setBounds (0, header + s * SlotFace::H, W, SlotFace::H);
            f->onPick = [this, s] (int what) { if (what == -1) menu (s); else move (s, what / 2); };
            addAndMakeVisible (*f); slots[(size_t) s] = std::move (f);
        }
        const float x[] = { 850, 944 };
        for (int i = 0; i < 2; ++i)
        {
            const int id = pInput + i; const Place p { 0, x[i], 40, 38, KnobStyle::cap, 0xff3d434b };
            auto d = std::make_unique<Dial> (p, table().c[(size_t) id], headTheme, faces);
            d->setBounds (juce::Rectangle<float> (64, 64).withCentre ({ x[i], 40 }).toNearestInt());
            auto* w = d.get();
            w->onDragStart = [this, id] { controls.begin (id); }; w->onDragEnd = [this, id] { controls.end (id); };
            w->onValueChange = [this, id, w] { controls.set (id, (float) w->getValue()); repaint (0, 0, W, header); };
            addAndMakeVisible (*w); gains[(size_t) i] = std::move (d);
        }
        presetsButton.setButtonText ("RACKS"); presetsButton.setTooltip ("Starting racks");
        presetsButton.onClick = [this] { presetMenu(); };
        presetsButton.setBounds (206, 52, 84, 24); addAndMakeVisible (presetsButton);
        for (int i = 0; i < 170; ++i) hz.push_back (20.0 * std::pow (1000.0, i / 169.0));
        setSize (W, H);
        refresh(); startTimerHz (30);
    }
    ~RaqFace() override { setLookAndFeel (nullptr); }

    void applyPreset (int i)
    {
        const auto& c = table().c;
        std::vector<float> v; for (auto& k : c) v.push_back (k.def);
        for (auto& [id, x] : presets()[(size_t) i].set) if (const int k = findParam (id); k >= 0) v[(size_t) k] = x;
        for (int k = 0; k < (int) c.size(); ++k) if (std::abs (controls.get (k) - v[(size_t) k]) > 1e-5f) controls.tap (k, v[(size_t) k]);
        refresh();
    }
    void refresh()
    {
        for (int s = 0; s < kSlots; ++s) { slots[(size_t) s]->setUnit (engineUnit (s)); slots[(size_t) s]->sync(); }
        for (int i = 0; i < 2; ++i) gains[(size_t) i]->setValue (controls.get (pInput + i), juce::dontSendNotification);
        std::vector<float> now ((size_t) kParamsTotal()); for (int i = 0; i < (int) now.size(); ++i) now[(size_t) i] = engine.get (i);
        if (now != seen || engine.sampleRate() != seenRate)
        {
            seen = std::move (now); seenRate = engine.sampleRate();
            total.assign (hz.size(), 0);
            for (int s = 0; s < kSlots; ++s)
            {
                auto& cu = curve[(size_t) s]; cu.assign (hz.size(), 0);
                if (const int u = engine.slotUnit (s); u >= 0) engine.addCurve (u, hz, cu);
                for (size_t k = 0; k < hz.size(); ++k) total[k] += cu[k];
            }
            repaint (0, 0, W, header);
        }
    }

    void paint (juce::Graphics& g) override
    {
        g.setGradientFill (juce::ColourGradient (juce::Colour (0xff2c2f34), 0, 0, juce::Colour (0xff15171a), 0, (float) header, false)); g.fillRect (0, 0, W, header);
        g.setFont (faces.font (Type::russo, 50)); g.setColour (juce::Colour (0xfff3f4f6)); g.drawText ("Ra", 22, 8, 80, 54, juce::Justification::centredLeft);
        const float w = juce::GlyphArrangement::getStringWidth (faces.font (Type::russo, 50), "Ra");
        g.setColour (juce::Colour (0xffff7a2f)); g.drawText ("Q", 22 + (int) w, 8, 60, 54, juce::Justification::centredLeft);
        g.setFont (faces.font (Type::barlow, 14)); g.setColour (juce::Colour (0xffaeb4bd)); g.drawText ("uFx Audio  |  the outboard EQ strip", 24, 62, 182, 16, juce::Justification::centredLeft);

        const juce::Rectangle<float> r (310, 8, 480, 76);
        g.setColour (juce::Colour (0xff07090b)); g.fillRoundedRectangle (r, 5);
        g.setFont (faces.font (Type::barlow, 10));
        auto xOf = [&] (double f) { return r.getX() + r.getWidth() * (float) (std::log (f / 20) / std::log (1000.0)); };
        auto yOf = [&] (double d) { return r.getCentreY() - (float) std::clamp (d, -19.0, 19.0) / 19.0f * r.getHeight() * 0.5f; };
        for (double f : { 50.0, 100.0, 200.0, 500.0, 1000.0, 2000.0, 5000.0, 10000.0 })
        {
            g.setColour (juce::Colours::white.withAlpha (0.08f)); g.drawVerticalLine ((int) xOf (f), r.getY(), r.getBottom());
            g.setColour (juce::Colours::white.withAlpha (0.4f)); g.drawText (hzText (f), juce::Rectangle<float> (30, 10).withCentre ({ xOf (f) + 11, r.getBottom() - 6 }), juce::Justification::centred, false);
        }
        for (double d : { -12.0, 0.0, 12.0 }) { g.setColour (juce::Colours::white.withAlpha (d == 0 ? 0.25f : 0.1f)); g.drawHorizontalLine ((int) yOf (d), r.getX(), r.getRight());
                                                g.setColour (juce::Colours::white.withAlpha (0.4f)); g.drawText ((d > 0 ? "+" : "") + juce::String ((int) d), juce::Rectangle<float> (r.getX() + 3, yOf (d) - 11, 24, 10), juce::Justification::centredLeft, false); }
        auto trace = [&] (const std::vector<double>& c) { juce::Path p; for (size_t k = 0; k < c.size(); ++k) { const juce::Point<float> pt (xOf (hz[k]), yOf (c[k])); if (k == 0) p.startNewSubPath (pt); else p.lineTo (pt); } return p; };
        {
            juce::Graphics::ScopedSaveState save (g); g.reduceClipRegion (r.toNearestInt());
            for (int s = 0; s < kSlots; ++s) if (const int u = slots[(size_t) s]->shownUnit(); u >= 0 && ! curve[(size_t) s].empty()) { g.setColour (juce::Colour (themeOf (u).accent).withAlpha (0.75f)); g.strokePath (trace (curve[(size_t) s]), juce::PathStrokeType (1.2f)); }
            if (! total.empty()) { g.setColour (juce::Colours::white); g.strokePath (trace (total), juce::PathStrokeType (2.0f)); }
        }
        g.setFont (faces.font (Type::barlow, 11));
        for (int i = 0; i < 2; ++i)
        {
            const float x = i == 0 ? 850.0f : 944.0f;
            g.setColour (juce::Colour (0xffd8dbe0)); g.drawText (i == 0 ? "INPUT" : "OUTPUT", juce::Rectangle<float> (60, 11).withCentre ({ x, 8 }), juce::Justification::centred, false);
            g.drawText (valueText (pInput + i, controls.get (pInput + i)), juce::Rectangle<float> (60, 12).withCentre ({ x, 70 }), juce::Justification::centred, false);
            const juce::Rectangle<float> m (x - 36, 79, 72, 6); g.setColour (juce::Colour (0xff07090b)); g.fillRoundedRectangle (m, 2);
            const float db = juce::jlimit (-48.0f, 3.0f, (float) gainToDb (level[(size_t) i])), f = (db + 48) / 51;
            g.setColour (db > -0.1f ? juce::Colour (0xffff3b30) : db > -9 ? juce::Colour (0xffffc52e) : juce::Colour (0xff41d06a)); g.fillRoundedRectangle (m.withWidth (m.getWidth() * f), 2);
        }
    }

private:
    struct Look final : juce::LookAndFeel_V4
    {
        Look()
        {
            setColour (juce::TextButton::buttonColourId, juce::Colour (0xff3a3f46)); setColour (juce::TextButton::textColourOffId, juce::Colour (0xfff0f1f3));
            setColour (juce::PopupMenu::backgroundColourId, juce::Colour (0xff1b1d21)); setColour (juce::PopupMenu::highlightedBackgroundColourId, juce::Colour (0xffd9622a));
        }
    };
    Look look;
    Typefaces faces;
    Theme headTheme { Type::russo, 14, Type::barlow, 0, 0, 0xffd8dbe0, 0xffff7a2f, 0xffff7a2f, Finish::satin, SwitchStyle::led, KnobStyle::cap, 0xff3d434b };
    Processor& engine; RaqControls& controls;
    std::array<std::unique_ptr<SlotFace>, kSlots> slots;
    std::array<std::unique_ptr<Dial>, 2> gains;
    juce::TextButton presetsButton;
    juce::TooltipWindow tips { this, 900 };
    std::vector<double> hz, total; std::array<std::vector<double>, kSlots> curve;
    std::vector<float> seen; double seenRate = 0;
    std::array<float, 2> level { 0, 0 };

    int engineUnit (int s) const { return engine.slotUnit (s); }

    void place (int s, int unitPlusOne)
    {
        // a unit exists once: if another slot has it, the two trade places
        const float here = controls.get (pSlot1 + s);
        for (int k = 0; k < kSlots; ++k) if (k != s && unitPlusOne > 0 && (int) std::lround (controls.get (pSlot1 + k)) == unitPlusOne) controls.tap (pSlot1 + k, here);
        controls.tap (pSlot1 + s, (float) unitPlusOne); refresh();
    }
    void move (int s, int by) { const int k = s + by; if (k >= 0 && k < kSlots) { const float a = controls.get (pSlot1 + s), b = controls.get (pSlot1 + k); controls.tap (pSlot1 + s, b); controls.tap (pSlot1 + k, a); refresh(); } }
    void menu (int s)
    {
        juce::PopupMenu m; const int now = (int) std::lround (controls.get (pSlot1 + s));
        auto group = [&] (const char* n, std::initializer_list<int> us) { m.addSectionHeader (n); for (int u : us) m.addItem (u + 2, juce::String (units()[(size_t) u].name) + "   " + units()[(size_t) u].type, true, now == u + 1); };
        group ("Console", { uMarlow, uRidgeline, uHalden }); group ("Tube, passive", { uBluebell, uIvory });
        group ("Air and colour", { uSkylark, uVoltaic, uAtelier }); group ("Surgical", { uSnapParam }); group ("Graphic", { uSnapDual31, uSnapDual15, uRoadcase });
        m.addSeparator(); m.addItem (1, "Empty slot", true, now == 0);
        m.setLookAndFeel (&look);
        m.showMenuAsync (juce::PopupMenu::Options().withTargetComponent (slots[(size_t) s].get()).withParentComponent (this),
                         [safe = juce::Component::SafePointer<RaqFace> (this), s] (int r) { if (safe != nullptr && r > 0) safe->place (s, r - 1); });
    }
    void presetMenu()
    {
        juce::PopupMenu m; int i = 1; for (auto& p : presets()) m.addItem (i++, p.name);
        m.setLookAndFeel (&look);
        m.showMenuAsync (juce::PopupMenu::Options().withTargetComponent (presetsButton).withParentComponent (this),
                         [safe = juce::Component::SafePointer<RaqFace> (this)] (int r) { if (safe != nullptr && r > 0) safe->applyPreset (r - 1); });
    }
    void timerCallback() override
    {
        refresh();
        std::array<float, 2> now { engine.inPeak.exchange (0), engine.outPeak.exchange (0) }; bool draw = false;
        for (size_t i = 0; i < 2; ++i) { const float v = std::max (now[i], level[i] * 0.86f); if (std::abs (v - level[i]) > 1e-4f) draw = true; level[i] = v < 1e-5f ? 0 : v; }
        if (draw) repaint (806, 76, 194, 12);
    }
};
}
