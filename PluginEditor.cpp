#include "PluginEditor.h"
#include <cmath>

namespace
{
juce::Font makeSketchFont(float height, bool bold = false)
{
    auto opts = juce::FontOptions(height);
    if (bold)
        opts = opts.withStyle("Bold");
    return juce::Font(opts);
}

void drawSketchRect(juce::Graphics& g, juce::Rectangle<float> r, juce::Colour ink, float stroke = 1.5f)
{
    g.setColour(ink);
    g.drawRect(r, stroke);
    g.setColour(ink.withAlpha(0.26f));
    g.drawRect(r.expanded(0.7f, 0.45f), 0.7f);
}

void drawCornerHatch(juce::Graphics& g, juce::Rectangle<float> r, juce::Colour ink)
{
    g.setColour(ink.withAlpha(0.10f));
    const float sz = 20.0f;
    for (float d = 4.0f; d < sz; d += 4.5f)
    {
        g.drawLine(r.getRight() - d, r.getY() + 1.0f, r.getRight() - 1.0f, r.getY() + d, 0.85f);
        g.drawLine(r.getX() + 1.0f, r.getBottom() - d, r.getX() + d, r.getBottom() - 1.0f, 0.85f);
    }
}

void drawSketchMicIcon(juce::Graphics& g, juce::Point<float> mic, juce::Colour fillCol, juce::Colour ink)
{
    g.setColour(fillCol);
    g.fillRoundedRectangle(mic.x - 4.5f, mic.y - 12.0f, 9.0f, 15.0f, 4.5f);
    g.setColour(ink);
    g.drawRoundedRectangle(mic.x - 4.5f, mic.y - 12.0f, 9.0f, 15.0f, 4.5f, 1.5f);
    g.drawLine(mic.x - 3.2f, mic.y - 7.5f, mic.x + 3.2f, mic.y - 7.5f, 0.9f);
    g.drawLine(mic.x - 3.2f, mic.y - 4.0f, mic.x + 3.2f, mic.y - 4.0f, 0.9f);

    juce::Path micCup;
    micCup.addCentredArc(mic.x, mic.y - 1.0f, 8.0f, 8.0f, 0.0f,
                         juce::MathConstants<float>::halfPi,
                         juce::MathConstants<float>::pi * 1.5f, true);
    g.strokePath(micCup, juce::PathStrokeType(1.4f));
    g.drawLine(mic.x, mic.y + 7.0f, mic.x, mic.y + 12.5f, 1.5f);
    g.drawLine(mic.x - 5.5f, mic.y + 12.5f, mic.x + 5.5f, mic.y + 12.5f, 1.6f);
}

void drawArrowHead(juce::Graphics& g, juce::Point<float> tip, float angleRad, float size, juce::Colour col)
{
    juce::Path p;
    p.startNewSubPath(tip);
    p.lineTo(tip.x - std::cos(angleRad - 0.45f) * size, tip.y - std::sin(angleRad - 0.45f) * size);
    p.lineTo(tip.x - std::cos(angleRad + 0.45f) * size, tip.y - std::sin(angleRad + 0.45f) * size);
    p.closeSubPath();
    g.setColour(col);
    g.fillPath(p);
}

void drawDashedCircle(juce::Graphics& g, juce::Point<float> center, float radius, juce::Colour col)
{
    juce::Path circle;
    circle.addEllipse(center.x - radius, center.y - radius, radius * 2.0f, radius * 2.0f);
    float dash[2] = { 2.5f, 2.5f };
    juce::Path dashed;
    juce::PathStrokeType(1.1f).createDashedStroke(dashed, circle, dash, 2);
    g.setColour(col);
    g.fillPath(dashed);
}

void drawHallMicDot(juce::Graphics& g, juce::Point<float> pt, bool isOn, float level,
                    juce::Colour accent, juce::Colour glow, juce::Colour ink)
{
    if (!isOn)
    {
        drawDashedCircle(g, pt, 4.8f, ink.withAlpha(0.55f));
        return;
    }

    const float r = 3.8f + level * 1.4f;
    g.setColour(glow.withAlpha(0.32f + level * 0.25f));
    g.fillEllipse(pt.x - r * 1.9f, pt.y - r * 1.9f, r * 3.8f, r * 3.8f);

    g.setColour(accent.interpolatedWith(glow, 0.35f + level * 0.35f));
    g.fillEllipse(pt.x - r, pt.y - r, r * 2.0f, r * 2.0f);

    g.setColour(ink);
    g.drawEllipse(pt.x - r, pt.y - r, r * 2.0f, r * 2.0f, 1.3f);
}
} // namespace

// ============================================================================
// SketchLookAndFeel - Crisp Hand-Drawn Knobs, Vertical & Horizontal Faders
// ============================================================================

