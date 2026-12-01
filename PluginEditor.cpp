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

void drawSketchRect(juce::Graphics& g, juce::Rectangle<float> r, juce::Colour ink, float stroke = 1.6f)
{
    g.setColour(ink);
    g.drawRect(r, stroke);
    g.setColour(ink.withAlpha(0.28f));
    g.drawRect(r.expanded(0.8f, 0.5f), 0.7f);
}

void drawCornerHatch(juce::Graphics& g, juce::Rectangle<float> r, juce::Colour ink)
{
    g.setColour(ink.withAlpha(0.11f));
    // Subtle hand-drawn pencil shading triangles at 4 corners of panels
    const float sz = 24.0f;
    for (float d = 4.0f; d < sz; d += 4.5f)
    {
        // Top-right corner hatch
        g.drawLine(r.getRight() - d, r.getY() + 1.0f, r.getRight() - 1.0f, r.getY() + d, 0.9f);
        // Bottom-left corner hatch
        g.drawLine(r.getX() + 1.0f, r.getBottom() - d, r.getX() + d, r.getBottom() - 1.0f, 0.9f);
    }
}

void drawSketchMicIcon(juce::Graphics& g, juce::Point<float> mic, juce::Colour fillCol, juce::Colour ink)
{
    g.setColour(fillCol);
    g.fillRoundedRectangle(mic.x - 5.5f, mic.y - 14.0f, 11.0f, 18.0f, 5.5f);
    g.setColour(ink);
    g.drawRoundedRectangle(mic.x - 5.5f, mic.y - 14.0f, 11.0f, 18.0f, 5.5f, 1.7f);
    g.drawLine(mic.x - 4.0f, mic.y - 8.5f, mic.x + 4.0f, mic.y - 8.5f, 1.0f);
    g.drawLine(mic.x - 4.0f, mic.y - 4.5f, mic.x + 4.0f, mic.y - 4.5f, 1.0f);

    juce::Path micCup;
    micCup.addCentredArc(mic.x, mic.y - 1.0f, 9.5f, 9.5f, 0.0f,
                         juce::MathConstants<float>::halfPi,
                         juce::MathConstants<float>::pi * 1.5f, true);
    g.strokePath(micCup, juce::PathStrokeType(1.6f));
    g.drawLine(mic.x, mic.y + 8.5f, mic.x, mic.y + 15.0f, 1.7f);
    g.drawLine(mic.x - 6.5f, mic.y + 15.0f, mic.x + 6.5f, mic.y + 15.0f, 1.8f);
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
} // namespace

// ============================================================================
// SketchLookAndFeel - Tactile Hand-Drawn Knobs, Sliders & Controls
// ============================================================================

