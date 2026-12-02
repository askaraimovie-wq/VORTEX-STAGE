#pragma once

#include <JuceHeader.h>
#include "VortexDSP.h"
#include "VortexThemes.h"

class VortexStageProcessor : public juce::AudioProcessor
{
public:
    VortexStageProcessor();
    ~VortexStageProcessor() override = default;

    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override {}
    void reset() override;

    bool isBusesLayoutSupported(const BusesLayout& layouts) const override;
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return "VORTEXSTAGE"; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 8.0; }

    int getNumPrograms() override { return Vortex::kNumPresets; }
    int getCurrentProgram() override { return currentPresetIndex; }
    void setCurrentProgram(int index) override;
    const juce::String getProgramName(int index) override;
    void changeProgramName(int, const juce::String&) override {}

    void getStateInformation(juce::MemoryBlock& destData) override;
    void setStateInformation(const void* data, int sizeInBytes) override;

    void loadFactoryPreset(int index);

    juce::AudioProcessorValueTreeState apvts;
    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();

    // Thread-safe UI telemetry from DSP
    float getUiInputLevel()  const { return dsp.getInputLevel(); }
    float getUiActiveX()     const { return dsp.getActiveX(); }
    float getUiActiveY()     const { return dsp.getActiveY(); }
    float getUiActiveZ()     const { return dsp.getActiveZ(); }
    float getUiMotionPhase() const { return dsp.getMotionPhase(); }
    float getUiDuckAmount()  const { return dsp.getDuckAmount(); }

    // Persistent UI preferences saved with DAW state
    std::atomic<int>  uiThemeIndex { 0 };
    std::atomic<int>  uiGuideMode  { 0 };    // 0=Off, 1=Orch, 2=Band
    std::atomic<bool> uiAnimOn     { true };
    std::atomic<bool> uiGridSnap   { false }; // false=FREE move, true=GRID SNAP
    std::atomic<int>  uiScaleIndex { 1 };     // 0=75%, 1=100%, 2=125%, 3=150%

private:
    Vortex::VortexDSP dsp;
    int currentPresetIndex = 0;

    std::atomic<float>* pPosX = nullptr;
    std::atomic<float>* pPosY = nullptr;
    std::atomic<float>* pPosZ = nullptr;
    std::atomic<float>* pStage = nullptr;
    std::atomic<float>* pWall = nullptr;

    std::atomic<float>* pMicClose = nullptr;   std::atomic<float>* pMicCloseOn = nullptr;
    std::atomic<float>* pMicTree = nullptr;    std::atomic<float>* pMicTreeOn = nullptr;
    std::atomic<float>* pMicOutrig = nullptr;  std::atomic<float>* pMicOutrigOn = nullptr;
    std::atomic<float>* pMicCanopy = nullptr;  std::atomic<float>* pMicCanopyOn = nullptr;
    std::atomic<float>* pMicAmbient = nullptr; std::atomic<float>* pMicAmbientOn = nullptr;
    std::atomic<float>* pMicGallery = nullptr; std::atomic<float>* pMicGalleryOn = nullptr;

    std::atomic<float>* pDecay = nullptr;
    std::atomic<float>* pWidth = nullptr;
    std::atomic<float>* pSpread = nullptr;
    std::atomic<float>* pTone = nullptr;
    std::atomic<float>* pDucking = nullptr;
    std::atomic<float>* pMix = nullptr;
    std::atomic<float>* pFreeze = nullptr;

    std::atomic<float>* pLowCut = nullptr;
    std::atomic<float>* pHighCut = nullptr;
    std::atomic<float>* pDamping = nullptr;
    std::atomic<float>* pBrightness = nullptr;

    std::atomic<float>* pMotionType = nullptr;
    std::atomic<float>* pMotionRate = nullptr;
    std::atomic<float>* pMotionRadius = nullptr;
    std::atomic<float>* pMotionChaos = nullptr;
    std::atomic<float>* pMotionPhase = nullptr;

    std::atomic<float>* pProximity = nullptr;
    std::atomic<float>* pTransient = nullptr;
    std::atomic<float>* pCrossBounce = nullptr;
    std::atomic<float>* pPreDelay = nullptr;
    std::atomic<float>* pPreDelaySync = nullptr;
    std::atomic<float>* pTailMod = nullptr;
    std::atomic<float>* pShimmer = nullptr;
    std::atomic<float>* pHeadShadow = nullptr;
    std::atomic<float>* pBassMono = nullptr;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(VortexStageProcessor)
};
