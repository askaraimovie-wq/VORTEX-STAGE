#include "PluginProcessor.h"
#include "PluginEditor.h"

VortexStageProcessor::VortexStageProcessor()
    : AudioProcessor(BusesProperties()
          .withInput("Input", juce::AudioChannelSet::stereo(), true)
          .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      apvts(*this, nullptr, "VORTEXSTAGE_PARAMS", createParameterLayout())
{
    pPosX         = apvts.getRawParameterValue("posX");
    pPosY         = apvts.getRawParameterValue("posY");
    pPosZ         = apvts.getRawParameterValue("posZ");
    pStage        = apvts.getRawParameterValue("stage");
    pWall         = apvts.getRawParameterValue("wall");

    pMicClose     = apvts.getRawParameterValue("micClose");
    pMicCloseOn   = apvts.getRawParameterValue("micCloseOn");
    pMicTree      = apvts.getRawParameterValue("micTree");
    pMicTreeOn    = apvts.getRawParameterValue("micTreeOn");
    pMicOutrig    = apvts.getRawParameterValue("micOutrig");
    pMicOutrigOn  = apvts.getRawParameterValue("micOutrigOn");
    pMicCanopy    = apvts.getRawParameterValue("micCanopy");
    pMicCanopyOn  = apvts.getRawParameterValue("micCanopyOn");
    pMicAmbient   = apvts.getRawParameterValue("micAmbient");
    pMicAmbientOn = apvts.getRawParameterValue("micAmbientOn");
    pMicGallery   = apvts.getRawParameterValue("micGallery");
    pMicGalleryOn = apvts.getRawParameterValue("micGalleryOn");

    pDecay        = apvts.getRawParameterValue("decay");
    pWidth        = apvts.getRawParameterValue("width");
    pSpread       = apvts.getRawParameterValue("spread");
    pTone         = apvts.getRawParameterValue("tone");
    pDucking      = apvts.getRawParameterValue("ducking");
    pMix          = apvts.getRawParameterValue("mix");
    pFreeze       = apvts.getRawParameterValue("freeze");

    pLowCut       = apvts.getRawParameterValue("lowCut");
    pHighCut      = apvts.getRawParameterValue("highCut");
    pDamping      = apvts.getRawParameterValue("damping");
    pBrightness   = apvts.getRawParameterValue("brightness");

    pMotionType   = apvts.getRawParameterValue("motionType");
    pMotionRate   = apvts.getRawParameterValue("motionRate");
    pMotionRadius = apvts.getRawParameterValue("motionRadius");
    pMotionChaos  = apvts.getRawParameterValue("motionChaos");
    pMotionPhase  = apvts.getRawParameterValue("motionPhase");

    pProximity    = apvts.getRawParameterValue("proximity");
    pTransient    = apvts.getRawParameterValue("transient");
    pCrossBounce  = apvts.getRawParameterValue("crossBounce");
    pPreDelay     = apvts.getRawParameterValue("preDelay");
    pPreDelaySync = apvts.getRawParameterValue("preDelaySync");
    pTailMod      = apvts.getRawParameterValue("tailMod");
    pShimmer      = apvts.getRawParameterValue("shimmer");
    pHeadShadow   = apvts.getRawParameterValue("headShadow");
    pBassMono     = apvts.getRawParameterValue("bassMono");
}

juce::AudioProcessorValueTreeState::ParameterLayout VortexStageProcessor::createParameterLayout()
{
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;

    juce::StringArray stageNames;
    for (const auto& s : Vortex::getStageSpecs()) stageNames.add(s.name);

    juce::StringArray wallNames;
    for (const auto& w : Vortex::getWallSpecs()) wallNames.add(w.name);

    juce::StringArray syncNames   { "Free (ms)", "1/64", "1/32", "1/16", "1/8", "1/8 Dot", "1/4" };
    juce::StringArray motionNames { "Off", "Orbit", "Spin", "Random" };

    // Main 3D Stage (Zero-start defaults: X=0.0, Y=0.0, Z=0.0!)
    params.push_back(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID("posX", 1), "X (Pan)",  juce::NormalisableRange<float>(-1.0f, 1.0f, 0.001f), 0.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID("posY", 1), "Y (Depth)",juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID("posZ", 1), "Z (Height)",juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.0f));
    params.push_back(std::make_unique<juce::AudioParameterChoice>(juce::ParameterID("stage", 1), "Stage Type", stageNames, Vortex::StageScoringStage));
    params.push_back(std::make_unique<juce::AudioParameterChoice>(juce::ParameterID("wall", 1), "Wall Material", wallNames, Vortex::WallWood));

    // 6 Virtual Stage Mics
    params.push_back(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID("micClose", 1),     "Mic Close",     juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.85f));
    params.push_back(std::make_unique<juce::AudioParameterBool> (juce::ParameterID("micCloseOn", 1),   "Mic Close On",  true));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID("micTree", 1),      "Mic Tree",      juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.72f));
    params.push_back(std::make_unique<juce::AudioParameterBool> (juce::ParameterID("micTreeOn", 1),    "Mic Tree On",   true));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID("micOutrig", 1),    "Mic Outrig",    juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.52f));
    params.push_back(std::make_unique<juce::AudioParameterBool> (juce::ParameterID("micOutrigOn", 1),  "Mic Outrig On", true));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID("micCanopy", 1),    "Mic Canopy",    juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.42f));
    params.push_back(std::make_unique<juce::AudioParameterBool> (juce::ParameterID("micCanopyOn", 1),  "Mic Canopy On", true));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID("micAmbient", 1),   "Mic Ambient",   juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.48f));
    params.push_back(std::make_unique<juce::AudioParameterBool> (juce::ParameterID("micAmbientOn", 1), "Mic Ambient On",true));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID("micGallery", 1),   "Mic Gallery",   juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.35f));
    params.push_back(std::make_unique<juce::AudioParameterBool> (juce::ParameterID("micGalleryOn", 1), "Mic Gallery On",false));

    // Bottom 6 Knobs + Freeze
    params.push_back(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID("decay", 1),   "Decay",   juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.52f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID("width", 1),   "Width",   juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.78f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID("spread", 1),  "Spread",  juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.35f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID("tone", 1),    "Tone",    juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.58f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID("ducking", 1), "Ducking", juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.18f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID("mix", 1),     "Mix",     juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.42f));
    params.push_back(std::make_unique<juce::AudioParameterBool> (juce::ParameterID("freeze", 1),  "Freeze",  false));

    // Tone Shape & EQ Filter
    params.push_back(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID("lowCut", 1),     "Low Cut",    juce::NormalisableRange<float>(20.0f, 600.0f, 1.0f, 0.5f), 130.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID("highCut", 1),    "High Cut",   juce::NormalisableRange<float>(1500.0f, 20000.0f, 10.0f, 0.45f), 13000.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID("damping", 1),    "Damping",    juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.40f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID("brightness", 1), "Brightness", juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.54f));

    // 3D Motion Section
    params.push_back(std::make_unique<juce::AudioParameterChoice>(juce::ParameterID("motionType", 1),  "Motion Type",   motionNames, Vortex::MotionOff));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID("motionRate", 1),   "Motion Rate",   juce::NormalisableRange<float>(0.05f, 2.5f, 0.01f, 0.6f), 0.30f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID("motionRadius", 1), "Motion Radius", juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.42f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID("motionChaos", 1),  "Motion Chaos",  juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.20f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID("motionPhase", 1),  "Motion Phase",  juce::NormalisableRange<float>(0.0f, 360.0f, 1.0f), 0.0f));

    // Space & Pro FX
    params.push_back(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID("proximity", 1),    "Proximity",    juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.35f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID("transient", 1),    "Punch Saver",  juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.22f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID("crossBounce", 1),  "Cross Bounce", juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.36f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID("preDelay", 1),     "Pre-Delay",    juce::NormalisableRange<float>(0.0f, 150.0f, 0.1f, 0.65f), 16.0f));
    params.push_back(std::make_unique<juce::AudioParameterChoice>(juce::ParameterID("preDelaySync", 1),"BPM Sync",     syncNames, 0));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID("tailMod", 1),      "Tail Mod",     juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.32f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID("shimmer", 1),      "Shimmer",      juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.0f));
    params.push_back(std::make_unique<juce::AudioParameterBool> (juce::ParameterID("headShadow", 1),   "Head Shadow",  true));
    params.push_back(std::make_unique<juce::AudioParameterBool> (juce::ParameterID("bassMono", 1),     "Bass Mono",    true));

    return { params.begin(), params.end() };
}

