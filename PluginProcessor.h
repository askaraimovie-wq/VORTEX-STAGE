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

    const juce::String getName() const override { return "VORTEX STAGE"; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 6.0; }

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
    std::atomic<int>  uiGuideMode  { 1 }; // 0=Off, 1=Orch, 2=Band
    std::atomic<bool> uiAnimOn     { true };

private:
    Vortex::VortexDSP dsp;
    int currentPresetIndex = 0;

    std::atomic<float>* pPosX = nullptr;
    std::atomic<float>* pPosY = nullptr;
    std::atomic<float>* pPosZ = nullptr;
    std::atomic<float>* pStage = nullptr;
    std::atomic<float>* pWall = nullptr;
    std::atomic<float>* pDepth = nullptr;
    std::atomic<float>* pWidth = nullptr;
    std::atomic<float>* pSpread = nullptr;
    std::atomic<float>* pAir = nullptr;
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
