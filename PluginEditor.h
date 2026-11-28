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

// Hand-drawn Paper-Sketch LookAndFeel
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

// Interactive 3D Perspective Stage Canvas with Material-Accurate Wall Reflection Animation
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
        float originX = 0.0f;   // -1..1
        float originY = 0.45f;  // 0..1
        float radius  = 0.0f;   // 0..1.6
        float energy  = 0.6f;
        float speed   = 0.018f;
    };

    struct StageGeom
    {
        juce::Point<float> fl, fr, bl, br; // floor corners (front-left, front-right, back-left, back-right)
        juce::Point<float> tl, tr;         // back wall top-left, top-right
        juce::Point<float> flTop, frTop;   // side wall front-top corners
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

class VortexStageEditor : public juce::AudioProcessorEditor,
                          private juce::Timer
{
public:
    explicit VortexStageEditor(VortexStageProcessor&);
    ~VortexStageEditor() override;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    void timerCallback() override;
    void applyTheme(int themeIdx);
    void updateDrawerVisibility();
    void configureKnob(juce::Slider& s, juce::Label& l, const juce::String& text, const juce::String& suffix = "");

    VortexStageProcessor& processor;
    SketchLookAndFeel sketchLnf;
    bool drawerOpen = false;
    int lastThemeIdx = -1;

    // Header Controls
    juce::ComboBox presetBox;
    juce::TextButton themeBtn { "THEME" };
    juce::TextButton drawerBtn { "TONE / MOTION" };

    // Main View Stage Selectors + 3D Stage + Z-Height
    juce::ComboBox stageBox;
    juce::ComboBox wallBox;
    juce::ComboBox guideBox;
    std::unique_ptr<Stage3DCanvas> stageCanvas;
    juce::Slider zHeightSlider;
    juce::Label  zHeightLabel;

    // Bottom Fixed Controls (6 Knobs + FREEZE)
    juce::Slider depthSlider, widthSlider, spreadSlider, airSlider, duckingSlider, mixSlider;
    juce::Label  depthLabel,  widthLabel,  spreadLabel,  airLabel,  duckingLabel,  mixLabel;
    juce::ToggleButton freezeBtn { "FREEZE" };

    // Tone / Motion Drawer Controls
    juce::Slider proxSlider, lowCutSlider, transientSlider, crossBounceSlider;
    juce::Label  proxLabel,  lowCutLabel,  transientLabel,  crossBounceLabel;
    juce::ToggleButton headShadowBtn { "HEAD SHADOW" };
    juce::ToggleButton bassMonoBtn   { "BASS MONO (<120Hz)" };

    juce::Slider preDelaySlider, tailModSlider, shimmerSlider;
    juce::Label  preDelayLabel,  tailModLabel,  shimmerLabel;
    juce::ComboBox syncBox;
    juce::Label    syncLabel;

    juce::ComboBox motionModeBox;
    juce::Label    motionModeLabel;
    juce::Slider motionSpeedSlider, motionDepthSlider;
    juce::Label  motionSpeedLabel,  motionDepthLabel;
    juce::ToggleButton animToggleBtn { "WALL ANIMATION" };
    juce::ComboBox themeSelectBox;
    juce::Label    themeSelectLabel;

    // APVTS Attachments
    using SliderAtt = juce::AudioProcessorValueTreeState::SliderAttachment;
    using ButtonAtt = juce::AudioProcessorValueTreeState::ButtonAttachment;
    using ComboAtt  = juce::AudioProcessorValueTreeState::ComboBoxAttachment;

    std::unique_ptr<ComboAtt>  stageAtt, wallAtt, syncAtt, motionModeAtt;
    std::unique_ptr<SliderAtt> zHeightAtt, depthAtt, widthAtt, spreadAtt, airAtt, duckingAtt, mixAtt;
    std::unique_ptr<SliderAtt> proxAtt, lowCutAtt, transientAtt, crossBounceAtt;
    std::unique_ptr<SliderAtt> preDelayAtt, tailModAtt, shimmerAtt, motionSpeedAtt, motionDepthAtt;
    std::unique_ptr<ButtonAtt> freezeAtt, headShadowAtt, bassMonoAtt;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(VortexStageEditor)
};