void VortexStageProcessor::prepareToPlay(double sampleRate, int)
{
    dsp.prepare(sampleRate);
}

void VortexStageProcessor::reset()
{
    dsp.reset();
}

bool VortexStageProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const
{
    const auto out = layouts.getMainOutputChannelSet();
    const auto in  = layouts.getMainInputChannelSet();
    if (out != juce::AudioChannelSet::stereo())
        return false;
    return (in == juce::AudioChannelSet::stereo() || in == juce::AudioChannelSet::mono());
}

void VortexStageProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;

    const int numSamples = buffer.getNumSamples();
    if (numSamples <= 0) return;

    if (getTotalNumInputChannels() == 1 && buffer.getNumChannels() >= 2)
        buffer.copyFrom(1, 0, buffer, 0, 0, numSamples);

    Vortex::DSPParams dp;
    dp.posX            = pPosX->load(std::memory_order_relaxed);
    dp.posY            = pPosY->load(std::memory_order_relaxed);
    dp.posZ            = pPosZ->load(std::memory_order_relaxed);
    dp.stageType       = (int)std::round(pStage->load(std::memory_order_relaxed));
    dp.wallMaterial    = (int)std::round(pWall->load(std::memory_order_relaxed));

    dp.micClose        = pMicClose->load(std::memory_order_relaxed);
    dp.micCloseOn      = pMicCloseOn->load(std::memory_order_relaxed) > 0.5f;
    dp.micTree         = pMicTree->load(std::memory_order_relaxed);
    dp.micTreeOn       = pMicTreeOn->load(std::memory_order_relaxed) > 0.5f;
    dp.micOutrig       = pMicOutrig->load(std::memory_order_relaxed);
    dp.micOutrigOn     = pMicOutrigOn->load(std::memory_order_relaxed) > 0.5f;
    dp.micCanopy       = pMicCanopy->load(std::memory_order_relaxed);
    dp.micCanopyOn     = pMicCanopyOn->load(std::memory_order_relaxed) > 0.5f;
    dp.micAmbient      = pMicAmbient->load(std::memory_order_relaxed);
    dp.micAmbientOn    = pMicAmbientOn->load(std::memory_order_relaxed) > 0.5f;
    dp.micGallery      = pMicGallery->load(std::memory_order_relaxed);
    dp.micGalleryOn    = pMicGalleryOn->load(std::memory_order_relaxed) > 0.5f;

    dp.decay           = pDecay->load(std::memory_order_relaxed);
    dp.width           = pWidth->load(std::memory_order_relaxed);
    dp.spread          = pSpread->load(std::memory_order_relaxed);
    dp.tone            = pTone->load(std::memory_order_relaxed);
    dp.ducking         = pDucking->load(std::memory_order_relaxed);
    dp.mix             = pMix->load(std::memory_order_relaxed);
    dp.freeze          = pFreeze->load(std::memory_order_relaxed) > 0.5f;

    dp.lowCutHz        = pLowCut->load(std::memory_order_relaxed);
    dp.highCutHz       = pHighCut->load(std::memory_order_relaxed);
    dp.damping         = pDamping->load(std::memory_order_relaxed);
    dp.brightness      = pBrightness->load(std::memory_order_relaxed);

    dp.motionType      = (int)std::round(pMotionType->load(std::memory_order_relaxed));
    dp.motionRate      = pMotionRate->load(std::memory_order_relaxed);
    dp.motionRadius    = pMotionRadius->load(std::memory_order_relaxed);
    dp.motionChaos     = pMotionChaos->load(std::memory_order_relaxed);
    dp.motionPhase     = pMotionPhase->load(std::memory_order_relaxed);

    dp.proximity       = pProximity->load(std::memory_order_relaxed);
    dp.transientBypass = pTransient->load(std::memory_order_relaxed);
    dp.crossBounce     = pCrossBounce->load(std::memory_order_relaxed);
    dp.preDelayMs      = pPreDelay->load(std::memory_order_relaxed);
    dp.preDelaySync    = (int)std::round(pPreDelaySync->load(std::memory_order_relaxed));
    dp.tailMod         = pTailMod->load(std::memory_order_relaxed);
    dp.shimmer         = pShimmer->load(std::memory_order_relaxed);
    dp.headShadow      = pHeadShadow->load(std::memory_order_relaxed) > 0.5f;
    dp.bassMono        = pBassMono->load(std::memory_order_relaxed) > 0.5f;

    if (auto* ph = getPlayHead())
    {
        if (auto posInfo = ph->getPosition())
        {
            if (auto bpm = posInfo->getBpm())
                dp.hostBpm = *bpm;
        }
    }

    dsp.updateParams(dp);
    dsp.processBlock(buffer.getWritePointer(0), buffer.getWritePointer(1), numSamples);
}

