#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"
#include "VortexThemes.h"
#include <array>

#define VORTEX_STR_IMPL(x) #x
#define VORTEX_STR(x) VORTEX_STR_IMPL(x)
#ifdef VORTEX_VER_RAW
    #define VORTEX_VERSION_STR VORTEX_STR(VORTEX_VER_RAW)
#else
    #define VORTEX_VERSION_STR "1.0.0"
#endif

// Hand-drawn Paper-Sketch LookAndFeel with Glowing Amber Rings
class SketchLookAndFeel : public juce::LookAndFeel_V4
{
public:
    void setPalette(const Vortex::ThemePalette& p) { pal = p; }
    const Vortex::ThemePalette& getPalette() const { return pal; }

    void drawRotarySlider(juce::Graphics& g, int x, int y, int width, int height,
                          float sliderPos, float rotaryStartAngle, float rotaryEndAngle,
                          juce::Slider& slider) override;

    void drawLinearSlider(juce::Graphics& g, int x, int y, int width, int height,
                          float sliderPos, float minSliderPos, float maxSliderPos,
                          juce::Slider::SliderStyle style, juce::Slider& slider) override;

    void drawToggleButton(juce::Graphics& g, juce::ToggleButton& button,
                          bool shouldDrawButtonAsHighlighted, bool shouldDrawButtonAsDown) override;

    void drawButtonBackground(juce::Graphics& g, juce::Button& button,
                              const juce::Colour& backgroundColour,
                              bool shouldDrawButtonAsHighlighted, bool shouldDrawButtonAsDown) override;

    void drawComboBox(juce::Graphics& g, int width, int height, bool isButtonDown,
                      int buttonX, int buttonY, int buttonW, int buttonH,
                      juce::ComboBox& box) override;

    void drawPopupMenuBackground(juce::Graphics& g, int width, int height) override;

private:
    Vortex::ThemePalette pal = Vortex::getThemes()[0];
};

// Custom Sun/Moon Theme Switcher Icon Button (Left-click cycles, Right-click opens 10-theme menu)
class ThemeIconButton : public juce::Component,
                        public juce::SettableTooltipClient
{
public:
    explicit ThemeIconButton(SketchLookAndFeel& lnf) : sketchLnf(lnf)
    {
        setRepaintsOnMouseActivity(true);
    }

    std::function<void()> onLeftClick;
    std::function<void()> onRightClick;

    void paint(juce::Graphics& g) override;
    void mouseUp(const juce::MouseEvent& e) override;

private:
    SketchLookAndFeel& sketchLnf;
};

// Custom Pill Toggle Switch ("TONE / MOTION")
class PillToggleButton : public juce::Component
{
public:
    explicit PillToggleButton(SketchLookAndFeel& lnf) : sketchLnf(lnf)
    {
        setRepaintsOnMouseActivity(true);
    }

    bool isActive() const { return active; }
    void setActive(bool shouldBeActive) { active = shouldBeActive; repaint(); }
    std::function<void(bool)> onToggle;

    void paint(juce::Graphics& g) override;
    void mouseUp(const juce::MouseEvent& e) override;

private:
    SketchLookAndFeel& sketchLnf;
    bool active = false;
};

// Interactive 3D Perspective Stage Canvas + Material-Accurate Wall Reflection Animation
class Stage3DCanvas : public juce::Component
{
public:
    Stage3DCanvas(VortexStageProcessor& proc, SketchLookAndFeel& lnf);

    void paint(juce::Graphics& g) override;
    void mouseDown(const juce::MouseEvent& e) override;
    void mouseDrag(const juce::MouseEvent& e) override;
    void mouseDoubleClick(const juce::MouseEvent& e) override;
    void mouseWheelMove(const juce::MouseEvent& e, const juce::MouseWheelDetails& wheel) override;

    void tickAnimation();

private:
    struct WavePulse
    {
        bool active = false;
        float originX = 0.0f;
        float originY = 0.42f;
        float radius  = 0.0f;
        float energy  = 0.6f;
        float speed   = 0.018f;
    };

