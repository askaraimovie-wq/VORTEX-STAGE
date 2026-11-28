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
    // Subtle hand-drawn second pass
    g.setColour(ink.withAlpha(0.28f));
    g.drawRect(r.expanded(0.8f, 0.5f), 0.7f);
}
} // namespace

// ============================================================================
// SketchLookAndFeel
// ============================================================================

void SketchLookAndFeel::drawRotarySlider(juce::Graphics& g, int x, int y, int width, int height,
                                         float sliderPos, float rotaryStartAngle, float rotaryEndAngle,
                                         juce::Slider& slider)
{
    const auto bounds = juce::Rectangle<int>(x, y, width, height).toFloat().reduced(6.0f);
    const float radius = std::min(bounds.getWidth(), bounds.getHeight()) * 0.42f;
    const float cx = bounds.getCentreX();
    const float cy = bounds.getCentreY();
    const float angle = rotaryStartAngle + sliderPos * (rotaryEndAngle - rotaryStartAngle);

    const auto ink    = juce::Colour(pal.inkPrimary);
    const auto subInk = juce::Colour(pal.inkSecondary);
    const auto accent = juce::Colour(pal.accent);
    const auto fill   = juce::Colour(pal.knobFill);

    // 11 hand-sketched outer radial tick marks
    constexpr int numTicks = 11;
    for (int i = 0; i < numTicks; ++i)
    {
        float t = (float)i / (float)(numTicks - 1);
        float a = rotaryStartAngle + t * (rotaryEndAngle - rotaryStartAngle) - juce::MathConstants<float>::halfPi;
        float r0 = radius + 3.5f;
        float r1 = radius + ((i % 2 == 0) ? 8.0f : 6.0f);
        bool active = (t <= sliderPos + 0.01f);
        g.setColour(active ? accent : subInk.withAlpha(0.55f));
        g.drawLine(cx + std::cos(a) * r0, cy + std::sin(a) * r0,
                   cx + std::cos(a) * r1, cy + std::sin(a) * r1,
                   active ? 1.8f : 1.1f);
    }

    // Active arc highlight
    juce::Path arc;
    arc.addCentredArc(cx, cy, radius + 2.2f, radius + 2.2f, 0.0f, rotaryStartAngle, angle, true);
    g.setColour(accent.withAlpha(0.75f));
    g.strokePath(arc, juce::PathStrokeType(2.2f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

    // Knob body with subtle paper-pencil crosshatch shading
    g.setColour(fill);
    g.fillEllipse(cx - radius, cy - radius, radius * 2.0f, radius * 2.0f);

    g.setColour(ink.withAlpha(0.08f));
    for (float off = -radius; off < radius; off += 4.5f)
    {
        float dx = std::sqrt(std::max(0.0f, radius * radius - off * off));
        g.drawLine(cx - dx * 0.7f, cy + off, cx + dx * 0.7f, cy + off - 3.0f, 0.8f);
    }

    // Double hand-sketched circle rim
    g.setColour(ink);
    g.drawEllipse(cx - radius, cy - radius, radius * 2.0f, radius * 2.0f, 1.8f);
    g.setColour(ink.withAlpha(0.35f));
    g.drawEllipse(cx - radius + 1.5f, cy - radius + 1.0f, radius * 2.0f - 2.5f, radius * 2.0f - 2.2f, 0.9f);

    // Pointer line from center to rim
    const float pa = angle - juce::MathConstants<float>::halfPi;
    g.setColour(ink);
    g.drawLine(cx, cy, cx + std::cos(pa) * (radius - 3.0f), cy + std::sin(pa) * (radius - 3.0f), 2.4f);
    g.setColour(accent);
    g.fillEllipse(cx - 2.8f, cy - 2.8f, 5.6f, 5.6f);

    // Show crisp live readout when dragging or hovering
    if (slider.isMouseOverOrDragging())
    {
        auto txt = slider.getTextFromValue(slider.getValue());
        g.setFont(makeSketchFont(10.5f, true));
        g.setColour(ink);
        g.drawText(txt, (int)(cx - 26), (int)(cy + radius + 5), 52, 13, juce::Justification::centred);
    }
}

void SketchLookAndFeel::drawLinearSlider(juce::Graphics& g, int x, int y, int width, int height,
                                         float sliderPos, float, float,
                                         juce::Slider::SliderStyle, juce::Slider&)
{
    const auto ink    = juce::Colour(pal.inkPrimary);
    const auto subInk = juce::Colour(pal.inkSecondary);
    const auto accent = juce::Colour(pal.accent);
    const auto fill   = juce::Colour(pal.knobFill);

    const float cx = (float)x + (float)width * 0.5f;
    const float top = (float)y + 8.0f;
    const float bot = (float)(y + height) - 8.0f;

    // Tick ruler marks along vertical Z-Height track
    for (int i = 0; i <= 10; ++i)
    {
        float ty = top + (bot - top) * ((float)i / 10.0f);
        float len = (i % 5 == 0) ? 9.0f : 5.0f;
        g.setColour(subInk.withAlpha(0.55f));
        g.drawLine(cx + 5.0f, ty, cx + 5.0f + len, ty, 1.0f);
    }

    // Track groove
    g.setColour(fill);
    g.fillRoundedRectangle(cx - 3.0f, top, 6.0f, bot - top, 3.0f);
    g.setColour(accent.withAlpha(0.7f));
    g.fillRoundedRectangle(cx - 2.5f, sliderPos, 5.0f, bot - sliderPos, 2.5f);
    g.setColour(ink);
    g.drawRoundedRectangle(cx - 3.0f, top, 6.0f, bot - top, 3.0f, 1.3f);

    // Thumb handle
    auto thumb = juce::Rectangle<float>(cx - 12.0f, sliderPos - 5.5f, 24.0f, 11.0f);
    g.setColour(juce::Colour(pal.panelBg));
    g.fillRoundedRectangle(thumb, 2.5f);
    g.setColour(ink);
    g.drawRoundedRectangle(thumb, 2.5f, 1.6f);
    g.setColour(accent);
    g.drawLine(thumb.getX() + 4.0f, thumb.getCentreY(), thumb.getRight() - 4.0f, thumb.getCentreY(), 1.8f);
}

void SketchLookAndFeel::drawToggleButton(juce::Graphics& g, juce::ToggleButton& button,
                                         bool shouldDrawButtonAsHighlighted, bool)
{
    const auto ink    = juce::Colour(pal.inkPrimary);
    const auto accent = juce::Colour(pal.accent);
    const auto bg     = juce::Colour(pal.panelBg);
    const auto r      = button.getLocalBounds().toFloat().reduced(1.5f);
    const bool on     = button.getToggleState();

    // FREEZE uses pill/box button style; drawer checkboxes use check-box style
    const bool isFreeze = (button.getButtonText() == "FREEZE");
    if (isFreeze)
    {
        g.setColour(on ? accent : (shouldDrawButtonAsHighlighted ? bg.darker(0.06f) : bg));
        g.fillRoundedRectangle(r, 4.0f);
        g.setColour(ink);
        g.drawRoundedRectangle(r, 4.0f, on ? 2.0f : 1.5f);
        g.setColour(on ? juce::Colours::white : ink);
        g.setFont(makeSketchFont(13.0f, true));
        g.drawText(button.getButtonText(), r.toNearestInt(), juce::Justification::centred);
        return;
    }

    auto box = juce::Rectangle<float>(r.getX() + 2.0f, r.getCentreY() - 8.0f, 16.0f, 16.0f);
    g.setColour(on ? accent.withAlpha(0.25f) : bg);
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
    g.drawText(button.getButtonText(), (int)(box.getRight() + 7.0f), (int)r.getY(),
               (int)(r.getWidth() - 25.0f), (int)r.getHeight(), juce::Justification::centredLeft);
}

void SketchLookAndFeel::drawButtonBackground(juce::Graphics& g, juce::Button& button,
                                             const juce::Colour&, bool isHover, bool isDown)
{
    const auto ink    = juce::Colour(pal.inkPrimary);
    const auto accent = juce::Colour(pal.accent);
    const auto bg     = juce::Colour(pal.panelBg);
    const auto r      = button.getLocalBounds().toFloat().reduced(1.0f);

    bool active = button.getToggleState();
    auto fillCol = active ? accent.withAlpha(0.25f) : (isDown ? bg.darker(0.12f) : (isHover ? bg.darker(0.05f) : bg));
    g.setColour(fillCol);
    g.fillRoundedRectangle(r, 4.0f);
    g.setColour(active ? accent : ink);
    g.drawRoundedRectangle(r, 4.0f, active ? 1.8f : 1.4f);
}

void SketchLookAndFeel::drawComboBox(juce::Graphics& g, int width, int height, bool,
                                     int, int, int, int, juce::ComboBox&)
{
    const auto ink = juce::Colour(pal.inkPrimary);
    const auto bg  = juce::Colour(pal.panelBg);
    auto r = juce::Rectangle<float>(1.0f, 1.0f, (float)width - 2.0f, (float)height - 2.0f);

    g.setColour(bg);
    g.fillRoundedRectangle(r, 3.0f);
    g.setColour(ink);
    g.drawRoundedRectangle(r, 3.0f, 1.4f);

    // Small hand-drawn dropdown triangle
    float ax = (float)width - 14.0f;
    float ay = (float)height * 0.5f - 2.5f;
    juce::Path arrow;
    arrow.addTriangle(ax - 4.0f, ay, ax + 4.0f, ay, ax, ay + 5.5f);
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
// Stage3DCanvas — 3D Perspective Stage + Live Wall Reflection Animation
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
    // sx in [-1, 1], sy in [0 (front/mic), 1 (back wall)]
    float u = (std::clamp(sx, -1.0f, 1.0f) + 1.0f) * 0.5f;
    float v = std::clamp(sy, 0.0f, 1.0f);
    // Perspective depth curve so back wall feels genuinely distant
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
    float nx = 0.0f, ny = 0.45f;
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
    if (auto* py = processor.apvts.getParameter("posY")) py->setValueNotifyingHost(py->convertTo0to1(0.45f));
    if (auto* pz = processor.apvts.getParameter("posZ")) pz->setValueNotifyingHost(pz->convertTo0to1(0.30f));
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

    // Spawn new wave pulse on audio energy or gentle ambient heartbeat when idle
    ++idleFrameCounter;
    bool triggerAudio = (audioLvl > 0.14f && idleFrameCounter > 9);
    bool triggerIdle  = (idleFrameCounter > 38);

    if (triggerAudio || triggerIdle)
    {
        idleFrameCounter = 0;
        auto& w = waves[(size_t)waveWriteIdx];
        waveWriteIdx = (waveWriteIdx + 1) % kMaxWaves;
        w.active  = true;
        w.originX = actX;
        w.originY = actY;
        w.radius  = 0.03f;
        w.energy  = triggerAudio ? std::clamp(0.45f + audioLvl * 0.65f, 0.45f, 1.0f) : 0.45f;
        w.speed   = 0.014f + (1.0f - wallSpec.absorption) * 0.010f;
    }

    // Decay wall highlight flashes
    wallFlashL *= 0.88f;
    wallFlashR *= 0.88f;
    wallFlashB *= 0.88f;

    // Advance waves and detect wall impacts (left: -1, right: +1, back: +1)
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
    const float posZ     = processor.apvts.getRawParameterValue("posZ")->load();
    const bool  frozen   = processor.apvts.getRawParameterValue("freeze")->load() > 0.5f;
    const float actX     = processor.getUiActiveX();
    const float actY     = processor.getUiActiveY();
    const bool  isOpenAir = (wallIdx == Vortex::WallOpenAir);

    // 1. Back & Side 3D Walls (fade out gracefully for Open Air!)
    const float wallAlpha = isOpenAir ? 0.12f : 1.0f;

    juce::Path backWall;
    backWall.startNewSubPath(geom.tl);
    backWall.lineTo(geom.tr);
    backWall.lineTo(geom.br);
    backWall.lineTo(geom.bl);
    backWall.closeSubPath();

    juce::Path leftWall;
    leftWall.startNewSubPath(geom.flTop);
    leftWall.lineTo(geom.tl);
    leftWall.lineTo(geom.bl);
    leftWall.lineTo(geom.fl);
    leftWall.closeSubPath();

    juce::Path rightWall;
    rightWall.startNewSubPath(geom.tr);
    rightWall.lineTo(geom.frTop);
    rightWall.lineTo(geom.fr);
    rightWall.lineTo(geom.br);
    rightWall.closeSubPath();

    if (!isOpenAir)
    {
        g.setColour(shade.withAlpha(0.50f));
        g.fillPath(backWall);
        g.setColour(shade.withAlpha(0.28f));
        g.fillPath(leftWall);
        g.fillPath(rightWall);

        // Pencil shading hatch on back wall matching blueprint
        g.setColour(ink.withAlpha(0.06f));
        for (float hx = geom.tl.x + 6.0f; hx < geom.tr.x; hx += 8.0f)
            g.drawLine(hx, geom.tl.y + 4.0f, hx - 5.0f, geom.bl.y - 2.0f, 0.8f);
    }

    // Live wall reflection glow flashes when sound wavefront hits each wall!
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

    // Wall corner strokes
    g.setColour(ink.withAlpha(0.65f * wallAlpha));
    g.drawLine(geom.bl.x, geom.bl.y, geom.tl.x, geom.tl.y, 1.5f);
    g.drawLine(geom.br.x, geom.br.y, geom.tr.x, geom.tr.y, 1.5f);
    g.drawLine(geom.bl.x, geom.bl.y, geom.br.x, geom.br.y, 1.6f);

    // 2. 3D Perspective Stage Floor Grid
    juce::Path floorPoly;
    floorPoly.startNewSubPath(geom.fl);
    floorPoly.lineTo(geom.bl);
    floorPoly.lineTo(geom.br);
    floorPoly.lineTo(geom.fr);
    floorPoly.closeSubPath();

    g.setColour(juce::Colour(pal.panelBg).withAlpha(0.65f));
    g.fillPath(floorPoly);

    // Perspective vertical grid lines (X)
    constexpr int cols = 8;
    for (int c = 0; c <= cols; ++c)
    {
        float sx = -1.0f + 2.0f * ((float)c / (float)cols);
        auto p0 = stageToScreen(sx, 0.0f, geom);
        auto p1 = stageToScreen(sx, 1.0f, geom);
        g.setColour(c == 0 || c == cols ? ink.withAlpha(0.85f) : gridC.withAlpha(0.75f));
        g.drawLine(p0.x, p0.y, p1.x, p1.y, (c == 0 || c == cols) ? 2.0f : 1.0f);
    }

    // Perspective horizontal depth lines (Y)
    constexpr int rows = 6;
    for (int r = 0; r <= rows; ++r)
    {
        float sy = (float)r / (float)rows;
        auto p0 = stageToScreen(-1.0f, sy, geom);
        auto p1 = stageToScreen( 1.0f, sy, geom);
        g.setColour(r == 0 || r == rows ? ink.withAlpha(0.85f) : gridC.withAlpha(0.75f));
        g.drawLine(p0.x, p0.y, p1.x, p1.y, (r == 0 || r == rows) ? 2.0f : 1.0f);
    }

    // Front stage lip thickness (tactile hand-drawn stage edge)
    g.setColour(ink.withAlpha(0.65f));
    g.drawLine(geom.fl.x, geom.fl.y + 4.0f, geom.fr.x, geom.fr.y + 4.0f, 1.2f);
    g.drawLine(geom.fl.x, geom.fl.y, geom.fl.x, geom.fl.y + 4.0f, 1.4f);
    g.drawLine(geom.fr.x, geom.fr.y, geom.fr.x, geom.fr.y + 4.0f, 1.4f);

    // 3. Ghost Stage Seating Guides (Off / Orch / Band)
    const int guideMode = processor.uiGuideMode.load(std::memory_order_relaxed);
    if (guideMode > 0)
    {
        // Semicircle dashed seating arcs from mic
        auto micPt = stageToScreen(0.0f, 0.0f, geom);
        static const float arcRadii[3] = { 0.30f, 0.60f, 0.88f };
        g.setColour(subInk.withAlpha(0.45f));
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
            { "VLN 1", -0.62f, 0.32f }, { "VLN 2", -0.38f, 0.50f },
            { "VIOLA",  0.22f, 0.45f }, { "CELLO",  0.58f, 0.32f },
            { "BRASS",  0.00f, 0.65f }, { "PERC",   0.00f, 0.88f }
        };
        static const GuideLabel bandGuides[6] = {
            { "LEAD",     0.00f, 0.22f }, { "FLUTE/NAD", -0.45f, 0.38f },
            { "KEYS/PAD", 0.48f, 0.42f }, { "BASS",       0.32f, 0.66f },
            { "THAVIL",  -0.38f, 0.70f }, { "DRUMS/PERC", 0.00f, 0.86f }
        };

        const auto* list = (guideMode == 1) ? orchGuides : bandGuides;
        g.setFont(makeSketchFont(11.0f, true));
        g.setColour(subInk.withAlpha(0.70f));
        for (int i = 0; i < 6; ++i)
        {
            auto pt = stageToScreen(list[i].x, list[i].y, geom);
            g.drawText(list[i].text, (int)(pt.x - 40), (int)(pt.y - 8), 80, 16, juce::Justification::centred);
        }
        (void)micPt;
    }

    // 4. LIVE 3D WALL REFLECTION ANIMATION (Material-Specific Physics!)
    if (processor.uiAnimOn.load(std::memory_order_relaxed))
    {
        g.saveState();
        // Clip floor wavefronts cleanly inside stage frame (except Open Air which floats freely)
        if (!isOpenAir)
            g.reduceClipRegion(getLocalBounds().reduced(10, 4));

        for (const auto& w : waves)
        {
            if (!w.active) continue;

            float lifeFade = std::clamp(1.0f - (w.radius / 1.55f), 0.0f, 1.0f);
            float alpha = lifeFade * w.energy * 0.58f;

            // Draw expanding 3D perspective wavefront ellipse on stage floor
            juce::Path waveRing;
            constexpr int pts = 32;
            for (int k = 0; k <= pts; ++k)
            {
                float ang = Vortex::kTwoPi * ((float)k / (float)pts);
                float wx = w.originX + std::cos(ang) * w.radius;
                float wy = w.originY + std::sin(ang) * (w.radius * 0.65f);

                // For solid walls, clamp ring softly at walls; for Open Air, let it expand freely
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

            g.setColour(accent.withAlpha(alpha));
            g.strokePath(waveRing, juce::PathStrokeType(1.4f));

            // Material-accurate Wall Reflection Visualization when wave reaches walls!
            if (!isOpenAir)
            {
                float bounceIntensity = (1.0f - wallSpec.absorption) * w.energy;

                // Back wall impact & reflection
                float overBack = w.radius - (1.0f - w.originY);
                if (overBack > 0.0f && overBack < 0.85f)
                {
                    float bFade = (1.0f - overBack / 0.85f) * bounceIntensity;
                    auto hitPt = stageToScreen(w.originX, 1.0f, geom);

                    if (wallIdx == Vortex::WallVelvet)
                    {
                        // Velvet absorbs sound right at the wall (soft damp dot, no bounce back)
                        g.setColour(subInk.withAlpha(bFade * 0.9f));
                        g.fillEllipse(hitPt.x - 10.0f, hitPt.y - 3.0f, 20.0f, 6.0f);
                    }
                    else if (wallSpec.scatterStyle < 0.25f)
                    {
                        // Glass, Marble, Stone: crisp specular bounce rays reflecting back from wall!
                        float rayLen = overBack * 0.72f;
                        auto reflCenter = stageToScreen(w.originX, std::max(0.0f, 1.0f - rayLen), geom);
                        auto reflL      = stageToScreen(std::clamp(w.originX - rayLen * 0.45f, -1.0f, 1.0f), std::max(0.0f, 1.0f - rayLen * 0.85f), geom);
                        auto reflR      = stageToScreen(std::clamp(w.originX + rayLen * 0.45f, -1.0f, 1.0f), std::max(0.0f, 1.0f - rayLen * 0.85f), geom);

                        g.setColour(glow.withAlpha(bFade * 0.85f));
                        g.drawLine(hitPt.x, hitPt.y, reflCenter.x, reflCenter.y, 1.7f);
                        g.drawLine(hitPt.x, hitPt.y, reflL.x, reflL.y, 1.2f);
                        g.drawLine(hitPt.x, hitPt.y, reflR.x, reflR.y, 1.2f);
                        // Bright streak along back wall surface
                        g.drawLine(hitPt.x - overBack * 42.0f, hitPt.y, hitPt.x + overBack * 42.0f, hitPt.y, 2.4f);
                    }
                    else if (wallSpec.scatterStyle > 0.70f)
                    {
                        // Metal / Plate & Tile / Brick: fast multi-line dense shimmer bounce arcs!
                        for (int m = 0; m < 3; ++m)
                        {
                            float mr = std::max(0.04f, overBack - m * 0.08f);
                            float rx = mr * 75.0f;
                            float ry = mr * 26.0f;
                            g.setColour(glow.withAlpha(bFade * (0.72f - m * 0.18f)));
                            juce::Path p;
                            p.addCentredArc(hitPt.x, hitPt.y, rx, ry, 0.0f,
                                            juce::MathConstants<float>::halfPi,
                                            juce::MathConstants<float>::pi * 1.5f, true);
                            g.strokePath(p, juce::PathStrokeType(1.3f));
                        }
                    }
                    else
                    {
                        // Wood, Bamboo, Concrete: warm diffuse semi-circle ripple spreading from wall
                        float rx = overBack * 95.0f;
                        float ry = overBack * 34.0f;
                        g.setColour(accent.withAlpha(bFade * 0.65f));
                        juce::Path p;
                        p.addCentredArc(hitPt.x, hitPt.y, rx, ry, 0.0f,
                                        juce::MathConstants<float>::halfPi,
                                        juce::MathConstants<float>::pi * 1.5f, true);
                        g.strokePath(p, juce::PathStrokeType(1.8f));
                    }
                }

                // Left & Right Wall impact ripples
                float overL = w.radius - (w.originX + 1.0f);
                if (overL > 0.0f && overL < 0.75f && wallIdx != Vortex::WallVelvet)
                {
                    float lFade = (1.0f - overL / 0.75f) * bounceIntensity;
                    auto hitL = stageToScreen(-1.0f, w.originY, geom);
                    auto bounceIn = stageToScreen(std::min(1.0f, -1.0f + overL * 0.65f), w.originY, geom);
                    g.setColour(accent.withAlpha(lFade * 0.65f));
                    g.drawLine(hitL.x, hitL.y, bounceIn.x, bounceIn.y, wallSpec.scatterStyle < 0.25f ? 1.6f : 1.1f);
                    g.drawEllipse(hitL.x - 4.0f, hitL.y - overL * 28.0f, 8.0f + overL * 28.0f, overL * 56.0f, 1.2f);
                }

                float overR = w.radius - (1.0f - w.originX);
                if (overR > 0.0f && overR < 0.75f && wallIdx != Vortex::WallVelvet)
                {
                    float rFade = (1.0f - overR / 0.75f) * bounceIntensity;
                    auto hitR = stageToScreen(1.0f, w.originY, geom);
                    auto bounceIn = stageToScreen(std::max(-1.0f, 1.0f - overR * 0.65f), w.originY, geom);
                    g.setColour(accent.withAlpha(rFade * 0.65f));
                    g.drawLine(hitR.x, hitR.y, bounceIn.x, bounceIn.y, wallSpec.scatterStyle < 0.25f ? 1.6f : 1.1f);
                    g.drawEllipse(hitR.x - 4.0f - overR * 28.0f, hitR.y - overR * 28.0f, 8.0f + overR * 28.0f, overR * 56.0f, 1.2f);
                }
            }
        }
        g.restoreState();
    }

    // 5. Sound Source Dot + Z-Height Elevation Stem + Concentric Spread Arcs
    auto floorPt = stageToScreen(actX, actY, geom);
    float zLiftPx = posZ * 54.0f;
    auto dotPt = floorPt.translated(0.0f, -zLiftPx);

    // Floor shadow ellipse + dashed Z-Height vertical stem when elevated
    g.setColour(ink.withAlpha(0.22f));
    g.fillEllipse(floorPt.x - 9.0f, floorPt.y - 3.5f, 18.0f, 7.0f);
    if (zLiftPx > 2.0f)
    {
        g.setColour(ink.withAlpha(0.50f));
        g.drawLine(floorPt.x, floorPt.y, dotPt.x, dotPt.y, 1.2f);
    }

    // Concentric Spread Arcs flanking the sound source dot (matching blueprint!)
    const int numArcs = 3;
    const float spreadScale = 0.45f + spread * 1.15f;
    for (int a = 1; a <= numArcs; ++a)
    {
        float rx = (12.0f + (float)a * 11.0f) * spreadScale;
        float ry = (7.0f  + (float)a * 6.0f)  * spreadScale;
        float al = (0.68f - (float)a * 0.16f);

        g.setColour((frozen ? juce::Colours::deepskyblue : accent).withAlpha(al));
        juce::Path leftArc, rightArc;
        leftArc.addCentredArc(dotPt.x, dotPt.y, rx, ry, 0.0f, -2.25f, -0.89f, true);
        rightArc.addCentredArc(dotPt.x, dotPt.y, rx, ry, 0.0f,  0.89f,  2.25f, true);
        g.strokePath(leftArc,  juce::PathStrokeType(1.6f));
        g.strokePath(rightArc, juce::PathStrokeType(1.6f));
    }

    // Glowing Warm-Amber Sound Source Orb
    const float orbR = 9.5f + processor.getUiInputLevel() * 2.5f;
    juce::Colour orbCol = frozen ? juce::Colours::deepskyblue : accent;
    g.setColour(orbCol.withAlpha(0.28f));
    g.fillEllipse(dotPt.x - orbR * 1.7f, dotPt.y - orbR * 1.7f, orbR * 3.4f, orbR * 3.4f);

    juce::ColourGradient orbGrad(glow.brighter(0.35f), dotPt.x - 3.0f, dotPt.y - 3.0f,
                                 orbCol.darker(0.25f), dotPt.x + orbR, dotPt.y + orbR, true);
    g.setGradientFill(orbGrad);
    g.fillEllipse(dotPt.x - orbR, dotPt.y - orbR, orbR * 2.0f, orbR * 2.0f);
    g.setColour(ink);
    g.drawEllipse(dotPt.x - orbR, dotPt.y - orbR, orbR * 2.0f, orbR * 2.0f, 1.8f);

    // 6. Minimalist Sketch Microphone Icon at Front-Bottom Center
    auto mic = stageToScreen(0.0f, 0.0f, geom).translated(0.0f, 2.0f);
    g.setColour(juce::Colour(pal.panelBg));
    g.fillRoundedRectangle(mic.x - 5.5f, mic.y - 14.0f, 11.0f, 18.0f, 5.5f);
    g.setColour(ink);
    g.drawRoundedRectangle(mic.x - 5.5f, mic.y - 14.0f, 11.0f, 18.0f, 5.5f, 1.7f);
    g.drawLine(mic.x - 4.0f, mic.y - 8.0f, mic.x + 4.0f, mic.y - 8.0f, 1.0f);
    g.drawLine(mic.x - 4.0f, mic.y - 4.0f, mic.x + 4.0f, mic.y - 4.0f, 1.0f);

    juce::Path micCup;
    micCup.addCentredArc(mic.x, mic.y - 1.0f, 9.5f, 9.5f, 0.0f,
                         juce::MathConstants<float>::halfPi,
                         juce::MathConstants<float>::pi * 1.5f, true);
    g.strokePath(micCup, juce::PathStrokeType(1.6f));
    g.drawLine(mic.x, mic.y + 8.5f, mic.x, mic.y + 15.0f, 1.7f);
    g.drawLine(mic.x - 6.5f, mic.y + 15.0f, mic.x + 6.5f, mic.y + 15.0f, 1.8f);

    // Subtle Material Physics Status Tag in top-left corner of canvas
    juce::String matInfo = juce::String(wallSpec.name);
    if (isOpenAir) matInfo += "  (No Walls / Free Air)";
    else if (wallIdx == Vortex::WallVelvet) matInfo += "  (High Absorption)";
    else if (wallSpec.scatterStyle < 0.25f) matInfo += "  (Sharp Specular Bounce)";
    else if (wallSpec.scatterStyle > 0.70f) matInfo += "  (Dense Shimmer Bounce)";
    else matInfo += "  (Warm Diffuse Scatter)";

    g.setFont(makeSketchFont(10.5f, false));
    g.setColour(subInk.withAlpha(0.75f));
    g.drawText(matInfo, 18, 6, 260, 16, juce::Justification::centredLeft);
}

// ============================================================================
// VortexStageEditor
// ============================================================================

VortexStageEditor::VortexStageEditor(VortexStageProcessor& p)
    : AudioProcessorEditor(&p), processor(p)
{
    setSize(840, 630);
    setLookAndFeel(&sketchLnf);

    // 1. Header Controls
    for (int i = 0; i < Vortex::kNumPresets; ++i)
        presetBox.addItem(Vortex::getFactoryPresets()[(size_t)i].name, i + 1);
    presetBox.setSelectedId(processor.getCurrentProgram() + 1, juce::dontSendNotification);
    presetBox.onChange = [this]
    {
        int id = presetBox.getSelectedId();
        if (id >= 1 && id <= Vortex::kNumPresets)
            processor.loadFactoryPreset(id - 1);
    };
    addAndMakeVisible(presetBox);

    themeBtn.onClick = [this]
    {
        int next = (processor.uiThemeIndex.load() + 1) % Vortex::kNumThemes;
        processor.uiThemeIndex.store(next);
        applyTheme(next);
    };
    addAndMakeVisible(themeBtn);

    drawerBtn.setClickingTogglesState(true);
    drawerBtn.onClick = [this]
    {
        drawerOpen = drawerBtn.getToggleState();
        drawerBtn.setButtonText(drawerOpen ? "< STAGE VIEW" : "TONE / MOTION");
        updateDrawerVisibility();
        repaint();
    };
    addAndMakeVisible(drawerBtn);

    // 2. Main Stage Selectors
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
    zHeightLabel.setFont(makeSketchFont(11.0f, true));
    addAndMakeVisible(zHeightLabel);

    // 3. Bottom Fixed Strip (6 Knobs + FREEZE)
    configureKnob(depthSlider,   depthLabel,   "DEPTH",   "");
    configureKnob(widthSlider,   widthLabel,   "WIDTH",   "");
    configureKnob(spreadSlider,  spreadLabel,  "SPREAD",  "");
    configureKnob(airSlider,     airLabel,     "AIR",     "");
    configureKnob(duckingSlider, duckingLabel, "DUCKING", "");
    configureKnob(mixSlider,     mixLabel,     "MIX",     "");
    addAndMakeVisible(freezeBtn);

    // 4. Tone / Motion Drawer Controls
    configureKnob(proxSlider,        proxLabel,        "PROXIMITY",    "");
    configureKnob(lowCutSlider,      lowCutLabel,      "LOW CUT",      " Hz");
    configureKnob(transientSlider,   transientLabel,   "PUNCH SAVE",   "");
    configureKnob(crossBounceSlider, crossBounceLabel, "CROSS-BOUNCE", "");
    addAndMakeVisible(headShadowBtn);
    addAndMakeVisible(bassMonoBtn);

    configureKnob(preDelaySlider, preDelayLabel, "PRE-DELAY", " ms");
    configureKnob(tailModSlider,  tailModLabel,  "TAIL MOD",  "");
    configureKnob(shimmerSlider,  shimmerLabel,  "SHIMMER",   "");

    juce::StringArray syncNames { "Free (ms)", "1/64", "1/32", "1/16", "1/8", "1/8 Dot", "1/4" };
    for (int i = 0; i < syncNames.size(); ++i) syncBox.addItem(syncNames[i], i + 1);
    addAndMakeVisible(syncBox);
    syncLabel.setText("BPM SYNC", juce::dontSendNotification);
    syncLabel.setJustificationType(juce::Justification::centred);
    syncLabel.setFont(makeSketchFont(11.0f, true));
    addAndMakeVisible(syncLabel);

    motionModeBox.addItem("Off",   1);
    motionModeBox.addItem("Sway",  2);
    motionModeBox.addItem("Orbit", 3);
    addAndMakeVisible(motionModeBox);
    motionModeLabel.setText("3D MOTION", juce::dontSendNotification);
    motionModeLabel.setJustificationType(juce::Justification::centred);
    motionModeLabel.setFont(makeSketchFont(11.0f, true));
    addAndMakeVisible(motionModeLabel);

    configureKnob(motionSpeedSlider, motionSpeedLabel, "SPEED", " Hz");
    configureKnob(motionDepthSlider, motionDepthLabel, "M.DEPTH", "");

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
    themeSelectLabel.setFont(makeSketchFont(11.0f, true));
    addAndMakeVisible(themeSelectLabel);

    // 5. Bind APVTS Attachments
    auto& ap = processor.apvts;
    stageAtt       = std::make_unique<ComboAtt>(ap,  "stage",        stageBox);
    wallAtt        = std::make_unique<ComboAtt>(ap,  "wall",         wallBox);
    syncAtt        = std::make_unique<ComboAtt>(ap,  "preDelaySync", syncBox);
    motionModeAtt  = std::make_unique<ComboAtt>(ap,  "motionMode",   motionModeBox);

    zHeightAtt     = std::make_unique<SliderAtt>(ap, "posZ",         zHeightSlider);
    depthAtt       = std::make_unique<SliderAtt>(ap, "depth",        depthSlider);
    widthAtt       = std::make_unique<SliderAtt>(ap, "width",        widthSlider);
    spreadAtt      = std::make_unique<SliderAtt>(ap, "spread",       spreadSlider);
    airAtt         = std::make_unique<SliderAtt>(ap, "air",          airSlider);
    duckingAtt     = std::make_unique<SliderAtt>(ap, "ducking",      duckingSlider);
    mixAtt         = std::make_unique<SliderAtt>(ap, "mix",          mixSlider);

    proxAtt        = std::make_unique<SliderAtt>(ap, "proximity",    proxSlider);
    lowCutAtt      = std::make_unique<SliderAtt>(ap, "lowCut",       lowCutSlider);
    transientAtt   = std::make_unique<SliderAtt>(ap, "transient",    transientSlider);
    crossBounceAtt = std::make_unique<SliderAtt>(ap, "crossBounce",  crossBounceSlider);
    preDelayAtt    = std::make_unique<SliderAtt>(ap, "preDelay",     preDelaySlider);
    tailModAtt     = std::make_unique<SliderAtt>(ap, "tailMod",      tailModSlider);
    shimmerAtt     = std::make_unique<SliderAtt>(ap, "shimmer",      shimmerSlider);
    motionSpeedAtt = std::make_unique<SliderAtt>(ap, "motionSpeed",  motionSpeedSlider);
    motionDepthAtt = std::make_unique<SliderAtt>(ap, "motionDepth",  motionDepthSlider);

    freezeAtt      = std::make_unique<ButtonAtt>(ap, "freeze",       freezeBtn);
    headShadowAtt  = std::make_unique<ButtonAtt>(ap, "headShadow",   headShadowBtn);
    bassMonoAtt    = std::make_unique<ButtonAtt>(ap, "bassMono",     bassMonoBtn);

    applyTheme(processor.uiThemeIndex.load());
    updateDrawerVisibility();
    startTimerHz(30); // Smooth & super Low-CPU 30fps animation
}

VortexStageEditor::~VortexStageEditor()
{
    stopTimer();
    setLookAndFeel(nullptr);
}

void VortexStageEditor::configureKnob(juce::Slider& s, juce::Label& l, const juce::String& text, const juce::String& suffix)
{
    s.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    s.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
    if (suffix.isNotEmpty())
        s.setTextValueSuffix(suffix);
    else
        s.textFromValueFunction = [](double v) { return juce::String((int)std::round(v * 100.0)) + "%"; };
    addAndMakeVisible(s);

    l.setText(text, juce::dontSendNotification);
    l.setJustificationType(juce::Justification::centred);
    l.setFont(makeSketchFont(11.5f, true));
    addAndMakeVisible(l);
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

    themeBtn.setTooltip("Theme: " + juce::String(pal.name));
    themeSelectBox.setSelectedId(themeIdx + 1, juce::dontSendNotification);
    repaint();
}

void VortexStageEditor::updateDrawerVisibility()
{
    const bool showStage = !drawerOpen;
    stageBox.setVisible(showStage);
    wallBox.setVisible(showStage);
    guideBox.setVisible(showStage);
    if (stageCanvas) stageCanvas->setVisible(showStage);
    zHeightSlider.setVisible(showStage);
    zHeightLabel.setVisible(showStage);

    const bool showDrawer = drawerOpen;
    proxSlider.setVisible(showDrawer);        proxLabel.setVisible(showDrawer);
    lowCutSlider.setVisible(showDrawer);      lowCutLabel.setVisible(showDrawer);
    transientSlider.setVisible(showDrawer);   transientLabel.setVisible(showDrawer);
    crossBounceSlider.setVisible(showDrawer); crossBounceLabel.setVisible(showDrawer);
    headShadowBtn.setVisible(showDrawer);     bassMonoBtn.setVisible(showDrawer);

    preDelaySlider.setVisible(showDrawer);    preDelayLabel.setVisible(showDrawer);
    syncBox.setVisible(showDrawer);           syncLabel.setVisible(showDrawer);
    tailModSlider.setVisible(showDrawer);     tailModLabel.setVisible(showDrawer);
    shimmerSlider.setVisible(showDrawer);     shimmerLabel.setVisible(showDrawer);

    motionModeBox.setVisible(showDrawer);     motionModeLabel.setVisible(showDrawer);
    motionSpeedSlider.setVisible(showDrawer); motionSpeedLabel.setVisible(showDrawer);
    motionDepthSlider.setVisible(showDrawer); motionDepthLabel.setVisible(showDrawer);
    animToggleBtn.setVisible(showDrawer);
    themeSelectBox.setVisible(showDrawer);    themeSelectLabel.setVisible(showDrawer);
}

void VortexStageEditor::timerCallback()
{
    int curTheme = processor.uiThemeIndex.load(std::memory_order_relaxed);
    if (curTheme != lastThemeIdx)
        applyTheme(curTheme);

    if (!drawerOpen && stageCanvas)
    {
        stageCanvas->tickAnimation();
        stageCanvas->repaint();
    }
}

void VortexStageEditor::paint(juce::Graphics& g)
{
    const auto& pal = sketchLnf.getPalette();
    const auto paper  = juce::Colour(pal.paperBg);
    const auto panel  = juce::Colour(pal.panelBg);
    const auto ink    = juce::Colour(pal.inkPrimary);
    const auto subInk = juce::Colour(pal.inkSecondary);
    const auto accent = juce::Colour(pal.accent);

    // Paper background + subtle drafting guide ticks
    g.fillAll(paper);

    // Subtle paper grain horizontal lines
    g.setColour(ink.withAlpha(0.025f));
    for (int y = 0; y < getHeight(); y += 6)
        g.drawHorizontalLine(y, 0.0f, (float)getWidth());

    // Outer frame (exact blueprint aesthetic)
    auto outer = getLocalBounds().toFloat().reduced(12.0f);
    drawSketchRect(g, outer, ink, 1.9f);

    // 3 Horizontal Sections: Top Header (68px), Center Stage/Drawer, Bottom Strip (118px)
    auto headerRect = juce::Rectangle<float>(outer.getX(), outer.getY(), outer.getWidth(), 68.0f);
    auto bottomRect = juce::Rectangle<float>(outer.getX(), outer.getBottom() - 120.0f, outer.getWidth(), 120.0f);
    auto centerRect = juce::Rectangle<float>(outer.getX(), headerRect.getBottom() + 6.0f,
                                             outer.getWidth(), bottomRect.getY() - headerRect.getBottom() - 12.0f);

    g.setColour(panel.withAlpha(0.75f));
    g.fillRect(headerRect);
    g.fillRect(centerRect);
    g.fillRect(bottomRect);

    drawSketchRect(g, headerRect, ink, 1.5f);
    drawSketchRect(g, centerRect, ink, 1.5f);
    drawSketchRect(g, bottomRect, ink, 1.5f);

    // TOP-LEFT: Hand-drawn Square Box Logo [N6] + Large VORTEX STAGE + small v1.0.0
    auto logoBox = juce::Rectangle<float>(headerRect.getX() + 14.0f, headerRect.getY() + 11.0f, 46.0f, 46.0f);
    g.setColour(paper);
    g.fillRect(logoBox);
    drawSketchRect(g, logoBox, ink, 2.4f);
    g.setColour(ink);
    g.setFont(makeSketchFont(24.0f, true));
    g.drawText("N6", logoBox.toNearestInt(), juce::Justification::centred);

    auto titleFont = makeSketchFont(28.0f, true);
    g.setFont(titleFont);
    g.setColour(ink);
    const float titleX = logoBox.getRight() + 14.0f;
    g.drawText("VORTEX STAGE", (int)titleX, (int)(headerRect.getY() + 16.0f),
               230, 36, juce::Justification::centredLeft);

    juce::GlyphArrangement ga;
    ga.addLineOfText(titleFont, "VORTEX STAGE", 0.0f, 0.0f);
    const float titleW = ga.getBoundingBox(0, -1, true).getWidth();

    g.setFont(makeSketchFont(12.5f, true));
    g.setColour(subInk);
    g.drawText("v" VORTEX_VERSION_STR, (int)(titleX + titleW + 8.0f), (int)(headerRect.getY() + 31.0f),
               60, 18, juce::Justification::centredLeft);

    // If Tone / Motion Drawer is open, draw 3 neat hand-sketched cards
    if (drawerOpen)
    {
        auto inner = centerRect.reduced(14.0f, 14.0f);
        float cardW = (inner.getWidth() - 24.0f) / 3.0f;
        const char* titles[3] = { "TONE & CLARITY", "TAIL & SPACE", "3D MOTION & DISPLAY" };
        for (int i = 0; i < 3; ++i)
        {
            auto card = juce::Rectangle<float>(inner.getX() + i * (cardW + 12.0f), inner.getY(), cardW, inner.getHeight());
            g.setColour(paper.withAlpha(0.55f));
            g.fillRoundedRectangle(card, 5.0f);
            g.setColour(ink.withAlpha(0.70f));
            g.drawRoundedRectangle(card, 5.0f, 1.4f);

            g.setColour(accent);
            g.drawHorizontalLine((int)(card.getY() + 30.0f), card.getX() + 12.0f, card.getRight() - 12.0f);
            g.setColour(ink);
            g.setFont(makeSketchFont(13.0f, true));
            g.drawText(titles[i], (int)card.getX(), (int)(card.getY() + 7.0f), (int)card.getWidth(), 20, juce::Justification::centred);
        }
    }
}

void VortexStageEditor::resized()
{
    auto outer = getLocalBounds().reduced(12);
    auto header = outer.removeFromTop(68);
    outer.removeFromTop(6);
    auto bottom = outer.removeFromBottom(120);
    outer.removeFromBottom(6);
    auto center = outer;

    // Header Controls (right half)
    drawerBtn.setBounds(header.getRight() - 126, header.getY() + 18, 112, 32);
    themeBtn.setBounds(drawerBtn.getX() - 78, header.getY() + 18, 68, 32);
    presetBox.setBounds(themeBtn.getX() - 210, header.getY() + 18, 198, 32);

    // Center Main View Layout
    auto stageTopBar = center.reduced(14, 10).removeFromTop(30);
    int selW = (stageTopBar.getWidth() - 24) / 3;
    stageBox.setBounds(stageTopBar.removeFromLeft(selW));
    stageTopBar.removeFromLeft(12);
    wallBox.setBounds(stageTopBar.removeFromLeft(selW));
    stageTopBar.removeFromLeft(12);
    guideBox.setBounds(stageTopBar);

    auto stageBody = center.reduced(10, 8);
    stageBody.removeFromTop(38);
    auto zCol = stageBody.removeFromRight(84);
    zHeightLabel.setBounds(zCol.removeFromTop(22));
    zHeightSlider.setBounds(zCol.reduced(18, 12));
    if (stageCanvas)
        stageCanvas->setBounds(stageBody);

    // Bottom Fixed Strip: 6 Knobs + FREEZE button
    auto botInner = bottom.reduced(18, 10);
    auto freezeArea = botInner.removeFromRight(94);
    freezeBtn.setBounds(freezeArea.withSizeKeepingCentre(88, 36));

    juce::Slider* mainKnobs[6] = { &depthSlider, &widthSlider, &spreadSlider, &airSlider, &duckingSlider, &mixSlider };
    juce::Label*  mainLabs[6]  = { &depthLabel,  &widthLabel,  &spreadLabel,  &airLabel,  &duckingLabel,  &mixLabel };
    int slotW = botInner.getWidth() / 6;
    for (int i = 0; i < 6; ++i)
    {
        auto slot = botInner.removeFromLeft(slotW);
        mainLabs[i]->setBounds(slot.removeFromBottom(20));
        mainKnobs[i]->setBounds(slot.reduced(8, 2));
    }

    // Tone / Motion Drawer Layout (3 Cards inside center)
    auto dInner = center.reduced(14, 14);
    int cardW = (dInner.getWidth() - 24) / 3;

    auto placeKnobCell = [](juce::Rectangle<int> cell, juce::Slider& s, juce::Label& l)
    {
        l.setBounds(cell.removeFromBottom(18));
        s.setBounds(cell.reduced(8, 2));
    };

    // Card 1: Tone & Clarity
    auto c1 = juce::Rectangle<int>(dInner.getX(), dInner.getY() + 36, cardW, dInner.getHeight() - 40).reduced(10, 6);
    auto c1Row1 = c1.removeFromTop(104);
    placeKnobCell(c1Row1.removeFromLeft(c1Row1.getWidth() / 2), proxSlider, proxLabel);
    placeKnobCell(c1Row1, lowCutSlider, lowCutLabel);
    auto c1Row2 = c1.removeFromTop(104);
    placeKnobCell(c1Row2.removeFromLeft(c1Row2.getWidth() / 2), transientSlider, transientLabel);
    placeKnobCell(c1Row2, crossBounceSlider, crossBounceLabel);
    c1.removeFromTop(8);
    headShadowBtn.setBounds(c1.removeFromTop(28).reduced(6, 0));
    bassMonoBtn.setBounds(c1.removeFromTop(28).reduced(6, 0));

    // Card 2: Tail & Space
    auto c2 = juce::Rectangle<int>(dInner.getX() + cardW + 12, dInner.getY() + 36, cardW, dInner.getHeight() - 40).reduced(10, 6);
    auto c2Row1 = c2.removeFromTop(104);
    placeKnobCell(c2Row1.removeFromLeft(c2Row1.getWidth() / 2), preDelaySlider, preDelayLabel);
    auto syncCell = c2Row1.reduced(6, 16);
    syncLabel.setBounds(syncCell.removeFromTop(20));
    syncBox.setBounds(syncCell.removeFromTop(30));

    auto c2Row2 = c2.removeFromTop(108);
    placeKnobCell(c2Row2.removeFromLeft(c2Row2.getWidth() / 2), tailModSlider, tailModLabel);
    placeKnobCell(c2Row2, shimmerSlider, shimmerLabel);

    // Card 3: 3D Motion & Display
    auto c3 = juce::Rectangle<int>(dInner.getX() + (cardW + 12) * 2, dInner.getY() + 36, cardW, dInner.getHeight() - 40).reduced(10, 6);
    auto mModeRow = c3.removeFromTop(54).reduced(6, 0);
    motionModeLabel.setBounds(mModeRow.removeFromTop(18));
    motionModeBox.setBounds(mModeRow.removeFromTop(30));

    auto c3Row2 = c3.removeFromTop(106);
    placeKnobCell(c3Row2.removeFromLeft(c3Row2.getWidth() / 2), motionSpeedSlider, motionSpeedLabel);
    placeKnobCell(c3Row2, motionDepthSlider, motionDepthLabel);

    c3.removeFromTop(6);
    animToggleBtn.setBounds(c3.removeFromTop(28).reduced(6, 0));
    c3.removeFromTop(8);
    auto thRow = c3.removeFromTop(52).reduced(6, 0);
    themeSelectLabel.setBounds(thRow.removeFromTop(18));
    themeSelectBox.setBounds(thRow.removeFromTop(30));
}