void VortexStageProcessor::setCurrentProgram(int index)
{
    loadFactoryPreset(index);
}

const juce::String VortexStageProcessor::getProgramName(int index)
{
    index = std::clamp(index, 0, Vortex::kNumPresets - 1);
    const auto& pr = Vortex::getFactoryPresets()[(size_t)index];
    return juce::String(pr.category) + " - " + juce::String(pr.name);
}

void VortexStageProcessor::loadFactoryPreset(int index)
{
    index = std::clamp(index, 0, Vortex::kNumPresets - 1);
    currentPresetIndex = index;
    const auto& pr = Vortex::getFactoryPresets()[(size_t)index];

    auto setParam = [this](const juce::String& id, float rawValue)
    {
        if (auto* param = apvts.getParameter(id))
            param->setValueNotifyingHost(param->convertTo0to1(rawValue));
    };

    setParam("stage",        (float)pr.stageType);
    setParam("wall",         (float)pr.wallMaterial);
    setParam("posX",         pr.posX);
    setParam("posY",         pr.posY);
    setParam("posZ",         pr.posZ);

    setParam("micClose",     pr.mClose);
    setParam("micCloseOn",   pr.onClose ? 1.0f : 0.0f);
    setParam("micTree",      pr.mTree);
    setParam("micTreeOn",    pr.onTree ? 1.0f : 0.0f);
    setParam("micOutrig",    pr.mOutrig);
    setParam("micOutrigOn",  pr.onOutrig ? 1.0f : 0.0f);
    setParam("micCanopy",    pr.mCanopy);
    setParam("micCanopyOn",  pr.onCanopy ? 1.0f : 0.0f);
    setParam("micAmbient",   pr.mAmbient);
    setParam("micAmbientOn", pr.onAmbient ? 1.0f : 0.0f);
    setParam("micGallery",   pr.mGallery);
    setParam("micGalleryOn", pr.onGallery ? 1.0f : 0.0f);

    setParam("decay",        pr.decay);
    setParam("width",        pr.width);
    setParam("spread",       pr.spread);
    setParam("tone",         pr.tone);
    setParam("ducking",      pr.ducking);
    setParam("mix",          pr.mix);

    setParam("lowCut",       pr.lowCutHz);
    setParam("highCut",      pr.highCutHz);
    setParam("damping",      pr.damping);
    setParam("brightness",   pr.brightness);

    setParam("motionType",   (float)pr.motionType);
    setParam("motionRate",   pr.motionRate);
    setParam("motionRadius", pr.motionRadius);
    setParam("motionChaos",  pr.motionChaos);
    setParam("motionPhase",  pr.motionPhase);

    setParam("proximity",    pr.proximity);
    setParam("transient",    pr.transientBypass);
    setParam("crossBounce",  pr.crossBounce);
    setParam("preDelay",     pr.preDelayMs);
    setParam("preDelaySync", (float)pr.preDelaySync);
    setParam("tailMod",      pr.tailMod);
    setParam("shimmer",      pr.shimmer);
    setParam("headShadow",   pr.headShadow ? 1.0f : 0.0f);
    setParam("bassMono",     pr.bassMono ? 1.0f : 0.0f);
    setParam("freeze",       pr.freeze ? 1.0f : 0.0f);
}