    struct StageGeom
    {
        juce::Point<float> fl, fr, bl, br;
        juce::Point<float> tl, tr;
        juce::Point<float> flTop, frTop;
    };

    StageGeom computeGeometry() const;
    juce::Point<float> stageToScreen(float sx, float sy, const StageGeom& g) const;
    void screenToStage(juce::Point<float> pt, float& outX, float& outY) const;
    void setPositionFromMouse(juce::Point<float> pt);

    VortexStageProcessor& processor;
    SketchLookAndFeel& sketchLnf;

    static constexpr int kMaxWaves = 6;
    std::array<WavePulse, kMaxWaves> waves {};
    int waveWriteIdx = 0;
    int idleFrameCounter = 0;
    float wallFlashL = 0.0f, wallFlashR = 0.0f, wallFlashB = 0.0f;
};

// Live Hand-Sketched EQ Frequency Response Graph (Tone Shape)
class ToneShapeGraph : public juce::Component
{
public:
    ToneShapeGraph(VortexStageProcessor& proc, SketchLookAndFeel& lnf)
        : processor(proc), sketchLnf(lnf) {}

    void paint(juce::Graphics& g) override;

private:
    VortexStageProcessor& processor;
    SketchLookAndFeel& sketchLnf;
};

// Live 3D Motion Path Visualizer (Orbit / Spin / Random trajectories + floating orb)
class MotionPathCanvas : public juce::Component
{
public:
    MotionPathCanvas(VortexStageProcessor& proc, SketchLookAndFeel& lnf)
        : processor(proc), sketchLnf(lnf) {}

    void paint(juce::Graphics& g) override;
    void mouseDown(const juce::MouseEvent& e) override;
    void mouseDrag(const juce::MouseEvent& e) override;

    void tickPreviewPhase(float dtSec);

private:
    struct MiniGeom
    {
        juce::Point<float> fl, fr, bl, br, tl, tr;
    };

    MiniGeom computeGeometry() const;
    juce::Point<float> mapStage(float sx, float sy, const MiniGeom& g) const;
    void updateAnchorFromMouse(juce::Point<float> pt);

    VortexStageProcessor& processor;
    SketchLookAndFeel& sketchLnf;
    float uiPreviewPhase = 0.0f;
};

// Small Animated "wander" Waveform Icon under Z-Height on Motion Page
class WanderWaveIcon : public juce::Component
{
public:
    WanderWaveIcon(VortexStageProcessor& proc, SketchLookAndFeel& lnf)
        : processor(proc), sketchLnf(lnf) {}

    void paint(juce::Graphics& g) override;
    void tick(float dtSec);

private:
    VortexStageProcessor& processor;
    SketchLookAndFeel& sketchLnf;
    float phase = 0.0f;
};

