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
    #define VORTEX_VERSION_STR "1.0.1"
#endif

// Slider supporting live Grid Snap ON / FREE toggle
class GridSnapSlider : public juce::Slider
{
public:
    void setGridSnapConfig(std::atomic<bool>* flagPtr, double stepSize)
    {
        snapFlag = flagPtr;
        step = stepSize;
    }

    double snapValue(double attemptedValue, juce::Slider::DragMode) override
    {
        if (snapFlag != nullptr && snapFlag->load(std::memory_order_relaxed) && step > 0.0)
        {
            double snapped = std::round(attemptedValue / step) * step;
            return juce::jlimit(getMinimum(), getMaximum(), snapped);
        }
        return attemptedValue;
    }

private:
    std::atomic<bool>* snapFlag = nullptr;
    double step = 0.25;
};

// Hand-drawn Paper-Sketch LookAndFeel with High-Contrast Text & Glowing Amber Accents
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

// Sun/Moon Theme Switcher Icon Button (Left-click cycles, Right-click opens 10-theme menu)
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

// Hand-drawn Pill Toggle Switch ("TONE / MOTION")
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

// Interactive 3D Stage Canvas:
// - 10 Wall Colors & Hand-Drawn Textures
// - Crisp Perspective Grid + Bold '0' Center Axis + Grid Snap Visual Dots
// - 6 Physical Hall Mic Position Dots (Live ON/OFF visual!)
// - 6-Knob Live Visual Effects (DECAY, WIDTH, SPREAD, TONE, DUCKING, MIX + FREEZE)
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
        float originY = 0.0f;
        float radius  = 0.0f;
        float maxRadius = 1.45f;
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
    void drawWallMaterialTexture(juce::Graphics& g, const StageGeom& geom, int wallIdx,
                                 const juce::Path& backWall, const juce::Path& leftWall, const juce::Path& rightWall);

    VortexStageProcessor& processor;
    SketchLookAndFeel& sketchLnf;

    static constexpr int kMaxWaves = 8;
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

// Live 3D Motion Path Visualizer (Synced to DSP Motion Phase)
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
    float lastDspPhase = -1.0f;
};

// Animated "wander" Waveform Icon on Motion Page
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