void SketchLookAndFeel::drawRotarySlider(juce::Graphics& g, int x, int y, int width, int height,
                                         float sliderPos, float rotaryStartAngle, float rotaryEndAngle,
                                         juce::Slider& slider)
{
    const auto bounds = juce::Rectangle<int>(x, y, width, height).toFloat().reduced(3.0f);
    const float radius = std::min(bounds.getWidth(), bounds.getHeight()) * 0.37f;
    const float cx = bounds.getCentreX();
    const float cy = bounds.getCentreY();
    const float angle = rotaryStartAngle + sliderPos * (rotaryEndAngle - rotaryStartAngle);

    const auto ink    = juce::Colour(pal.inkPrimary);
    const auto accent = juce::Colour(pal.accent);
    const auto glow   = juce::Colour(pal.accentGlow);
    const auto fill   = juce::Colour(pal.knobFill);

    // Warm outer halo behind active arc
    if (sliderPos > 0.02f)
    {
        juce::Path glowArc;
        glowArc.addCentredArc(cx, cy, radius + 1.0f, radius + 1.0f, 0.0f, rotaryStartAngle, angle, true);
        g.setColour(glow.withAlpha(0.28f));
        g.strokePath(glowArc, juce::PathStrokeType(7.5f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
    }

    // 11 hand-sketched outer radial ink ticks
    constexpr int numTicks = 11;
    for (int i = 0; i < numTicks; ++i)
    {
        float t = (float)i / (float)(numTicks - 1);
        float a = rotaryStartAngle + t * (rotaryEndAngle - rotaryStartAngle) - juce::MathConstants<float>::halfPi;
        float r0 = radius + 3.5f;
        float r1 = radius + ((i % 2 == 0) ? 7.5f : 5.8f);
        g.setColour(ink.withAlpha(0.82f));
        g.drawLine(cx + std::cos(a) * r0, cy + std::sin(a) * r0,
                   cx + std::cos(a) * r1, cy + std::sin(a) * r1,
                   (i % 2 == 0) ? 1.4f : 1.0f);
    }

    // Bezel ring
    g.setColour(fill.darker(0.10f));
    g.fillEllipse(cx - radius, cy - radius, radius * 2.0f, radius * 2.0f);

    if (sliderPos > 0.005f)
    {
        juce::Path activeRing;
        activeRing.addCentredArc(cx, cy, radius - 2.2f, radius - 2.2f, 0.0f, rotaryStartAngle, angle, true);
        g.setColour(accent);
        g.strokePath(activeRing, juce::PathStrokeType(4.2f, juce::PathStrokeType::curved, juce::PathStrokeType::butt));
        g.setColour(glow.withAlpha(0.75f));
        g.strokePath(activeRing, juce::PathStrokeType(1.7f, juce::PathStrokeType::curved, juce::PathStrokeType::butt));
    }

    const float innerR = std::max(4.0f, radius - 4.6f);
    g.setColour(juce::Colour(pal.panelBg));
    g.fillEllipse(cx - innerR, cy - innerR, innerR * 2.0f, innerR * 2.0f);

    g.setColour(ink.withAlpha(0.08f));
    for (float off = -innerR; off < innerR; off += 3.8f)
    {
        float dx = std::sqrt(std::max(0.0f, innerR * innerR - off * off));
        g.drawLine(cx - dx * 0.72f, cy + off, cx + dx * 0.72f, cy + off - 2.0f, 0.75f);
    }

    g.setColour(ink);
    g.drawEllipse(cx - radius, cy - radius, radius * 2.0f, radius * 2.0f, 1.6f);
    g.drawEllipse(cx - innerR, cy - innerR, innerR * 2.0f, innerR * 2.0f, 1.3f);

    const float pa = angle - juce::MathConstants<float>::halfPi;
    g.setColour(ink);
    g.drawLine(cx, cy, cx + std::cos(pa) * (innerR - 1.5f), cy + std::sin(pa) * (innerR - 1.5f), 2.1f);
    g.fillEllipse(cx - 2.0f, cy - 2.0f, 4.0f, 4.0f);

    if (slider.isMouseOverOrDragging())
    {
        auto txt = slider.getTextFromValue(slider.getValue());
        auto pill = juce::Rectangle<float>(cx - 25.0f, cy - 8.0f, 50.0f, 16.0f);
        g.setColour(juce::Colour(pal.panelBg).withAlpha(0.95f));
        g.fillRoundedRectangle(pill, 3.0f);
        g.setColour(accent);
        g.drawRoundedRectangle(pill, 3.0f, 1.2f);
        g.setFont(makeSketchFont(9.5f, true));
        g.setColour(ink);
        g.drawText(txt, pill.toNearestInt(), juce::Justification::centred);
    }
}

void SketchLookAndFeel::drawLinearSlider(juce::Graphics& g, int x, int y, int width, int height,
                                         float sliderPos, float, float,
                                         juce::Slider::SliderStyle style, juce::Slider& slider)
{
    const auto ink    = juce::Colour(pal.inkPrimary);
    const auto subInk = juce::Colour(pal.inkSecondary);
    const auto accent = juce::Colour(pal.accent);
    const auto glow   = juce::Colour(pal.accentGlow);
    const auto fill   = juce::Colour(pal.knobFill);

    if (style == juce::Slider::LinearHorizontal)
    {
        // Horizontal X (PAN) Fader matching blueprint 686fbe79.png!
        const float cy    = (float)y + (float)height * 0.42f;
        const float left  = (float)x + 10.0f;
        const float right = (float)(x + width) - 10.0f;
        const float midX  = 0.5f * (left + right);

        // Graduated ticks underneath track with bold center '0' mark
        constexpr int numMarks = 16;
        for (int i = 0; i <= numMarks; ++i)
        {
            float tx = left + (right - left) * ((float)i / (float)numMarks);
            bool isCenter = (i == numMarks / 2);
            bool isMajor  = (i % 4 == 0);
            float len = isCenter ? 8.5f : (isMajor ? 6.0f : 3.8f);
            g.setColour(isCenter ? ink : subInk.withAlpha(0.75f));
            g.drawLine(tx, cy + 5.0f, tx, cy + 5.0f + len, isCenter ? 1.8f : 1.0f);
        }

        // Horizontal groove
        g.setColour(fill);
        g.fillRoundedRectangle(left, cy - 2.8f, right - left, 5.6f, 2.8f);

        // Warm amber active fill from center '0' to thumb position
        float fillL = std::min(midX, sliderPos);
        float fillR = std::max(midX, sliderPos);
        if (fillR - fillL > 1.0f)
        {
            g.setColour(glow.withAlpha(0.32f));
            g.fillRoundedRectangle(fillL, cy - 5.0f, fillR - fillL, 10.0f, 4.0f);
            g.setColour(accent);
            g.fillRoundedRectangle(fillL, cy - 2.4f, fillR - fillL, 4.8f, 2.4f);
        }

        g.setColour(ink);
        g.drawRoundedRectangle(left, cy - 2.8f, right - left, 5.6f, 2.8f, 1.3f);

        // Hand-sketched vertical thumb block
        auto thumb = juce::Rectangle<float>(sliderPos - 5.5f, cy - 9.0f, 11.0f, 18.0f);
        g.setColour(juce::Colour(pal.panelBg));
        g.fillRoundedRectangle(thumb, 2.5f);
        g.setColour(ink.withAlpha(0.25f));
        g.drawLine(thumb.getCentreX(), thumb.getY() + 3.0f, thumb.getCentreX(), thumb.getBottom() - 3.0f, 1.1f);
        g.setColour(ink);
        g.drawRoundedRectangle(thumb, 2.5f, 1.5f);

        if (slider.isMouseOverOrDragging())
        {
            int pct = (int)std::round(slider.getValue() * 100.0);
            juce::String txt = (pct == 0) ? "0" : (pct < 0 ? "L" + juce::String(-pct) : "R" + juce::String(pct));
            g.setFont(makeSketchFont(9.5f, true));
            g.setColour(ink);
            g.drawText(txt, (int)(sliderPos - 18.0f), (int)(cy - 21.0f), 36, 12, juce::Justification::centred);
        }
        return;
    }

    // Vertical Fader (used for Y, Z, and all 6 STAGE MICS faders)
    const float cx  = (float)x + (float)width * 0.45f;
    const float top = (float)y + 7.0f;
    const float bot = (float)(y + height) - 7.0f;

    // Graduated ruler ticks along right side (matching blueprint!)
    constexpr int numMarks = 12;
    for (int i = 0; i <= numMarks; ++i)
    {
        float ty = top + (bot - top) * ((float)i / (float)numMarks);
        float len = (i % 4 == 0) ? 7.0f : 4.2f;
        g.setColour(subInk.withAlpha(0.75f));
        g.drawLine(cx + 6.5f, ty, cx + 6.5f + len, ty, 1.0f);
    }

    // Vertical groove
    const bool enabled = slider.isEnabled();
    const float alphaMul = enabled ? 1.0f : 0.35f;

    if (bot > sliderPos + 2.0f && enabled)
    {
        g.setColour(glow.withAlpha(0.26f));
        g.fillRoundedRectangle(cx - 5.5f, sliderPos, 11.0f, bot - sliderPos, 5.0f);
    }

    g.setColour(fill.withAlpha(alphaMul));
    g.fillRoundedRectangle(cx - 3.0f, top, 6.0f, bot - top, 3.0f);

    if (bot > sliderPos + 1.0f)
    {
        g.setColour(accent.withAlpha(alphaMul));
        g.fillRoundedRectangle(cx - 2.4f, sliderPos, 4.8f, std::max(0.0f, bot - sliderPos), 2.4f);
    }

    g.setColour(ink.withAlpha(enabled ? 0.90f : 0.45f));
    g.drawRoundedRectangle(cx - 3.0f, top, 6.0f, bot - top, 3.0f, 1.3f);

    // Hand-drawn horizontal fader cap
    auto thumb = juce::Rectangle<float>(cx - 10.5f, sliderPos - 4.8f, 21.0f, 9.6f);
    g.setColour(juce::Colour(pal.panelBg));
    g.fillRoundedRectangle(thumb, 2.2f);
    g.setColour(ink.withAlpha(0.25f));
    g.drawLine(thumb.getX() + 3.0f, thumb.getCentreY(), thumb.getRight() - 3.0f, thumb.getCentreY(), 1.1f);
    g.setColour(ink.withAlpha(enabled ? 0.95f : 0.45f));
    g.drawRoundedRectangle(thumb, 2.2f, 1.5f);
}

void SketchLookAndFeel::drawToggleButton(juce::Graphics& g, juce::ToggleButton& button,
                                         bool isHover, bool)
{
    const auto ink    = juce::Colour(pal.inkPrimary);
    const auto accent = juce::Colour(pal.accent);
    const auto glow   = juce::Colour(pal.accentGlow);
    const auto bg     = juce::Colour(pal.panelBg);
    const auto r      = button.getLocalBounds().toFloat().reduced(1.2f);
    const bool on     = button.getToggleState();

    // Mic ON/OFF power toggle button (matching blueprint STAGE MICS!)
    if ((bool)button.getProperties().getWithDefault("isMicBtn", false))
    {
        if (on)
        {
            g.setColour(glow.withAlpha(0.32f));
            g.fillRoundedRectangle(r.expanded(1.5f), 4.0f);
        }
        g.setColour(on ? accent.interpolatedWith(glow, 0.25f)
                       : (isHover ? bg.darker(0.06f) : juce::Colour(pal.knobFill).withAlpha(0.75f)));
        g.fillRoundedRectangle(r, 3.5f);
        g.setColour(ink.withAlpha(on ? 0.95f : 0.65f));
        g.drawRoundedRectangle(r, 3.5f, on ? 1.6f : 1.2f);

        // Dark ink on bright amber ON button, high-contrast ink on OFF button
        g.setColour(on ? juce::Colour(0xFF14110E) : juce::Colour(pal.inkSecondary));
        g.setFont(makeSketchFont(10.5f, true));
        g.drawText(on ? "ON" : "OFF", r.toNearestInt(), juce::Justification::centred);
        return;
    }

    // FREEZE button
    if (button.getButtonText() == "FREEZE")
    {
        if (on)
        {
            g.setColour(juce::Colours::deepskyblue.withAlpha(0.38f));
            g.fillRoundedRectangle(r.expanded(2.5f), 5.0f);
        }
        g.setColour(on ? juce::Colour(0xFF1D9BF0) : (isHover ? bg.darker(0.06f) : bg));
        g.fillRoundedRectangle(r, 4.0f);
        g.setColour(ink);
        g.drawRoundedRectangle(r, 4.0f, on ? 2.0f : 1.6f);
        g.setColour(on ? juce::Colours::white : ink);
        g.setFont(makeSketchFont(12.5f, true));
        g.drawText("FREEZE", r.toNearestInt(), juce::Justification::centred);
        return;
    }

    // Standard checkbox for Space & FX page
    auto box = juce::Rectangle<float>(r.getX() + 2.0f, r.getCentreY() - 7.5f, 15.0f, 15.0f);
    g.setColour(on ? accent.withAlpha(0.30f) : bg);
    g.fillRoundedRectangle(box, 2.5f);
    g.setColour(ink);
    g.drawRoundedRectangle(box, 2.5f, 1.4f);

    if (on)
    {
        g.setColour(accent);
        g.drawLine(box.getX() + 3.0f, box.getCentreY(), box.getCentreX() - 1.0f, box.getBottom() - 3.0f, 2.1f);
        g.drawLine(box.getCentreX() - 1.0f, box.getBottom() - 3.0f, box.getRight() - 2.5f, box.getY() + 3.0f, 2.1f);
    }

    g.setColour(ink);
    g.setFont(makeSketchFont(11.5f, true));
    g.drawText(button.getButtonText(), (int)(box.getRight() + 7.0f), (int)r.getY(),
               (int)(r.getWidth() - 24.0f), (int)r.getHeight(), juce::Justification::centredLeft);
}

void SketchLookAndFeel::drawButtonBackground(juce::Graphics& g, juce::Button& button,
                                             const juce::Colour&, bool isHover, bool isDown)
{
    const auto ink    = juce::Colour(pal.inkPrimary);
    const auto accent = juce::Colour(pal.accent);
    const auto bg     = juce::Colour(pal.panelBg);
    const auto r      = button.getLocalBounds().toFloat().reduced(0.8f);

    const bool active = button.getToggleState();
    auto fillCol = active ? accent.withAlpha(0.32f)
                          : (isDown ? bg.darker(0.14f) : (isHover ? bg.darker(0.06f) : bg));
    g.setColour(fillCol);
    g.fillRoundedRectangle(r, 3.0f);
    if (active)
    {
        g.setColour(ink.withAlpha(0.09f));
        for (float sx = r.getX() + 4.0f; sx < r.getRight() + r.getHeight(); sx += 5.0f)
            g.drawLine(sx, r.getY() + 1.0f, sx - r.getHeight(), r.getBottom() - 1.0f, 0.8f);
    }
    g.setColour(active ? ink : ink.withAlpha(0.85f));
    g.drawRoundedRectangle(r, 3.0f, active ? 1.7f : 1.3f);
}

void SketchLookAndFeel::drawComboBox(juce::Graphics& g, int width, int height, bool,
                                     int, int, int, int, juce::ComboBox&)
{
    const auto ink = juce::Colour(pal.inkPrimary);
    const auto bg  = juce::Colour(pal.panelBg);
    auto r = juce::Rectangle<float>(1.0f, 1.0f, (float)width - 2.0f, (float)height - 2.0f);

    g.setColour(bg);
    g.fillRect(r);
    drawSketchRect(g, r, ink, 1.4f);

    float ax = (float)width - 12.0f;
    float ay = (float)height * 0.5f - 2.2f;
    juce::Path arrow;
    arrow.addTriangle(ax - 4.0f, ay, ax + 4.0f, ay, ax, ay + 5.2f);
    g.setColour(ink);
    g.fillPath(arrow);
}

void SketchLookAndFeel::drawPopupMenuBackground(juce::Graphics& g, int width, int height)
{
    g.fillAll(juce::Colour(pal.panelBg));
    g.setColour(juce::Colour(pal.inkPrimary));
    g.drawRect(0, 0, width, height, 1);
}

// ============================================================================
// ThemeIconButton - Hand-drawn Sun/Moon Icon
// ============================================================================

void ThemeIconButton::paint(juce::Graphics& g)
{
    const auto& pal = sketchLnf.getPalette();
    const auto ink    = juce::Colour(pal.inkPrimary);
    const auto accent = juce::Colour(pal.accent);
    const auto glow   = juce::Colour(pal.accentGlow);
    auto b = getLocalBounds().toFloat();

    const float cx = b.getCentreX();
    const float cy = b.getY() + 15.0f;
    const float r  = 8.0f;

    if (isMouseOver())
    {
        g.setColour(glow.withAlpha(0.32f));
        g.fillEllipse(cx - r * 1.7f, cy - r * 1.7f, r * 3.4f, r * 3.4f);
    }

    for (int i = 0; i < 8; ++i)
    {
        float a = Vortex::kTwoPi * ((float)i / 8.0f);
        g.setColour(ink.withAlpha(0.90f));
        g.drawLine(cx + std::cos(a) * (r + 2.5f), cy + std::sin(a) * (r + 2.5f),
                   cx + std::cos(a) * (r + 5.2f), cy + std::sin(a) * (r + 5.2f), 1.3f);
    }

    g.setColour(juce::Colour(pal.panelBg));
    g.fillEllipse(cx - r, cy - r, r * 2.0f, r * 2.0f);

    juce::Path halfMoon;
    halfMoon.addPieSegment(cx - r, cy - r, r * 2.0f, r * 2.0f, 0.25f, juce::MathConstants<float>::pi + 0.25f, 0.0f);
    g.setColour(pal.isDark ? accent : ink.withAlpha(0.80f));
    g.fillPath(halfMoon);

    g.setColour(ink);
    g.drawEllipse(cx - r, cy - r, r * 2.0f, r * 2.0f, 1.5f);

    g.setFont(makeSketchFont(9.5f, true));
    g.setColour(ink);
    g.drawText("THEME", 0, (int)(b.getBottom() - 13.0f), getWidth(), 12, juce::Justification::centred);
}

void ThemeIconButton::mouseUp(const juce::MouseEvent& e)
{
    if (!getLocalBounds().contains(e.getPosition())) return;
    if (e.mods.isPopupMenu() || e.mods.isRightButtonDown())
    {
        if (onRightClick) onRightClick();
    }
    else
    {
        if (onLeftClick) onLeftClick();
    }
}

// ============================================================================
// PillToggleButton - "TONE / MOTION" Switch
// ============================================================================

void PillToggleButton::paint(juce::Graphics& g)
{
    const auto& pal = sketchLnf.getPalette();
    const auto ink    = juce::Colour(pal.inkPrimary);
    const auto accent = juce::Colour(pal.accent);
    const auto glow   = juce::Colour(pal.accentGlow);
    auto b = getLocalBounds().toFloat();

    auto pill = juce::Rectangle<float>(b.getCentreX() - 28.0f, b.getY() + 4.0f, 56.0f, 22.0f);

    if (active)
    {
        g.setColour(glow.withAlpha(0.36f));
        g.fillRoundedRectangle(pill.expanded(3.0f), 11.0f);
    }

    g.setColour(juce::Colour(pal.knobFill));
    g.fillRoundedRectangle(pill, 10.0f);

    if (active)
    {
        g.setColour(accent);
        g.fillRoundedRectangle(pill, 10.0f);
        g.setColour(juce::Colour(0xFF14110E));
        g.setFont(makeSketchFont(8.5f, true));
        g.drawText("TONE", (int)(pill.getX() + 4.0f), (int)pill.getY(), 30, (int)pill.getHeight(), juce::Justification::centred);
    }
    else
    {
        auto rightHalf = pill.withTrimmedLeft(pill.getWidth() * 0.44f);
        g.setColour(ink.withAlpha(0.14f));
        g.fillRoundedRectangle(rightHalf, 8.0f);
    }

    auto thumb = active ? juce::Rectangle<float>(pill.getRight() - 20.0f, pill.getY() + 2.5f, 17.5f, 17.0f)
                        : juce::Rectangle<float>(pill.getX() + 2.5f, pill.getY() + 2.5f, 17.5f, 17.0f);
    g.setColour(juce::Colour(pal.panelBg));
    g.fillEllipse(thumb);
    g.setColour(ink);
    g.drawEllipse(thumb, 1.4f);
    g.drawRoundedRectangle(pill, 10.0f, 1.7f);

    g.setFont(makeSketchFont(9.5f, true));
    g.setColour(ink);
    g.drawText("TONE / MOTION", 0, (int)(b.getBottom() - 13.0f), getWidth(), 12, juce::Justification::centred);
}

void PillToggleButton::mouseUp(const juce::MouseEvent& e)
{
    if (!getLocalBounds().contains(e.getPosition())) return;
    active = !active;
    repaint();
    if (onToggle) onToggle(active);
}

// ============================================================================
// Stage3DCanvas - 10 Wall Textures + Grid Snap + 6 Hall Mic Dots + 6 Knob FX
// ============================================================================

Stage3DCanvas::Stage3DCanvas(VortexStageProcessor& proc, SketchLookAndFeel& lnf)
    : processor(proc), sketchLnf(lnf)
{
    setRepaintsOnMouseActivity(true);
}

Stage3DCanvas::StageGeom Stage3DCanvas::computeGeometry() const
{
    auto b = getLocalBounds().toFloat().reduced(6.0f, 4.0f);
    StageGeom g;
    const float floorBot = b.getBottom() - 20.0f;
    const float floorTop = b.getY() + b.getHeight() * 0.34f;
    const float wallTop  = b.getY() + 4.0f;

    g.fl = { b.getX() + 6.0f, floorBot };
    g.fr = { b.getRight() - 6.0f, floorBot };
    g.bl = { b.getX() + b.getWidth() * 0.21f, floorTop };
    g.br = { b.getRight() - b.getWidth() * 0.21f, floorTop };

    g.tl = { g.bl.x, wallTop };
    g.tr = { g.br.x, wallTop };
    g.flTop = { g.fl.x + 8.0f, wallTop + 6.0f };
    g.frTop = { g.fr.x - 8.0f, wallTop + 6.0f };
    return g;
}

juce::Point<float> Stage3DCanvas::stageToScreen(float sx, float sy, const StageGeom& g) const
{
    float u = (std::clamp(sx, -1.0f, 1.0f) + 1.0f) * 0.5f;
    float v = std::clamp(sy, 0.0f, 1.0f);
    float vp = std::pow(v, 0.85f);

    float leftX  = g.fl.x + (g.bl.x - g.fl.x) * vp;
    float rightX = g.fr.x + (g.br.x - g.fr.x) * vp;
    float y      = g.fl.y + (g.bl.y - g.fl.y) * vp;
    float x      = leftX + (rightX - leftX) * u;
    return { x, y };
}

void Stage3DCanvas::screenToStage(juce::Point<float> pt, float& outX, float& outY) const
{
    auto g = computeGeometry();
    float vp = std::clamp((g.fl.y - pt.y) / std::max(1.0f, g.fl.y - g.bl.y), 0.0f, 1.0f);
    float sy = std::pow(vp, 1.0f / 0.85f);

    float leftX  = g.fl.x + (g.bl.x - g.fl.x) * vp;
    float rightX = g.fr.x + (g.br.x - g.fr.x) * vp;
    float u      = std::clamp((pt.x - leftX) / std::max(1.0f, rightX - leftX), 0.0f, 1.0f);

    outX = u * 2.0f - 1.0f;
    outY = sy;
}

void Stage3DCanvas::setPositionFromMouse(juce::Point<float> pt)
{
    float nx = 0.0f, ny = 0.0f;
    screenToStage(pt, nx, ny);

    // Apply Grid Snap when GRID: SNAP is ON! (8 columns -> 0.25 step, 6 rows -> 1/6 step)
    if (processor.uiGridSnap.load(std::memory_order_relaxed))
    {
        nx = std::clamp(std::round(nx * 4.0f) / 4.0f, -1.0f, 1.0f);
        ny = std::clamp(std::round(ny * 6.0f) / 6.0f,  0.0f, 1.0f);
    }

    if (auto* px = processor.apvts.getParameter("posX"))
        px->setValueNotifyingHost(px->convertTo0to1(nx));
    if (auto* py = processor.apvts.getParameter("posY"))
        py->setValueNotifyingHost(py->convertTo0to1(ny));
    repaint();
}

void Stage3DCanvas::mouseDown(const juce::MouseEvent& e) { setPositionFromMouse(e.position); }
void Stage3DCanvas::mouseDrag(const juce::MouseEvent& e) { setPositionFromMouse(e.position); }

void Stage3DCanvas::mouseDoubleClick(const juce::MouseEvent&)
{
    if (auto* px = processor.apvts.getParameter("posX")) px->setValueNotifyingHost(px->convertTo0to1(0.0f));
    if (auto* py = processor.apvts.getParameter("posY")) py->setValueNotifyingHost(py->convertTo0to1(0.0f));
    if (auto* pz = processor.apvts.getParameter("posZ")) pz->setValueNotifyingHost(pz->convertTo0to1(0.0f));
    repaint();
}

void Stage3DCanvas::mouseWheelMove(const juce::MouseEvent&, const juce::MouseWheelDetails& wheel)
{
    if (auto* pz = processor.apvts.getParameter("posZ"))
    {
        float cur = pz->getValue();
        pz->setValueNotifyingHost(std::clamp(cur + wheel.deltaY * 0.10f, 0.0f, 1.0f));
        repaint();
    }
}

void Stage3DCanvas::tickAnimation()
{
    if (!processor.uiAnimOn.load(std::memory_order_relaxed))
        return;

    const float audioLvl = processor.getUiInputLevel();
    const float actX     = processor.getUiActiveX();
    const float actY     = processor.getUiActiveY();
    const float decay    = processor.apvts.getRawParameterValue("decay")->load();
    const bool  frozen   = processor.apvts.getRawParameterValue("freeze")->load() > 0.5f;
    const int   wallIdx  = std::clamp((int)std::round(processor.apvts.getRawParameterValue("wall")->load()), 0, Vortex::NumWallMaterials - 1);
    const auto& wallSpec = Vortex::getWallSpecs()[(size_t)wallIdx];

    // FREEZE holds active waves suspended in place with gentle shimmer!
    if (frozen)
    {
        wallFlashL = std::max(wallFlashL * 0.992f, 0.30f);
        wallFlashR = std::max(wallFlashR * 0.992f, 0.30f);
        wallFlashB = std::max(wallFlashB * 0.992f, 0.36f);
        bool anyWave = false;
        for (const auto& w : waves) if (w.active) { anyWave = true; break; }
        if (!anyWave)
        {
            waves[0] = { true, actX, actY, 0.35f, 1.5f, 0.85f, 0.015f };
            waves[1] = { true, actX, actY, 0.78f, 1.5f, 0.65f, 0.015f };
        }
        return;
    }

    // DECAY knob directly controls wave persistence & afterglow!
    const float maxRad = 0.72f + decay * 1.15f;
    const float flashPersist = 0.78f + decay * 0.17f;

    ++idleFrameCounter;
    int spawnGap = (int)(38.0f - decay * 14.0f);
    bool triggerAudio = (audioLvl > 0.12f && idleFrameCounter > 8);
    bool triggerIdle  = (idleFrameCounter > spawnGap);

    if (triggerAudio || triggerIdle)
    {
        idleFrameCounter = 0;
        auto& w = waves[(size_t)waveWriteIdx];
        waveWriteIdx = (waveWriteIdx + 1) % kMaxWaves;
        w.active    = true;
        w.originX   = actX;
        w.originY   = actY;
        w.radius    = 0.03f;
        w.maxRadius = maxRad;
        w.energy    = triggerAudio ? std::clamp(0.50f + audioLvl * 0.65f, 0.50f, 1.0f) : 0.48f;
        w.speed     = 0.014f + (1.0f - wallSpec.absorption) * 0.009f;
    }

    wallFlashL *= flashPersist;
    wallFlashR *= flashPersist;
    wallFlashB *= flashPersist;

    const float widthVal = processor.apvts.getRawParameterValue("width")->load();
    const float widthSpan = 0.18f + widthVal * 0.92f;

    for (auto& w : waves)
    {
        if (!w.active) continue;
        float prevR = w.radius;
        w.radius += w.speed;

        float dLeft  = (w.originX - (-1.0f)) / widthSpan;
        float dRight = (1.0f - w.originX) / widthSpan;
        float dBack  = 1.0f - w.originY;

        float reflStrength = (1.0f - wallSpec.absorption * 0.85f) * w.energy;
        if (widthVal > 0.18f && prevR < dLeft  && w.radius >= dLeft)  wallFlashL = std::min(1.0f, wallFlashL + reflStrength);
        if (widthVal > 0.18f && prevR < dRight && w.radius >= dRight) wallFlashR = std::min(1.0f, wallFlashR + reflStrength);
        if (prevR < dBack && w.radius >= dBack)                       wallFlashB = std::min(1.0f, wallFlashB + reflStrength);

        if (w.radius > w.maxRadius)
            w.active = false;
    }
}

void Stage3DCanvas::drawWallMaterialTexture(juce::Graphics& g, const StageGeom& geom, int wallIdx,
                                            const juce::Path& backWall, const juce::Path& leftWall, const juce::Path& rightWall)
{
    const auto& pal = sketchLnf.getPalette();
    const auto& vis = Vortex::getWallVisuals()[(size_t)std::clamp(wallIdx, 0, Vortex::NumWallMaterials - 1)];

    // Blend material color softly with dark themes so dark themes stay classy while clearly showing wall color!
    const float fillAlpha = pal.isDark ? 0.62f : 0.84f;
    auto backCol  = juce::Colour(vis.backFill).withAlpha(fillAlpha);
    auto sideCol  = juce::Colour(vis.sideFill).withAlpha(fillAlpha * 0.92f);
    auto grainCol = juce::Colour(vis.grainStroke).withAlpha(pal.isDark ? 0.30f : 0.28f);

    if (wallIdx == Vortex::WallOpenAir)
    {
        // Open Air: walls vanish into subtle airy horizon gradient!
        g.setColour(juce::Colour(vis.backFill).withAlpha(0.16f));
        g.fillPath(backWall);
        g.setColour(grainCol.withAlpha(0.28f));
        float dash[2] = { 4.0f, 6.0f };
        juce::Path horizon;
        horizon.startNewSubPath(geom.tl); horizon.lineTo(geom.tr);
        juce::Path dashed;
        juce::PathStrokeType(1.0f).createDashedStroke(dashed, horizon, dash, 2);
        g.fillPath(dashed);
        return;
    }

    g.setColour(backCol);
    g.fillPath(backWall);
    g.setColour(sideCol);
    g.fillPath(leftWall);
    g.fillPath(rightWall);

    // Material-specific hand-drawn texture inside backWall!
    g.saveState();
    g.reduceClipRegion(backWall);
    g.setColour(grainCol);

    const float x0 = geom.tl.x, x1 = geom.tr.x;
    const float y0 = geom.tl.y, y1 = geom.bl.y;

    switch (vis.patternType)
    {
        case 0: // Wood: vertical natural teak panels + subtle wood grain
            for (float wx = x0 + 14.0f; wx < x1; wx += 18.0f)
                g.drawLine(wx, y0, wx, y1, 1.0f);
            for (float wx = x0 + 6.0f; wx < x1; wx += 9.0f)
                g.drawLine(wx, y0 + 2.0f, wx + 2.5f, y1 - 2.0f, 0.6f);
            break;

        case 1: // Stone: staggered ashlar stone blocks
        case 4: // Tile / Brick: terracotta brick grid
        {
            float rowH = (vis.patternType == 4) ? 10.0f : 16.0f;
            float colW = (vis.patternType == 4) ? 22.0f : 34.0f;
            int row = 0;
            for (float wy = y0 + rowH; wy < y1; wy += rowH, ++row)
            {
                g.drawLine(x0, wy, x1, wy, 0.9f);
                float offset = (row & 1) ? (colW * 0.5f) : 0.0f;
                for (float wx = x0 + offset; wx < x1; wx += colW)
                    g.drawLine(wx, wy - rowH, wx, wy, 0.85f);
            }
            break;
        }

        case 2: // Velvet: soft vertical curtain drapery folds
            for (float wx = x0 + 7.0f; wx < x1; wx += 11.0f)
            {
                g.setColour(grainCol.withAlpha(0.32f));
                g.drawLine(wx, y0, wx, y1, 2.2f);
                g.setColour(juce::Colours::white.withAlpha(0.08f));
                g.drawLine(wx + 3.0f, y0, wx + 3.0f, y1, 1.0f);
            }
            break;

        case 3: // Glass: diagonal translucent reflection glints
            g.setColour(juce::Colours::white.withAlpha(0.45f));
            for (float wx = x0 - 20.0f; wx < x1 + 20.0f; wx += 28.0f)
            {
                g.drawLine(wx, y1, wx + 28.0f, y0, 2.5f);
                g.drawLine(wx + 7.0f, y1, wx + 35.0f, y0, 1.0f);
            }
            break;

        case 5: // Metal / Plate: crisp horizontal brushed-metal sheen
            for (float wy = y0 + 3.0f; wy < y1; wy += 4.5f)
                g.drawLine(x0, wy, x1, wy, 0.7f);
            g.setColour(juce::Colours::white.withAlpha(0.22f));
            g.drawLine(x0, y0 + (y1 - y0) * 0.35f, x1, y0 + (y1 - y0) * 0.35f, 3.0f);
            break;

        case 7: // Marble: delicate diagonal mineral veins
            for (int v = 0; v < 4; ++v)
            {
                float sx = x0 + (x1 - x0) * (0.12f + v * 0.24f);
                g.drawLine(sx, y0, sx + 22.0f, y0 + (y1 - y0) * 0.55f, 0.9f);
                g.drawLine(sx + 22.0f, y0 + (y1 - y0) * 0.55f, sx + 10.0f, y1, 0.7f);
            }
            break;

        case 8: // Concrete: raw horizontal formwork seams + gritty speckles
            g.drawLine(x0, y0 + (y1 - y0) * 0.5f, x1, y0 + (y1 - y0) * 0.5f, 1.1f);
            for (int s = 0; s < 48; ++s)
            {
                float px = x0 + std::fmod((float)(s * 37.3f), std::max(1.0f, x1 - x0));
                float py = y0 + std::fmod((float)(s * 19.7f), std::max(1.0f, y1 - y0));
                g.fillEllipse(px, py, 1.8f, 1.8f);
            }
            break;

        case 9: // Bamboo / Reed: vertical bamboo culms with horizontal nodes
            for (float wx = x0 + 6.0f; wx < x1; wx += 9.0f)
            {
                g.drawLine(wx, y0, wx, y1, 1.1f);
                float nodeY = y0 + std::fmod(wx * 1.7f, std::max(6.0f, y1 - y0 - 6.0f)) + 3.0f;
                g.drawLine(wx - 3.5f, nodeY, wx + 3.5f, nodeY, 1.4f);
            }
            break;

        default:
            break;
    }
    g.restoreState();

    // Subtle vertical lines on side walls for perspective depth
    g.saveState();
    g.reduceClipRegion(leftWall);
    g.setColour(grainCol.withAlpha(0.22f));
    for (float t = 0.2f; t < 0.95f; t += 0.22f)
    {
        float lx = geom.fl.x + (geom.bl.x - geom.fl.x) * t;
        g.drawLine(lx, geom.flTop.y, lx, geom.fl.y, 0.9f);
    }
    g.restoreState();

    g.saveState();
    g.reduceClipRegion(rightWall);
    g.setColour(grainCol.withAlpha(0.22f));
    for (float t = 0.2f; t < 0.95f; t += 0.22f)
    {
        float rx = geom.fr.x + (geom.br.x - geom.fr.x) * t;
        g.drawLine(rx, geom.frTop.y, rx, geom.fr.y, 0.9f);
    }
    g.restoreState();
}

void Stage3DCanvas::paint(juce::Graphics& g)
{
    const auto& pal = sketchLnf.getPalette();
    const auto ink    = juce::Colour(pal.inkPrimary);
    const auto subInk = juce::Colour(pal.inkSecondary);
    const auto gridC  = juce::Colour(pal.gridLine);
    const auto shade  = juce::Colour(pal.wallShade);
    const auto accent = juce::Colour(pal.accent);
    const auto glow   = juce::Colour(pal.accentGlow);

    const auto geom = computeGeometry();

    const int   wallIdx  = std::clamp((int)std::round(processor.apvts.getRawParameterValue("wall")->load()), 0, Vortex::NumWallMaterials - 1);
    const auto& wallSpec = Vortex::getWallSpecs()[(size_t)wallIdx];
    const float widthVal = processor.apvts.getRawParameterValue("width")->load();
    const float spread   = processor.apvts.getRawParameterValue("spread")->load();
    const float toneVal  = processor.apvts.getRawParameterValue("tone")->load();
    const float mixVal   = processor.apvts.getRawParameterValue("mix")->load();
    const float duckAmt  = processor.getUiDuckAmount();
    const float posZ     = processor.getUiActiveZ();
    const bool  frozen   = processor.apvts.getRawParameterValue("freeze")->load() > 0.5f;
    const float actX     = processor.getUiActiveX();
    const float actY     = processor.getUiActiveY();
    const bool  isOpenAir = (wallIdx == Vortex::WallOpenAir);

    // TONE Knob Live Visual Color: Deep Warm Amber (0) -> Bright Gold-White (1) | FREEZE -> Ice Cyan!
    const juce::Colour wavePrimary = frozen
        ? juce::Colour(0xFF38D4FF)
        : juce::Colour(0xFFC85214).interpolatedWith(juce::Colour(0xFFFFEC9E), toneVal);
    const juce::Colour waveGlow = frozen
        ? juce::Colour(0xFF9CEEFF)
        : juce::Colour(0xFFE8882A).interpolatedWith(juce::Colours::white, toneVal * 0.72f);

    // MIX & DUCKING Live Visual Modulators
    const float wetVisAlpha = std::clamp(mixVal * 1.15f, 0.0f, 1.0f);
    const float duckDim     = std::clamp(1.0f - duckAmt * 0.65f, 0.25f, 1.0f);
    const float roomGlowMul = wetVisAlpha * duckDim;

    // 1. Back & Side 3D Walls (Material-colored + Textured!)
    juce::Path backWall;
    backWall.startNewSubPath(geom.tl); backWall.lineTo(geom.tr);
    backWall.lineTo(geom.br); backWall.lineTo(geom.bl); backWall.closeSubPath();

    juce::Path leftWall;
    leftWall.startNewSubPath(geom.flTop); leftWall.lineTo(geom.tl);
    leftWall.lineTo(geom.bl); leftWall.lineTo(geom.fl); leftWall.closeSubPath();

    juce::Path rightWall;
    rightWall.startNewSubPath(geom.tr); rightWall.lineTo(geom.frTop);
    rightWall.lineTo(geom.fr); rightWall.lineTo(geom.br); rightWall.closeSubPath();

    drawWallMaterialTexture(g, geom, wallIdx, backWall, leftWall, rightWall);

    // Live wall reflection flashes (modulated by MIX, DUCKING, TONE, DECAY!)
    if (processor.uiAnimOn.load(std::memory_order_relaxed) && !isOpenAir && roomGlowMul > 0.02f)
    {
        const float reflScale = (1.0f - wallSpec.absorption * 0.65f) * roomGlowMul;
        if (wallFlashB > 0.02f)
        {
            g.setColour(waveGlow.withAlpha(wallFlashB * 0.44f * reflScale));
            g.fillPath(backWall);
        }
        if (wallFlashL > 0.02f)
        {
            g.setColour(waveGlow.withAlpha(wallFlashL * 0.40f * reflScale));
            g.fillPath(leftWall);
        }
        if (wallFlashR > 0.02f)
        {
            g.setColour(waveGlow.withAlpha(wallFlashR * 0.40f * reflScale));
            g.fillPath(rightWall);
        }
    }

    const float wallEdgeAlpha = isOpenAir ? 0.20f : 0.85f;
    g.setColour(ink.withAlpha(wallEdgeAlpha));
    g.drawLine(geom.bl.x, geom.bl.y, geom.tl.x, geom.tl.y, 1.5f);
    g.drawLine(geom.br.x, geom.br.y, geom.tr.x, geom.tr.y, 1.5f);
    g.drawLine(geom.tl.x, geom.tl.y, geom.tr.x, geom.tr.y, 1.3f);
    g.drawLine(geom.bl.x, geom.bl.y, geom.br.x, geom.br.y, 1.6f);
    g.drawLine(geom.fl.x, geom.fl.y, geom.flTop.x, geom.flTop.y, 1.3f);
    g.drawLine(geom.fr.x, geom.fr.y, geom.frTop.x, geom.frTop.y, 1.3f);

    // 2. Crisp 3D Perspective Stage Floor Grid + Bold '0' Center Axis!
    juce::Path floorPoly;
    floorPoly.startNewSubPath(geom.fl); floorPoly.lineTo(geom.bl);
    floorPoly.lineTo(geom.br); floorPoly.lineTo(geom.fr); floorPoly.closeSubPath();

    g.setColour(juce::Colour(pal.stageFloorBg).withAlpha(0.88f));
    g.fillPath(floorPoly);

    constexpr int cols = 8;
    for (int c = 0; c <= cols; ++c)
    {
        float sx = -1.0f + 2.0f * ((float)c / (float)cols);
        auto p0 = stageToScreen(sx, 0.0f, geom);
        auto p1 = stageToScreen(sx, 1.0f, geom);
        bool isEdge   = (c == 0 || c == cols);
        bool isCenter = (c == cols / 2);
        g.setColour(isEdge ? ink : (isCenter ? ink.withAlpha(0.75f) : gridC.withAlpha(0.85f)));
        g.drawLine(p0.x, p0.y, p1.x, p1.y, isEdge ? 2.0f : (isCenter ? 1.6f : 1.0f));
    }

    constexpr int rows = 6;
    for (int r = 0; r <= rows; ++r)
    {
        float sy = (float)r / (float)rows;
        auto p0 = stageToScreen(-1.0f, sy, geom);
        auto p1 = stageToScreen( 1.0f, sy, geom);
        bool isEdge = (r == 0 || r == rows);
        g.setColour(isEdge ? ink : gridC.withAlpha(0.85f));
        g.drawLine(p0.x, p0.y, p1.x, p1.y, isEdge ? 2.0f : 1.0f);
    }

    // Highlight exact Grid Snap intersection dots when GRID: SNAP is ON!
    if (processor.uiGridSnap.load(std::memory_order_relaxed))
    {
        g.setColour(accent.withAlpha(0.70f));
        for (int c = 0; c <= cols; ++c)
        {
            float sx = -1.0f + 2.0f * ((float)c / (float)cols);
            for (int r = 0; r <= rows; ++r)
            {
                float sy = (float)r / (float)rows;
                auto gp = stageToScreen(sx, sy, geom);
                g.fillEllipse(gp.x - 1.8f, gp.y - 1.8f, 3.6f, 3.6f);
            }
        }
    }

    // Center '0' Axis marker on floor
    auto zeroPt = stageToScreen(0.0f, 0.08f, geom);
    g.setFont(makeSketchFont(10.5f, true));
    g.setColour(ink.withAlpha(0.78f));
    g.drawText("0", (int)(zeroPt.x + 5.0f), (int)(zeroPt.y - 6.0f), 14, 12, juce::Justification::centredLeft);

    // Front stage lip
    auto lip = juce::Rectangle<float>(geom.fl.x, geom.fl.y, geom.fr.x - geom.fl.x, 5.5f);
    g.setColour(shade.withAlpha(0.85f));
    g.fillRect(lip);
    g.setColour(ink.withAlpha(0.85f));
    g.drawRect(lip, 1.2f);

    // 3. Optional Ghost Seating Guides (Off / Orch / Band)
    const int guideMode = processor.uiGuideMode.load(std::memory_order_relaxed);
    if (guideMode > 0)
    {
        struct GuideLabel { const char* text; float x, y; };
        static const GuideLabel orchGuides[6] = {
            { "VLN 1", -0.62f, 0.48f }, { "VLN 2", -0.40f, 0.36f },
            { "VIOLA",  0.34f, 0.36f }, { "CELLO",  0.62f, 0.24f },
            { "BRASS",  0.00f, 0.62f }, { "PERC",   0.00f, 0.86f }
        };
        static const GuideLabel bandGuides[6] = {
            { "LEAD",     0.00f, 0.18f }, { "FLUTE",  -0.46f, 0.38f },
            { "KEYS",     0.48f, 0.40f }, { "BASS",    0.34f, 0.66f },
            { "THAVIL",  -0.40f, 0.70f }, { "DRUMS",   0.00f, 0.86f }
        };

        const auto* list = (guideMode == 1) ? orchGuides : bandGuides;
        g.setFont(makeSketchFont(9.5f, true));
        g.setColour(subInk.withAlpha(0.75f));
        for (int i = 0; i < 6; ++i)
        {
            auto pt = stageToScreen(list[i].x, list[i].y, geom);
            g.drawText(list[i].text, (int)(pt.x - 32), (int)(pt.y - 7), 64, 14, juce::Justification::centred);
        }
    }

    // 4. 6-KNOB LIVE 3D WAVEFRONT & WALL REFLECTION ANIMATION
    if (processor.uiAnimOn.load(std::memory_order_relaxed) && roomGlowMul > 0.02f)
    {
        g.saveState();
        if (!isOpenAir)
            g.reduceClipRegion(getLocalBounds().reduced(4, 2));

        // WIDTH knob controls horizontal span of waves (0% = tight center line, 100% = wide wall-to-wall!)
        const float widthSpan = 0.14f + widthVal * 0.96f;
        const float lineThick = 1.9f - toneVal * 0.65f; // Warm = softer thicker line, Bright = crisp sharper line

        for (const auto& w : waves)
        {
            if (!w.active) continue;

            float lifeFade = std::clamp(1.0f - (w.radius / std::max(0.2f, w.maxRadius)), 0.0f, 1.0f);
            float alpha = lifeFade * w.energy * 0.70f * roomGlowMul;
            if (alpha < 0.015f) continue;

            juce::Path waveRing;
            constexpr int pts = 28;
            for (int k = 0; k <= pts; ++k)
            {
                float ang = Vortex::kTwoPi * ((float)k / (float)pts);
                float wx = w.originX + std::cos(ang) * (w.radius * widthSpan);
                float wy = w.originY + std::sin(ang) * (w.radius * 0.62f);
                if (!isOpenAir)
                {
                    wx = std::clamp(wx, -1.0f, 1.0f);
                    wy = std::clamp(wy,  0.0f, 1.0f);
                }
                auto sp = stageToScreen(wx, std::clamp(wy, 0.0f, 1.0f), geom);
                if (k == 0) waveRing.startNewSubPath(sp);
                else        waveRing.lineTo(sp);
            }
            waveRing.closeSubPath();

            g.setColour(waveGlow.withAlpha(alpha * 0.42f));
            g.strokePath(waveRing, juce::PathStrokeType(3.8f));
            g.setColour(wavePrimary.withAlpha(alpha));
            g.strokePath(waveRing, juce::PathStrokeType(lineThick));

            if (!isOpenAir)
            {
                float bounceInt = (1.0f - wallSpec.absorption) * w.energy * roomGlowMul;
                float overBack = w.radius - (1.0f - w.originY);
                if (overBack > 0.0f && overBack < 0.85f && bounceInt > 0.02f)
                {
                    float bFade = (1.0f - overBack / 0.85f) * bounceInt;
                    auto hitPt = stageToScreen(w.originX, 1.0f, geom);

                    if (wallIdx == Vortex::WallVelvet)
                    {
                        g.setColour(subInk.withAlpha(bFade * 0.85f));
                        g.fillEllipse(hitPt.x - 9.0f, hitPt.y - 2.5f, 18.0f, 5.0f);
                    }
                    else if (wallSpec.scatterStyle < 0.25f)
                    {
                        // Glass, Marble, Stone: crisp specular bounce rays
                        float rayLen = overBack * 0.65f;
                        auto reflC = stageToScreen(w.originX, std::max(0.0f, 1.0f - rayLen), geom);
                        auto reflL = stageToScreen(std::clamp(w.originX - rayLen * 0.4f, -1.0f, 1.0f), std::max(0.0f, 1.0f - rayLen * 0.8f), geom);
                        auto reflR = stageToScreen(std::clamp(w.originX + rayLen * 0.4f, -1.0f, 1.0f), std::max(0.0f, 1.0f - rayLen * 0.8f), geom);
                        g.setColour(waveGlow.withAlpha(bFade * 0.90f));
                        g.drawLine(hitPt.x, hitPt.y, reflC.x, reflC.y, 1.7f);
                        g.drawLine(hitPt.x, hitPt.y, reflL.x, reflL.y, 1.2f);
                        g.drawLine(hitPt.x, hitPt.y, reflR.x, reflR.y, 1.2f);
                    }
                    else
                    {
                        // Wood, Bamboo, Tile, Metal, Concrete: glowing curved ripples on back wall
                        int rings = (wallSpec.scatterStyle > 0.70f) ? 3 : 2;
                        for (int m = 0; m < rings; ++m)
                        {
                            float mr = std::max(0.05f, overBack - m * 0.12f);
                            float rx = mr * 58.0f * (0.45f + widthVal * 0.65f);
                            float ry = mr * 42.0f;
                            juce::Path arc;
                            arc.addCentredArc(hitPt.x, hitPt.y, rx, ry, 0.0f,
                                              -juce::MathConstants<float>::halfPi,
                                               juce::MathConstants<float>::halfPi, true);
                            g.setColour(waveGlow.withAlpha(bFade * 0.35f));
                            g.strokePath(arc, juce::PathStrokeType(4.5f));
                            g.setColour(wavePrimary.withAlpha(bFade * (0.80f - m * 0.20f)));
                            g.strokePath(arc, juce::PathStrokeType(lineThick));
                        }
                    }
                }
            }
        }
        g.restoreState();
    }

    // 5. 6 PHYSICAL HALL MIC POSITION DOTS (Live ON = Glowing Amber | OFF = Faint Dotted Circle!)
    const bool  onClose   = processor.apvts.getRawParameterValue("micCloseOn")->load()   > 0.5f;
    const bool  onTree    = processor.apvts.getRawParameterValue("micTreeOn")->load()    > 0.5f;
    const bool  onOutrig  = processor.apvts.getRawParameterValue("micOutrigOn")->load()  > 0.5f;
    const bool  onCanopy  = processor.apvts.getRawParameterValue("micCanopyOn")->load()  > 0.5f;
    const bool  onAmbient = processor.apvts.getRawParameterValue("micAmbientOn")->load() > 0.5f;
    const bool  onGallery = processor.apvts.getRawParameterValue("micGalleryOn")->load() > 0.5f;

    const float lvClose   = processor.apvts.getRawParameterValue("micClose")->load();
    const float lvTree    = processor.apvts.getRawParameterValue("micTree")->load();
    const float lvOutrig  = processor.apvts.getRawParameterValue("micOutrig")->load();
    const float lvCanopy  = processor.apvts.getRawParameterValue("micCanopy")->load();
    const float lvAmbient = processor.apvts.getRawParameterValue("micAmbient")->load();
    const float lvGallery = processor.apvts.getRawParameterValue("micGallery")->load();

    // CLOSE (1 front-center dot)
    drawHallMicDot(g, stageToScreen(0.0f, 0.16f, geom), onClose, lvClose, accent, glow, ink);

    // TREE (3 Decca Tree triangle dots)
    drawHallMicDot(g, stageToScreen( 0.00f, 0.28f, geom), onTree, lvTree, accent, glow, ink);
    drawHallMicDot(g, stageToScreen(-0.22f, 0.40f, geom), onTree, lvTree, accent, glow, ink);
    drawHallMicDot(g, stageToScreen( 0.22f, 0.40f, geom), onTree, lvTree, accent, glow, ink);

    // OUTRIG (2 wide left & right dots)
    drawHallMicDot(g, stageToScreen(-0.78f, 0.40f, geom), onOutrig, lvOutrig, accent, glow, ink);
    drawHallMicDot(g, stageToScreen( 0.78f, 0.40f, geom), onOutrig, lvOutrig, accent, glow, ink);

    // CANOPY (2 overhead mid-stage dots lifted slightly toward ceiling)
    drawHallMicDot(g, stageToScreen(-0.26f, 0.62f, geom).translated(0.0f, -10.0f), onCanopy, lvCanopy, accent, glow, ink);
    drawHallMicDot(g, stageToScreen( 0.26f, 0.62f, geom).translated(0.0f, -10.0f), onCanopy, lvCanopy, accent, glow, ink);

    // AMBIENT (2 mid-rear dots)
    drawHallMicDot(g, stageToScreen(-0.42f, 0.84f, geom), onAmbient, lvAmbient, accent, glow, ink);
    drawHallMicDot(g, stageToScreen( 0.42f, 0.84f, geom), onAmbient, lvAmbient, accent, glow, ink);

    // GALLERY (2 back-wall balcony dots lifted onto back wall!)
    float backMidY = 0.5f * (geom.tl.y + geom.bl.y);
    float galLX = geom.tl.x + (geom.tr.x - geom.tl.x) * 0.30f;
    float galRX = geom.tl.x + (geom.tr.x - geom.tl.x) * 0.70f;
    drawHallMicDot(g, { galLX, backMidY }, onGallery, lvGallery, accent, glow, ink);
    drawHallMicDot(g, { galRX, backMidY }, onGallery, lvGallery, accent, glow, ink);

    // 6. Sound Source Orb + Z-Height Stem + SPREAD Arcs
    auto floorPt = stageToScreen(actX, actY, geom);
    float zLiftPx = 4.0f + posZ * 42.0f;
    auto dotPt = floorPt.translated(0.0f, -zLiftPx);

    g.setColour(ink.withAlpha(0.28f));
    g.fillEllipse(floorPt.x - 8.5f, floorPt.y - 3.0f, 17.0f, 6.0f);
    if (zLiftPx > 5.0f)
    {
        g.setColour(ink.withAlpha(0.82f));
        g.drawLine(floorPt.x, floorPt.y, dotPt.x, dotPt.y + 7.0f, 1.8f);
    }

    // SPREAD Knob Live Visual: 0% = tight point source, 100% = wide ensemble ((( O ))) arcs!
    const float spreadScale = 0.25f + spread * 1.25f;
    if (spread > 0.04f)
    {
        for (int a = 1; a <= 3; ++a)
        {
            float rx = (11.0f + (float)a * 10.0f) * spreadScale;
            float ry = (6.0f  + (float)a * 5.2f)  * spreadScale;
            float al = (0.72f - (float)a * 0.16f) * std::min(1.0f, spread * 3.0f);
            juce::Path lArc, rArc;
            lArc.addCentredArc(dotPt.x, dotPt.y, rx, ry, 0.0f, -2.25f, -0.89f, true);
            rArc.addCentredArc(dotPt.x, dotPt.y, rx, ry, 0.0f,  0.89f,  2.25f, true);
            g.setColour(wavePrimary.withAlpha(al));
            g.strokePath(lArc, juce::PathStrokeType(1.5f));
            g.strokePath(rArc, juce::PathStrokeType(1.5f));
        }
    }

    // Sound Source Orb (pulses bright when audio hits / ducking active; recedes gently at 100% Wet)
    const float audioHit = processor.getUiInputLevel();
    const float orbAlpha = std::clamp(1.0f - (mixVal * 0.35f) + audioHit * 0.30f, 0.55f, 1.0f);
    const float orbR = 8.5f + audioHit * 2.5f + duckAmt * 1.8f;

    g.setColour(waveGlow.withAlpha((0.35f + audioHit * 0.30f) * orbAlpha));
    g.fillEllipse(dotPt.x - orbR * 1.85f, dotPt.y - orbR * 1.85f, orbR * 3.7f, orbR * 3.7f);

    juce::ColourGradient orbGrad(waveGlow.brighter(0.35f).withAlpha(orbAlpha), dotPt.x - 3.0f, dotPt.y - 3.0f,
                                 (frozen ? juce::Colour(0xFF1A8FE3) : accent).darker(0.25f).withAlpha(orbAlpha),
                                 dotPt.x + orbR, dotPt.y + orbR, true);
    g.setGradientFill(orbGrad);
    g.fillEllipse(dotPt.x - orbR, dotPt.y - orbR, orbR * 2.0f, orbR * 2.0f);
    g.setColour(ink);
    g.drawEllipse(dotPt.x - orbR, dotPt.y - orbR, orbR * 2.0f, orbR * 2.0f, 1.6f);

    // 7. Minimalist Sketch Microphone Icon at Front-Bottom Center
    auto mic = stageToScreen(0.0f, 0.0f, geom).translated(0.0f, 3.0f);
    drawSketchMicIcon(g, mic, juce::Colour(pal.panelBg), ink);
}

// ============================================================================
// ToneShapeGraph - Live EQ Frequency Response Curve
// ============================================================================

void ToneShapeGraph::paint(juce::Graphics& g)
{
    const auto& pal = sketchLnf.getPalette();
    const auto ink    = juce::Colour(pal.inkPrimary);
    const auto gridC  = juce::Colour(pal.gridLine);
    const auto accent = juce::Colour(pal.accent);
    const auto panel  = juce::Colour(pal.panelBg);

    auto r = getLocalBounds().toFloat().reduced(2.0f);
    g.setColour(panel);
    g.fillRect(r);

    static const float freqLines[] = {
        30.f, 40.f, 50.f, 60.f, 80.f, 100.f, 200.f, 300.f, 400.f, 500.f, 600.f, 800.f,
        1000.f, 2000.f, 3000.f, 4000.f, 5000.f, 6000.f, 8000.f, 10000.f, 15000.f
    };
    const float logMin = std::log10(20.0f);
    const float logMax = std::log10(20000.0f);

    for (float f : freqLines)
    {
        float norm = (std::log10(f) - logMin) / (logMax - logMin);
        float x = r.getX() + norm * r.getWidth();
        bool major = (f == 100.f || f == 1000.f || f == 10000.f);
        g.setColour(gridC.withAlpha(major ? 0.85f : 0.45f));
        g.drawVerticalLine((int)std::round(x), r.getY(), r.getBottom());
    }

    for (int row = 1; row < 4; ++row)
    {
        float y = r.getY() + r.getHeight() * ((float)row / 4.0f);
        g.setColour(gridC.withAlpha(row == 2 ? 0.75f : 0.45f));
        g.drawHorizontalLine((int)std::round(y), r.getX(), r.getRight());
    }

    const float lowCut  = processor.apvts.getRawParameterValue("lowCut")->load();
    const float highCut = processor.apvts.getRawParameterValue("highCut")->load();
    const float damping = processor.apvts.getRawParameterValue("damping")->load();
    const float bright  = processor.apvts.getRawParameterValue("brightness")->load();
    const float tone    = processor.apvts.getRawParameterValue("tone")->load();

    const float effHighCut = std::clamp(highCut * (0.42f + tone * 0.95f), 1400.0f, 20000.0f);
    const float brightDb   = (bright - 0.5f) * 10.0f + (tone - 0.5f) * 5.0f;
    const float dampCut    = 18000.0f * std::clamp(1.25f - damping * 0.90f, 0.14f, 1.25f);

    juce::Path curve, fillArea;
    constexpr int numPts = 88;
    for (int i = 0; i <= numPts; ++i)
    {
        float t = (float)i / (float)numPts;
        float freq = std::pow(10.0f, logMin + t * (logMax - logMin));

        float rHp = lowCut / freq;
        float magHp = 1.0f / std::sqrt(1.0f + std::pow(rHp, 4.0f));
        float rLp = freq / effHighCut;
        float magLp = 1.0f / std::sqrt(1.0f + std::pow(rLp, 4.0f));
        float rDp = freq / dampCut;
        float magDp = 1.0f / std::sqrt(1.0f + rDp * rDp * 0.45f);
        float shelfAmt = 1.0f / (1.0f + std::pow(3400.0f / freq, 2.2f));
        float db = 20.0f * std::log10(std::max(1e-4f, magHp * magLp * magDp)) + brightDb * shelfAmt;

        float yNorm = std::clamp((db - (-18.0f)) / 28.0f, 0.0f, 1.0f);
        float px = r.getX() + t * r.getWidth();
        float py = r.getBottom() - yNorm * (r.getHeight() - 8.0f) - 2.0f;

        if (i == 0)
        {
            curve.startNewSubPath(px, py);
            fillArea.startNewSubPath(px, r.getBottom());
            fillArea.lineTo(px, py);
        }
        else
        {
            curve.lineTo(px, py);
            fillArea.lineTo(px, py);
        }
    }
    fillArea.lineTo(r.getRight(), r.getBottom());
    fillArea.closeSubPath();

    g.saveState();
    g.reduceClipRegion(fillArea);
    g.setColour(accent.withAlpha(0.16f));
    g.fillRect(r);
    g.setColour(ink.withAlpha(0.12f));
    for (float sx = r.getX() - r.getHeight(); sx < r.getRight() + r.getHeight(); sx += 6.0f)
        g.drawLine(sx, r.getBottom(), sx + r.getHeight() * 0.65f, r.getY(), 0.8f);
    g.restoreState();

    g.setColour(ink);
    g.strokePath(curve, juce::PathStrokeType(2.0f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
    drawSketchRect(g, r, ink, 1.4f);
}

// ============================================================================
// MotionPathCanvas - Live 3D Trajectory Preview (Synced to DSP!)
// ============================================================================

MotionPathCanvas::MiniGeom MotionPathCanvas::computeGeometry() const
{
    auto b = getLocalBounds().toFloat().reduced(6.0f, 4.0f);
    MiniGeom g;
    const float floorBot = b.getBottom() - 20.0f;
    const float floorTop = b.getY() + b.getHeight() * 0.28f;
    const float wallTop  = b.getY() + 2.0f;

    g.fl = { b.getX() + 4.0f, floorBot };
    g.fr = { b.getRight() - 4.0f, floorBot };
    g.bl = { b.getX() + 4.0f, floorTop };
    g.br = { b.getRight() - b.getWidth() * 0.22f, floorTop };
    g.tl = { g.bl.x, wallTop };
    g.tr = { g.br.x, wallTop };
    return g;
}

juce::Point<float> MotionPathCanvas::mapStage(float sx, float sy, const MiniGeom& g) const
{
    float u = (std::clamp(sx, -1.0f, 1.0f) + 1.0f) * 0.5f;
    float v = std::clamp(sy, 0.0f, 1.0f);
    float vp = std::pow(v, 0.88f);

    float leftX  = g.fl.x + (g.bl.x - g.fl.x) * vp;
    float rightX = g.fr.x + (g.br.x - g.fr.x) * vp;
    float y      = g.fl.y + (g.bl.y - g.fl.y) * vp;
    float x      = leftX + (rightX - leftX) * u;
    return { x, y };
}

void MotionPathCanvas::updateAnchorFromMouse(juce::Point<float> pt)
{
    auto g = computeGeometry();
    float vp = std::clamp((g.fl.y - pt.y) / std::max(1.0f, g.fl.y - g.bl.y), 0.0f, 1.0f);
    float sy = std::pow(vp, 1.0f / 0.88f);
    float leftX  = g.fl.x + (g.bl.x - g.fl.x) * vp;
    float rightX = g.fr.x + (g.br.x - g.fr.x) * vp;
    float u = std::clamp((pt.x - leftX) / std::max(1.0f, rightX - leftX), 0.0f, 1.0f);

    if (auto* px = processor.apvts.getParameter("posX")) px->setValueNotifyingHost(px->convertTo0to1(u * 2.0f - 1.0f));
    if (auto* py = processor.apvts.getParameter("posY")) py->setValueNotifyingHost(py->convertTo0to1(sy));
    repaint();
}

void MotionPathCanvas::mouseDown(const juce::MouseEvent& e) { updateAnchorFromMouse(e.position); }
void MotionPathCanvas::mouseDrag(const juce::MouseEvent& e) { updateAnchorFromMouse(e.position); }

void MotionPathCanvas::tickPreviewPhase(float dtSec)
{
    // Sync directly to audio DSP motion phase when audio engine is running; smooth fallback when idle
    float dspPh = processor.getUiMotionPhase();
    if (std::abs(dspPh - lastDspPhase) > 1e-5f)
    {
        uiPreviewPhase = dspPh;
        lastDspPhase = dspPh;
    }
    else
    {
        float rate = processor.apvts.getRawParameterValue("motionRate")->load();
        uiPreviewPhase += Vortex::kTwoPi * rate * dtSec;
        if (uiPreviewPhase >= Vortex::kTwoPi * 64.0f)
            uiPreviewPhase -= Vortex::kTwoPi * 64.0f;
    }
}

void MotionPathCanvas::paint(juce::Graphics& g)
{
    const auto& pal = sketchLnf.getPalette();
    const auto ink    = juce::Colour(pal.inkPrimary);
    const auto subInk = juce::Colour(pal.inkSecondary);
    const auto gridC  = juce::Colour(pal.gridLine);
    const auto shade  = juce::Colour(pal.wallShade);
    const auto accent = juce::Colour(pal.accent);
    const auto glow   = juce::Colour(pal.accentGlow);

    const auto geom = computeGeometry();

    juce::Path backWall;
    backWall.startNewSubPath(geom.tl); backWall.lineTo(geom.tr);
    backWall.lineTo(geom.br); backWall.lineTo(geom.bl); backWall.closeSubPath();
    g.setColour(shade.withAlpha(0.55f));
    g.fillPath(backWall);

    g.setColour(ink.withAlpha(0.75f));
    g.drawLine(geom.bl.x, geom.bl.y, geom.tl.x, geom.tl.y, 1.3f);
    g.drawLine(geom.br.x, geom.br.y, geom.tr.x, geom.tr.y, 1.3f);
    g.drawLine(geom.bl.x, geom.bl.y, geom.br.x, geom.br.y, 1.4f);

    juce::Path floorPoly;
    floorPoly.startNewSubPath(geom.fl); floorPoly.lineTo(geom.bl);
    floorPoly.lineTo(geom.br); floorPoly.lineTo(geom.fr); floorPoly.closeSubPath();
    g.setColour(juce::Colour(pal.stageFloorBg).withAlpha(0.85f));
    g.fillPath(floorPoly);

    for (int c = 0; c <= 5; ++c)
    {
        float sx = -1.0f + 2.0f * ((float)c / 5.0f);
        auto p0 = mapStage(sx, 0.0f, geom);
        auto p1 = mapStage(sx, 1.0f, geom);
        g.setColour(c == 0 || c == 5 ? ink.withAlpha(0.85f) : gridC.withAlpha(0.70f));
        g.drawLine(p0.x, p0.y, p1.x, p1.y, (c == 0 || c == 5) ? 1.6f : 1.0f);
    }
    for (int r = 0; r <= 5; ++r)
    {
        float sy = (float)r / 5.0f;
        auto p0 = mapStage(-1.0f, sy, geom);
        auto p1 = mapStage( 1.0f, sy, geom);
        g.setColour(r == 0 || r == 5 ? ink.withAlpha(0.85f) : gridC.withAlpha(0.70f));
        g.drawLine(p0.x, p0.y, p1.x, p1.y, (r == 0 || r == 5) ? 1.6f : 1.0f);
    }

    const int   mType   = (int)std::round(processor.apvts.getRawParameterValue("motionType")->load());
    const float radius  = processor.apvts.getRawParameterValue("motionRadius")->load();
    const float chaos   = processor.apvts.getRawParameterValue("motionChaos")->load();
    const float phaseDg = processor.apvts.getRawParameterValue("motionPhase")->load();
    const float baseX   = processor.apvts.getRawParameterValue("posX")->load();
    const float baseY   = processor.apvts.getRawParameterValue("posY")->load();
    const float posZ    = processor.getUiActiveZ();
    const float phaseRd = phaseDg * (Vortex::kPi / 180.0f);

    auto evalPoint = [&](float ph, float radScale) -> juce::Point<float>
    {
        float cx = chaos * 0.28f * (std::sin(ph * 1.732f) * 0.6f + std::cos(ph * 2.618f) * 0.4f);
        float cy = chaos * 0.20f * (std::cos(ph * 1.414f) * 0.6f + std::sin(ph * 2.236f) * 0.4f);
        float r = radius * radScale;
        if (mType == Vortex::MotionOrbit || mType == Vortex::MotionOff)
        {
            float sx = std::clamp(baseX + std::cos(ph) * (r * 0.68f) + cx, -0.96f, 0.96f);
            float sy = std::clamp(baseY + std::sin(ph) * (r * 0.36f) + cy,  0.02f, 0.96f);
            return mapStage(sx, sy, geom);
        }
        if (mType == Vortex::MotionSpin)
        {
            float sx = std::clamp(std::cos(ph) * (r * 0.78f) + cx, -0.96f, 0.96f);
            float sy = std::clamp(0.50f + std::sin(ph) * (r * 0.46f) + cy, 0.04f, 0.96f);
            return mapStage(sx, sy, geom);
        }
        float wx = 0.50f * std::sin(ph * 0.71f) + 0.32f * std::cos(ph * 1.37f) + 0.18f * std::sin(ph * 2.43f);
        float wy = 0.50f * std::cos(ph * 0.89f) + 0.32f * std::sin(ph * 1.63f) + 0.18f * std::cos(ph * 2.11f);
        float sx = std::clamp(baseX + wx * (r * 0.72f) + cx, -0.96f, 0.96f);
        float sy = std::clamp(baseY + wy * (r * 0.40f) + cy,  0.02f, 0.96f);
        return mapStage(sx, sy, geom);
    };

    float dash[2] = { 5.0f, 4.5f };
    const float pathAlpha = (mType == Vortex::MotionOff) ? 0.35f : 0.85f;
    const int numLoops = (mType == Vortex::MotionRandom) ? 1 : 2;

    for (int loop = 0; loop < numLoops; ++loop)
    {
        float rScale = (loop == 0) ? 1.0f : 0.58f;
        float maxAng = (mType == Vortex::MotionRandom) ? (Vortex::kTwoPi * 3.0f) : Vortex::kTwoPi;
        int steps = (mType == Vortex::MotionRandom) ? 100 : 56;

        juce::Path raw;
        for (int s = 0; s <= steps; ++s)
        {
            float ph = phaseRd + maxAng * ((float)s / (float)steps);
            auto pt = evalPoint(ph, rScale);
            if (s == 0) raw.startNewSubPath(pt);
            else        raw.lineTo(pt);
        }
        if (mType != Vortex::MotionRandom) raw.closeSubPath();

        juce::Path dashed;
        juce::PathStrokeType(1.3f).createDashedStroke(dashed, raw, dash, 2);
        g.setColour(ink.withAlpha(pathAlpha * (loop == 0 ? 1.0f : 0.70f)));
        g.fillPath(dashed);

        if (mType != Vortex::MotionOff)
        {
            for (int aIdx = 0; aIdx < 2; ++aIdx)
            {
                float aPh = phaseRd + (loop == 0 ? 0.9f : 2.5f) + (float)aIdx * Vortex::kPi;
                auto p0 = evalPoint(aPh, rScale);
                auto p1 = evalPoint(aPh + 0.08f, rScale);
                float dir = std::atan2(p1.y - p0.y, p1.x - p0.x);
                drawArrowHead(g, p1, dir, 6.5f, ink.withAlpha(0.85f));
            }
        }
    }

    float curPh = (mType == Vortex::MotionOff) ? phaseRd : (uiPreviewPhase + phaseRd);
    auto orbFloor = (mType == Vortex::MotionOff) ? mapStage(baseX, baseY, geom) : evalPoint(curPh, 1.0f);
    float zLiftPx = 6.0f + posZ * 30.0f;
    auto orbPt = orbFloor.translated(0.0f, -zLiftPx);

    g.setColour(ink.withAlpha(0.25f));
    g.fillEllipse(orbFloor.x - 8.0f, orbFloor.y - 2.5f, 16.0f, 5.0f);
    g.setColour(ink.withAlpha(0.80f));
    g.drawLine(orbFloor.x, orbFloor.y, orbPt.x, orbPt.y + 6.0f, 1.7f);

    const float orbR = 9.0f;
    g.setColour(glow.withAlpha(0.35f));
    g.fillEllipse(orbPt.x - orbR * 1.8f, orbPt.y - orbR * 1.8f, orbR * 3.6f, orbR * 3.6f);
    juce::ColourGradient grad(glow.brighter(0.4f), orbPt.x - 3.0f, orbPt.y - 3.0f,
                              accent.darker(0.28f), orbPt.x + orbR, orbPt.y + orbR, true);
    g.setGradientFill(grad);
    g.fillEllipse(orbPt.x - orbR, orbPt.y - orbR, orbR * 2.0f, orbR * 2.0f);
    g.setColour(ink);
    g.drawEllipse(orbPt.x - orbR, orbPt.y - orbR, orbR * 2.0f, orbR * 2.0f, 1.5f);

    g.setFont(makeSketchFont(10.0f, true));
    g.setColour(subInk);
    g.drawText("MOTION\nPATH", (int)(geom.fl.x + 24.0f), (int)(geom.fl.y - 38.0f), 62, 26, juce::Justification::centredLeft);

    drawSketchMicIcon(g, { geom.fl.x + 13.0f, geom.fl.y - 4.0f }, juce::Colour(pal.panelBg), ink);
}

// ============================================================================
// WanderWaveIcon - Animated "wander" Wave Sketch
// ============================================================================

void WanderWaveIcon::tick(float dtSec)
{
    float rate = processor.apvts.getRawParameterValue("motionRate")->load();
    phase += Vortex::kTwoPi * (0.45f + rate * 0.65f) * dtSec;
    if (phase >= Vortex::kTwoPi * 32.0f) phase -= Vortex::kTwoPi * 32.0f;
}

void WanderWaveIcon::paint(juce::Graphics& g)
{
    const auto& pal = sketchLnf.getPalette();
    const auto ink    = juce::Colour(pal.inkPrimary);
    const auto accent = juce::Colour(pal.accent);
    const float chaos = processor.apvts.getRawParameterValue("motionChaos")->load();
    const int   mType = (int)std::round(processor.apvts.getRawParameterValue("motionType")->load());

    auto b = getLocalBounds().toFloat();
    auto waveArea = b.withTrimmedBottom(14.0f).reduced(6.0f, 3.0f);
    const float cy = waveArea.getCentreY();
    const float amp = waveArea.getHeight() * (0.28f + chaos * 0.20f);

    for (int k = 0; k < 2; ++k)
    {
        juce::Path p;
        constexpr int steps = 30;
        juce::Point<float> prevPt, lastPt;
        for (int i = 0; i <= steps; ++i)
        {
            float t = (float)i / (float)steps;
            float px = waveArea.getX() + t * (waveArea.getWidth() - 4.0f);
            float phShift = (mType == Vortex::MotionOff ? 0.0f : phase) + (float)k * 1.9f;
            float py = cy + std::sin(t * Vortex::kTwoPi * (1.8f + (float)k * 0.35f) + phShift) * amp
                          + std::cos(t * Vortex::kTwoPi * 3.1f + phShift) * (amp * chaos * 0.35f);
            if (i == 0) p.startNewSubPath(px, py);
            else        p.lineTo(px, py);
            prevPt = lastPt;
            lastPt = { px, py };
        }
        g.setColour(k == 0 ? ink.withAlpha(0.88f) : (mType == Vortex::MotionOff ? ink.withAlpha(0.45f) : accent.withAlpha(0.88f)));
        g.strokePath(p, juce::PathStrokeType(1.3f));

        if (k == 0)
            drawArrowHead(g, lastPt, std::atan2(lastPt.y - prevPt.y, lastPt.x - prevPt.x), 5.0f, ink.withAlpha(0.88f));
    }

    g.setFont(makeSketchFont(10.0f, true));
    g.setColour(ink);
    g.drawText("wander", 0, (int)(b.getBottom() - 13.0f), getWidth(), 12, juce::Justification::centred);
}

// ============================================================================
// VortexStageEditor - Main Controller (780x520 Compact + 75/100/125/150% Scale)
// ============================================================================

VortexStageEditor::VortexStageEditor(VortexStageProcessor& p)
    : AudioProcessorEditor(&p), processor(p), root(*this)
{
    setOpaque(true);
    setLookAndFeel(&sketchLnf);
    addAndMakeVisible(root);
    root.setBounds(0, 0, kBaseW, kBaseH);

    // 1. Top Header Bar Controls
    presetPrevBtn.onClick = [this]
    {
        int next = (processor.getCurrentProgram() - 1 + Vortex::kNumPresets) % Vortex::kNumPresets;
        processor.loadFactoryPreset(next);
        updatePresetButtonText();
        updateMotionTypeButtons();
    };
    root.addAndMakeVisible(presetPrevBtn);

    presetMenuBtn.onClick = [this] { showCategorizedPresetMenu(); };
    root.addAndMakeVisible(presetMenuBtn);

    presetNextBtn.onClick = [this]
    {
        int next = (processor.getCurrentProgram() + 1) % Vortex::kNumPresets;
        processor.loadFactoryPreset(next);
        updatePresetButtonText();
        updateMotionTypeButtons();
    };
    root.addAndMakeVisible(presetNextBtn);

    themeIconBtn = std::make_unique<ThemeIconButton>(sketchLnf);
    themeIconBtn->onLeftClick = [this]
    {
        int next = (processor.uiThemeIndex.load() + 1) % Vortex::kNumThemes;
        processor.uiThemeIndex.store(next);
        applyTheme(next);
    };
    themeIconBtn->onRightClick = [this] { showThemePopupMenu(); };
    root.addAndMakeVisible(*themeIconBtn);

    toneMotionToggle = std::make_unique<PillToggleButton>(sketchLnf);
    toneMotionToggle->onToggle = [this](bool on)
    {
        setActivePage(on ? PageToneMotion : PageStage);
    };
    root.addAndMakeVisible(*toneMotionToggle);

    // 2. Page 0 Left Box: Compact 3D Stage + Y/Z/X Faders + GRID SNAP ON/FREE
    for (int i = 0; i < Vortex::NumStageTypes; ++i)
        stageBox.addItem("STAGE: " + juce::String(Vortex::getStageSpecs()[(size_t)i].name), i + 1);
    root.addAndMakeVisible(stageBox);

    for (int i = 0; i < Vortex::NumWallMaterials; ++i)
        wallBox.addItem("WALL: " + juce::String(Vortex::getWallSpecs()[(size_t)i].name), i + 1);
    root.addAndMakeVisible(wallBox);

    gridSnapBtn.setClickingTogglesState(true);
    gridSnapBtn.onClick = [this]
    {
        processor.uiGridSnap.store(gridSnapBtn.getToggleState());
        updateGridSnapState();
    };
    root.addAndMakeVisible(gridSnapBtn);

    stageCanvas = std::make_unique<Stage3DCanvas>(processor, sketchLnf);
    root.addAndMakeVisible(*stageCanvas);

    // Y Vertical Fader (Double-Click resets ONLY Y to 0.0!)
    yDepthSlider.setSliderStyle(juce::Slider::LinearVertical);
    yDepthSlider.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
    yDepthSlider.setDoubleClickReturnValue(true, 0.0);
    yDepthSlider.setGridSnapConfig(&processor.uiGridSnap, 1.0 / 6.0);
    root.addAndMakeVisible(yDepthSlider);

    yDepthLabel.setText("Y", juce::dontSendNotification);
    yDepthLabel.setJustificationType(juce::Justification::centred);
    yDepthLabel.setFont(makeSketchFont(11.5f, true));
    root.addAndMakeVisible(yDepthLabel);

    // Z Vertical Fader (Double-Click resets ONLY Z to 0.0!)
    zHeightSlider.setSliderStyle(juce::Slider::LinearVertical);
    zHeightSlider.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
    zHeightSlider.setDoubleClickReturnValue(true, 0.0);
    root.addAndMakeVisible(zHeightSlider);

    zHeightLabel.setText("Z", juce::dontSendNotification);
    zHeightLabel.setJustificationType(juce::Justification::centred);
    zHeightLabel.setFont(makeSketchFont(11.5f, true));
    root.addAndMakeVisible(zHeightLabel);

    // X (PAN) Horizontal Fader directly below Stage (Double-Click resets ONLY X to 0.0!)
    xPanSlider.setSliderStyle(juce::Slider::LinearHorizontal);
    xPanSlider.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
    xPanSlider.setDoubleClickReturnValue(true, 0.0);
    xPanSlider.setGridSnapConfig(&processor.uiGridSnap, 0.25);
    root.addAndMakeVisible(xPanSlider);

    xPanLabel.setText("X (PAN)", juce::dontSendNotification);
    xPanLabel.setJustificationType(juce::Justification::centredLeft);
    xPanLabel.setFont(makeSketchFont(11.0f, true));
    root.addAndMakeVisible(xPanLabel);

    // 3. Page 0 Right Box: STAGE MICS (6 Vertical Mixer Strips + ON/OFF)
    stageMicsTitle.setText("STAGE MICS", juce::dontSendNotification);
    stageMicsTitle.setJustificationType(juce::Justification::centred);
    stageMicsTitle.setFont(makeSketchFont(13.5f, true));
    root.addAndMakeVisible(stageMicsTitle);

    static const char* micTitles[6]   = { "CLOSE", "TREE", "OUTRIG", "CANOPY", "AMBIENT", "GALLERY" };
    static const double micDefs[6]    = { 0.85, 0.72, 0.52, 0.42, 0.48, 0.35 };
    for (int i = 0; i < 6; ++i)
        configureMicStrip(i, micOnBtns[(size_t)i], micFaders[(size_t)i], micLabels[(size_t)i], micTitles[i], micDefs[i]);

    // 4. Bottom Fixed Control Strip (6 Knobs + FREEZE)
    configureKnob(decaySlider,   decayLabel,   "DECAY");
    configureKnob(widthSlider,   widthLabel,   "WIDTH");
    configureKnob(spreadSlider,  spreadLabel,  "SPREAD");
    configureKnob(toneSlider,    toneLabel,    "TONE");
    configureKnob(duckingSlider, duckingLabel, "DUCKING");
    configureKnob(mixSlider,     mixLabel,     "MIX");
    root.addAndMakeVisible(freezeBtn);

    // 5. Page 1: Tone & Motion Control Page
    subTabToneBtn.setClickingTogglesState(false);
    subTabToneBtn.onClick = [this] { setActivePage(PageToneMotion); };
    root.addAndMakeVisible(subTabToneBtn);

    subTabSpaceBtn.setClickingTogglesState(false);
    subTabSpaceBtn.onClick = [this] { setActivePage(PageSpaceFx); };
    root.addAndMakeVisible(subTabSpaceBtn);

    toneShapeTitle.setText("TONE SHAPE", juce::dontSendNotification);
    toneShapeTitle.setFont(makeSketchFont(12.0f, true));
    root.addAndMakeVisible(toneShapeTitle);

    eqFilterSubtitle.setText("EQ FILTER (high & low roll-off)", juce::dontSendNotification);
    eqFilterSubtitle.setFont(makeSketchFont(11.0f, true));
    root.addAndMakeVisible(eqFilterSubtitle);

    toneShapeGraph = std::make_unique<ToneShapeGraph>(processor, sketchLnf);
    root.addAndMakeVisible(*toneShapeGraph);

    configureKnob(lowCutSlider,     lowCutLabel,     "LOW CUT",    " Hz", true);
    configureKnob(highCutSlider,    highCutLabel,    "HIGH CUT",   " Hz", true);
    configureKnob(dampingSlider,    dampingLabel,    "DAMPING");
    configureKnob(brightnessSlider, brightnessLabel, "BRIGHTNESS");

    motionTypeLabel.setText("MOTION", juce::dontSendNotification);
    motionTypeLabel.setJustificationType(juce::Justification::centredRight);
    motionTypeLabel.setFont(makeSketchFont(11.0f, true));
    root.addAndMakeVisible(motionTypeLabel);

    motionSectionLabel.setText("MOTION PATH (3D)", juce::dontSendNotification);
    motionSectionLabel.setFont(makeSketchFont(12.0f, true));
    root.addAndMakeVisible(motionSectionLabel);

    auto bindMotionBtn = [this](juce::TextButton& btn, int typeIdx)
    {
        btn.setClickingTogglesState(false);
        btn.onClick = [this, typeIdx]
        {
            if (auto* param = processor.apvts.getParameter("motionType"))
                param->setValueNotifyingHost(param->convertTo0to1((float)typeIdx));
            updateMotionTypeButtons();
        };
        root.addAndMakeVisible(btn);
    };
    bindMotionBtn(mOffBtn,    Vortex::MotionOff);
    bindMotionBtn(mOrbitBtn,  Vortex::MotionOrbit);
    bindMotionBtn(mSpinBtn,   Vortex::MotionSpin);
    bindMotionBtn(mRandomBtn, Vortex::MotionRandom);

    motionPathCanvas = std::make_unique<MotionPathCanvas>(processor, sketchLnf);
    root.addAndMakeVisible(*motionPathCanvas);

    configureKnob(motionRateSlider,   motionRateLabel,   "RATE",   " Hz");
    configureKnob(motionRadiusSlider, motionRadiusLabel, "RADIUS");
    configureKnob(motionChaosSlider,  motionChaosLabel,  "CHAOS");
    configureKnob(motionPhaseSlider,  motionPhaseLabel,  "PHASE",  " deg");

    wanderIcon = std::make_unique<WanderWaveIcon>(processor, sketchLnf);
    root.addAndMakeVisible(*wanderIcon);

    // 6. Page 2: Space & Pro FX Sub-Page
    configureKnob(proxSlider,        proxLabel,        "PROXIMITY");
    configureKnob(transientSlider,   transientLabel,   "PUNCH SAVE");
    configureKnob(crossBounceSlider, crossBounceLabel, "CROSS-BOUNCE");
    root.addAndMakeVisible(headShadowBtn);
    root.addAndMakeVisible(bassMonoBtn);

    configureKnob(preDelaySlider, preDelayLabel, "PRE-DELAY", " ms");
    configureKnob(tailModSlider,  tailModLabel,  "TAIL MOD");
    configureKnob(shimmerSlider,  shimmerLabel,  "SHIMMER");

    juce::StringArray syncNames { "Free (ms)", "1/64", "1/32", "1/16", "1/8", "1/8 Dot", "1/4" };
    for (int i = 0; i < syncNames.size(); ++i) syncBox.addItem(syncNames[i], i + 1);
    root.addAndMakeVisible(syncBox);
    syncLabel.setText("BPM SYNC", juce::dontSendNotification);
    syncLabel.setJustificationType(juce::Justification::centred);
    syncLabel.setFont(makeSketchFont(10.5f, true));
    root.addAndMakeVisible(syncLabel);

    for (int i = 0; i < Vortex::kNumThemes; ++i)
        themeSelectBox.addItem(Vortex::getThemes()[(size_t)i].name, i + 1);
    themeSelectBox.setSelectedId(processor.uiThemeIndex.load() + 1, juce::dontSendNotification);
    themeSelectBox.onChange = [this]
    {
        int idx = std::max(0, themeSelectBox.getSelectedId() - 1);
        processor.uiThemeIndex.store(idx);
        applyTheme(idx);
    };
    root.addAndMakeVisible(themeSelectBox);
    themeSelectLabel.setText("UI THEME (10)", juce::dontSendNotification);
    themeSelectLabel.setJustificationType(juce::Justification::centredLeft);
    themeSelectLabel.setFont(makeSketchFont(10.5f, true));
    root.addAndMakeVisible(themeSelectLabel);

    scaleSelectBox.addItem("75%  (585x390)",  1);
    scaleSelectBox.addItem("100% (780x520)",  2);
    scaleSelectBox.addItem("125% (975x650)",  3);
    scaleSelectBox.addItem("150% (1170x780)", 4);
    scaleSelectBox.setSelectedId(processor.uiScaleIndex.load() + 1, juce::dontSendNotification);
    scaleSelectBox.onChange = [this]
    {
        int idx = std::max(0, scaleSelectBox.getSelectedId() - 1);
        processor.uiScaleIndex.store(idx);
        applyWindowScale(idx);
    };
    root.addAndMakeVisible(scaleSelectBox);
    scaleSelectLabel.setText("WINDOW SCALE", juce::dontSendNotification);
    scaleSelectLabel.setJustificationType(juce::Justification::centredLeft);
    scaleSelectLabel.setFont(makeSketchFont(10.5f, true));
    root.addAndMakeVisible(scaleSelectLabel);

    guideSelectBox.addItem("Off",  1);
    guideSelectBox.addItem("Orchestra", 2);
    guideSelectBox.addItem("Band / Folk", 3);
    guideSelectBox.setSelectedId(processor.uiGuideMode.load() + 1, juce::dontSendNotification);
    guideSelectBox.onChange = [this]
    {
        processor.uiGuideMode.store(std::max(0, guideSelectBox.getSelectedId() - 1));
        if (stageCanvas) stageCanvas->repaint();
    };
    root.addAndMakeVisible(guideSelectBox);
    guideSelectLabel.setText("STAGE SEATING GUIDE", juce::dontSendNotification);
    guideSelectLabel.setJustificationType(juce::Justification::centredLeft);
    guideSelectLabel.setFont(makeSketchFont(10.5f, true));
    root.addAndMakeVisible(guideSelectLabel);

    animToggleBtn.setToggleState(processor.uiAnimOn.load(), juce::dontSendNotification);
    animToggleBtn.onClick = [this] { processor.uiAnimOn.store(animToggleBtn.getToggleState()); };
    root.addAndMakeVisible(animToggleBtn);

    resetStageBtn.onClick = [this]
    {
        if (auto* px = processor.apvts.getParameter("posX")) px->setValueNotifyingHost(px->convertTo0to1(0.0f));
        if (auto* py = processor.apvts.getParameter("posY")) py->setValueNotifyingHost(py->convertTo0to1(0.0f));
        if (auto* pz = processor.apvts.getParameter("posZ")) pz->setValueNotifyingHost(pz->convertTo0to1(0.0f));
    };
    root.addAndMakeVisible(resetStageBtn);

    // 7. Bind APVTS Attachments
    auto& ap = processor.apvts;
    stageAtt = std::make_unique<ComboAtt>(ap, "stage", stageBox);
    wallAtt  = std::make_unique<ComboAtt>(ap, "wall",  wallBox);
    syncAtt  = std::make_unique<ComboAtt>(ap, "preDelaySync", syncBox);

    xPanAtt    = std::make_unique<SliderAtt>(ap, "posX", xPanSlider);
    yDepthAtt  = std::make_unique<SliderAtt>(ap, "posY", yDepthSlider);
    zHeightAtt = std::make_unique<SliderAtt>(ap, "posZ", zHeightSlider);

    static const char* micParamIds[6]   = { "micClose", "micTree", "micOutrig", "micCanopy", "micAmbient", "micGallery" };
    static const char* micOnParamIds[6] = { "micCloseOn", "micTreeOn", "micOutrigOn", "micCanopyOn", "micAmbientOn", "micGalleryOn" };
    for (int i = 0; i < 6; ++i)
    {
        micFaderAtts[(size_t)i] = std::make_unique<SliderAtt>(ap, micParamIds[i],   micFaders[(size_t)i]);
        micOnAtts[(size_t)i]    = std::make_unique<ButtonAtt>(ap, micOnParamIds[i], micOnBtns[(size_t)i]);
    }

    decayAtt   = std::make_unique<SliderAtt>(ap, "decay",   decaySlider);
    widthAtt   = std::make_unique<SliderAtt>(ap, "width",   widthSlider);
    spreadAtt  = std::make_unique<SliderAtt>(ap, "spread",  spreadSlider);
    toneAtt    = std::make_unique<SliderAtt>(ap, "tone",    toneSlider);
    duckingAtt = std::make_unique<SliderAtt>(ap, "ducking", duckingSlider);
    mixAtt     = std::make_unique<SliderAtt>(ap, "mix",     mixSlider);

    lowCutAtt     = std::make_unique<SliderAtt>(ap, "lowCut",     lowCutSlider);
    highCutAtt    = std::make_unique<SliderAtt>(ap, "highCut",    highCutSlider);
    dampingAtt    = std::make_unique<SliderAtt>(ap, "damping",    dampingSlider);
    brightnessAtt = std::make_unique<SliderAtt>(ap, "brightness", brightnessSlider);

    motionRateAtt   = std::make_unique<SliderAtt>(ap, "motionRate",   motionRateSlider);
    motionRadiusAtt = std::make_unique<SliderAtt>(ap, "motionRadius", motionRadiusSlider);
    motionChaosAtt  = std::make_unique<SliderAtt>(ap, "motionChaos",  motionChaosSlider);
    motionPhaseAtt  = std::make_unique<SliderAtt>(ap, "motionPhase",  motionPhaseSlider);

    proxAtt        = std::make_unique<SliderAtt>(ap, "proximity",   proxSlider);
    transientAtt   = std::make_unique<SliderAtt>(ap, "transient",   transientSlider);
    crossBounceAtt = std::make_unique<SliderAtt>(ap, "crossBounce", crossBounceSlider);
    preDelayAtt    = std::make_unique<SliderAtt>(ap, "preDelay",    preDelaySlider);
    tailModAtt     = std::make_unique<SliderAtt>(ap, "tailMod",     tailModSlider);
    shimmerAtt     = std::make_unique<SliderAtt>(ap, "shimmer",     shimmerSlider);

    freezeAtt     = std::make_unique<ButtonAtt>(ap, "freeze",     freezeBtn);
    headShadowAtt = std::make_unique<ButtonAtt>(ap, "headShadow", headShadowBtn);
    bassMonoAtt   = std::make_unique<ButtonAtt>(ap, "bassMono",   bassMonoBtn);

    uiReady = true;
    applyTheme(processor.uiThemeIndex.load());
    updateGridSnapState();
    updatePresetButtonText();
    setActivePage(PageStage);
    updateMotionTypeButtons();
    applyWindowScale(processor.uiScaleIndex.load());
    startTimerHz(30);
}

VortexStageEditor::~VortexStageEditor()
{
    stopTimer();
    setLookAndFeel(nullptr);
}

void VortexStageEditor::parentHierarchyChanged()
{
#if JUCE_WINDOWS
    if (auto* peer = getPeer())
        peer->setCurrentRenderingEngine(0); // Force Software Renderer on Windows (100% FL Studio safe)
#endif
    if (uiReady)
    {
        rebuildBackgroundCache();
        root.repaint();
        repaint();
    }
}

void VortexStageEditor::configureKnob(juce::Slider& s, juce::Label& l, const juce::String& text,
                                      const juce::String& suffix, bool hzFormat)
{
    s.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    s.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);

    if (hzFormat)
    {
        s.textFromValueFunction = [](double v)
        {
            if (v >= 1000.0) return juce::String(v / 1000.0, 1) + "k";
            return juce::String((int)std::round(v)) + "Hz";
        };
    }
    else if (suffix == " deg")
    {
        s.textFromValueFunction = [](double v) { return juce::String((int)std::round(v)) + juce::String::charToString(0x00B0); };
    }
    else if (suffix == " Hz")
    {
        s.textFromValueFunction = [](double v) { return juce::String(v, 2) + "Hz"; };
    }
    else if (suffix.isNotEmpty())
    {
        s.setTextValueSuffix(suffix);
    }
    else
    {
        s.textFromValueFunction = [](double v) { return juce::String((int)std::round(v * 100.0)) + "%"; };
    }

    root.addAndMakeVisible(s);

    l.setText(text, juce::dontSendNotification);
    l.setJustificationType(juce::Justification::centred);
    l.setFont(makeSketchFont(10.5f, true));
    root.addAndMakeVisible(l);
}

void VortexStageEditor::configureMicStrip(int idx, juce::ToggleButton& btn, juce::Slider& fader,
                                          juce::Label& lbl, const juce::String& name, double defaultVal)
{
    btn.getProperties().set("isMicBtn", true);
    btn.setButtonText("ON");
    btn.onClick = [this, idx]
    {
        micFaders[(size_t)idx].setEnabled(micOnBtns[(size_t)idx].getToggleState());
        if (stageCanvas) stageCanvas->repaint();
    };
    root.addAndMakeVisible(btn);

    fader.setSliderStyle(juce::Slider::LinearVertical);
    fader.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
    fader.setDoubleClickReturnValue(true, defaultVal);
    root.addAndMakeVisible(fader);

    lbl.setText(name, juce::dontSendNotification);
    lbl.setJustificationType(juce::Justification::centred);
    lbl.setFont(makeSketchFont(10.0f, true));
    root.addAndMakeVisible(lbl);
}

void VortexStageEditor::updateGridSnapState()
{
    bool snapOn = processor.uiGridSnap.load(std::memory_order_relaxed);
    gridSnapBtn.setToggleState(snapOn, juce::dontSendNotification);
    gridSnapBtn.setButtonText(snapOn ? "GRID: SNAP" : "GRID: FREE");
    if (stageCanvas) stageCanvas->repaint();
}

void VortexStageEditor::updatePresetButtonText()
{
    int idx = std::clamp(processor.getCurrentProgram(), 0, Vortex::kNumPresets - 1);
    const auto& pr = Vortex::getFactoryPresets()[(size_t)idx];
    juce::String shortCat = juce::String(pr.category).upToFirstOccurrenceOf(" ", false, false);
    presetMenuBtn.setButtonText(shortCat + " - " + juce::String(pr.name) + "  v");
}

void VortexStageEditor::showCategorizedPresetMenu()
{
    juce::PopupMenu rootMenu;
    const auto& presets = Vortex::getFactoryPresets();
    const int curIdx = processor.getCurrentProgram();

    // Group presets into ordered Category Sub-Menus (with side arrow -> full preset list!)
    juce::StringArray seenCats;
    for (int i = 0; i < Vortex::kNumPresets; ++i)
    {
        juce::String cat(presets[(size_t)i].category);
        if (!seenCats.contains(cat))
            seenCats.add(cat);
    }

    for (const auto& cat : seenCats)
    {
        juce::PopupMenu sub;
        for (int i = 0; i < Vortex::kNumPresets; ++i)
        {
            if (juce::String(presets[(size_t)i].category) == cat)
                sub.addItem(i + 1, presets[(size_t)i].name, true, i == curIdx);
        }
        rootMenu.addSubMenu(cat, sub);
    }

    rootMenu.showMenuAsync(juce::PopupMenu::Options().withTargetComponent(&presetMenuBtn),
                           [this](int result)
                           {
                               if (result >= 1 && result <= Vortex::kNumPresets)
                               {
                                   processor.loadFactoryPreset(result - 1);
                                   updatePresetButtonText();
                                   updateMotionTypeButtons();
                                   if (stageCanvas) stageCanvas->repaint();
                               }
                           });
}

void VortexStageEditor::showThemePopupMenu()
{
    juce::PopupMenu menu;
    int cur = processor.uiThemeIndex.load();
    for (int i = 0; i < Vortex::kNumThemes; ++i)
        menu.addItem(i + 1, Vortex::getThemes()[(size_t)i].name, true, i == cur);

    menu.showMenuAsync(juce::PopupMenu::Options().withTargetComponent(themeIconBtn.get()),
                       [this](int result)
                       {
                           if (result >= 1 && result <= Vortex::kNumThemes)
                           {
                               processor.uiThemeIndex.store(result - 1);
                               applyTheme(result - 1);
                           }
                       });
}

void VortexStageEditor::applyWindowScale(int scaleIdx)
{
    static constexpr float scales[4] = { 0.75f, 1.00f, 1.25f, 1.50f };
    scaleIdx = std::clamp(scaleIdx, 0, 3);
    lastScaleIdx = scaleIdx;
    const float sc = scales[scaleIdx];

    root.setBounds(0, 0, kBaseW, kBaseH);
    root.setTransform(juce::AffineTransform::scale(sc));
    scaleSelectBox.setSelectedId(scaleIdx + 1, juce::dontSendNotification);

    const int newW = (int)std::round((float)kBaseW * sc);
    const int newH = (int)std::round((float)kBaseH * sc);
    if (getWidth() != newW || getHeight() != newH)
        setSize(newW, newH);

    layoutRoot();
    rebuildBackgroundCache();
    root.repaint();
}

void VortexStageEditor::applyTheme(int themeIdx)
{
    themeIdx = std::clamp(themeIdx, 0, Vortex::kNumThemes - 1);
    lastThemeIdx = themeIdx;
    const auto& pal = Vortex::getThemes()[(size_t)themeIdx];
    sketchLnf.setPalette(pal);

    const auto ink = juce::Colour(pal.inkPrimary);
    const auto bg  = juce::Colour(pal.panelBg);

    sketchLnf.setColour(juce::Label::textColourId, ink);
    sketchLnf.setColour(juce::ComboBox::textColourId, ink);
    sketchLnf.setColour(juce::ComboBox::backgroundColourId, bg);
    sketchLnf.setColour(juce::PopupMenu::textColourId, ink);
    sketchLnf.setColour(juce::PopupMenu::highlightedBackgroundColourId, juce::Colour(pal.accent));
    sketchLnf.setColour(juce::PopupMenu::highlightedTextColourId, juce::Colour(0xFF14110E));
    sketchLnf.setColour(juce::TextButton::textColourOffId, ink);
    sketchLnf.setColour(juce::TextButton::textColourOnId, ink);

    if (themeIconBtn)
        themeIconBtn->setTooltip("Theme: " + juce::String(pal.name) + " (Right-click for all 10)");
    themeSelectBox.setSelectedId(themeIdx + 1, juce::dontSendNotification);

    rebuildBackgroundCache();
    root.repaint();
}

void VortexStageEditor::rebuildBackgroundCache()
{
    const auto& pal = sketchLnf.getPalette();
    const auto paper  = juce::Colour(pal.paperBg);
    const auto panel  = juce::Colour(pal.panelBg);
    const auto ink    = juce::Colour(pal.inkPrimary);
    const auto subInk = juce::Colour(pal.inkSecondary);

    cachedBg = juce::Image(juce::Image::ARGB, kBaseW, kBaseH, true, juce::SoftwareImageType());
    juce::Graphics g(cachedBg);

    g.fillAll(paper);

    g.setColour(ink.withAlpha(0.022f));
    for (int y = 0; y < kBaseH; y += 5)
        g.drawHorizontalLine(y, 0.0f, (float)kBaseW);

    if (pal.noiseIntensity > 0.05f)
    {
        juce::Random rng(6192026);
        const int speckles = (int)(pal.noiseIntensity * 2200.0f);
        for (int i = 0; i < speckles; ++i)
        {
            float sx = rng.nextFloat() * (float)kBaseW;
            float sy = rng.nextFloat() * (float)kBaseH;
            float sz = 0.8f + rng.nextFloat() * (pal.noiseIntensity > 0.5f ? 2.2f : 1.1f);
            float al = (0.04f + rng.nextFloat() * 0.15f) * pal.noiseIntensity;
            bool lightSpec = pal.isDark && (rng.nextFloat() > 0.45f);
            g.setColour((lightSpec ? juce::Colours::white : ink).withAlpha(al));
            g.fillEllipse(sx, sy, sz, sz);
        }

        if (pal.noiseIntensity > 0.5f)
        {
            for (int i = 0; i < 65; ++i)
            {
                float sx = rng.nextFloat() * (float)kBaseW;
                float sy = rng.nextFloat() * (float)kBaseH;
                float dx = (rng.nextFloat() - 0.5f) * 28.0f;
                float dy = (rng.nextFloat() - 0.5f) * 18.0f;
                g.setColour((pal.isDark ? juce::Colours::white : ink).withAlpha(0.08f));
                g.drawLine(sx, sy, sx + dx, sy + dy, 0.8f);
            }
        }
    }

    auto outer      = juce::Rectangle<float>(10.0f, 10.0f, (float)kBaseW - 20.0f, (float)kBaseH - 20.0f);
    auto headerRect = juce::Rectangle<float>(outer.getX(), outer.getY(), outer.getWidth(), 56.0f);
    auto bottomRect = juce::Rectangle<float>(outer.getX(), outer.getBottom() - 102.0f, outer.getWidth(), 102.0f);
    auto centerRect = juce::Rectangle<float>(outer.getX(), headerRect.getBottom() + 5.0f,
                                             outer.getWidth(), bottomRect.getY() - headerRect.getBottom() - 10.0f);

    g.setColour(panel.withAlpha(pal.noiseIntensity > 0.5f ? 0.62f : 0.82f));
    g.fillRect(headerRect);
    g.fillRect(bottomRect);

    drawCornerHatch(g, headerRect, ink);
    drawCornerHatch(g, bottomRect, ink);

    drawSketchRect(g, outer, ink, 1.9f);
    drawSketchRect(g, headerRect, ink, 1.5f);
    drawSketchRect(g, bottomRect, ink, 1.5f);

    // Registration crosshair marks matching blueprint 686fbe79.png
    g.setColour(ink.withAlpha(0.38f));
    g.drawLine(outer.getCentreX(), outer.getY() - 8.0f, outer.getCentreX(), outer.getY() + 6.0f, 0.9f);
    g.drawLine(outer.getCentreX(), outer.getBottom() - 6.0f, outer.getCentreX(), outer.getBottom() + 8.0f, 0.9f);
    g.drawLine(outer.getX() - 8.0f, outer.getCentreY(), outer.getX() + 6.0f, outer.getCentreY(), 0.9f);
    g.drawLine(outer.getRight() - 6.0f, outer.getCentreY(), outer.getRight() + 8.0f, outer.getCentreY(), 0.9f);

    // TOP-LEFT: Square Box Logo [N6] + Large VORTEXSTAGE + small v1.0.1 (NO studio text!)
    auto logoBox = juce::Rectangle<float>(headerRect.getX() + 10.0f, headerRect.getY() + 8.0f, 40.0f, 40.0f);
    g.setColour(paper);
    g.fillRect(logoBox);
    drawSketchRect(g, logoBox, ink, 2.4f);
    g.setColour(ink);
    g.setFont(makeSketchFont(21.0f, true));
    g.drawText("N6", logoBox.toNearestInt(), juce::Justification::centred);

    auto titleFont = makeSketchFont(25.0f, true);
    g.setFont(titleFont);
    g.setColour(ink);
    const float titleX = logoBox.getRight() + 10.0f;
    g.drawText("VORTEXSTAGE", (int)titleX, (int)(headerRect.getY() + 10.0f),
               196, 34, juce::Justification::centredLeft);

    juce::GlyphArrangement ga;
    ga.addLineOfText(titleFont, "VORTEXSTAGE", 0.0f, 0.0f);
    const float titleW = ga.getBoundingBox(0, -1, true).getWidth();

    g.setFont(makeSketchFont(11.5f, true));
    g.setColour(subInk);
    g.drawText("v" VORTEX_VERSION_STR, (int)(titleX + titleW + 6.0f), (int)(headerRect.getY() + 24.0f),
               52, 16, juce::Justification::centredLeft);

    (void)centerRect;
}

void VortexStageEditor::setActivePage(ActivePage page)
{
    currentPage = page;
    if (toneMotionToggle)
        toneMotionToggle->setActive(page != PageStage);

    const bool isStage = (page == PageStage);
    const bool isTone  = (page == PageToneMotion);
    const bool isSpace = (page == PageSpaceFx);

    // Page 0: Main Stage + 6 Stage Mics
    stageBox.setVisible(isStage);
    wallBox.setVisible(isStage);
    gridSnapBtn.setVisible(isStage);
    if (stageCanvas) stageCanvas->setVisible(isStage);

    yDepthSlider.setVisible(isStage);
    yDepthLabel.setVisible(isStage);
    xPanSlider.setVisible(isStage);
    xPanLabel.setVisible(isStage);

    // Z-Height visible on BOTH Main Stage and Tone & Motion Page!
    zHeightSlider.setVisible(isStage || isTone);
    zHeightLabel.setVisible(isStage || isTone);

    stageMicsTitle.setVisible(isStage);
    for (int i = 0; i < 6; ++i)
    {
        micOnBtns[(size_t)i].setVisible(isStage);
        micFaders[(size_t)i].setVisible(isStage);
        micLabels[(size_t)i].setVisible(isStage);
        micFaders[(size_t)i].setEnabled(micOnBtns[(size_t)i].getToggleState());
    }

    // Sub-tabs on Tone & Motion / Space & FX
    subTabToneBtn.setVisible(isTone || isSpace);
    subTabSpaceBtn.setVisible(isTone || isSpace);
    subTabToneBtn.setToggleState(isTone, juce::dontSendNotification);
    subTabSpaceBtn.setToggleState(isSpace, juce::dontSendNotification);

    // Page 1: Tone & Motion
    toneShapeTitle.setVisible(isTone);
    eqFilterSubtitle.setVisible(isTone);
    if (toneShapeGraph) toneShapeGraph->setVisible(isTone);
    lowCutSlider.setVisible(isTone);     lowCutLabel.setVisible(isTone);
    highCutSlider.setVisible(isTone);    highCutLabel.setVisible(isTone);
    dampingSlider.setVisible(isTone);    dampingLabel.setVisible(isTone);
    brightnessSlider.setVisible(isTone); brightnessLabel.setVisible(isTone);

    motionTypeLabel.setVisible(isTone);
    motionSectionLabel.setVisible(isTone);
    mOffBtn.setVisible(isTone);
    mOrbitBtn.setVisible(isTone);
    mSpinBtn.setVisible(isTone);
    mRandomBtn.setVisible(isTone);

    if (motionPathCanvas) motionPathCanvas->setVisible(isTone);
    motionRateSlider.setVisible(isTone);   motionRateLabel.setVisible(isTone);
    motionRadiusSlider.setVisible(isTone); motionRadiusLabel.setVisible(isTone);
    motionChaosSlider.setVisible(isTone);  motionChaosLabel.setVisible(isTone);
    motionPhaseSlider.setVisible(isTone);  motionPhaseLabel.setVisible(isTone);
    if (wanderIcon) wanderIcon->setVisible(isTone);

    // Page 2: Space & FX
    proxSlider.setVisible(isSpace);        proxLabel.setVisible(isSpace);
    transientSlider.setVisible(isSpace);   transientLabel.setVisible(isSpace);
    crossBounceSlider.setVisible(isSpace); crossBounceLabel.setVisible(isSpace);
    headShadowBtn.setVisible(isSpace);
    bassMonoBtn.setVisible(isSpace);

    preDelaySlider.setVisible(isSpace);    preDelayLabel.setVisible(isSpace);
    syncBox.setVisible(isSpace);           syncLabel.setVisible(isSpace);
    tailModSlider.setVisible(isSpace);     tailModLabel.setVisible(isSpace);
    shimmerSlider.setVisible(isSpace);     shimmerLabel.setVisible(isSpace);

    themeSelectBox.setVisible(isSpace);    themeSelectLabel.setVisible(isSpace);
    scaleSelectBox.setVisible(isSpace);    scaleSelectLabel.setVisible(isSpace);
    guideSelectBox.setVisible(isSpace);    guideSelectLabel.setVisible(isSpace);
    animToggleBtn.setVisible(isSpace);
    resetStageBtn.setVisible(isSpace);

    layoutRoot();
    root.repaint();
}

void VortexStageEditor::updateMotionTypeButtons()
{
    int cur = (int)std::round(processor.apvts.getRawParameterValue("motionType")->load());
    mOffBtn.setToggleState(cur == Vortex::MotionOff, juce::dontSendNotification);
    mOrbitBtn.setToggleState(cur == Vortex::MotionOrbit, juce::dontSendNotification);
    mSpinBtn.setToggleState(cur == Vortex::MotionSpin, juce::dontSendNotification);
    mRandomBtn.setToggleState(cur == Vortex::MotionRandom, juce::dontSendNotification);
    if (motionPathCanvas) motionPathCanvas->repaint();
}

void VortexStageEditor::timerCallback()
{
    int curTheme = processor.uiThemeIndex.load(std::memory_order_relaxed);
    if (curTheme != lastThemeIdx)
        applyTheme(curTheme);

    int curScale = processor.uiScaleIndex.load(std::memory_order_relaxed);
    if (curScale != lastScaleIdx)
        applyWindowScale(curScale);

    // Keep mic fader enabled states synced with automation/presets
    for (int i = 0; i < 6; ++i)
    {
        bool on = micOnBtns[(size_t)i].getToggleState();
        if (micFaders[(size_t)i].isEnabled() != on)
            micFaders[(size_t)i].setEnabled(on);
    }

    if (currentPage == PageStage && stageCanvas)
    {
        stageCanvas->tickAnimation();
        stageCanvas->repaint();
    }
    else if (currentPage == PageToneMotion)
    {
        if (toneShapeGraph) toneShapeGraph->repaint();
        if (motionPathCanvas)
        {
            motionPathCanvas->tickPreviewPhase(1.0f / 30.0f);
            motionPathCanvas->repaint();
        }
        if (wanderIcon)
        {
            wanderIcon->tick(1.0f / 30.0f);
            wanderIcon->repaint();
        }
        updateMotionTypeButtons();
    }
}

void VortexStageEditor::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colour(sketchLnf.getPalette().paperBg));
}

void VortexStageEditor::paintRoot(juce::Graphics& g)
{
    if (!cachedBg.isValid())
        rebuildBackgroundCache();

    if (cachedBg.isValid())
        g.drawImageAt(cachedBg, 0, 0);
    else
        g.fillAll(juce::Colour(sketchLnf.getPalette().paperBg));

    const auto& pal = sketchLnf.getPalette();
    const auto ink    = juce::Colour(pal.inkPrimary);
    const auto accent = juce::Colour(pal.accent);
    const auto paper  = juce::Colour(pal.paperBg);
    const auto panel  = juce::Colour(pal.panelBg);

    auto outer      = juce::Rectangle<float>(10.0f, 10.0f, (float)kBaseW - 20.0f, (float)kBaseH - 20.0f);
    auto centerRect = juce::Rectangle<float>(outer.getX(), outer.getY() + 61.0f,
                                             outer.getWidth(), outer.getHeight() - 61.0f - 107.0f);

    if (currentPage == PageStage)
    {
        // Two equal-height side-by-side panels matching blueprint 686fbe79.png!
        const float leftW = 392.0f;
        auto leftBox  = juce::Rectangle<float>(centerRect.getX(), centerRect.getY(), leftW, centerRect.getHeight());
        auto rightBox = juce::Rectangle<float>(leftBox.getRight() + 6.0f, centerRect.getY(),
                                               centerRect.getWidth() - leftW - 6.0f, centerRect.getHeight());

        g.setColour(panel.withAlpha(pal.noiseIntensity > 0.5f ? 0.62f : 0.82f));
        g.fillRect(leftBox);
        g.fillRect(rightBox);

        drawCornerHatch(g, leftBox, ink);
        drawCornerHatch(g, rightBox, ink);
        drawSketchRect(g, leftBox, ink, 1.5f);
        drawSketchRect(g, rightBox, ink, 1.5f);

        // Header underline inside STAGE MICS panel
        g.setColour(ink.withAlpha(0.70f));
        g.drawHorizontalLine((int)(rightBox.getY() + 30.0f), rightBox.getX() + 10.0f, rightBox.getRight() - 10.0f);
    }
    else
    {
        g.setColour(panel.withAlpha(pal.noiseIntensity > 0.5f ? 0.62f : 0.82f));
        g.fillRect(centerRect);
        drawCornerHatch(g, centerRect, ink);
        drawSketchRect(g, centerRect, ink, 1.5f);

        if (currentPage == PageToneMotion)
        {
            float divX = centerRect.getX() + centerRect.getWidth() * 0.44f;
            g.setColour(ink.withAlpha(0.32f));
            g.drawLine(divX, centerRect.getY() + 44.0f, divX, centerRect.getBottom() - 10.0f, 1.1f);
        }
        else if (currentPage == PageSpaceFx)
        {
            auto inner = centerRect.reduced(12.0f, 10.0f).withTrimmedTop(38.0f);
            float cardW = (inner.getWidth() - 20.0f) / 3.0f;
            const char* titles[3] = { "STAGE CLARITY", "TAIL & BPM SYNC", "DISPLAY & SETUP" };
            for (int i = 0; i < 3; ++i)
            {
                auto card = juce::Rectangle<float>(inner.getX() + (float)i * (cardW + 10.0f), inner.getY(), cardW, inner.getHeight());
                g.setColour(paper.withAlpha(0.55f));
                g.fillRoundedRectangle(card, 5.0f);
                g.setColour(ink.withAlpha(0.75f));
                g.drawRoundedRectangle(card, 5.0f, 1.4f);

                g.setColour(accent);
                g.drawHorizontalLine((int)(card.getY() + 25.0f), card.getX() + 10.0f, card.getRight() - 10.0f);
                g.setColour(ink);
                g.setFont(makeSketchFont(11.5f, true));
                g.drawText(titles[i], (int)card.getX(), (int)(card.getY() + 4.0f), (int)card.getWidth(), 18, juce::Justification::centred);
            }
        }
    }
}

void VortexStageEditor::resized()
{
    if (!uiReady)
        return;
    layoutRoot();
}

void VortexStageEditor::layoutRoot()
{
    auto outer  = juce::Rectangle<int>(10, 10, kBaseW - 20, kBaseH - 20);
    auto header = outer.removeFromTop(56);
    outer.removeFromTop(5);
    auto bottom = outer.removeFromBottom(102);
    outer.removeFromBottom(5);
    auto center = outer;

    // 1. Header Bar Right-Half Controls
    if (toneMotionToggle)
        toneMotionToggle->setBounds(header.getRight() - 94, header.getY() + 6, 86, 44);
    if (themeIconBtn)
        themeIconBtn->setBounds(header.getRight() - 144, header.getY() + 6, 46, 44);

    int presetRight = header.getRight() - 154;
    presetNextBtn.setBounds(presetRight - 22, header.getY() + 14, 22, 28);
    presetMenuBtn.setBounds(presetRight - 22 - 202, header.getY() + 14, 198, 28);
    presetPrevBtn.setBounds(presetMenuBtn.getX() - 26, header.getY() + 14, 22, 28);

    // 2. Bottom Fixed Control Strip (6 Knobs + FREEZE)
    auto botInner = bottom.reduced(14, 6);
    auto freezeArea = botInner.removeFromRight(84);
    freezeBtn.setBounds(freezeArea.withSizeKeepingCentre(78, 34));

    juce::Slider* mainKnobs[6] = { &decaySlider, &widthSlider, &spreadSlider, &toneSlider, &duckingSlider, &mixSlider };
    juce::Label*  mainLabs[6]  = { &decayLabel,  &widthLabel,  &spreadLabel,  &toneLabel,  &duckingLabel,  &mixLabel };
    int slotW = botInner.getWidth() / 6;
    for (int i = 0; i < 6; ++i)
    {
        auto slot = botInner.removeFromLeft(slotW);
        mainLabs[i]->setBounds(slot.removeFromBottom(16));
        mainKnobs[i]->setBounds(slot.reduced(10, 0));
    }

    auto placeKnob = [](juce::Rectangle<int> cell, juce::Slider& s, juce::Label& l)
    {
        l.setBounds(cell.removeFromBottom(15));
        s.setBounds(cell.reduced(3, 0));
    };

    // 3. Page-Specific Center Area
    if (currentPage == PageStage)
    {
        auto leftBox  = center.removeFromLeft(392);
        center.removeFromLeft(6);
        auto rightBox = center;

        // LEFT BOX: Stage + Wall + Grid Snap bar | Y Fader | 3D Canvas | Z Fader | X (PAN) Horizontal Fader
        auto lInner = leftBox.reduced(8, 7);
        auto topSel = lInner.removeFromTop(26);
        stageBox.setBounds(topSel.removeFromLeft(148));
        topSel.removeFromLeft(5);
        wallBox.setBounds(topSel.removeFromLeft(130));
        topSel.removeFromLeft(5);
        gridSnapBtn.setBounds(topSel);

        lInner.removeFromTop(4);

        // Bottom horizontal X (PAN) fader row
        auto panRow = lInner.removeFromBottom(34);
        auto panCenter = panRow.reduced(24, 2);
        xPanLabel.setBounds(panCenter.removeFromRight(56));
        xPanSlider.setBounds(panCenter);

        // Left Y fader & Right Z fader flanking the 3D Stage Canvas
        auto yCol = lInner.removeFromLeft(40);
        yDepthLabel.setBounds(yCol.removeFromTop(16));
        yDepthSlider.setBounds(yCol.reduced(2, 4));

        auto zCol = lInner.removeFromRight(40);
        zHeightLabel.setBounds(zCol.removeFromTop(16));
        zHeightSlider.setBounds(zCol.reduced(2, 4));

        if (stageCanvas)
            stageCanvas->setBounds(lInner);

        // RIGHT BOX: STAGE MICS (6 Vertical Channels)
        auto rInner = rightBox.reduced(8, 4);
        stageMicsTitle.setBounds(rInner.removeFromTop(26));
        rInner.removeFromTop(8);

        int chW = rInner.getWidth() / 6;
        for (int i = 0; i < 6; ++i)
        {
            auto ch = rInner.removeFromLeft(chW).reduced(3, 2);
            micOnBtns[(size_t)i].setBounds(ch.removeFromTop(24).reduced(2, 0));
            ch.removeFromTop(6);
            micLabels[(size_t)i].setBounds(ch.removeFromBottom(18));
            micFaders[(size_t)i].setBounds(ch.reduced(4, 2));
        }
    }
    else if (currentPage == PageToneMotion)
    {
        auto inner = center.reduced(12, 8);
        auto topBar = inner.removeFromTop(28);
        subTabToneBtn.setBounds(topBar.removeFromLeft(126).reduced(0, 1));
        topBar.removeFromLeft(5);
        subTabSpaceBtn.setBounds(topBar.removeFromLeft(102).reduced(0, 1));

        auto mSeg = topBar.removeFromRight(232).reduced(0, 1);
        int segW = mSeg.getWidth() / 4;
        mOffBtn.setBounds(mSeg.removeFromLeft(segW));
        mOrbitBtn.setBounds(mSeg.removeFromLeft(segW));
        mSpinBtn.setBounds(mSeg.removeFromLeft(segW));
        mRandomBtn.setBounds(mSeg);
        motionTypeLabel.setBounds(topBar.removeFromRight(68));

        inner.removeFromTop(6);

        // Left Half: TONE SHAPE Graph + 4 EQ Knobs
        auto leftCol = inner.removeFromLeft((int)(inner.getWidth() * 0.435f));
        toneShapeTitle.setBounds(leftCol.removeFromTop(18));
        if (toneShapeGraph)
            toneShapeGraph->setBounds(leftCol.removeFromTop(148).reduced(2, 3));
        leftCol.removeFromTop(4);
        eqFilterSubtitle.setBounds(leftCol.removeFromTop(18));

        auto eqRow = leftCol.removeFromTop(88);
        int eqW = eqRow.getWidth() / 4;
        placeKnob(eqRow.removeFromLeft(eqW), lowCutSlider,     lowCutLabel);
        placeKnob(eqRow.removeFromLeft(eqW), highCutSlider,    highCutLabel);
        placeKnob(eqRow.removeFromLeft(eqW), dampingSlider,    dampingLabel);
        placeKnob(eqRow,                     brightnessSlider, brightnessLabel);

        inner.removeFromLeft(14);

        // Right Half: MOTION Section
        auto rightCol = inner;
        auto zCol = rightCol.removeFromRight(58);
        zHeightLabel.setBounds(zCol.removeFromTop(18));
        if (wanderIcon)
            wanderIcon->setBounds(zCol.removeFromBottom(52));
        zHeightSlider.setBounds(zCol.reduced(8, 2));

        auto knobCol = rightCol.removeFromRight(146);
        knobCol.removeFromTop(6);
        auto kRow1 = knobCol.removeFromTop(88);
        placeKnob(kRow1.removeFromLeft(73), motionRateSlider, motionRateLabel);
        placeKnob(kRow1,                    motionRadiusSlider, motionRadiusLabel);

        auto kRow2 = knobCol.removeFromTop(88);
        kRow2.removeFromLeft(73);
        placeKnob(kRow2, motionChaosSlider, motionChaosLabel);

        auto kRow3 = knobCol.removeFromTop(88);
        kRow3.removeFromLeft(73);
        placeKnob(kRow3, motionPhaseSlider, motionPhaseLabel);

        motionSectionLabel.setBounds(rightCol.removeFromTop(18));
        if (motionPathCanvas)
            motionPathCanvas->setBounds(rightCol.reduced(2, 4));
    }
    else if (currentPage == PageSpaceFx)
    {
        auto inner = center.reduced(12, 8);
        auto topBar = inner.removeFromTop(28);
        subTabToneBtn.setBounds(topBar.removeFromLeft(126).reduced(0, 1));
        topBar.removeFromLeft(5);
        subTabSpaceBtn.setBounds(topBar.removeFromLeft(102).reduced(0, 1));

        inner.removeFromTop(10);
        int cardW = (inner.getWidth() - 20) / 3;

        // Card 1: Stage Clarity
        auto c1 = juce::Rectangle<int>(inner.getX(), inner.getY() + 28, cardW, inner.getHeight() - 32).reduced(8, 4);
        auto c1Row1 = c1.removeFromTop(88);
        placeKnob(c1Row1.removeFromLeft(c1Row1.getWidth() / 2), proxSlider, proxLabel);
        placeKnob(c1Row1, transientSlider, transientLabel);
        auto c1Row2 = c1.removeFromTop(88);
        placeKnob(c1Row2.withSizeKeepingCentre(92, 86), crossBounceSlider, crossBounceLabel);
        c1.removeFromTop(4);
        headShadowBtn.setBounds(c1.removeFromTop(24).reduced(4, 0));
        bassMonoBtn.setBounds(c1.removeFromTop(24).reduced(4, 0));

        // Card 2: Tail & BPM Sync
        auto c2 = juce::Rectangle<int>(inner.getX() + cardW + 10, inner.getY() + 28, cardW, inner.getHeight() - 32).reduced(8, 4);
        auto c2Row1 = c2.removeFromTop(92);
        placeKnob(c2Row1.removeFromLeft(c2Row1.getWidth() / 2), preDelaySlider, preDelayLabel);
        auto syncCell = c2Row1.reduced(4, 14);
        syncLabel.setBounds(syncCell.removeFromTop(16));
        syncBox.setBounds(syncCell.removeFromTop(26));

        c2.removeFromTop(10);
        auto c2Row2 = c2.removeFromTop(94);
        placeKnob(c2Row2.removeFromLeft(c2Row2.getWidth() / 2), tailModSlider, tailModLabel);
        placeKnob(c2Row2, shimmerSlider, shimmerLabel);

        // Card 3: Display & Setup
        auto c3 = juce::Rectangle<int>(inner.getX() + (cardW + 10) * 2, inner.getY() + 28, cardW, inner.getHeight() - 32).reduced(10, 6);
        themeSelectLabel.setBounds(c3.removeFromTop(16));
        themeSelectBox.setBounds(c3.removeFromTop(26));
        c3.removeFromTop(8);
        scaleSelectLabel.setBounds(c3.removeFromTop(16));
        scaleSelectBox.setBounds(c3.removeFromTop(26));
        c3.removeFromTop(8);
        guideSelectLabel.setBounds(c3.removeFromTop(16));
        guideSelectBox.setBounds(c3.removeFromTop(26));
        c3.removeFromTop(10);
        animToggleBtn.setBounds(c3.removeFromTop(24));
        c3.removeFromTop(10);
        resetStageBtn.setBounds(c3.removeFromTop(28).reduced(4, 0));
    }
}