// Main Plugin Editor (3 Views: Stage Main, Tone & Motion Page, Space & FX Sub-Page)
class VortexStageEditor : public juce::AudioProcessorEditor,
                          private juce::Timer
{
public:
    explicit VortexStageEditor(VortexStageProcessor&);
    ~VortexStageEditor() override;

    void paint(juce::Graphics&) override;
    void resized() override;
    void parentHierarchyChanged() override;

private:
    enum ActivePage { PageStage = 0, PageToneMotion = 1, PageSpaceFx = 2 };

    void timerCallback() override;
    void applyTheme(int themeIdx);
    void rebuildBackgroundCache();
    void setActivePage(ActivePage page);
    void updateMotionTypeButtons();
    void showThemePopupMenu();
    void configureKnob(juce::Slider& s, juce::Label& l, const juce::String& text,
                       const juce::String& suffix = "", bool hzFormat = false);

    VortexStageProcessor& processor;
    SketchLookAndFeel sketchLnf;
    ActivePage currentPage = PageStage;
    int lastThemeIdx = -1;
    bool uiReady = false;
    juce::Image cachedBg;

    // Header Controls
    juce::ComboBox presetBox;
    std::unique_ptr<ThemeIconButton>  themeIconBtn;
    std::unique_ptr<PillToggleButton> toneMotionToggle;

    // Page 0: Main 3D Stage Controls
    juce::ComboBox stageBox;
    juce::ComboBox wallBox;
    juce::ComboBox guideBox;
    std::unique_ptr<Stage3DCanvas> stageCanvas;
    juce::Slider zHeightSlider;
    juce::Label  zHeightLabel;

    // Bottom Fixed Controls (Always visible: 6 Knobs + FREEZE)
    juce::Slider depthSlider, widthSlider, spreadSlider, airSlider, duckingSlider, mixSlider;
    juce::Label  depthLabel,  widthLabel,  spreadLabel,  airLabel,  duckingLabel,  mixLabel;
    juce::ToggleButton freezeBtn { "FREEZE" };

    // Page 1: Tone & Motion Control Page (Exact match to reference photo!)
    juce::TextButton subTabToneBtn  { "TONE & MOTION" };
    juce::TextButton subTabSpaceBtn { "SPACE & FX" };

    juce::Label toneShapeTitle, eqFilterSubtitle;
    std::unique_ptr<ToneShapeGraph> toneShapeGraph;
    juce::Slider lowCutSlider, highCutSlider, dampingSlider, brightnessSlider;
    juce::Label  lowCutLabel,  highCutLabel,  dampingLabel,  brightnessLabel;

    juce::Label motionTypeLabel, motionSectionLabel;
    juce::TextButton mOffBtn    { "OFF" };
    juce::TextButton mOrbitBtn  { "ORBIT" };
    juce::TextButton mSpinBtn   { "SPIN" };
    juce::TextButton mRandomBtn { "RANDOM" };

    std::unique_ptr<MotionPathCanvas> motionPathCanvas;
    juce::Slider motionRateSlider, motionRadiusSlider, motionChaosSlider, motionPhaseSlider;
    juce::Label  motionRateLabel,  motionRadiusLabel,  motionChaosLabel,  motionPhaseLabel;
    std::unique_ptr<WanderWaveIcon> wanderIcon;

    // Page 2: Space & Pro FX Sub-Page (All Industry-Best Extra Suggestions)
    juce::Slider proxSlider, transientSlider, crossBounceSlider;
    juce::Label  proxLabel,  transientLabel,  crossBounceLabel;
    juce::ToggleButton headShadowBtn { "HEAD SHADOW (Binaural ITD)" };
    juce::ToggleButton bassMonoBtn   { "BASS MONO (<120Hz Safe)" };

    juce::Slider preDelaySlider, tailModSlider, shimmerSlider;
    juce::Label  preDelayLabel,  tailModLabel,  shimmerLabel;
    juce::ComboBox syncBox;
    juce::Label    syncLabel;

    juce::ToggleButton animToggleBtn { "3D WALL & MOTION ANIMATION" };
    juce::ComboBox themeSelectBox;
    juce::Label    themeSelectLabel;
    juce::TextButton resetStageBtn { "RESET STAGE CENTER" };

    // APVTS Attachments
    using SliderAtt = juce::AudioProcessorValueTreeState::SliderAttachment;
    using ButtonAtt = juce::AudioProcessorValueTreeState::ButtonAttachment;
    using ComboAtt  = juce::AudioProcessorValueTreeState::ComboBoxAttachment;

    std::unique_ptr<ComboAtt>  stageAtt, wallAtt, syncAtt;
    std::unique_ptr<SliderAtt> zHeightAtt, depthAtt, widthAtt, spreadAtt, airAtt, duckingAtt, mixAtt;
    std::unique_ptr<SliderAtt> lowCutAtt, highCutAtt, dampingAtt, brightnessAtt;
    std::unique_ptr<SliderAtt> motionRateAtt, motionRadiusAtt, motionChaosAtt, motionPhaseAtt;
    std::unique_ptr<SliderAtt> proxAtt, transientAtt, crossBounceAtt;
    std::unique_ptr<SliderAtt> preDelayAtt, tailModAtt, shimmerAtt;
    std::unique_ptr<ButtonAtt> freezeAtt, headShadowAtt, bassMonoAtt;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(VortexStageEditor)
};