// Scaled Inner Root View (780x520 logical design scaled cleanly to 75%/100%/125%/150%)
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
    static constexpr int kBaseW = 780;
    static constexpr int kBaseH = 520;

    enum ActivePage { PageStage = 0, PageToneMotion = 1, PageSpaceFx = 2 };

    struct RootCanvas : public juce::Component
    {
        explicit RootCanvas(VortexStageEditor& ed) : owner(ed) { setOpaque(true); }
        void paint(juce::Graphics& g) override { owner.paintRoot(g); }
        VortexStageEditor& owner;
    };

    void paintRoot(juce::Graphics& g);
    void layoutRoot();
    void timerCallback() override;
    void applyTheme(int themeIdx);
    void applyWindowScale(int scaleIdx);
    void rebuildBackgroundCache();
    void setActivePage(ActivePage page);
    void updateMotionTypeButtons();
    void updatePresetButtonText();
    void updateGridSnapState();
    void showCategorizedPresetMenu();
    void showThemePopupMenu();
    void configureKnob(juce::Slider& s, juce::Label& l, const juce::String& text,
                       const juce::String& suffix = "", bool hzFormat = false);
    void configureMicStrip(int idx, juce::ToggleButton& btn, juce::Slider& fader,
                           juce::Label& lbl, const juce::String& name, double defaultVal);

    VortexStageProcessor& processor;
    SketchLookAndFeel sketchLnf;
    RootCanvas root;
    ActivePage currentPage = PageStage;
    int lastThemeIdx = -1;
    int lastScaleIdx = -1;
    bool uiReady = false;
    juce::Image cachedBg;

    // Header Controls
    juce::TextButton presetPrevBtn { "<" };
    juce::TextButton presetMenuBtn { "Strings - Scoring Stage" };
    juce::TextButton presetNextBtn { ">" };
    std::unique_ptr<ThemeIconButton>  themeIconBtn;
    std::unique_ptr<PillToggleButton> toneMotionToggle;

    // Page 0 Left Box: Compact 3D Stage Positioner + X/Y/Z Faders + Grid Snap
    juce::ComboBox stageBox;
    juce::ComboBox wallBox;
    juce::TextButton gridSnapBtn { "GRID: FREE" };
    std::unique_ptr<Stage3DCanvas> stageCanvas;

    GridSnapSlider yDepthSlider;
    juce::Label  yDepthLabel;
    juce::Slider zHeightSlider;
    juce::Label  zHeightLabel;
    GridSnapSlider xPanSlider;
    juce::Label  xPanLabel;

    // Page 0 Right Box: 6 Virtual Stage Mics (ON/OFF + Vertical Faders)
    juce::Label stageMicsTitle;
    std::array<juce::ToggleButton, 6> micOnBtns;
    std::array<juce::Slider, 6>       micFaders;
    std::array<juce::Label, 6>        micLabels;

    // Bottom Fixed Strip (6 Knobs + FREEZE)
    juce::Slider decaySlider, widthSlider, spreadSlider, toneSlider, duckingSlider, mixSlider;
    juce::Label  decayLabel,  widthLabel,  spreadLabel,  toneLabel,  duckingLabel,  mixLabel;
    juce::ToggleButton freezeBtn { "FREEZE" };

    // Page 1: Tone & Motion Control Page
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

    // Page 2: Space & Pro FX Sub-Page
    juce::Slider proxSlider, transientSlider, crossBounceSlider;
    juce::Label  proxLabel,  transientLabel,  crossBounceLabel;
    juce::ToggleButton headShadowBtn { "HEAD SHADOW (ITD)" };
    juce::ToggleButton bassMonoBtn   { "BASS MONO (<150Hz)" };

    juce::Slider preDelaySlider, tailModSlider, shimmerSlider;
    juce::Label  preDelayLabel,  tailModLabel,  shimmerLabel;
    juce::ComboBox syncBox;
    juce::Label    syncLabel;

    juce::ComboBox themeSelectBox;
    juce::Label    themeSelectLabel;
    juce::ComboBox scaleSelectBox;
    juce::Label    scaleSelectLabel;
    juce::ComboBox guideSelectBox;
    juce::Label    guideSelectLabel;
    juce::ToggleButton animToggleBtn { "3D WALL ANIMATION" };
    juce::TextButton resetStageBtn { "RESET STAGE (0, 0, 0)" };

    // APVTS Attachments
    using SliderAtt = juce::AudioProcessorValueTreeState::SliderAttachment;
    using ButtonAtt = juce::AudioProcessorValueTreeState::ButtonAttachment;
    using ComboAtt  = juce::AudioProcessorValueTreeState::ComboBoxAttachment;

    std::unique_ptr<ComboAtt>  stageAtt, wallAtt, syncAtt;
    std::unique_ptr<SliderAtt> xPanAtt, yDepthAtt, zHeightAtt;
    std::array<std::unique_ptr<SliderAtt>, 6> micFaderAtts;
    std::array<std::unique_ptr<ButtonAtt>, 6> micOnAtts;

    std::unique_ptr<SliderAtt> decayAtt, widthAtt, spreadAtt, toneAtt, duckingAtt, mixAtt;
    std::unique_ptr<SliderAtt> lowCutAtt, highCutAtt, dampingAtt, brightnessAtt;
    std::unique_ptr<SliderAtt> motionRateAtt, motionRadiusAtt, motionChaosAtt, motionPhaseAtt;
    std::unique_ptr<SliderAtt> proxAtt, transientAtt, crossBounceAtt;
    std::unique_ptr<SliderAtt> preDelayAtt, tailModAtt, shimmerAtt;
    std::unique_ptr<ButtonAtt> freezeAtt, headShadowAtt, bassMonoAtt;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(VortexStageEditor)
};