void VortexStageProcessor::getStateInformation(juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    state.setProperty("uiThemeIndex", uiThemeIndex.load(), nullptr);
    state.setProperty("uiGuideMode",  uiGuideMode.load(),  nullptr);
    state.setProperty("uiAnimOn",     uiAnimOn.load(),     nullptr);
    state.setProperty("uiGridSnap",   uiGridSnap.load(),   nullptr);
    state.setProperty("uiScaleIndex", uiScaleIndex.load(), nullptr);
    state.setProperty("presetIndex",  currentPresetIndex,  nullptr);

    if (auto xml = state.createXml())
        copyXmlToBinary(*xml, destData);
}

void VortexStageProcessor::setStateInformation(const void* data, int sizeInBytes)
{
    if (auto xml = getXmlFromBinary(data, sizeInBytes))
    {
        if (xml->hasTagName(apvts.state.getType()))
        {
            auto tree = juce::ValueTree::fromXml(*xml);
            uiThemeIndex.store(std::clamp((int)tree.getProperty("uiThemeIndex", 0), 0, Vortex::kNumThemes - 1));
            uiGuideMode.store(std::clamp((int)tree.getProperty("uiGuideMode", 0), 0, 2));
            uiAnimOn.store((bool)tree.getProperty("uiAnimOn", true));
            uiGridSnap.store((bool)tree.getProperty("uiGridSnap", false));
            uiScaleIndex.store(std::clamp((int)tree.getProperty("uiScaleIndex", 1), 0, 3));
            currentPresetIndex = std::clamp((int)tree.getProperty("presetIndex", 0), 0, Vortex::kNumPresets - 1);
            apvts.replaceState(tree);
        }
    }
}

juce::AudioProcessorEditor* VortexStageProcessor::createEditor()
{
    return new VortexStageEditor(*this);
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new VortexStageProcessor();
}