void SketchLookAndFeel::drawRotarySlider(juce::Graphics& g, int x, int y, int width, int height,
                                         float sliderPos, float rotaryStartAngle, float rotaryEndAngle,
                                         juce::Slider& slider)
{
    const auto bounds = juce::Rectangle<int>(x, y, width, height).toFloat().reduced(4.0f);
    const float radius = std::min(bounds.getWidth(), bounds.getHeight()) * 0.37f;
    const float cx = bounds.getCentreX();
    const float cy = bounds.getCentreY();
    const float angle = rotaryStartAngle + sliderPos * (rotaryEndAngle - rotaryStartAngle);

    const auto ink    = juce::Colour(pal.inkPrimary);
    const auto accent = juce::Colour(pal.accent);
    const auto glow   = juce::Colour(pal.accentGlow);
    const auto fill   = juce::Colour(pal.knobFill);

    // Soft warm-amber outer halo behind active portion of knob (matches blueprint photos!)
    if (sliderPos > 0.02f)
    {
        juce::Path glowArc;
        glowArc.addCentredArc(cx, cy, radius + 1.0f, radius + 1.0f, 0.0f, rotaryStartAngle, angle, true);
        g.setColour(glow.withAlpha(0.28f));
        g.strokePath(glowArc, juce::PathStrokeType(9.0f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
    }

    // 11 hand-sketched outer radial ink tick marks
    constexpr int numTicks = 11;
    for (int i = 0; i < numTicks; ++i)
    {
        float t = (float)i / (float)(numTicks - 1);
        float a = rotaryStartAngle + t * (rotaryEndAngle - rotaryStartAngle) - juce::MathConstants<float>::halfPi;
        float r0 = radius + 4.5f;
        float r1 = radius + ((i % 2 == 0) ? 9.0f : 7.0f);
        g.setColour(ink.withAlpha(0.75f));
        g.drawLine(cx + std::cos(a) * r0, cy + std::sin(a) * r0,
                   cx + std::cos(a) * r1, cy + std::sin(a) * r1,
                   (i % 2 == 0) ? 1.5f : 1.1f);
    }

    // Outer recessed pencil-shaded bezel ring
    g.setColour(fill.darker(0.10f));
    g.fillEllipse(cx - radius, cy - radius, radius * 2.0f, radius * 2.0f);

    // Glowing amber active progress ring inside bezel
    if (sliderPos > 0.005f)
    {
        juce::Path activeRing;
        activeRing.addCentredArc(cx, cy, radius - 2.6f, radius - 2.6f, 0.0f, rotaryStartAngle, angle, true);
        g.setColour(accent);
        g.strokePath(activeRing, juce::PathStrokeType(4.8f, juce::PathStrokeType::curved, juce::PathStrokeType::butt));
        g.setColour(glow.withAlpha(0.75f));
        g.strokePath(activeRing, juce::PathStrokeType(2.0f, juce::PathStrokeType::curved, juce::PathStrokeType::butt));
    }

    // Inner tactile cream/paper knob cap
    const float innerR = radius - 5.2f;
    g.setColour(juce::Colour(pal.panelBg));
    g.fillEllipse(cx - innerR, cy - innerR, innerR * 2.0f, innerR * 2.0f);

    // Subtle diagonal pencil shading inside cap
    g.setColour(ink.withAlpha(0.08f));
    for (float off = -innerR; off < innerR; off += 4.2f)
    {
        float dx = std::sqrt(std::max(0.0f, innerR * innerR - off * off));
        g.drawLine(cx - dx * 0.72f, cy + off, cx + dx * 0.72f, cy + off - 2.5f, 0.8f);
    }

    // Double hand-drawn ink circles (outer rim + inner cap rim)
    g.setColour(ink);
    g.drawEllipse(cx - radius, cy - radius, radius * 2.0f, radius * 2.0f, 1.7f);
    g.drawEllipse(cx - innerR, cy - innerR, innerR * 2.0f, innerR * 2.0f, 1.4f);

    // Bold ink pointer needle from center to inner rim
    const float pa = angle - juce::MathConstants<float>::halfPi;
    g.setColour(ink);
    g.drawLine(cx, cy, cx + std::cos(pa) * (innerR - 1.5f), cy + std::sin(pa) * (innerR - 1.5f), 2.3f);
    g.fillEllipse(cx - 2.2f, cy - 2.2f, 4.4f, 4.4f);

    // Live numeric readout pill when hovering or dragging
    if (slider.isMouseOverOrDragging())
    {
        auto txt = slider.getTextFromValue(slider.getValue());
        auto pill = juce::Rectangle<float>(cx - 27.0f, cy - 8.5f, 54.0f, 17.0f);
        g.setColour(juce::Colour(pal.panelBg).withAlpha(0.92f));
        g.fillRoundedRectangle(pill, 3.0f);
        g.setColour(accent);
        g.drawRoundedRectangle(pill, 3.0f, 1.2f);
        g.setFont(makeSketchFont(10.0f, true));
        g.setColour(ink);
        g.drawText(txt, pill.toNearestInt(), juce::Justification::centred);
    }
}

void SketchLookAndFeel::drawLinearSlider(juce::Graphics& g, int x, int y, int width, int height,
                                         float sliderPos, float, float,
                                         juce::Slider::SliderStyle, juce::Slider&)
{
    const auto ink    = juce::Colour(pal.inkPrimary);
    const auto subInk = juce::Colour(pal.inkSecondary);
    const auto accent = juce::Colour(pal.accent);
    const auto glow   = juce::Colour(pal.accentGlow);
    const auto fill   = juce::Colour(pal.knobFill);

    const float cx = (float)x + (float)width * 0.5f;
    const float top = (float)y + 8.0f;
    const float bot = (float)(y + height) - 8.0f;

    // Dual-side graduated ruler ticks (matching both reference photos!)
    constexpr int numMarks = 16;
    for (int i = 0; i <= numMarks; ++i)
    {
        float ty = top + (bot - top) * ((float)i / (float)numMarks);
        float len = (i % 4 == 0) ? 9.0f : 5.0f;
        g.setColour(subInk.withAlpha(0.65f));
        g.drawLine(cx - 6.0f - len, ty, cx - 6.0f, ty, 1.0f);
        g.drawLine(cx + 6.0f, ty, cx + 6.0f + len, ty, 1.0f);
    }

    // Soft amber halo on lower active fill
    if (bot > sliderPos + 2.0f)
    {
        g.setColour(glow.withAlpha(0.28f));
        g.fillRoundedRectangle(cx - 6.5f, sliderPos, 13.0f, bot - sliderPos, 6.0f);
    }

    // Vertical groove
    g.setColour(fill);
    g.fillRoundedRectangle(cx - 3.2f, top, 6.4f, bot - top, 3.2f);
    g.setColour(accent);
    g.fillRoundedRectangle(cx - 2.6f, sliderPos, 5.2f, std::max(0.0f, bot - sliderPos), 2.6f);
    g.setColour(ink);
    g.drawRoundedRectangle(cx - 3.2f, top, 6.4f, bot - top, 3.2f, 1.35f);

    // Hand-drawn horizontal slider thumb handle
    auto thumb = juce::Rectangle<float>(cx - 14.0f, sliderPos - 5.5f, 28.0f, 11.0f);
    g.setColour(juce::Colour(pal.panelBg));
    g.fillRoundedRectangle(thumb, 2.5f);
    g.setColour(ink.withAlpha(0.12f));
    for (float sx = thumb.getX() + 4.0f; sx < thumb.getRight() - 3.0f; sx += 4.0f)
        g.drawLine(sx, thumb.getY() + 2.0f, sx - 2.0f, thumb.getBottom() - 2.0f, 0.8f);
    g.setColour(ink);
    g.drawRoundedRectangle(thumb, 2.5f, 1.6f);
}

void SketchLookAndFeel::drawToggleButton(juce::Graphics& g, juce::ToggleButton& button,
                                         bool isHover, bool)
{
    const auto ink    = juce::Colour(pal.inkPrimary);
    const auto accent = juce::Colour(pal.accent);
    const auto glow   = juce::Colour(pal.accentGlow);
    const auto bg     = juce::Colour(pal.panelBg);
    const auto r      = button.getLocalBounds().toFloat().reduced(1.5f);
    const bool on     = button.getToggleState();

    if (button.getButtonText() == "FREEZE")
    {
        if (on)
        {
            g.setColour(glow.withAlpha(0.35f));
            g.fillRoundedRectangle(r.expanded(2.5f), 5.0f);
        }
        g.setColour(on ? accent : (isHover ? bg.darker(0.06f) : bg));
        g.fillRoundedRectangle(r, 4.0f);
        g.setColour(ink);
        g.drawRoundedRectangle(r, 4.0f, on ? 2.1f : 1.6f);
        g.setColour(on ? juce::Colours::white : ink);
        g.setFont(makeSketchFont(13.5f, true));
        g.drawText(button.getButtonText(), r.toNearestInt(), juce::Justification::centred);
        return;
    }

    auto box = juce::Rectangle<float>(r.getX() + 2.0f, r.getCentreY() - 8.0f, 16.0f, 16.0f);
    g.setColour(on ? accent.withAlpha(0.28f) : bg);
    g.fillRoundedRectangle(box, 2.5f);
    g.setColour(ink);
    g.drawRoundedRectangle(box, 2.5f, 1.4f);

    if (on)
    {
        g.setColour(accent);
        g.drawLine(box.getX() + 3.0f, box.getCentreY(), box.getCentreX() - 1.0f, box.getBottom() - 3.5f, 2.2f);
        g.drawLine(box.getCentreX() - 1.0f, box.getBottom() - 3.5f, box.getRight() - 3.0f, box.getY() + 3.5f, 2.2f);
    }

    g.setColour(ink);
    g.setFont(makeSketchFont(12.0f, true));
    g.drawText(button.getButtonText(), (int)(box.getRight() + 8.0f), (int)r.getY(),
               (int)(r.getWidth() - 26.0f), (int)r.getHeight(), juce::Justification::centredLeft);
}

void SketchLookAndFeel::drawButtonBackground(juce::Graphics& g, juce::Button& button,
                                             const juce::Colour&, bool isHover, bool isDown)
{
    const auto ink    = juce::Colour(pal.inkPrimary);
    const auto accent = juce::Colour(pal.accent);
    const auto bg     = juce::Colour(pal.panelBg);
    const auto r      = button.getLocalBounds().toFloat().reduced(0.8f);

    const bool active = button.getToggleState();
    auto fillCol = active ? accent.withAlpha(0.26f)
                          : (isDown ? bg.darker(0.14f) : (isHover ? bg.darker(0.06f) : bg));
    g.setColour(fillCol);
    g.fillRoundedRectangle(r, 3.0f);
    if (active)
    {
        // Subtle diagonal sketch hatch inside active segmented button (matches ORBIT button in photo!)
        g.setColour(ink.withAlpha(0.08f));
        for (float sx = r.getX() + 4.0f; sx < r.getRight() + r.getHeight(); sx += 5.0f)
            g.drawLine(sx, r.getY() + 1.0f, sx - r.getHeight(), r.getBottom() - 1.0f, 0.8f);
    }
    g.setColour(active ? ink : ink.withAlpha(0.80f));
    g.drawRoundedRectangle(r, 3.0f, active ? 1.8f : 1.3f);
}

void SketchLookAndFeel::drawComboBox(juce::Graphics& g, int width, int height, bool,
                                     int, int, int, int, juce::ComboBox&)
{
    const auto ink = juce::Colour(pal.inkPrimary);
    const auto bg  = juce::Colour(pal.panelBg);
    auto r = juce::Rectangle<float>(1.0f, 1.0f, (float)width - 2.0f, (float)height - 2.0f);

    g.setColour(bg);
    g.fillRect(r);
    drawSketchRect(g, r, ink, 1.5f);

    float ax = (float)width - 14.0f;
    float ay = (float)height * 0.5f - 2.5f;
    juce::Path arrow;
    arrow.addTriangle(ax - 4.5f, ay, ax + 4.5f, ay, ax, ay + 6.0f);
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
// ThemeIconButton - Hand-drawn Sun/Moon Icon matching Reference Photos
// ============================================================================

void ThemeIconButton::paint(juce::Graphics& g)
{
    const auto& pal = sketchLnf.getPalette();
    const auto ink    = juce::Colour(pal.inkPrimary);
    const auto accent = juce::Colour(pal.accent);
    const auto glow   = juce::Colour(pal.accentGlow);
    auto b = getLocalBounds().toFloat();

    const float cx = b.getCentreX();
    const float cy = b.getY() + 18.0f;
    const float r  = 9.5f;

    if (isMouseOver())
    {
        g.setColour(glow.withAlpha(0.32f));
        g.fillEllipse(cx - r * 1.7f, cy - r * 1.7f, r * 3.4f, r * 3.4f);
    }

    // 8 radial sun rays
    for (int i = 0; i < 8; ++i)
    {
        float a = Vortex::kTwoPi * ((float)i / 8.0f);
        g.setColour(ink.withAlpha(0.85f));
        g.drawLine(cx + std::cos(a) * (r + 3.0f), cy + std::sin(a) * (r + 3.0f),
                   cx + std::cos(a) * (r + 6.2f), cy + std::sin(a) * (r + 6.2f), 1.4f);
    }

    // Half-shaded sun/moon circle
    g.setColour(juce::Colour(pal.panelBg));
    g.fillEllipse(cx - r, cy - r, r * 2.0f, r * 2.0f);

    juce::Path halfMoon;
    halfMoon.addPieSegment(cx - r, cy - r, r * 2.0f, r * 2.0f, 0.25f, juce::MathConstants<float>::pi + 0.25f, 0.0f);
    g.setColour(pal.isDark ? accent : ink.withAlpha(0.75f));
    g.fillPath(halfMoon);

    g.setColour(ink);
    g.drawEllipse(cx - r, cy - r, r * 2.0f, r * 2.0f, 1.6f);

    g.setFont(makeSketchFont(10.0f, true));
    g.setColour(ink);
    g.drawText("THEME", 0, (int)(b.getBottom() - 14.0f), getWidth(), 13, juce::Justification::centred);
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
// PillToggleButton - Hand-drawn TONE / MOTION Pill Switch matching Photos
// ============================================================================

void PillToggleButton::paint(juce::Graphics& g)
{
    const auto& pal = sketchLnf.getPalette();
    const auto ink    = juce::Colour(pal.inkPrimary);
    const auto accent = juce::Colour(pal.accent);
    const auto glow   = juce::Colour(pal.accentGlow);
    auto b = getLocalBounds().toFloat();

    auto pill = juce::Rectangle<float>(b.getCentreX() - 28.0f, b.getY() + 6.0f, 56.0f, 24.0f);

    if (active)
    {
        g.setColour(glow.withAlpha(0.38f));
        g.fillRoundedRectangle(pill.expanded(4.0f), 11.0f);
    }

    // Track background
    g.setColour(juce::Colour(pal.knobFill));
    g.fillRoundedRectangle(pill, 8.0f);

    // Active amber left fill or subtle shaded right half
    if (active)
    {
        auto leftHalf = pill.withWidth(pill.getWidth() * 0.56f);
        g.setColour(accent);
        g.fillRoundedRectangle(leftHalf, 7.0f);
    }
    else
    {
        auto rightHalf = pill.withTrimmedLeft(pill.getWidth() * 0.44f);
        g.setColour(ink.withAlpha(0.14f));
        g.fillRoundedRectangle(rightHalf, 7.0f);
    }

    // Thumb knob
    auto thumb = active ? pill.withTrimmedLeft(pill.getWidth() * 0.48f).reduced(2.5f)
                        : pill.withWidth(pill.getWidth() * 0.52f).reduced(2.5f);
    g.setColour(juce::Colour(pal.panelBg));
    g.fillRoundedRectangle(thumb, 6.0f);
    g.setColour(ink);
    g.drawRoundedRectangle(thumb, 6.0f, 1.5f);
    g.drawRoundedRectangle(pill, 8.0f, 1.8f);

    g.setFont(makeSketchFont(10.0f, true));
    g.setColour(ink);
    g.drawText("TONE / MOTION", 0, (int)(b.getBottom() - 14.0f), getWidth(), 13, juce::Justification::centred);
}

void PillToggleButton::mouseUp(const juce::MouseEvent& e)
{
    if (!getLocalBounds().contains(e.getPosition())) return;
    active = !active;
    repaint();
    if (onToggle) onToggle(active);
}

// ============================================================================
// Stage3DCanvas - 3D Perspective Stage + Live Wall Reflection Animation
// ============================================================================

Stage3DCanvas::Stage3DCanvas(VortexStageProcessor& proc, SketchLookAndFeel& lnf)
    : processor(proc), sketchLnf(lnf)
{
    setRepaintsOnMouseActivity(true);
}

Stage3DCanvas::StageGeom Stage3DCanvas::computeGeometry() const
{
    auto b = getLocalBounds().toFloat().reduced(16.0f, 8.0f);
    StageGeom g;
    const float floorBot = b.getBottom() - 28.0f;
    const float floorTop = b.getY() + b.getHeight() * 0.30f;
    const float wallTop  = b.getY() + 6.0f;

    g.fl = { b.getX() + 14.0f, floorBot };
    g.fr = { b.getRight() - 14.0f, floorBot };
    g.bl = { b.getX() + b.getWidth() * 0.22f, floorTop };
    g.br = { b.getRight() - b.getWidth() * 0.22f, floorTop };

    g.tl = { g.bl.x, wallTop };
    g.tr = { g.br.x, wallTop };
    g.flTop = { g.fl.x, wallTop - 4.0f };
    g.frTop = { g.fr.x, wallTop - 4.0f };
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
    float nx = 0.0f, ny = 0.42f;
    screenToStage(pt, nx, ny);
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
    if (auto* py = processor.apvts.getParameter("posY")) py->setValueNotifyingHost(py->convertTo0to1(0.42f));
    if (auto* pz = processor.apvts.getParameter("posZ")) pz->setValueNotifyingHost(pz->convertTo0to1(0.32f));
    repaint();
}

void Stage3DCanvas::mouseWheelMove(const juce::MouseEvent&, const juce::MouseWheelDetails& wheel)
{
    if (auto* pz = processor.apvts.getParameter("posZ"))
    {
        float cur = pz->getValue();
        pz->setValueNotifyingHost(std::clamp(cur + wheel.deltaY * 0.12f, 0.0f, 1.0f));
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
    const int   wallIdx  = std::clamp((int)std::round(processor.apvts.getRawParameterValue("wall")->load()), 0, Vortex::NumWallMaterials - 1);
    const auto& wallSpec = Vortex::getWallSpecs()[(size_t)wallIdx];

    ++idleFrameCounter;
    bool triggerAudio = (audioLvl > 0.12f && idleFrameCounter > 9);
    bool triggerIdle  = (idleFrameCounter > 36);

    if (triggerAudio || triggerIdle)
    {
        idleFrameCounter = 0;
        auto& w = waves[(size_t)waveWriteIdx];
        waveWriteIdx = (waveWriteIdx + 1) % kMaxWaves;
        w.active  = true;
        w.originX = actX;
        w.originY = actY;
        w.radius  = 0.03f;
        w.energy  = triggerAudio ? std::clamp(0.50f + audioLvl * 0.65f, 0.50f, 1.0f) : 0.48f;
        w.speed   = 0.015f + (1.0f - wallSpec.absorption) * 0.010f;
    }

    wallFlashL *= 0.89f;
    wallFlashR *= 0.89f;
    wallFlashB *= 0.89f;

    for (auto& w : waves)
    {
        if (!w.active) continue;
        float prevR = w.radius;
        w.radius += w.speed;

        float dLeft  = w.originX - (-1.0f);
        float dRight = 1.0f - w.originX;
        float dBack  = 1.0f - w.originY;

        float reflStrength = (1.0f - wallSpec.absorption * 0.85f) * w.energy;
        if (prevR < dLeft  && w.radius >= dLeft)  wallFlashL = std::min(1.0f, wallFlashL + reflStrength);
        if (prevR < dRight && w.radius >= dRight) wallFlashR = std::min(1.0f, wallFlashR + reflStrength);
        if (prevR < dBack  && w.radius >= dBack)  wallFlashB = std::min(1.0f, wallFlashB + reflStrength);

        if (w.radius > 1.55f)
            w.active = false;
    }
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
    const float spread   = processor.apvts.getRawParameterValue("spread")->load();
    const float posZ     = processor.getUiActiveZ();
    const bool  frozen   = processor.apvts.getRawParameterValue("freeze")->load() > 0.5f;
    const float actX     = processor.getUiActiveX();
    const float actY     = processor.getUiActiveY();
    const bool  isOpenAir = (wallIdx == Vortex::WallOpenAir);

    // 1. Back & Side 3D Walls
    const float wallAlpha = isOpenAir ? 0.12f : 1.0f;

    juce::Path backWall;
    backWall.startNewSubPath(geom.tl); backWall.lineTo(geom.tr);
    backWall.lineTo(geom.br); backWall.lineTo(geom.bl); backWall.closeSubPath();

    juce::Path leftWall;
    leftWall.startNewSubPath(geom.flTop); leftWall.lineTo(geom.tl);
    leftWall.lineTo(geom.bl); leftWall.lineTo(geom.fl); leftWall.closeSubPath();

    juce::Path rightWall;
    rightWall.startNewSubPath(geom.tr); rightWall.lineTo(geom.frTop);
    rightWall.lineTo(geom.fr); rightWall.lineTo(geom.br); rightWall.closeSubPath();

    if (!isOpenAir)
    {
        g.setColour(shade.withAlpha(0.55f));
        g.fillPath(backWall);
        g.setColour(shade.withAlpha(0.24f));
        g.fillPath(leftWall);
        g.fillPath(rightWall);

        // Diagonal pencil cross-hatch shading on back wall
        g.setColour(ink.withAlpha(0.065f));
        for (float hx = geom.tl.x + 5.0f; hx < geom.tr.x + 20.0f; hx += 7.5f)
            g.drawLine(hx, geom.tl.y + 3.0f, hx - 16.0f, geom.bl.y - 2.0f, 0.85f);
    }

    // Live wall reflection glow flashes when wavefronts impact walls
    if (processor.uiAnimOn.load(std::memory_order_relaxed) && !isOpenAir)
    {
        auto flashCol = (wallIdx == Vortex::WallGlass || wallIdx == Vortex::WallMarble || wallIdx == Vortex::WallMetalPlate)
                        ? glow : accent;

        if (wallFlashB > 0.02f)
        {
            g.setColour(flashCol.withAlpha(wallFlashB * (0.42f * (1.0f - wallSpec.absorption * 0.65f))));
            g.fillPath(backWall);
        }
        if (wallFlashL > 0.02f)
        {
            g.setColour(flashCol.withAlpha(wallFlashL * (0.38f * (1.0f - wallSpec.absorption * 0.65f))));
            g.fillPath(leftWall);
        }
        if (wallFlashR > 0.02f)
        {
            g.setColour(flashCol.withAlpha(wallFlashR * (0.38f * (1.0f - wallSpec.absorption * 0.65f))));
            g.fillPath(rightWall);
        }
    }

    g.setColour(ink.withAlpha(0.70f * wallAlpha));
    g.drawLine(geom.bl.x, geom.bl.y, geom.tl.x, geom.tl.y, 1.5f);
    g.drawLine(geom.br.x, geom.br.y, geom.tr.x, geom.tr.y, 1.5f);
    g.drawLine(geom.bl.x, geom.bl.y, geom.br.x, geom.br.y, 1.7f);

    // 2. 3D Perspective Stage Floor Grid
    juce::Path floorPoly;
    floorPoly.startNewSubPath(geom.fl); floorPoly.lineTo(geom.bl);
    floorPoly.lineTo(geom.br); floorPoly.lineTo(geom.fr); floorPoly.closeSubPath();

    g.setColour(juce::Colour(pal.stageFloorBg).withAlpha(0.82f));
    g.fillPath(floorPoly);

    constexpr int cols = 8;
    for (int c = 0; c <= cols; ++c)
    {
        float sx = -1.0f + 2.0f * ((float)c / (float)cols);
        auto p0 = stageToScreen(sx, 0.0f, geom);
        auto p1 = stageToScreen(sx, 1.0f, geom);
        g.setColour(c == 0 || c == cols ? ink.withAlpha(0.88f) : gridC.withAlpha(0.75f));
        g.drawLine(p0.x, p0.y, p1.x, p1.y, (c == 0 || c == cols) ? 2.1f : 1.0f);
    }

    constexpr int rows = 6;
    for (int r = 0; r <= rows; ++r)
    {
        float sy = (float)r / (float)rows;
        auto p0 = stageToScreen(-1.0f, sy, geom);
        auto p1 = stageToScreen( 1.0f, sy, geom);
        g.setColour(r == 0 || r == rows ? ink.withAlpha(0.88f) : gridC.withAlpha(0.75f));
        g.drawLine(p0.x, p0.y, p1.x, p1.y, (r == 0 || r == rows) ? 2.1f : 1.0f);
    }

    // Hand-sketched front stage lip thickness with diagonal pencil hatching
    auto lip = juce::Rectangle<float>(geom.fl.x, geom.fl.y, geom.fr.x - geom.fl.x, 7.5f);
    g.setColour(shade.withAlpha(0.85f));
    g.fillRect(lip);
    g.setColour(ink.withAlpha(0.28f));
    for (float lx = lip.getX() + 4.0f; lx < lip.getRight(); lx += 6.0f)
        g.drawLine(lx, lip.getY() + 1.0f, lx - 4.0f, lip.getBottom() - 1.0f, 0.8f);
    g.setColour(ink.withAlpha(0.80f));
    g.drawRect(lip, 1.3f);

    // 3. Ghost Stage Seating Guides (Off / Orch / Band)
    const int guideMode = processor.uiGuideMode.load(std::memory_order_relaxed);
    if (guideMode > 0)
    {
        static const float arcRadii[3] = { 0.30f, 0.60f, 0.88f };
        g.setColour(subInk.withAlpha(0.50f));
        for (float ar : arcRadii)
        {
            juce::Path arcPath;
            bool started = false;
            for (int seg = 0; seg <= 28; ++seg)
            {
                float ang = juce::MathConstants<float>::pi * ((float)seg / 28.0f);
                float sx = -std::cos(ang) * ar * 0.95f;
                float sy = std::sin(ang) * ar;
                auto pt = stageToScreen(sx, sy, geom);
                if (!started) { arcPath.startNewSubPath(pt); started = true; }
                else          { arcPath.lineTo(pt); }
            }
            float dash[2] = { 5.0f, 5.0f };
            juce::Path dashed;
            juce::PathStrokeType(1.0f).createDashedStroke(dashed, arcPath, dash, 2);
            g.fillPath(dashed);
        }

        struct GuideLabel { const char* text; float x, y; };
        static const GuideLabel orchGuides[6] = {
            { "VLN 1", -0.58f, 0.54f }, { "VLN 2", -0.45f, 0.42f },
            { "VIOLA", -0.52f, 0.16f }, { "CELLO", -0.14f, 0.16f },
            { "BRASS", -0.06f, 0.60f }, { "PERC",  -0.06f, 0.86f }
        };
        static const GuideLabel bandGuides[6] = {
            { "LEAD",     0.00f, 0.22f }, { "FLUTE/NAD", -0.45f, 0.40f },
            { "KEYS/PAD", 0.48f, 0.42f }, { "BASS",       0.32f, 0.66f },
            { "THAVIL",  -0.38f, 0.70f }, { "DRUMS/PERC", 0.00f, 0.86f }
        };

        const auto* list = (guideMode == 1) ? orchGuides : bandGuides;
        g.setFont(makeSketchFont(11.0f, true));
        g.setColour(ink.withAlpha(0.72f));
        for (int i = 0; i < 6; ++i)
        {
            auto pt = stageToScreen(list[i].x, list[i].y, geom);
            g.drawText(list[i].text, (int)(pt.x - 42), (int)(pt.y - 8), 84, 16, juce::Justification::centred);
        }
    }

    // 4. LIVE 3D WALL REFLECTION ANIMATION (Material-Specific Physics!)
    if (processor.uiAnimOn.load(std::memory_order_relaxed))
    {
        g.saveState();
        if (!isOpenAir)
            g.reduceClipRegion(getLocalBounds().reduced(10, 4));

        for (const auto& w : waves)
        {
            if (!w.active) continue;

            float lifeFade = std::clamp(1.0f - (w.radius / 1.55f), 0.0f, 1.0f);
            float alpha = lifeFade * w.energy * 0.62f;

            juce::Path waveRing;
            constexpr int pts = 32;
            for (int k = 0; k <= pts; ++k)
            {
                float ang = Vortex::kTwoPi * ((float)k / (float)pts);
                float wx = w.originX + std::cos(ang) * w.radius;
                float wy = w.originY + std::sin(ang) * (w.radius * 0.65f);
                if (!isOpenAir)
                {
                    wx = std::clamp(wx, -1.0f, 1.0f);
                    wy = std::clamp(wy, 0.0f, 1.0f);
                }
                auto sp = stageToScreen(wx, std::clamp(wy, 0.0f, 1.0f), geom);
                if (k == 0) waveRing.startNewSubPath(sp);
                else        waveRing.lineTo(sp);
            }
            waveRing.closeSubPath();

            g.setColour(glow.withAlpha(alpha * 0.45f));
            g.strokePath(waveRing, juce::PathStrokeType(4.2f));
            g.setColour(accent.withAlpha(alpha));
            g.strokePath(waveRing, juce::PathStrokeType(1.5f));

            if (!isOpenAir)
            {
                float bounceIntensity = (1.0f - wallSpec.absorption) * w.energy;

                // Back wall impact & material-specific bounce
                float overBack = w.radius - (1.0f - w.originY);
                if (overBack > 0.0f && overBack < 0.85f)
                {
                    float bFade = (1.0f - overBack / 0.85f) * bounceIntensity;
                    auto hitPt = stageToScreen(w.originX, 1.0f, geom);

                    if (wallIdx == Vortex::WallVelvet)
                    {
                        g.setColour(subInk.withAlpha(bFade * 0.85f));
                        g.fillEllipse(hitPt.x - 11.0f, hitPt.y - 3.0f, 22.0f, 6.0f);
                    }
                    else if (wallSpec.scatterStyle < 0.25f)
                    {
                        // Glass, Marble, Stone: sharp specular bounce rays!
                        float rayLen = overBack * 0.72f;
                        auto reflC = stageToScreen(w.originX, std::max(0.0f, 1.0f - rayLen), geom);
                        auto reflL = stageToScreen(std::clamp(w.originX - rayLen * 0.45f, -1.0f, 1.0f), std::max(0.0f, 1.0f - rayLen * 0.85f), geom);
                        auto reflR = stageToScreen(std::clamp(w.originX + rayLen * 0.45f, -1.0f, 1.0f), std::max(0.0f, 1.0f - rayLen * 0.85f), geom);

                        g.setColour(glow.withAlpha(bFade * 0.90f));
                        g.drawLine(hitPt.x, hitPt.y, reflC.x, reflC.y, 1.9f);
                        g.drawLine(hitPt.x, hitPt.y, reflL.x, reflL.y, 1.3f);
                        g.drawLine(hitPt.x, hitPt.y, reflR.x, reflR.y, 1.3f);
                        g.drawLine(hitPt.x - overBack * 44.0f, hitPt.y, hitPt.x + overBack * 44.0f, hitPt.y, 2.5f);
                    }
                    else if (wallSpec.scatterStyle > 0.70f)
                    {
                        // Metal / Plate & Tile / Brick: dense multi-arc shimmer ripples climbing the wall
                        for (int m = 0; m < 3; ++m)
                        {
                            float mr = std::max(0.05f, overBack - m * 0.09f);
                            float rx = mr * 72.0f;
                            float ry = mr * 52.0f;
                            g.setColour(glow.withAlpha(bFade * (0.78f - m * 0.18f)));
                            juce::Path p;
                            p.addCentredArc(hitPt.x, hitPt.y, rx, ry, 0.0f,
                                            -juce::MathConstants<float>::halfPi,
                                             juce::MathConstants<float>::halfPi, true);
                            g.strokePath(p, juce::PathStrokeType(1.6f));
                        }
                    }
                    else
                    {
                        // Wood, Bamboo, Concrete: warm glowing diffuse concentric wall ripples (matches photo!)
                        for (int m = 0; m < 2; ++m)
                        {
                            float mr = std::max(0.06f, overBack - m * 0.14f);
                            float rx = mr * 88.0f;
                            float ry = mr * 64.0f;
                            g.setColour(glow.withAlpha(bFade * (0.34f - m * 0.10f)));
                            juce::Path glowArc;
                            glowArc.addCentredArc(hitPt.x, hitPt.y, rx, ry, 0.0f,
                                                  -juce::MathConstants<float>::halfPi,
                                                   juce::MathConstants<float>::halfPi, true);
                            g.strokePath(glowArc, juce::PathStrokeType(6.0f));
                            g.setColour(accent.withAlpha(bFade * (0.78f - m * 0.22f)));
                            g.strokePath(glowArc, juce::PathStrokeType(1.8f));
                        }
                    }
                }

                // Left & Right Wall impact ripples
                float overL = w.radius - (w.originX + 1.0f);
                if (overL > 0.0f && overL < 0.75f && wallIdx != Vortex::WallVelvet)
                {
                    float lFade = (1.0f - overL / 0.75f) * bounceIntensity;
                    auto hitL = stageToScreen(-1.0f, w.originY, geom);
                    g.setColour(glow.withAlpha(lFade * 0.35f));
                    g.drawEllipse(hitL.x - 4.0f, hitL.y - overL * 32.0f, 8.0f + overL * 32.0f, overL * 64.0f, 4.5f);
                    g.setColour(accent.withAlpha(lFade * 0.72f));
                    g.drawEllipse(hitL.x - 4.0f, hitL.y - overL * 32.0f, 8.0f + overL * 32.0f, overL * 64.0f, 1.5f);
                }

                float overR = w.radius - (1.0f - w.originX);
                if (overR > 0.0f && overR < 0.75f && wallIdx != Vortex::WallVelvet)
                {
                    float rFade = (1.0f - overR / 0.75f) * bounceIntensity;
                    auto hitR = stageToScreen(1.0f, w.originY, geom);
                    g.setColour(glow.withAlpha(rFade * 0.35f));
                    g.drawEllipse(hitR.x - 4.0f - overR * 32.0f, hitR.y - overR * 32.0f, 8.0f + overR * 32.0f, overR * 64.0f, 4.5f);
                    g.setColour(accent.withAlpha(rFade * 0.72f));
                    g.drawEllipse(hitR.x - 4.0f - overR * 32.0f, hitR.y - overR * 32.0f, 8.0f + overR * 32.0f, overR * 64.0f, 1.5f);
                }
            }
        }
        g.restoreState();
    }

    // 5. Sound Source Orb + Z-Height Stem + Concentric Spread Arcs
    auto floorPt = stageToScreen(actX, actY, geom);
    float zLiftPx = 10.0f + posZ * 50.0f;
    auto dotPt = floorPt.translated(0.0f, -zLiftPx);

    g.setColour(ink.withAlpha(0.28f));
    g.fillEllipse(floorPt.x - 10.0f, floorPt.y - 3.5f, 20.0f, 7.0f);
    g.setColour(ink.withAlpha(0.78f));
    g.drawLine(floorPt.x, floorPt.y, dotPt.x, dotPt.y + 8.0f, 2.0f);

    const int numArcs = 3;
    const float spreadScale = 0.55f + spread * 1.10f;
    for (int a = 1; a <= numArcs; ++a)
    {
        float rx = (16.0f + (float)a * 14.0f) * spreadScale;
        float ry = (9.0f  + (float)a * 7.5f)  * spreadScale;
        float al = (0.76f - (float)a * 0.18f);

        juce::Colour arcCol = frozen ? juce::Colours::deepskyblue : accent;
        juce::Path leftArc, rightArc;
        leftArc.addCentredArc(dotPt.x, dotPt.y, rx, ry, 0.0f, -2.30f, -0.84f, true);
        rightArc.addCentredArc(dotPt.x, dotPt.y, rx, ry, 0.0f,  0.84f,  2.30f, true);

        g.setColour((frozen ? juce::Colours::cyan : glow).withAlpha(al * 0.40f));
        g.strokePath(leftArc,  juce::PathStrokeType(4.5f));
        g.strokePath(rightArc, juce::PathStrokeType(4.5f));

        g.setColour(arcCol.withAlpha(al));
        g.strokePath(leftArc,  juce::PathStrokeType(1.7f));
        g.strokePath(rightArc, juce::PathStrokeType(1.7f));
    }

    const float orbR = 11.0f + processor.getUiInputLevel() * 2.5f;
    juce::Colour orbCol = frozen ? juce::Colours::deepskyblue : accent;
    g.setColour((frozen ? juce::Colours::cyan : glow).withAlpha(0.32f));
    g.fillEllipse(dotPt.x - orbR * 1.85f, dotPt.y - orbR * 1.85f, orbR * 3.7f, orbR * 3.7f);

    juce::ColourGradient orbGrad(glow.brighter(0.45f), dotPt.x - 3.5f, dotPt.y - 3.5f,
                                 orbCol.darker(0.30f), dotPt.x + orbR, dotPt.y + orbR, true);
    g.setGradientFill(orbGrad);
    g.fillEllipse(dotPt.x - orbR, dotPt.y - orbR, orbR * 2.0f, orbR * 2.0f);
    g.setColour(ink);
    g.drawEllipse(dotPt.x - orbR, dotPt.y - orbR, orbR * 2.0f, orbR * 2.0f, 1.7f);

    // 6. Minimalist Sketch Microphone Icon at Front-Bottom Center
    auto mic = stageToScreen(0.0f, 0.0f, geom).translated(0.0f, 4.0f);
    drawSketchMicIcon(g, mic, juce::Colour(pal.panelBg), ink);
}

// ============================================================================
// ToneShapeGraph - Live Hand-Sketched EQ Response Curve (Tone & Motion Page)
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

    // Logarithmic vertical frequency grid lines (20Hz .. 20kHz)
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

    // Horizontal dB grid lines
    for (int row = 1; row < 4; ++row)
    {
        float y = r.getY() + r.getHeight() * ((float)row / 4.0f);
        g.setColour(gridC.withAlpha(row == 2 ? 0.75f : 0.45f));
        g.drawHorizontalLine((int)std::round(y), r.getX(), r.getRight());
    }

    // Read real-time EQ parameters
    const float lowCut  = processor.apvts.getRawParameterValue("lowCut")->load();
    const float highCut = processor.apvts.getRawParameterValue("highCut")->load();
    const float damping = processor.apvts.getRawParameterValue("damping")->load();
    const float bright  = processor.apvts.getRawParameterValue("brightness")->load();

    const float brightDb = (bright - 0.5f) * 12.0f;
    const float dampCut  = 18000.0f * std::clamp(1.25f - damping * 0.90f, 0.14f, 1.25f);

    // Evaluate smooth magnitude response curve (in dB mapped to graph Y)
    juce::Path curve;
    juce::Path fillArea;
    constexpr int numPts = 96;

    for (int i = 0; i <= numPts; ++i)
    {
        float t = (float)i / (float)numPts;
        float freq = std::pow(10.0f, logMin + t * (logMax - logMin));

        // 2nd-order High-Pass (Low Cut)
        float rHp = lowCut / freq;
        float magHp = 1.0f / std::sqrt(1.0f + std::pow(rHp, 4.0f));

        // 2nd-order Low-Pass (High Cut)
        float rLp = freq / highCut;
        float magLp = 1.0f / std::sqrt(1.0f + std::pow(rLp, 4.0f));

        // 1st-order Damping gentle tail tilt
        float rDp = freq / dampCut;
        float magDp = 1.0f / std::sqrt(1.0f + rDp * rDp * 0.45f);

        // Brightness High-Shelf around 3.6kHz
        float shelfAmt = 1.0f / (1.0f + std::pow(3600.0f / freq, 2.2f));
        float db = 20.0f * std::log10(std::max(1e-4f, magHp * magLp * magDp)) + brightDb * shelfAmt;

        // Map [-18dB .. +10dB] -> [bottom .. top]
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

    // Hand-sketched hatched fill under EQ curve (matches reference photo!)
    g.saveState();
    g.reduceClipRegion(fillArea);
    g.setColour(accent.withAlpha(0.14f));
    g.fillRect(r);
    g.setColour(ink.withAlpha(0.12f));
    for (float sx = r.getX() - r.getHeight(); sx < r.getRight() + r.getHeight(); sx += 6.0f)
        g.drawLine(sx, r.getBottom(), sx + r.getHeight() * 0.65f, r.getY(), 0.85f);
    g.restoreState();

    // Crisp dark ink EQ curve stroke
    g.setColour(ink);
    g.strokePath(curve, juce::PathStrokeType(2.2f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

    // Outer hand-drawn border
    drawSketchRect(g, r, ink, 1.5f);
}

// ============================================================================
// MotionPathCanvas - Live 3D Trajectory Preview (Tone & Motion Page)
// ============================================================================

MotionPathCanvas::MiniGeom MotionPathCanvas::computeGeometry() const
{
    auto b = getLocalBounds().toFloat().reduced(8.0f, 6.0f);
    MiniGeom g;
    const float floorBot = b.getBottom() - 24.0f;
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
    float rate = processor.apvts.getRawParameterValue("motionRate")->load();
    uiPreviewPhase += Vortex::kTwoPi * rate * dtSec;
    if (uiPreviewPhase >= Vortex::kTwoPi * 64.0f)
        uiPreviewPhase -= Vortex::kTwoPi * 64.0f;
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

    // 1. Shaded Back Wall with diagonal pencil hatch
    juce::Path backWall;
    backWall.startNewSubPath(geom.tl); backWall.lineTo(geom.tr);
    backWall.lineTo(geom.br); backWall.lineTo(geom.bl); backWall.closeSubPath();
    g.setColour(shade.withAlpha(0.55f));
    g.fillPath(backWall);

    g.setColour(ink.withAlpha(0.07f));
    for (float hx = geom.tl.x + 4.0f; hx < geom.tr.x + 18.0f; hx += 6.5f)
        g.drawLine(hx, geom.tl.y + 2.0f, hx - 16.0f, geom.bl.y - 2.0f, 0.8f);

    g.setColour(ink.withAlpha(0.75f));
    g.drawLine(geom.bl.x, geom.bl.y, geom.tl.x, geom.tl.y, 1.4f);
    g.drawLine(geom.br.x, geom.br.y, geom.tr.x, geom.tr.y, 1.4f);
    g.drawLine(geom.bl.x, geom.bl.y, geom.br.x, geom.br.y, 1.5f);

    // 2. Perspective Stage Floor Grid
    juce::Path floorPoly;
    floorPoly.startNewSubPath(geom.fl); floorPoly.lineTo(geom.bl);
    floorPoly.lineTo(geom.br); floorPoly.lineTo(geom.fr); floorPoly.closeSubPath();
    g.setColour(juce::Colour(pal.stageFloorBg).withAlpha(0.82f));
    g.fillPath(floorPoly);

    for (int c = 0; c <= 5; ++c)
    {
        float sx = -1.0f + 2.0f * ((float)c / 5.0f);
        auto p0 = mapStage(sx, 0.0f, geom);
        auto p1 = mapStage(sx, 1.0f, geom);
        g.setColour(c == 0 || c == 5 ? ink.withAlpha(0.85f) : gridC.withAlpha(0.70f));
        g.drawLine(p0.x, p0.y, p1.x, p1.y, (c == 0 || c == 5) ? 1.8f : 1.0f);
    }
    for (int r = 0; r <= 5; ++r)
    {
        float sy = (float)r / 5.0f;
        auto p0 = mapStage(-1.0f, sy, geom);
        auto p1 = mapStage( 1.0f, sy, geom);
        g.setColour(r == 0 || r == 5 ? ink.withAlpha(0.85f) : gridC.withAlpha(0.70f));
        g.drawLine(p0.x, p0.y, p1.x, p1.y, (r == 0 || r == 5) ? 1.8f : 1.0f);
    }

    auto lip = juce::Rectangle<float>(geom.fl.x, geom.fl.y, geom.fr.x - geom.fl.x, 6.0f);
    g.setColour(shade.withAlpha(0.85f));
    g.fillRect(lip);
    g.setColour(ink.withAlpha(0.75f));
    g.drawRect(lip, 1.2f);

    // 3. Dashed Motion Trajectory Path + Directional Arrowheads (matches reference photo!)
    const int   mType   = (int)std::round(processor.apvts.getRawParameterValue("motionType")->load());
    const float radius  = processor.apvts.getRawParameterValue("motionRadius")->load();
    const float chaos   = processor.apvts.getRawParameterValue("motionChaos")->load();
    const float phaseDg = processor.apvts.getRawParameterValue("motionPhase")->load();
    const float baseX   = processor.apvts.getRawParameterValue("posX")->load();
    const float baseY   = processor.apvts.getRawParameterValue("posY")->load();
    const float posZ    = processor.apvts.getRawParameterValue("posZ")->load();
    const float phaseRd = phaseDg * (Vortex::kPi / 180.0f);

    auto evalPoint = [&](float ph, float radScale) -> juce::Point<float>
    {
        float cx = chaos * 0.28f * (std::sin(ph * 1.732f) * 0.6f + std::cos(ph * 2.618f) * 0.4f);
        float cy = chaos * 0.20f * (std::cos(ph * 1.414f) * 0.6f + std::sin(ph * 2.236f) * 0.4f);
        float r = radius * radScale;
        if (mType == Vortex::MotionOrbit || mType == Vortex::MotionOff)
        {
            float sx = std::clamp(baseX + std::cos(ph) * (r * 0.68f) + cx, -0.96f, 0.96f);
            float sy = std::clamp(baseY + std::sin(ph) * (r * 0.34f) + cy,  0.06f, 0.94f);
            return mapStage(sx, sy, geom);
        }
        if (mType == Vortex::MotionSpin)
        {
            float sx = std::clamp(std::cos(ph) * (r * 0.78f) + cx, -0.96f, 0.96f);
            float sy = std::clamp(0.50f + std::sin(ph) * (r * 0.44f) + cy, 0.06f, 0.94f);
            return mapStage(sx, sy, geom);
        }
        // Random wander
        float wx = 0.50f * std::sin(ph * 0.71f) + 0.32f * std::cos(ph * 1.37f) + 0.18f * std::sin(ph * 2.43f);
        float wy = 0.50f * std::cos(ph * 0.89f) + 0.32f * std::sin(ph * 1.63f) + 0.18f * std::cos(ph * 2.11f);
        float sx = std::clamp(baseX + wx * (r * 0.72f) + cx, -0.96f, 0.96f);
        float sy = std::clamp(baseY + wy * (r * 0.38f) + cy,  0.06f, 0.94f);
        return mapStage(sx, sy, geom);
    };

    // Draw outer & inner dashed rings for Orbit/Spin, or organic multi-loop for Random
    float dash[2] = { 6.0f, 5.0f };
    const float pathAlpha = (mType == Vortex::MotionOff) ? 0.35f : 0.82f;
    const int numLoops = (mType == Vortex::MotionRandom) ? 1 : 2;

    for (int loop = 0; loop < numLoops; ++loop)
    {
        float rScale = (loop == 0) ? 1.0f : 0.58f;
        float maxAng = (mType == Vortex::MotionRandom) ? (Vortex::kTwoPi * 3.0f) : Vortex::kTwoPi;
        int steps = (mType == Vortex::MotionRandom) ? 120 : 64;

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
        juce::PathStrokeType(1.4f).createDashedStroke(dashed, raw, dash, 2);
        g.setColour(ink.withAlpha(pathAlpha * (loop == 0 ? 1.0f : 0.72f)));
        g.fillPath(dashed);

        // Directional arrowheads along the orbit/spin path (exact reference sketch feel!)
        if (mType != Vortex::MotionOff)
        {
            for (int aIdx = 0; aIdx < 2; ++aIdx)
            {
                float aPh = phaseRd + (loop == 0 ? 0.9f : 2.5f) + (float)aIdx * Vortex::kPi;
                auto p0 = evalPoint(aPh, rScale);
                auto p1 = evalPoint(aPh + 0.08f, rScale);
                float dir = std::atan2(p1.y - p0.y, p1.x - p0.x);
                drawArrowHead(g, p1, dir, 7.5f, ink.withAlpha(0.85f));
            }
        }
    }

    // 4. Live Floating Amber Orb (moves smoothly even when transport is stopped so user can preview!)
    float curPh = (mType == Vortex::MotionOff) ? phaseRd : (uiPreviewPhase + phaseRd);
    auto orbFloor = (mType == Vortex::MotionOff) ? mapStage(baseX, baseY, geom) : evalPoint(curPh, 1.0f);
    float zLiftPx = 12.0f + posZ * 38.0f;
    auto orbPt = orbFloor.translated(0.0f, -zLiftPx);

    g.setColour(ink.withAlpha(0.26f));
    g.fillEllipse(orbFloor.x - 9.0f, orbFloor.y - 3.0f, 18.0f, 6.0f);
    g.setColour(ink.withAlpha(0.80f));
    g.drawLine(orbFloor.x, orbFloor.y, orbPt.x, orbPt.y + 8.0f, 2.0f);

    const float orbR = 11.5f;
    g.setColour(glow.withAlpha(0.34f));
    g.fillEllipse(orbPt.x - orbR * 1.8f, orbPt.y - orbR * 1.8f, orbR * 3.6f, orbR * 3.6f);
    juce::ColourGradient grad(glow.brighter(0.45f), orbPt.x - 3.5f, orbPt.y - 3.5f,
                              accent.darker(0.30f), orbPt.x + orbR, orbPt.y + orbR, true);
    g.setGradientFill(grad);
    g.fillEllipse(orbPt.x - orbR, orbPt.y - orbR, orbR * 2.0f, orbR * 2.0f);
    g.setColour(ink);
    g.drawEllipse(orbPt.x - orbR, orbPt.y - orbR, orbR * 2.0f, orbR * 2.0f, 1.7f);

    // 5. Labels & Microphone Icon matching reference photo
    g.setFont(makeSketchFont(11.0f, true));
    g.setColour(subInk);
    g.drawText("MOTION\nPATH", (int)(geom.fl.x + 28.0f), (int)(geom.fl.y - 44.0f), 68, 30, juce::Justification::centredLeft);

    drawSketchMicIcon(g, { geom.fl.x + 16.0f, geom.fl.y - 4.0f }, juce::Colour(pal.panelBg), ink);
}

// ============================================================================
// WanderWaveIcon - Animated "wander" Oscillation Sketch Icon under Z-Height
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
    auto waveArea = b.withTrimmedBottom(16.0f).reduced(8.0f, 4.0f);
    const float cy = waveArea.getCentreY();
    const float amp = waveArea.getHeight() * (0.28f + chaos * 0.20f);

    // Draw two intertwined hand-sketched sine/wander curves with tip arrow (matches photo!)
    for (int k = 0; k < 2; ++k)
    {
        juce::Path p;
        constexpr int steps = 36;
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
        g.setColour(k == 0 ? ink.withAlpha(0.85f) : (mType == Vortex::MotionOff ? ink.withAlpha(0.45f) : accent.withAlpha(0.85f)));
        g.strokePath(p, juce::PathStrokeType(1.4f));

        if (k == 0)
            drawArrowHead(g, lastPt, std::atan2(lastPt.y - prevPt.y, lastPt.x - prevPt.x), 5.5f, ink.withAlpha(0.85f));
    }

    g.setFont(makeSketchFont(11.0f, false));
    g.setColour(ink);
    g.drawText("wander", 0, (int)(b.getBottom() - 15.0f), getWidth(), 14, juce::Justification::centred);
}

// ============================================================================
// VortexStageEditor - Main Controller & 3-Page Layout
// ============================================================================

VortexStageEditor::VortexStageEditor(VortexStageProcessor& p)
    : AudioProcessorEditor(&p), processor(p)
{
    setOpaque(true);
    setLookAndFeel(&sketchLnf);

    // 1. Top Header Bar Controls
    for (int i = 0; i < Vortex::kNumPresets; ++i)
        presetBox.addItem(Vortex::getFactoryPresets()[(size_t)i].name, i + 1);
    presetBox.setSelectedId(processor.getCurrentProgram() + 1, juce::dontSendNotification);
    presetBox.onChange = [this]
    {
        int id = presetBox.getSelectedId();
        if (id >= 1 && id <= Vortex::kNumPresets)
        {
            processor.loadFactoryPreset(id - 1);
            updateMotionTypeButtons();
        }
    };
    addAndMakeVisible(presetBox);

    themeIconBtn = std::make_unique<ThemeIconButton>(sketchLnf);
    themeIconBtn->onLeftClick = [this]
    {
        int next = (processor.uiThemeIndex.load() + 1) % Vortex::kNumThemes;
        processor.uiThemeIndex.store(next);
        applyTheme(next);
    };
    themeIconBtn->onRightClick = [this] { showThemePopupMenu(); };
    addAndMakeVisible(*themeIconBtn);

    toneMotionToggle = std::make_unique<PillToggleButton>(sketchLnf);
    toneMotionToggle->onToggle = [this](bool on)
    {
        setActivePage(on ? PageToneMotion : PageStage);
    };
    addAndMakeVisible(*toneMotionToggle);

    // 2. Page 0: Main 3D Stage Controls
    for (int i = 0; i < Vortex::NumStageTypes; ++i)
        stageBox.addItem("STAGE: " + juce::String(Vortex::getStageSpecs()[(size_t)i].name), i + 1);
    addAndMakeVisible(stageBox);

    for (int i = 0; i < Vortex::NumWallMaterials; ++i)
        wallBox.addItem("WALL: " + juce::String(Vortex::getWallSpecs()[(size_t)i].name), i + 1);
    addAndMakeVisible(wallBox);

    guideBox.addItem("GUIDE: Off",  1);
    guideBox.addItem("GUIDE: Orch", 2);
    guideBox.addItem("GUIDE: Band", 3);
    guideBox.setSelectedId(processor.uiGuideMode.load() + 1, juce::dontSendNotification);
    guideBox.onChange = [this]
    {
        processor.uiGuideMode.store(std::max(0, guideBox.getSelectedId() - 1));
        if (stageCanvas) stageCanvas->repaint();
    };
    addAndMakeVisible(guideBox);

    stageCanvas = std::make_unique<Stage3DCanvas>(processor, sketchLnf);
    addAndMakeVisible(*stageCanvas);

    zHeightSlider.setSliderStyle(juce::Slider::LinearVertical);
    zHeightSlider.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
    addAndMakeVisible(zHeightSlider);

    zHeightLabel.setText("Z-HEIGHT", juce::dontSendNotification);
    zHeightLabel.setJustificationType(juce::Justification::centred);
    zHeightLabel.setFont(makeSketchFont(11.5f, true));
    addAndMakeVisible(zHeightLabel);

    // 3. Bottom Fixed Strip (Always visible: 6 Knobs + FREEZE)
    configureKnob(depthSlider,   depthLabel,   "DEPTH");
    configureKnob(widthSlider,   widthLabel,   "WIDTH");
    configureKnob(spreadSlider,  spreadLabel,  "SPREAD");
    configureKnob(airSlider,     airLabel,     "AIR");
    configureKnob(duckingSlider, duckingLabel, "DUCKING");
    configureKnob(mixSlider,     mixLabel,     "MIX");
    addAndMakeVisible(freezeBtn);

    // 4. Page 1: Tone & Motion Control Page
    subTabToneBtn.setClickingTogglesState(false);
    subTabToneBtn.onClick = [this] { setActivePage(PageToneMotion); };
    addAndMakeVisible(subTabToneBtn);

    subTabSpaceBtn.setClickingTogglesState(false);
    subTabSpaceBtn.onClick = [this] { setActivePage(PageSpaceFx); };
    addAndMakeVisible(subTabSpaceBtn);

    toneShapeTitle.setText("TONE SHAPE", juce::dontSendNotification);
    toneShapeTitle.setFont(makeSketchFont(13.0f, true));
    addAndMakeVisible(toneShapeTitle);

    eqFilterSubtitle.setText("EQ FILTER (high & low roll-off)", juce::dontSendNotification);
    eqFilterSubtitle.setFont(makeSketchFont(12.5f, false));
    addAndMakeVisible(eqFilterSubtitle);

    toneShapeGraph = std::make_unique<ToneShapeGraph>(processor, sketchLnf);
    addAndMakeVisible(*toneShapeGraph);

    configureKnob(lowCutSlider,     lowCutLabel,     "LOW CUT",    " Hz", true);
    configureKnob(highCutSlider,    highCutLabel,    "HIGH CUT",   " Hz", true);
    configureKnob(dampingSlider,    dampingLabel,    "DAMPING");
    configureKnob(brightnessSlider, brightnessLabel, "BRIGHTNESS");

    motionTypeLabel.setText("MOTION TYPE", juce::dontSendNotification);
    motionTypeLabel.setJustificationType(juce::Justification::centredRight);
    motionTypeLabel.setFont(makeSketchFont(12.0f, true));
    addAndMakeVisible(motionTypeLabel);

    motionSectionLabel.setText("MOTION Section", juce::dontSendNotification);
    motionSectionLabel.setFont(makeSketchFont(13.0f, true));
    addAndMakeVisible(motionSectionLabel);

    auto bindMotionBtn = [this](juce::TextButton& btn, int typeIdx)
    {
        btn.setClickingTogglesState(false);
        btn.onClick = [this, typeIdx]
        {
            if (auto* param = processor.apvts.getParameter("motionType"))
                param->setValueNotifyingHost(param->convertTo0to1((float)typeIdx));
            updateMotionTypeButtons();
        };
        addAndMakeVisible(btn);
    };
    bindMotionBtn(mOffBtn,    Vortex::MotionOff);
    bindMotionBtn(mOrbitBtn,  Vortex::MotionOrbit);
    bindMotionBtn(mSpinBtn,   Vortex::MotionSpin);
    bindMotionBtn(mRandomBtn, Vortex::MotionRandom);

    motionPathCanvas = std::make_unique<MotionPathCanvas>(processor, sketchLnf);
    addAndMakeVisible(*motionPathCanvas);

    configureKnob(motionRateSlider,   motionRateLabel,   "RATE",   " Hz");
    configureKnob(motionRadiusSlider, motionRadiusLabel, "RADIUS");
    configureKnob(motionChaosSlider,  motionChaosLabel,  "CHAOS");
    configureKnob(motionPhaseSlider,  motionPhaseLabel,  "PHASE",  " deg");

    wanderIcon = std::make_unique<WanderWaveIcon>(processor, sketchLnf);
    addAndMakeVisible(*wanderIcon);

    // 5. Page 2: Space & Pro FX Sub-Page (All Industry-Best Extra Options)
    configureKnob(proxSlider,        proxLabel,        "PROXIMITY");
    configureKnob(transientSlider,   transientLabel,   "PUNCH SAVE");
    configureKnob(crossBounceSlider, crossBounceLabel, "CROSS-BOUNCE");
    addAndMakeVisible(headShadowBtn);
    addAndMakeVisible(bassMonoBtn);

    configureKnob(preDelaySlider, preDelayLabel, "PRE-DELAY", " ms");
    configureKnob(tailModSlider,  tailModLabel,  "TAIL MOD");
    configureKnob(shimmerSlider,  shimmerLabel,  "SHIMMER");

    juce::StringArray syncNames { "Free (ms)", "1/64", "1/32", "1/16", "1/8", "1/8 Dot", "1/4" };
    for (int i = 0; i < syncNames.size(); ++i) syncBox.addItem(syncNames[i], i + 1);
    addAndMakeVisible(syncBox);
    syncLabel.setText("BPM SYNC", juce::dontSendNotification);
    syncLabel.setJustificationType(juce::Justification::centred);
    syncLabel.setFont(makeSketchFont(11.0f, true));
    addAndMakeVisible(syncLabel);

    animToggleBtn.setToggleState(processor.uiAnimOn.load(), juce::dontSendNotification);
    animToggleBtn.onClick = [this] { processor.uiAnimOn.store(animToggleBtn.getToggleState()); };
    addAndMakeVisible(animToggleBtn);

    for (int i = 0; i < Vortex::kNumThemes; ++i)
        themeSelectBox.addItem(Vortex::getThemes()[(size_t)i].name, i + 1);
    themeSelectBox.setSelectedId(processor.uiThemeIndex.load() + 1, juce::dontSendNotification);
    themeSelectBox.onChange = [this]
    {
        int idx = std::max(0, themeSelectBox.getSelectedId() - 1);
        processor.uiThemeIndex.store(idx);
        applyTheme(idx);
    };
    addAndMakeVisible(themeSelectBox);
    themeSelectLabel.setText("UI THEME (10)", juce::dontSendNotification);
    themeSelectLabel.setJustificationType(juce::Justification::centred);
    themeSelectLabel.setFont(makeSketchFont(11.5f, true));
    addAndMakeVisible(themeSelectLabel);

    resetStageBtn.onClick = [this]
    {
        if (auto* px = processor.apvts.getParameter("posX")) px->setValueNotifyingHost(px->convertTo0to1(0.0f));
        if (auto* py = processor.apvts.getParameter("posY")) py->setValueNotifyingHost(py->convertTo0to1(0.42f));
        if (auto* pz = processor.apvts.getParameter("posZ")) pz->setValueNotifyingHost(pz->convertTo0to1(0.32f));
    };
    addAndMakeVisible(resetStageBtn);

    // 6. Bind APVTS Attachments
    auto& ap = processor.apvts;
    stageAtt        = std::make_unique<ComboAtt>(ap,  "stage",        stageBox);
    wallAtt         = std::make_unique<ComboAtt>(ap,  "wall",         wallBox);
    syncAtt         = std::make_unique<ComboAtt>(ap,  "preDelaySync", syncBox);

    zHeightAtt      = std::make_unique<SliderAtt>(ap, "posZ",         zHeightSlider);
    depthAtt        = std::make_unique<SliderAtt>(ap, "depth",        depthSlider);
    widthAtt        = std::make_unique<SliderAtt>(ap, "width",        widthSlider);
    spreadAtt       = std::make_unique<SliderAtt>(ap, "spread",       spreadSlider);
    airAtt          = std::make_unique<SliderAtt>(ap, "air",          airSlider);
    duckingAtt      = std::make_unique<SliderAtt>(ap, "ducking",      duckingSlider);
    mixAtt          = std::make_unique<SliderAtt>(ap, "mix",          mixSlider);

    lowCutAtt       = std::make_unique<SliderAtt>(ap, "lowCut",       lowCutSlider);
    highCutAtt      = std::make_unique<SliderAtt>(ap, "highCut",      highCutSlider);
    dampingAtt      = std::make_unique<SliderAtt>(ap, "damping",      dampingSlider);
    brightnessAtt   = std::make_unique<SliderAtt>(ap, "brightness",   brightnessSlider);

    motionRateAtt   = std::make_unique<SliderAtt>(ap, "motionRate",   motionRateSlider);
    motionRadiusAtt = std::make_unique<SliderAtt>(ap, "motionRadius", motionRadiusSlider);
    motionChaosAtt  = std::make_unique<SliderAtt>(ap, "motionChaos",  motionChaosSlider);
    motionPhaseAtt  = std::make_unique<SliderAtt>(ap, "motionPhase",  motionPhaseSlider);

    proxAtt         = std::make_unique<SliderAtt>(ap, "proximity",    proxSlider);
    transientAtt    = std::make_unique<SliderAtt>(ap, "transient",    transientSlider);
    crossBounceAtt  = std::make_unique<SliderAtt>(ap, "crossBounce",  crossBounceSlider);
    preDelayAtt     = std::make_unique<SliderAtt>(ap, "preDelay",     preDelaySlider);
    tailModAtt      = std::make_unique<SliderAtt>(ap, "tailMod",      tailModSlider);
    shimmerAtt      = std::make_unique<SliderAtt>(ap, "shimmer",      shimmerSlider);

    freezeAtt       = std::make_unique<ButtonAtt>(ap, "freeze",       freezeBtn);
    headShadowAtt   = std::make_unique<ButtonAtt>(ap, "headShadow",   headShadowBtn);
    bassMonoAtt     = std::make_unique<ButtonAtt>(ap, "bassMono",     bassMonoBtn);

    uiReady = true;
    applyTheme(processor.uiThemeIndex.load());
    setActivePage(PageStage);
    updateMotionTypeButtons();
    setSize(900, 660);
    startTimerHz(30);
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
        repaint();
    }
}

VortexStageEditor::~VortexStageEditor()
{
    stopTimer();
    setLookAndFeel(nullptr);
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

    addAndMakeVisible(s);

    l.setText(text, juce::dontSendNotification);
    l.setJustificationType(juce::Justification::centred);
    l.setFont(makeSketchFont(11.0f, true));
    addAndMakeVisible(l);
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
    sketchLnf.setColour(juce::PopupMenu::highlightedTextColourId, juce::Colours::white);
    sketchLnf.setColour(juce::TextButton::textColourOffId, ink);
    sketchLnf.setColour(juce::TextButton::textColourOnId, ink);

    if (themeIconBtn)
        themeIconBtn->setTooltip("Theme: " + juce::String(pal.name) + " (Right-click for all 10)");
    themeSelectBox.setSelectedId(themeIdx + 1, juce::dontSendNotification);

    rebuildBackgroundCache();
    repaint();
}

void VortexStageEditor::rebuildBackgroundCache()
{
    if (getWidth() <= 0 || getHeight() <= 0) return;

    const auto& pal = sketchLnf.getPalette();
    const auto paper  = juce::Colour(pal.paperBg);
    const auto panel  = juce::Colour(pal.panelBg);
    const auto ink    = juce::Colour(pal.inkPrimary);
    const auto subInk = juce::Colour(pal.inkSecondary);

    cachedBg = juce::Image(juce::Image::ARGB, getWidth(), getHeight(), true, juce::SoftwareImageType());
    juce::Graphics g(cachedBg);

    g.fillAll(paper);

    // Subtle paper fiber lines
    g.setColour(ink.withAlpha(0.024f));
    for (int y = 0; y < getHeight(); y += 5)
        g.drawHorizontalLine(y, 0.0f, (float)getWidth());

    // Procedural Noise / Speckle Grain (cached once per theme switch -> 0% extra runtime CPU!)
    if (pal.noiseIntensity > 0.05f)
    {
        juce::Random rng(6192026);
        const int speckles = (int)(pal.noiseIntensity * 2600.0f);
        for (int i = 0; i < speckles; ++i)
        {
            float sx = rng.nextFloat() * (float)getWidth();
            float sy = rng.nextFloat() * (float)getHeight();
            float sz = 0.8f + rng.nextFloat() * (pal.noiseIntensity > 0.5f ? 2.4f : 1.2f);
            float al = (0.04f + rng.nextFloat() * 0.16f) * pal.noiseIntensity;
            bool lightSpec = pal.isDark && (rng.nextFloat() > 0.45f);
            g.setColour((lightSpec ? juce::Colours::white : ink).withAlpha(al));
            g.fillEllipse(sx, sy, sz, sz);
        }

        // Tactile grunge scratches on Noise / Noise & Paper themes
        if (pal.noiseIntensity > 0.5f)
        {
            const int scratches = 75;
            for (int i = 0; i < scratches; ++i)
            {
                float sx = rng.nextFloat() * (float)getWidth();
                float sy = rng.nextFloat() * (float)getHeight();
                float dx = (rng.nextFloat() - 0.5f) * 32.0f;
                float dy = (rng.nextFloat() - 0.5f) * 20.0f;
                g.setColour((pal.isDark ? juce::Colours::white : ink).withAlpha(0.09f));
                g.drawLine(sx, sy, sx + dx, sy + dy, 0.8f);
            }
        }
    }

    // Outer frame + 3 blueprint sections + corner pencil hatching + registration crosshairs
    auto outer = getLocalBounds().toFloat().reduced(14.0f);
    auto headerRect = juce::Rectangle<float>(outer.getX(), outer.getY(), outer.getWidth(), 72.0f);
    auto bottomRect = juce::Rectangle<float>(outer.getX(), outer.getBottom() - 122.0f, outer.getWidth(), 122.0f);
    auto centerRect = juce::Rectangle<float>(outer.getX(), headerRect.getBottom() + 6.0f,
                                             outer.getWidth(), bottomRect.getY() - headerRect.getBottom() - 12.0f);

    g.setColour(panel.withAlpha(pal.noiseIntensity > 0.5f ? 0.58f : 0.78f));
    g.fillRect(headerRect);
    g.fillRect(centerRect);
    g.fillRect(bottomRect);

    drawCornerHatch(g, headerRect, ink);
    drawCornerHatch(g, centerRect, ink);
    drawCornerHatch(g, bottomRect, ink);

    drawSketchRect(g, outer, ink, 2.0f);
    drawSketchRect(g, headerRect, ink, 1.5f);
    drawSketchRect(g, centerRect, ink, 1.5f);
    drawSketchRect(g, bottomRect, ink, 1.5f);

    // Architectural drafting registration ticks at midpoints of outer frame
    g.setColour(ink.withAlpha(0.35f));
    g.drawLine(outer.getCentreX(), outer.getY() - 10.0f, outer.getCentreX(), outer.getY() + 8.0f, 0.9f);
    g.drawLine(outer.getCentreX(), outer.getBottom() - 8.0f, outer.getCentreX(), outer.getBottom() + 10.0f, 0.9f);
    g.drawLine(outer.getX() - 10.0f, outer.getCentreY(), outer.getX() + 8.0f, outer.getCentreY(), 0.9f);
    g.drawLine(outer.getRight() - 8.0f, outer.getCentreY(), outer.getRight() + 10.0f, outer.getCentreY(), 0.9f);

    // TOP-LEFT: Hand-drawn Square Box Logo [N6] + Large VORTEX STAGE + small v1.0.0
    auto logoBox = juce::Rectangle<float>(headerRect.getX() + 14.0f, headerRect.getY() + 12.0f, 48.0f, 48.0f);
    g.setColour(paper);
    g.fillRect(logoBox);
    drawSketchRect(g, logoBox, ink, 2.6f);
    g.setColour(ink);
    g.setFont(makeSketchFont(25.0f, true));
    g.drawText("N6", logoBox.toNearestInt(), juce::Justification::centred);

    auto titleFont = makeSketchFont(30.0f, true);
    g.setFont(titleFont);
    g.setColour(ink);
    const float titleX = logoBox.getRight() + 14.0f;
    g.drawText("VORTEX STAGE", (int)titleX, (int)(headerRect.getY() + 16.0f),
               240, 38, juce::Justification::centredLeft);

    juce::GlyphArrangement ga;
    ga.addLineOfText(titleFont, "VORTEX STAGE", 0.0f, 0.0f);
    const float titleW = ga.getBoundingBox(0, -1, true).getWidth();

    g.setFont(makeSketchFont(13.0f, true));
    g.setColour(subInk);
    g.drawText("v" VORTEX_VERSION_STR, (int)(titleX + titleW + 8.0f), (int)(headerRect.getY() + 33.0f),
               64, 18, juce::Justification::centredLeft);
}

void VortexStageEditor::setActivePage(ActivePage page)
{
    currentPage = page;
    if (toneMotionToggle)
        toneMotionToggle->setActive(page != PageStage);

    const bool isStage = (page == PageStage);
    const bool isTone  = (page == PageToneMotion);
    const bool isSpace = (page == PageSpaceFx);

    // Page 0: Main Stage
    stageBox.setVisible(isStage);
    wallBox.setVisible(isStage);
    guideBox.setVisible(isStage);
    if (stageCanvas) stageCanvas->setVisible(isStage);

    // Z-Height appears on BOTH Stage View and Tone & Motion Page!
    zHeightSlider.setVisible(isStage || isTone);
    zHeightLabel.setVisible(isStage || isTone);

    // Sub-tabs appear on Tone & Motion + Space & FX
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

    // Page 2: Space & Pro FX
    proxSlider.setVisible(isSpace);        proxLabel.setVisible(isSpace);
    transientSlider.setVisible(isSpace);   transientLabel.setVisible(isSpace);
    crossBounceSlider.setVisible(isSpace); crossBounceLabel.setVisible(isSpace);
    headShadowBtn.setVisible(isSpace);
    bassMonoBtn.setVisible(isSpace);

    preDelaySlider.setVisible(isSpace);    preDelayLabel.setVisible(isSpace);
    syncBox.setVisible(isSpace);           syncLabel.setVisible(isSpace);
    tailModSlider.setVisible(isSpace);     tailModLabel.setVisible(isSpace);
    shimmerSlider.setVisible(isSpace);     shimmerLabel.setVisible(isSpace);

    animToggleBtn.setVisible(isSpace);
    themeSelectBox.setVisible(isSpace);    themeSelectLabel.setVisible(isSpace);
    resetStageBtn.setVisible(isSpace);

    resized();
    repaint();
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
    if (!cachedBg.isValid() && getWidth() > 0 && getHeight() > 0)
        rebuildBackgroundCache();

    if (cachedBg.isValid())
        g.drawImageAt(cachedBg, 0, 0);
    else
        g.fillAll(juce::Colour(sketchLnf.getPalette().paperBg));

    const auto& pal = sketchLnf.getPalette();
    const auto ink    = juce::Colour(pal.inkPrimary);
    const auto accent = juce::Colour(pal.accent);
    const auto paper  = juce::Colour(pal.paperBg);

    auto outer = getLocalBounds().toFloat().reduced(14.0f);
    auto centerRect = juce::Rectangle<float>(outer.getX(), outer.getY() + 78.0f,
                                             outer.getWidth(), outer.getHeight() - 78.0f - 128.0f);

    if (currentPage == PageToneMotion)
    {
        // Vertical hand-drawn center divider between Tone Shape (left) and Motion Section (right)
        float divX = centerRect.getX() + centerRect.getWidth() * 0.435f;
        g.setColour(ink.withAlpha(0.32f));
        g.drawLine(divX, centerRect.getY() + 62.0f, divX, centerRect.getBottom() - 16.0f, 1.1f);
    }
    else if (currentPage == PageSpaceFx)
    {
        auto inner = centerRect.reduced(16.0f, 12.0f).withTrimmedTop(46.0f);
        float cardW = (inner.getWidth() - 24.0f) / 3.0f;
        const char* titles[3] = { "STAGE CLARITY", "TAIL & BPM SYNC", "VISUALS & THEMES" };
        for (int i = 0; i < 3; ++i)
        {
            auto card = juce::Rectangle<float>(inner.getX() + (float)i * (cardW + 12.0f), inner.getY(), cardW, inner.getHeight());
            g.setColour(paper.withAlpha(0.55f));
            g.fillRoundedRectangle(card, 5.0f);
            g.setColour(ink.withAlpha(0.72f));
            g.drawRoundedRectangle(card, 5.0f, 1.4f);

            g.setColour(accent);
            g.drawHorizontalLine((int)(card.getY() + 30.0f), card.getX() + 12.0f, card.getRight() - 12.0f);
            g.setColour(ink);
            g.setFont(makeSketchFont(13.0f, true));
            g.drawText(titles[i], (int)card.getX(), (int)(card.getY() + 6.0f), (int)card.getWidth(), 20, juce::Justification::centred);
        }
    }
}

void VortexStageEditor::resized()
{
    if (!uiReady || getWidth() <= 0 || getHeight() <= 0)
        return;

    rebuildBackgroundCache();

    auto outer = getLocalBounds().reduced(14);
    auto header = outer.removeFromTop(72);
    outer.removeFromTop(6);
    auto bottom = outer.removeFromBottom(122);
    outer.removeFromBottom(6);
    auto center = outer;

    // 1. Header Bar Right-Half Controls (matches exact spacing of reference photos)
    if (toneMotionToggle)
        toneMotionToggle->setBounds(header.getRight() - 108, header.getY() + 11, 96, 52);
    if (themeIconBtn)
        themeIconBtn->setBounds(header.getRight() - 170, header.getY() + 11, 56, 52);
    presetBox.setBounds(header.getRight() - 404, header.getY() + 19, 218, 34);

    // 2. Bottom Fixed Control Strip (6 Knobs + FREEZE)
    auto botInner = bottom.reduced(20, 8);
    auto freezeArea = botInner.removeFromRight(96);
    freezeBtn.setBounds(freezeArea.withSizeKeepingCentre(88, 36));

    juce::Slider* mainKnobs[6] = { &depthSlider, &widthSlider, &spreadSlider, &airSlider, &duckingSlider, &mixSlider };
    juce::Label*  mainLabs[6]  = { &depthLabel,  &widthLabel,  &spreadLabel,  &airLabel,  &duckingLabel,  &mixLabel };
    int slotW = botInner.getWidth() / 6;
    for (int i = 0; i < 6; ++i)
    {
        auto slot = botInner.removeFromLeft(slotW);
        mainLabs[i]->setBounds(slot.removeFromBottom(20));
        mainKnobs[i]->setBounds(slot.reduced(10, 0));
    }

    auto placeKnob = [](juce::Rectangle<int> cell, juce::Slider& s, juce::Label& l)
    {
        l.setBounds(cell.removeFromBottom(18));
        s.setBounds(cell.reduced(4, 0));
    };

    // 3. Page-Specific Center Layout
    if (currentPage == PageStage)
    {
        auto topBar = center.reduced(18, 12).removeFromTop(32);
        int selW = (topBar.getWidth() - 28) / 3;
        stageBox.setBounds(topBar.removeFromLeft(selW));
        topBar.removeFromLeft(14);
        wallBox.setBounds(topBar.removeFromLeft(selW));
        topBar.removeFromLeft(14);
        guideBox.setBounds(topBar);

        auto stageBody = center.reduced(12, 8);
        stageBody.removeFromTop(42);
        auto zCol = stageBody.removeFromRight(86);
        zHeightLabel.setBounds(zCol.removeFromTop(22));
        zHeightSlider.setBounds(zCol.reduced(16, 10));
        if (stageCanvas)
            stageCanvas->setBounds(stageBody);
    }
    else if (currentPage == PageToneMotion)
    {
        auto inner = center.reduced(16, 12);

        // Top Control Bar: [TONE & MOTION] [SPACE & FX] .... MOTION TYPE [OFF|ORBIT|SPIN|RANDOM]
        auto topBar = inner.removeFromTop(34);
        subTabToneBtn.setBounds(topBar.removeFromLeft(142).reduced(0, 2));
        topBar.removeFromLeft(6);
        subTabSpaceBtn.setBounds(topBar.removeFromLeft(112).reduced(0, 2));

        auto mSeg = topBar.removeFromRight(260).reduced(0, 2);
        int segW = mSeg.getWidth() / 4;
        mOffBtn.setBounds(mSeg.removeFromLeft(segW));
        mOrbitBtn.setBounds(mSeg.removeFromLeft(segW));
        mSpinBtn.setBounds(mSeg.removeFromLeft(segW));
        mRandomBtn.setBounds(mSeg);
        motionTypeLabel.setBounds(topBar.removeFromRight(108));

        inner.removeFromTop(10);

        // Left Half: TONE SHAPE Graph + EQ FILTER 4 Knobs (Exact layout of reference photo!)
        auto leftCol = inner.removeFromLeft((int)(inner.getWidth() * 0.43f));
        toneShapeTitle.setBounds(leftCol.removeFromTop(22));
        if (toneShapeGraph)
            toneShapeGraph->setBounds(leftCol.removeFromTop(182).reduced(2, 4));
        leftCol.removeFromTop(8);
        eqFilterSubtitle.setBounds(leftCol.removeFromTop(22));
        leftCol.removeFromTop(4);

        auto eqRow = leftCol.removeFromTop(108);
        int eqW = eqRow.getWidth() / 4;
        placeKnob(eqRow.removeFromLeft(eqW), lowCutSlider,     lowCutLabel);
        placeKnob(eqRow.removeFromLeft(eqW), highCutSlider,    highCutLabel);
        placeKnob(eqRow.removeFromLeft(eqW), dampingSlider,    dampingLabel);
        placeKnob(eqRow,                     brightnessSlider, brightnessLabel);

        inner.removeFromLeft(18);

        // Right Half: MOTION Section (3D Motion Path Canvas + RATE/RADIUS/CHAOS/PHASE + Z-HEIGHT + wander!)
        auto rightCol = inner;

        // Far-right column: Z-HEIGHT + wander wave icon
        auto zCol = rightCol.removeFromRight(76);
        zHeightLabel.setBounds(zCol.removeFromTop(22));
        if (wanderIcon)
            wanderIcon->setBounds(zCol.removeFromBottom(66));
        zHeightSlider.setBounds(zCol.reduced(12, 4));

        // Knobs strip next to Z-HEIGHT (matches 1002259741.png layout!)
        auto knobCol = rightCol.removeFromRight(174);
        knobCol.removeFromTop(14);
        auto kRow1 = knobCol.removeFromTop(104);
        placeKnob(kRow1.removeFromLeft(87), motionRateSlider, motionRateLabel);
        placeKnob(kRow1,                    motionRadiusSlider, motionRadiusLabel);

        auto kRow2 = knobCol.removeFromTop(104);
        kRow2.removeFromLeft(87);
        placeKnob(kRow2, motionChaosSlider, motionChaosLabel);

        auto kRow3 = knobCol.removeFromTop(104);
        kRow3.removeFromLeft(87);
        placeKnob(kRow3, motionPhaseSlider, motionPhaseLabel);

        // Motion Path 3D Canvas on left side of right section
        motionSectionLabel.setBounds(rightCol.removeFromTop(22));
        if (motionPathCanvas)
            motionPathCanvas->setBounds(rightCol.reduced(2, 8));
    }
    else if (currentPage == PageSpaceFx)
    {
        auto inner = center.reduced(16, 12);
        auto topBar = inner.removeFromTop(34);
        subTabToneBtn.setBounds(topBar.removeFromLeft(142).reduced(0, 2));
        topBar.removeFromLeft(6);
        subTabSpaceBtn.setBounds(topBar.removeFromLeft(112).reduced(0, 2));

        inner.removeFromTop(12);
        int cardW = (inner.getWidth() - 24) / 3;

        // Card 1: Stage Clarity
        auto c1 = juce::Rectangle<int>(inner.getX(), inner.getY() + 36, cardW, inner.getHeight() - 40).reduced(10, 6);
        auto c1Row1 = c1.removeFromTop(110);
        placeKnob(c1Row1.removeFromLeft(c1Row1.getWidth() / 2), proxSlider, proxLabel);
        placeKnob(c1Row1, transientSlider, transientLabel);
        auto c1Row2 = c1.removeFromTop(110);
        placeKnob(c1Row2.withSizeKeepingCentre(110, 108), crossBounceSlider, crossBounceLabel);
        c1.removeFromTop(8);
        headShadowBtn.setBounds(c1.removeFromTop(30).reduced(6, 0));
        bassMonoBtn.setBounds(c1.removeFromTop(30).reduced(6, 0));

        // Card 2: Tail & BPM Sync
        auto c2 = juce::Rectangle<int>(inner.getX() + cardW + 12, inner.getY() + 36, cardW, inner.getHeight() - 40).reduced(10, 6);
        auto c2Row1 = c2.removeFromTop(114);
        placeKnob(c2Row1.removeFromLeft(c2Row1.getWidth() / 2), preDelaySlider, preDelayLabel);
        auto syncCell = c2Row1.reduced(6, 20);
        syncLabel.setBounds(syncCell.removeFromTop(20));
        syncBox.setBounds(syncCell.removeFromTop(32));

        c2.removeFromTop(14);
        auto c2Row2 = c2.removeFromTop(116);
        placeKnob(c2Row2.removeFromLeft(c2Row2.getWidth() / 2), tailModSlider, tailModLabel);
        placeKnob(c2Row2, shimmerSlider, shimmerLabel);

        // Card 3: Visuals & Themes
        auto c3 = juce::Rectangle<int>(inner.getX() + (cardW + 12) * 2, inner.getY() + 36, cardW, inner.getHeight() - 40).reduced(12, 10);
        themeSelectLabel.setBounds(c3.removeFromTop(22));
        themeSelectBox.setBounds(c3.removeFromTop(34));
        c3.removeFromTop(22);
        animToggleBtn.setBounds(c3.removeFromTop(32));
        c3.removeFromTop(28);
        resetStageBtn.setBounds(c3.removeFromTop(36).reduced(10, 0));
    }
}
