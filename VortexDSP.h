#pragma once

#include <cmath>
#include <cstring>
#include <algorithm>
#include <array>
#include <vector>
#include <atomic>

namespace Vortex
{
constexpr float kPi    = 3.14159265358979323846f;
constexpr float kTwoPi = 6.28318530717958647692f;

enum StageType
{
    StageVocalBooth = 0,
    StageStudioRoom,
    StageChamber,
    StageScoringStage,
    StageConcertHall,
    StageCathedral,
    StageTempleMandapam,
    StageArena,
    StageCave,
    StageDeepSpace,
    NumStageTypes
};

enum WallMaterial
{
    WallWood = 0,
    WallStone,
    WallVelvet,
    WallGlass,
    WallTileBrick,
    WallMetalPlate,
    WallOpenAir,
    WallMarble,
    WallConcrete,
    WallBambooReed,
    NumWallMaterials
};

enum MotionType
{
    MotionOff = 0,
    MotionOrbit,
    MotionSpin,
    MotionRandom,
    NumMotionTypes
};

enum SyncDiv
{
    SyncFree = 0,
    Sync1_64,
    Sync1_32,
    Sync1_16,
    Sync1_8,
    Sync1_8D,
    Sync1_4,
    NumSyncDivs
};

struct StageSpec
{
    const char* name;
    float sizeScale;
    float baseRt60;
    float erGain;
    float diffusion;
    float modDepthScale;
    float basePreDelayMs;
    float modalRes;
};

struct WallSpec
{
    const char* name;
    float dampHz;
    float erReflectivity;
    float brightTilt;
    float absorption;      // 0 = mirror-like, 1 = absorbs all
    float scatterStyle;    // 0 = specular sharp, 0.5 = warm diffuse, 1 = shimmer
};

inline const std::array<StageSpec, NumStageTypes>& getStageSpecs()
{
    static const std::array<StageSpec, NumStageTypes> specs = {{
        { "Vocal Booth",     0.28f, 0.36f, 0.85f, 0.55f, 0.35f,  4.0f, 0.05f },
        { "Studio Room",     0.52f, 0.78f, 0.90f, 0.65f, 0.50f,  9.0f, 0.08f },
        { "Chamber",         0.74f, 1.30f, 0.95f, 0.75f, 0.65f, 14.0f, 0.12f },
        { "Scoring Stage",   1.00f, 1.95f, 0.90f, 0.80f, 0.75f, 20.0f, 0.10f },
        { "Concert Hall",    1.36f, 2.80f, 0.82f, 0.85f, 0.85f, 28.0f, 0.14f },
        { "Cathedral",       1.85f, 5.20f, 0.74f, 0.90f, 1.00f, 42.0f, 0.20f },
        { "Temple Mandapam", 1.54f, 3.65f, 1.05f, 0.72f, 0.60f, 32.0f, 0.36f },
        { "Arena / Stadium", 2.10f, 4.10f, 0.70f, 0.82f, 0.90f, 58.0f, 0.18f },
        { "Cave / Canyon",   1.92f, 4.70f, 0.84f, 0.70f, 0.75f, 48.0f, 0.42f },
        { "Deep Space",      2.35f, 9.80f, 0.38f, 0.96f, 1.25f, 65.0f, 0.25f }
    }};
    return specs;
}

inline const std::array<WallSpec, NumWallMaterials>& getWallSpecs()
{
    static const std::array<WallSpec, NumWallMaterials> specs = {{
        { "Wood",         6800.0f, 0.78f,  0.00f, 0.38f, 0.55f },
        { "Stone",       11200.0f, 0.94f,  0.22f, 0.16f, 0.18f },
        { "Velvet",       2200.0f, 0.24f, -0.35f, 0.90f, 0.80f },
        { "Glass",       16200.0f, 1.00f,  0.42f, 0.06f, 0.05f },
        { "Tile / Brick", 8800.0f, 0.92f,  0.18f, 0.24f, 0.75f },
        { "Metal / Plate",13800.0f,0.96f,  0.34f, 0.12f, 0.95f },
        { "Open Air",     5200.0f, 0.04f, -0.15f, 0.98f, 0.50f },
        { "Marble",      14600.0f, 0.95f,  0.30f, 0.09f, 0.10f },
        { "Concrete",     7400.0f, 0.86f,  0.08f, 0.32f, 0.30f },
        { "Bamboo / Reed",4900.0f, 0.62f, -0.12f, 0.62f, 0.60f }
    }};
    return specs;
}

struct DSPParams
{
    // Main 3D Stage (Zero-start defaults: X=0 Center, Y=0 Front, Z=0 Floor)
    float posX = 0.0f;             // -1..1
    float posY = 0.0f;             // 0 (mic/front) .. 1 (back wall)
    float posZ = 0.0f;             // 0 (floor) .. 1 (ceiling)
    int   stageType = StageScoringStage;
    int   wallMaterial = WallWood;

    // 6 Virtual Stage Mics (Level 0..1 + ON/OFF)
    float micClose   = 0.85f; bool micCloseOn   = true;
    float micTree    = 0.72f; bool micTreeOn    = true;
    float micOutrig  = 0.52f; bool micOutrigOn  = true;
    float micCanopy  = 0.42f; bool micCanopyOn  = true;
    float micAmbient = 0.48f; bool micAmbientOn = true;
    float micGallery = 0.35f; bool micGalleryOn = false;

    // Bottom 6 Knobs + Freeze
    float decay   = 0.52f;         // 0..1 (RT60 Decay length)
    float width   = 0.78f;         // 0..1 (Stereo Width)
    float spread  = 0.35f;         // 0..1 (Phase-safe Solo -> Ensemble)
    float tone    = 0.58f;         // 0..1 (Warm Dark -> Bright Airy)
    float ducking = 0.18f;         // 0..1 (Smart Dynamic Ducking)
    float mix     = 0.42f;         // 0..1 (Master Wet Mix)
    bool  freeze  = false;

    // Tone Shape & EQ Filter (Tone & Motion Page)
    float lowCutHz   = 130.0f;     // 20..600 Hz
    float highCutHz  = 13000.0f;   // 1500..20000 Hz
    float damping    = 0.40f;      // 0..1
    float brightness = 0.54f;      // 0..1

    // 3D Motion Section (Tone & Motion Page)
    int   motionType   = MotionOff;
    float motionRate   = 0.30f;    // 0.05..2.5 Hz
    float motionRadius = 0.42f;    // 0..1
    float motionChaos  = 0.20f;    // 0..1
    float motionPhase  = 0.0f;     // 0..360 deg

    // Space & Pro FX Controls
    float proximity       = 0.35f; // 0..1
    float transientBypass = 0.22f; // 0..1
    float crossBounce     = 0.36f; // 0..1
    float preDelayMs      = 16.0f; // 0..150 ms
    int   preDelaySync    = SyncFree;
    float tailMod         = 0.32f; // 0..1
    float shimmer         = 0.0f;  // 0..1
    bool  headShadow      = true;
    bool  bassMono        = true;  // <150Hz summed to mono

    double hostBpm = 120.0;
};

struct SmoothParam
{
    float current = 0.0f;
    float target = 0.0f;
    float coeff = 0.002f;

    void setSampleRate(double sr, float timeMs = 20.0f)
    {
        float samples = std::max(1.0f, (float)(sr * (timeMs * 0.001)));
        coeff = 1.0f - std::exp(-1.0f / samples);
    }

    void reset(float v) { current = target = v; }
    void setTarget(float v) { target = v; }
    inline float next() { current += (target - current) * coeff; return current; }
};

struct OnePoleLP
{
    float z = 0.0f;
    float a = 0.5f;

    void setCutoff(float hz, double sr)
    {
        hz = std::clamp(hz, 20.0f, (float)(sr * 0.45));
        float x = std::exp(-kTwoPi * hz / (float)sr);
        a = 1.0f - x;
    }

    inline float process(float in)
    {
        z += a * (in - z);
        return z;
    }

    void reset() { z = 0.0f; }
};

struct OnePoleHP
{
    float z = 0.0f;
    float a = 0.01f;

    void setCutoff(float hz, double sr)
    {
        hz = std::clamp(hz, 10.0f, (float)(sr * 0.45));
        float x = std::exp(-kTwoPi * hz / (float)sr);
        a = 1.0f - x;
    }

    inline float process(float in)
    {
        z += a * (in - z);
        return in - z;
    }

    void reset() { z = 0.0f; }
};

struct BiquadFilter
{
    float b0 = 1.0f, b1 = 0.0f, b2 = 0.0f, a1 = 0.0f, a2 = 0.0f;
    float z1 = 0.0f, z2 = 0.0f;

    void reset() { z1 = z2 = 0.0f; }

    void setHighPass(float hz, float q, double sr)
    {
        hz = std::clamp(hz, 15.0f, (float)(sr * 0.45));
        float w0 = kTwoPi * hz / (float)sr;
        float cosw = std::cos(w0);
        float alpha = std::sin(w0) / (2.0f * q);
        float invA0 = 1.0f / (1.0f + alpha);
        b0 =  (1.0f + cosw) * 0.5f * invA0;
        b1 = -(1.0f + cosw) * invA0;
        b2 =  (1.0f + cosw) * 0.5f * invA0;
        a1 = (-2.0f * cosw) * invA0;
        a2 = (1.0f - alpha) * invA0;
    }

    void setLowPass(float hz, float q, double sr)
    {
        hz = std::clamp(hz, 120.0f, (float)(sr * 0.46));
        float w0 = kTwoPi * hz / (float)sr;
        float cosw = std::cos(w0);
        float alpha = std::sin(w0) / (2.0f * q);
        float invA0 = 1.0f / (1.0f + alpha);
        b0 = (1.0f - cosw) * 0.5f * invA0;
        b1 = (1.0f - cosw) * invA0;
        b2 = (1.0f - cosw) * 0.5f * invA0;
        a1 = (-2.0f * cosw) * invA0;
        a2 = (1.0f - alpha) * invA0;
    }

    void setLowShelf(float hz, float gainDb, double sr)
    {
        hz = std::clamp(hz, 30.0f, (float)(sr * 0.42));
        float A = std::pow(10.0f, gainDb / 40.0f);
        float w0 = kTwoPi * hz / (float)sr;
        float cosw = std::cos(w0);
        float sinw = std::sin(w0);
        float alpha = sinw * 0.5f * std::sqrt(2.0f);
        float twoSqrtAAlpha = 2.0f * std::sqrt(A) * alpha;
        float a0 = (A + 1.0f) + (A - 1.0f) * cosw + twoSqrtAAlpha;
        float invA0 = 1.0f / a0;
        b0 = (A * ((A + 1.0f) - (A - 1.0f) * cosw + twoSqrtAAlpha)) * invA0;
        b1 = (2.0f * A * ((A - 1.0f) - (A + 1.0f) * cosw)) * invA0;
        b2 = (A * ((A + 1.0f) - (A - 1.0f) * cosw - twoSqrtAAlpha)) * invA0;
        a1 = (-2.0f * ((A - 1.0f) + (A + 1.0f) * cosw)) * invA0;
        a2 = ((A + 1.0f) + (A - 1.0f) * cosw - twoSqrtAAlpha) * invA0;
    }

    void setHighShelf(float hz, float gainDb, double sr)
    {
        hz = std::clamp(hz, 400.0f, (float)(sr * 0.45));
        float A = std::pow(10.0f, gainDb / 40.0f);
        float w0 = kTwoPi * hz / (float)sr;
        float cosw = std::cos(w0);
        float sinw = std::sin(w0);
        float alpha = sinw * 0.5f * std::sqrt(2.0f);
        float twoSqrtAAlpha = 2.0f * std::sqrt(A) * alpha;
        float a0 = (A + 1.0f) - (A - 1.0f) * cosw + twoSqrtAAlpha;
        float invA0 = 1.0f / a0;
        b0 = (A * ((A + 1.0f) + (A - 1.0f) * cosw + twoSqrtAAlpha)) * invA0;
        b1 = (-2.0f * A * ((A - 1.0f) + (A + 1.0f) * cosw)) * invA0;
        b2 = (A * ((A + 1.0f) + (A - 1.0f) * cosw - twoSqrtAAlpha)) * invA0;
        a1 = (2.0f * ((A - 1.0f) - (A + 1.0f) * cosw)) * invA0;
        a2 = ((A + 1.0f) - (A - 1.0f) * cosw - twoSqrtAAlpha) * invA0;
    }

    inline float process(float in)
    {
        float out = b0 * in + z1;
        z1 = b1 * in - a1 * out + z2;
        z2 = b2 * in - a2 * out;
        return out;
    }
};

struct FastDelay
{
    std::vector<float> buf;
    int mask = 0;
    int writeIdx = 0;

    void init(int minSamples)
    {
        int pow2 = 64;
        while (pow2 < minSamples + 4) pow2 <<= 1;
        buf.assign((size_t)pow2, 0.0f);
        mask = pow2 - 1;
        writeIdx = 0;
    }

    void clear()
    {
        std::fill(buf.begin(), buf.end(), 0.0f);
        writeIdx = 0;
    }

    inline void push(float v)
    {
        buf[(size_t)writeIdx] = v;
        writeIdx = (writeIdx + 1) & mask;
    }

    inline float readLinear(float delaySamples) const
    {
        delaySamples = std::clamp(delaySamples, 1.0f, (float)(mask - 2));
        float pos = (float)writeIdx - delaySamples;
        int i0 = (int)std::floor(pos);
        float frac = pos - (float)i0;
        int idx0 = i0 & mask;
        int idx1 = (idx0 + 1) & mask;
        return buf[(size_t)idx0] + frac * (buf[(size_t)idx1] - buf[(size_t)idx0]);
    }
};

struct AllpassDiffuser
{
    FastDelay delay;
    float delaySamples = 120.0f;

    void init(int maxSamples, float dSamples)
    {
        delay.init(maxSamples);
        delaySamples = dSamples;
    }

    void clear() { delay.clear(); }

    inline float process(float in, float g)
    {
        float delayed = delay.readLinear(delaySamples);
        float v = in - g * delayed;
        delay.push(v);
        return delayed + g * v;
    }
};

struct OctaveShimmer
{
    FastDelay buf;
    float phase = 0.0f;
    float windowSamples = 2048.0f;

    void init(double sr)
    {
        windowSamples = std::max(512.0f, (float)(sr * 0.055));
        buf.init((int)(windowSamples * 2.5f));
        phase = 0.0f;
    }

    void clear()
    {
        buf.clear();
        phase = 0.0f;
    }

    inline float process(float in)
    {
        buf.push(in);
        phase -= 1.0f / windowSamples;
        if (phase < 0.0f) phase += 1.0f;

        float p1 = phase;
        float p2 = phase + 0.5f;
        if (p2 >= 1.0f) p2 -= 1.0f;

        float w1 = 1.0f - std::abs(2.0f * p1 - 1.0f);
        float w2 = 1.0f - std::abs(2.0f * p2 - 1.0f);

        float s1 = buf.readLinear(2.0f + p1 * windowSamples);
        float s2 = buf.readLinear(2.0f + p2 * windowSamples);
        return s1 * w1 + s2 * w2;
    }
};

class VortexDSP
{
public:
    VortexDSP() = default;

    void prepare(double sampleRate)
    {
        sr = std::max(22050.0, sampleRate);
        const float srRatio = (float)(sr / 44100.0);

        sPosX.setSampleRate(sr, 20.0f);
        sPosY.setSampleRate(sr, 20.0f);
        sPosZ.setSampleRate(sr, 20.0f);

        sMicClose.setSampleRate(sr, 20.0f);
        sMicTree.setSampleRate(sr, 20.0f);
        sMicOutrig.setSampleRate(sr, 20.0f);
        sMicCanopy.setSampleRate(sr, 20.0f);
        sMicAmbient.setSampleRate(sr, 20.0f);
        sMicGallery.setSampleRate(sr, 20.0f);

        sDecay.setSampleRate(sr, 25.0f);
        sWidth.setSampleRate(sr, 25.0f);
        sSpread.setSampleRate(sr, 25.0f);
        sTone.setSampleRate(sr, 25.0f);
        sDucking.setSampleRate(sr, 25.0f);
        sMix.setSampleRate(sr, 20.0f);
        sDamping.setSampleRate(sr, 30.0f);
        sShimmer.setSampleRate(sr, 30.0f);
        sTailMod.setSampleRate(sr, 30.0f);
        sCrossBounce.setSampleRate(sr, 25.0f);
        sFreezeFade.setSampleRate(sr, 35.0f);
        sStageSize.setSampleRate(sr, 45.0f);
        sStageRt60.setSampleRate(sr, 40.0f);
        sWallDamp.setSampleRate(sr, 35.0f);
        sWallEr.setSampleRate(sr, 30.0f);
        sPreDelay.setSampleRate(sr, 35.0f);
        sMotionRadius.setSampleRate(sr, 30.0f);
        sMotionChaos.setSampleRate(sr, 30.0f);

        itdDelayL.init((int)(sr * 0.025));
        itdDelayR.init((int)(sr * 0.025));
        // Phase-safe complementary allpass decorrelators for SPREAD
        spreadApL1.init((int)(37.0f * srRatio) + 16, 37.0f * srRatio);
        spreadApL2.init((int)(83.0f * srRatio) + 16, 83.0f * srRatio);
        spreadApR1.init((int)(47.0f * srRatio) + 16, 47.0f * srRatio);
        spreadApR2.init((int)(101.0f * srRatio) + 16, 101.0f * srRatio);

        preDelayL.init((int)(sr * 0.65));
        preDelayR.init((int)(sr * 0.65));
        erDelayL.init((int)(sr * 0.30));
        erDelayR.init((int)(sr * 0.30));
        galleryDelayL.init((int)(sr * 0.12));
        galleryDelayR.init((int)(sr * 0.12));

        static const float apTimesL[4] = { 142.0f, 211.0f, 347.0f, 521.0f };
        static const float apTimesR[4] = { 163.0f, 239.0f, 373.0f, 557.0f };
        for (int i = 0; i < 4; ++i)
        {
            apL[i].init((int)(apTimesL[i] * srRatio) + 32, apTimesL[i] * srRatio);
            apR[i].init((int)(apTimesR[i] * srRatio) + 32, apTimesR[i] * srRatio);
        }

        static const float fdnBase[8] = {
            1327.0f, 1609.0f, 1933.0f, 2297.0f,
            2689.0f, 3119.0f, 3581.0f, 4093.0f
        };
        for (int c = 0; c < 8; ++c)
        {
            fdnBaseSamples[c] = fdnBase[c] * srRatio;
            fdnDelays[c].init((int)(fdnBaseSamples[c] * 2.6f) + 256);
            fdnLfoPhase[c] = (float)c * (kTwoPi / 8.0f);
            fdnLp[c].reset();
            fdnHp[c].setCutoff(42.0f, sr);
        }

        shimmerL.init(sr);
        shimmerR.init(sr);
        shimmerLpL.setCutoff(6500.0f, sr);
        shimmerLpR.setCutoff(6500.0f, sr);

        // User-preferred 150 Hz Bass Mono crossover
        bassMonoLpL.setCutoff(150.0f, sr);
        bassMonoLpR.setCutoff(150.0f, sr);

        galleryLpL.setCutoff(5200.0f, sr);
        galleryLpR.setCutoff(5200.0f, sr);
        canopyHpL.setCutoff(420.0f, sr);
        canopyHpR.setCutoff(420.0f, sr);

        fastAtk  = 1.0f - std::exp(-1.0f / (float)(sr * 0.0015));
        fastRel  = 1.0f - std::exp(-1.0f / (float)(sr * 0.035));
        slowAtk  = 1.0f - std::exp(-1.0f / (float)(sr * 0.045));
        slowRel  = 1.0f - std::exp(-1.0f / (float)(sr * 0.140));
        duckAtk  = 1.0f - std::exp(-1.0f / (float)(sr * 0.004));
        duckRel  = 1.0f - std::exp(-1.0f / (float)(sr * 0.180));
        meterRel = 1.0f - std::exp(-1.0f / (float)(sr * 0.080));

        reset();
    }

    void reset()
    {
        itdDelayL.clear(); itdDelayR.clear();
        spreadApL1.clear(); spreadApL2.clear();
        spreadApR1.clear(); spreadApR2.clear();
        preDelayL.clear(); preDelayR.clear();
        erDelayL.clear(); erDelayR.clear();
        galleryDelayL.clear(); galleryDelayR.clear();

        for (int i = 0; i < 4; ++i) { apL[i].clear(); apR[i].clear(); }
        for (int c = 0; c < 8; ++c) { fdnDelays[c].clear(); fdnLp[c].reset(); fdnHp[c].reset(); }
        shimmerL.clear(); shimmerR.clear();
        shimmerLpL.reset(); shimmerLpR.reset();
        headShadowL.reset(); headShadowR.reset();
        airDistL.reset(); airDistR.reset();
        erLpL.reset(); erLpR.reset();
        proxShelfL.reset(); proxShelfR.reset();
        elevShelfL.reset(); elevShelfR.reset();
        wallTiltL.reset(); wallTiltR.reset();
        wetLowCutL.reset(); wetLowCutR.reset();
        wetHighCutL.reset(); wetHighCutR.reset();
        wetBrightShelfL.reset(); wetBrightShelfR.reset();
        bassMonoLpL.reset(); bassMonoLpR.reset();
        galleryLpL.reset(); galleryLpR.reset();
        canopyHpL.reset(); canopyHpR.reset();

        envFast = envSlow = duckEnv = meterEnv = 0.0f;
        motionPhase = 0.0f;

        sPosX.reset(params.posX);
        sPosY.reset(params.posY);
        sPosZ.reset(params.posZ);

        sMicClose.reset(params.micCloseOn ? params.micClose : 0.0f);
        sMicTree.reset(params.micTreeOn ? params.micTree : 0.0f);
        sMicOutrig.reset(params.micOutrigOn ? params.micOutrig : 0.0f);
        sMicCanopy.reset(params.micCanopyOn ? params.micCanopy : 0.0f);
        sMicAmbient.reset(params.micAmbientOn ? params.micAmbient : 0.0f);
        sMicGallery.reset(params.micGalleryOn ? params.micGallery : 0.0f);

        sDecay.reset(params.decay);
        sWidth.reset(params.width);
        sSpread.reset(params.spread);
        sTone.reset(params.tone);
        sDucking.reset(params.ducking);
        sMix.reset(params.mix);
        sDamping.reset(params.damping);
        sShimmer.reset(params.shimmer);
        sTailMod.reset(params.tailMod);
        sCrossBounce.reset(params.crossBounce);
        sFreezeFade.reset(params.freeze ? 1.0f : 0.0f);
        sMotionRadius.reset(params.motionRadius);
        sMotionChaos.reset(params.motionChaos);

        const auto& st = getStageSpecs()[(size_t)std::clamp(params.stageType, 0, NumStageTypes - 1)];
        const auto& wl = getWallSpecs()[(size_t)std::clamp(params.wallMaterial, 0, NumWallMaterials - 1)];
        sStageSize.reset(st.sizeScale);
        sStageRt60.reset(st.baseRt60);
        sWallDamp.reset(wl.dampHz);
        sWallEr.reset(wl.erReflectivity * st.erGain);
        sPreDelay.reset(params.preDelayMs);
    }

    void updateParams(const DSPParams& p)
    {
        params = p;
        const auto& st = getStageSpecs()[(size_t)std::clamp(p.stageType, 0, NumStageTypes - 1)];
        const auto& wl = getWallSpecs()[(size_t)std::clamp(p.wallMaterial, 0, NumWallMaterials - 1)];

        sPosX.setTarget(std::clamp(p.posX, -1.0f, 1.0f));
        sPosY.setTarget(std::clamp(p.posY, 0.0f, 1.0f));
        sPosZ.setTarget(std::clamp(p.posZ, 0.0f, 1.0f));

        sMicClose.setTarget(p.micCloseOn ? std::clamp(p.micClose, 0.0f, 1.0f) : 0.0f);
        sMicTree.setTarget(p.micTreeOn ? std::clamp(p.micTree, 0.0f, 1.0f) : 0.0f);
        sMicOutrig.setTarget(p.micOutrigOn ? std::clamp(p.micOutrig, 0.0f, 1.0f) : 0.0f);
        sMicCanopy.setTarget(p.micCanopyOn ? std::clamp(p.micCanopy, 0.0f, 1.0f) : 0.0f);
        sMicAmbient.setTarget(p.micAmbientOn ? std::clamp(p.micAmbient, 0.0f, 1.0f) : 0.0f);
        sMicGallery.setTarget(p.micGalleryOn ? std::clamp(p.micGallery, 0.0f, 1.0f) : 0.0f);

        sDecay.setTarget(std::clamp(p.decay, 0.0f, 1.0f));
        sWidth.setTarget(std::clamp(p.width, 0.0f, 1.0f));
        sSpread.setTarget(std::clamp(p.spread, 0.0f, 1.0f));
        sTone.setTarget(std::clamp(p.tone, 0.0f, 1.0f));
        sDucking.setTarget(std::clamp(p.ducking, 0.0f, 1.0f));
        sMix.setTarget(std::clamp(p.mix, 0.0f, 1.0f));
        sDamping.setTarget(std::clamp(p.damping, 0.0f, 1.0f));
        sShimmer.setTarget(std::clamp(p.shimmer, 0.0f, 1.0f));
        sTailMod.setTarget(std::clamp(p.tailMod, 0.0f, 1.0f));
        sCrossBounce.setTarget(std::clamp(p.crossBounce, 0.0f, 1.0f));
        sFreezeFade.setTarget(p.freeze ? 1.0f : 0.0f);
        sMotionRadius.setTarget(std::clamp(p.motionRadius, 0.0f, 1.0f));
        sMotionChaos.setTarget(std::clamp(p.motionChaos, 0.0f, 1.0f));

        sStageSize.setTarget(st.sizeScale);
        sStageRt60.setTarget(st.baseRt60);
        sWallDamp.setTarget(wl.dampHz);
        sWallEr.setTarget(wl.erReflectivity * st.erGain);

        // Pre-delay shrinks realistically as Y pushes sound closer to the back wall
        float pdMs = p.preDelayMs;
        if (p.preDelaySync > SyncFree && p.preDelaySync < NumSyncDivs)
        {
            double bpm = std::clamp(p.hostBpm, 40.0, 260.0);
            double beatMs = 60000.0 / bpm;
            static const double mult[NumSyncDivs] = { 0.0, 0.0625, 0.125, 0.25, 0.5, 0.75, 1.0 };
            pdMs = (float)(beatMs * mult[p.preDelaySync]);
        }
        else
        {
            float distScale = std::clamp(1.0f - 0.78f * p.posY, 0.15f, 1.0f);
            pdMs = (pdMs + st.basePreDelayMs) * distScale;
        }
        sPreDelay.setTarget(std::clamp(pdMs, 0.5f, 550.0f));

        // Tone Shape EQ Biquads (Low Cut + High Cut + Brightness + Master Tone Tilt)
        wetLowCutL.setHighPass(p.lowCutHz, 0.7071f, sr);
        wetLowCutR.setHighPass(p.lowCutHz, 0.7071f, sr);

        // Master TONE gently shapes upper rolloff & air tilt without clashing with HIGH CUT
        float toneHighLimit = std::clamp(p.highCutHz * (0.42f + p.tone * 0.95f), 1400.0f, 20000.0f);
        wetHighCutL.setLowPass(toneHighLimit, 0.7071f, sr);
        wetHighCutR.setLowPass(toneHighLimit, 0.7071f, sr);

        float brightDb = ((std::clamp(p.brightness, 0.0f, 1.0f) - 0.5f) * 10.0f)
                       + ((std::clamp(p.tone, 0.0f, 1.0f) - 0.5f) * 5.0f);
        wetBrightShelfL.setHighShelf(3400.0f, std::clamp(brightDb, -9.0f, 9.0f), sr);
        wetBrightShelfR.setHighShelf(3400.0f, std::clamp(brightDb, -9.0f, 9.0f), sr);

        // Proximity warm bass boost when close to front mic (Y near 0)
        float closeAmt = std::max(0.0f, 1.0f - (p.posY * 2.1f));
        float proxDb = closeAmt * p.proximity * 6.5f;
        proxShelfL.setLowShelf(145.0f, proxDb, sr);
        proxShelfR.setLowShelf(145.0f, proxDb, sr);

        // Wall spectral tilt
        float wallTiltDb = wl.brightTilt * 5.5f;
        wallTiltL.setHighShelf(3400.0f, wallTiltDb, sr);
        wallTiltR.setHighShelf(3400.0f, wallTiltDb, sr);
    }

    void processBlock(float* left, float* right, int numSamples)
    {
        if (numSamples <= 0) return;

        const auto& st = getStageSpecs()[(size_t)std::clamp(params.stageType, 0, NumStageTypes - 1)];
        const float apGain = std::clamp(st.diffusion * 0.72f, 0.30f, 0.72f);
        const float motionInc = kTwoPi * std::clamp(params.motionRate, 0.05f, 2.5f) / (float)sr;
        const float phaseRad = params.motionPhase * (kPi / 180.0f);

        static const float erTimesL[4] = { 6.7f, 14.3f, 22.9f, 34.1f };
        static const float erTimesR[4] = { 8.3f, 16.9f, 26.3f, 37.9f };
        static const float erGains[4]  = { 0.44f, 0.33f, 0.24f, 0.16f };

        float lastEffX = params.posX;
        float lastEffY = params.posY;
        float lastEffZ = params.posZ;
        float lastDuck = 0.0f;

        for (int i = 0; i < numSamples; ++i)
        {
            const float dryL = left[i];
            const float dryR = right[i];
            const float absIn = 0.5f * (std::abs(dryL) + std::abs(dryR));

            float pX = sPosX.next();
            float pY = sPosY.next();
            float pZ = sPosZ.next();

            float gClose   = sMicClose.next();
            float gTree    = sMicTree.next();
            float gOutrig  = sMicOutrig.next();
            float gCanopy  = sMicCanopy.next();
            float gAmbient = sMicAmbient.next();
            float gGallery = sMicGallery.next();

            float decay      = sDecay.next();
            float width      = sWidth.next();
            float spread     = sSpread.next();
            float tone       = sTone.next();
            float duckAmt    = sDucking.next();
            float mix        = sMix.next();
            float dampKnob   = sDamping.next();
            float shimmerAmt = sShimmer.next();
            float modAmt     = sTailMod.next();
            float crossAmt   = sCrossBounce.next();
            float freezeFade = sFreezeFade.next();
            float stageSize  = sStageSize.next();
            float stageRt60  = sStageRt60.next();
            float wallDampHz = sWallDamp.next();
            float wallErGain = sWallEr.next();
            float preDelayMs = sPreDelay.next();
            float mRadius    = sMotionRadius.next();
            float mChaos     = sMotionChaos.next();

            // 1. 3D Auto-Motion Engine (Off / Orbit / Spin / Random)
            float effX = pX;
            float effY = pY;
            float effZ = pZ;
            if (params.motionType != MotionOff)
            {
                motionPhase += motionInc;
                if (motionPhase >= kTwoPi * 64.0f) motionPhase -= kTwoPi * 64.0f;

                float ph = motionPhase + phaseRad;
                float chaosX = mChaos * 0.28f * (std::sin(ph * 1.732f) * 0.6f + std::cos(ph * 2.618f) * 0.4f);
                float chaosY = mChaos * 0.20f * (std::cos(ph * 1.414f) * 0.6f + std::sin(ph * 2.236f) * 0.4f);
                float chaosZ = mChaos * 0.18f * std::sin(ph * 1.272f);

                if (params.motionType == MotionOrbit)
                {
                    float rx = mRadius * 0.68f;
                    float ry = mRadius * 0.36f;
                    effX = std::clamp(pX + std::cos(ph) * rx + chaosX, -0.98f, 0.98f);
                    effY = std::clamp(pY + std::sin(ph) * ry + chaosY,  0.00f, 0.98f);
                    effZ = std::clamp(pZ + chaosZ, 0.0f, 1.0f);
                }
                else if (params.motionType == MotionSpin)
                {
                    float r = mRadius * 0.78f;
                    effX = std::clamp(std::cos(ph) * r + chaosX, -0.98f, 0.98f);
                    effY = std::clamp(0.50f + std::sin(ph) * (r * 0.48f) + chaosY, 0.02f, 0.98f);
                    effZ = std::clamp(pZ + std::sin(ph * 0.5f) * (mRadius * 0.28f) + chaosZ, 0.0f, 1.0f);
                }
                else if (params.motionType == MotionRandom)
                {
                    float r = mRadius * 0.72f;
                    float wx = 0.50f * std::sin(ph * 0.71f) + 0.32f * std::cos(ph * 1.37f) + 0.18f * std::sin(ph * 2.43f);
                    float wy = 0.50f * std::cos(ph * 0.89f) + 0.32f * std::sin(ph * 1.63f) + 0.18f * std::cos(ph * 2.11f);
                    effX = std::clamp(pX + wx * r + chaosX, -0.98f, 0.98f);
                    effY = std::clamp(pY + wy * (r * 0.44f) + chaosY, 0.00f, 0.98f);
                    effZ = std::clamp(pZ + (0.5f * std::sin(ph * 0.97f) * mRadius * 0.30f) + chaosZ, 0.0f, 1.0f);
                }
            }
            lastEffX = effX;
            lastEffY = effY;
            lastEffZ = effZ;

            // 2. Transient Bypass + Smart Ducking Envelopes
            envFast += (absIn > envFast ? fastAtk : fastRel) * (absIn - envFast);
            envSlow += (absIn > envSlow ? slowAtk : slowRel) * (absIn - envSlow);
            float transientRatio = std::max(0.0f, envFast - envSlow);
            float transientDuck = 1.0f / (1.0f + transientRatio * params.transientBypass * 18.0f);

            duckEnv += (absIn > duckEnv ? duckAtk : duckRel) * (absIn - duckEnv);
            float smartDuckGain = 1.0f / (1.0f + duckEnv * duckAmt * 15.0f);
            lastDuck = 1.0f - smartDuckGain;
            meterEnv += (absIn > meterEnv ? fastAtk : meterRel) * (absIn - meterEnv);

            // 3. Direct Path 3D Spatializer (Zero Raw Dry Leak + Strong Front-to-Back Y-Axis!)
            float panNorm = (effX + 1.0f) * 0.5f;
            float panL = std::cos(panNorm * kPi * 0.5f);
            float panR = std::sin(panNorm * kPi * 0.5f);

            // Phase-safe SPREAD: 0% = crisp point source, 100% = wide allpass-decorrelated ensemble
            float monoIn = 0.5f * (dryL + dryR);
            float pointL = monoIn * panL * 1.4142f;
            float pointR = monoIn * panR * 1.4142f;

            float decL = spreadApL2.process(spreadApL1.process(dryL, 0.55f), 0.45f);
            float decR = spreadApR2.process(spreadApR1.process(dryR, 0.55f), 0.45f);
            float wideL = (dryL * 0.55f + decL * 0.45f) * (0.35f + 0.65f * panL * 1.4142f);
            float wideR = (dryR * 0.55f + decR * 0.45f) * (0.35f + 0.65f * panR * 1.4142f);

            float directL = pointL * (1.0f - spread) + wideL * spread;
            float directR = pointR * (1.0f - spread) + wideR * spread;

            // ITD Micro-Delay + Head Shadowing
            itdDelayL.push(directL);
            itdDelayR.push(directR);
            if (params.headShadow)
            {
                float maxItdSamples = (float)(sr * 0.00048);
                float delayL = (effX > 0.0f) ? (effX * maxItdSamples) : 0.0f;
                float delayR = (effX < 0.0f) ? (-effX * maxItdSamples) : 0.0f;
                directL = itdDelayL.readLinear(1.0f + delayL);
                directR = itdDelayR.readLinear(1.0f + delayR);

                if ((i & 7) == 0)
                {
                    float hsCutL = (effX > 0.0f) ? (19000.0f - effX * 14500.0f) : 19500.0f;
                    float hsCutR = (effX < 0.0f) ? (19000.0f + effX * 14500.0f) : 19500.0f;
                    headShadowL.setCutoff(hsCutL, sr);
                    headShadowR.setCutoff(hsCutR, sr);
                }
                directL = headShadowL.process(directL);
                directR = headShadowR.process(directR);
            }

            // Update dynamic Z-Elevation shelf & strong 12dB/oct Y-Distance Air Absorption every 16 samples
            if ((i & 15) == 0)
            {
                // Real-time Z-Height elevation EQ (works live even during 3D Motion!)
                float elevDb = (effZ - 0.30f) * 6.5f;
                elevShelfL.setHighShelf(4800.0f, elevDb, sr);
                elevShelfR.setHighShelf(4800.0f, elevDb, sr);

                // Dramatic, unmistakable Y-Distance Air Absorption: 19kHz at Front (Y=0) -> 2.3kHz at Back Wall (Y=1)!
                float yCurve = effY * effY * 0.45f + effY * 0.55f;
                float distCutoff = 19500.0f * std::pow(2300.0f / 19500.0f, yCurve);
                distCutoff = std::clamp(distCutoff * (0.75f + 0.50f * tone), 1600.0f, 19800.0f);
                airDistL.setLowPass(distCutoff, 0.7071f, sr);
                airDistR.setLowPass(distCutoff, 0.7071f, sr);

                float erCut = std::clamp(wallDampHz * (0.40f + 0.85f * tone) * (1.25f - 0.55f * dampKnob), 850.0f, 18500.0f);
                erLpL.setCutoff(erCut, sr);
                erLpR.setCutoff(erCut, sr);
            }

            // Apply Proximity Bass + Z-Elevation to stage feed, then Air Absorption + -12dB distance attenuation for CLOSE mic
            float stageFeedL = elevShelfL.process(proxShelfL.process(directL));
            float stageFeedR = elevShelfR.process(proxShelfR.process(directR));

            // Close mic drops smoothly ~ -10.5 dB (1.0 -> 0.30) and loses air highs as orb recedes to Back Wall
            float closeDistGain = 1.0f / (1.0f + effY * 2.35f);
            float closeMicL = airDistL.process(stageFeedL) * closeDistGain;
            float closeMicR = airDistR.process(stageFeedR) * closeDistGain;

            // 4. Pre-Delay + Transient Bypass Send into Room/Hall Engine
            // Pushing orb further back (Y=1) feeds richer energy into hall mics (Tree/Outrig/Canopy/Ambient/Gallery)!
            float hallSendBoost = 0.72f + effY * 1.18f;
            float sendScale = transientDuck * (1.0f - freezeFade) * hallSendBoost;
            preDelayL.push(stageFeedL * sendScale);
            preDelayR.push(stageFeedR * sendScale);

            float pdSamples = preDelayMs * (float)(sr * 0.001);
            float revInL = preDelayL.readLinear(pdSamples);
            float revInR = preDelayR.readLinear(pdSamples);

            // 5. Early Reflections with Y-Axis Back-Wall Coupling + Z-Height Ceiling Shift
            erDelayL.push(revInL);
            erDelayR.push(revInR);

            float erCenterL = 0.0f, erCenterR = 0.0f;
            float erWideL   = 0.0f, erWideR   = 0.0f;
            float erCanopyL = 0.0f, erCanopyR = 0.0f;

            // Back-wall reflection gets tighter and stronger as effY -> 1.0!
            float yBackTight = 1.15f - 0.45f * effY;
            float zCeilTight = 1.18f - 0.48f * effZ;
            float erScale = (float)(sr * 0.001) * std::clamp(stageSize, 0.35f, 1.9f);
            float leftWallShift  = 1.0f + effX * 0.28f;
            float rightWallShift = 1.0f - effX * 0.28f;

            for (int t = 0; t < 4; ++t)
            {
                float tapL = erDelayL.readLinear(erTimesL[t] * erScale * leftWallShift * yBackTight);
                float tapR = erDelayR.readLinear(erTimesR[t] * erScale * rightWallShift * yBackTight);
                float resSign = (t & 1) ? -1.0f : 1.0f;
                float modTapL = tapL * erGains[t] * (1.0f + st.modalRes * 0.25f * resSign);
                float modTapR = tapR * erGains[t] * (1.0f - st.modalRes * 0.25f * resSign);

                if (t < 2)
                {
                    // Front/Center Decca Tree early reflections
                    erCenterL += modTapL;
                    erCenterR += modTapR;
                }
                else
                {
                    // Wide Outrigger side-wall & back-wall reflections
                    erWideL += modTapL;
                    erWideR += modTapR;
                }
            }

            // Overhead Canopy reflection tap driven by Z-Height!
            erCanopyL = erDelayL.readLinear(11.4f * erScale * zCeilTight) * (0.45f + 0.55f * effZ);
            erCanopyR = erDelayR.readLinear(13.1f * erScale * zCeilTight) * (0.45f + 0.55f * effZ);

            float erTreeL = wallTiltL.process(erLpL.process((erCenterL * 0.85f + erCenterR * 0.25f) * wallErGain));
            float erTreeR = wallTiltR.process(erLpR.process((erCenterR * 0.85f + erCenterL * 0.25f) * wallErGain));

            float erOutL = (erWideL * (1.0f - crossAmt * 0.45f) + erWideR * (crossAmt * 0.72f)) * wallErGain;
            float erOutR = (erWideR * (1.0f - crossAmt * 0.45f) + erWideL * (crossAmt * 0.72f)) * wallErGain;

            // 6. Allpass Diffusers + 8-Channel Modulated Hadamard FDN
            float diffL = revInL + (erTreeL + erOutL) * 0.28f;
            float diffR = revInR + (erTreeR + erOutR) * 0.28f;
            for (int a = 0; a < 4; ++a)
            {
                diffL = apL[a].process(diffL, apGain);
                diffR = apR[a].process(diffR, apGain);
            }

            float rt60 = std::clamp(stageRt60 * (0.28f + decay * 1.65f), 0.16f, 22.0f);
            if ((i & 15) == 0)
            {
                float dampFactor = std::clamp(1.38f - dampKnob * 0.92f, 0.22f, 1.38f);
                float fdnDamp = std::clamp(wallDampHz * (0.35f + tone * 0.95f) * dampFactor, 650.0f, 18500.0f);
                fdnDamp = fdnDamp * (1.0f - freezeFade) + 17500.0f * freezeFade;
                for (int c = 0; c < 8; ++c)
                    fdnLp[c].setCutoff(fdnDamp, sr);
            }

            float fdnRead[8];
            const float modExcursion = modAmt * st.modDepthScale * 14.0f * (float)(sr / 44100.0);
            const float baseModRate  = (0.28f + modAmt * 0.65f) * kTwoPi / (float)sr;

            for (int c = 0; c < 8; ++c)
            {
                fdnLfoPhase[c] += baseModRate * (0.83f + 0.06f * (float)c);
                if (fdnLfoPhase[c] >= kTwoPi) fdnLfoPhase[c] -= kTwoPi;

                float modOffset = std::sin(fdnLfoPhase[c]) * modExcursion;
                float dLen = fdnBaseSamples[c] * stageSize + modOffset;

                float x = fdnDelays[c].readLinear(dLen);
                x = fdnLp[c].process(x);
                x = fdnHp[c].process(x);

                float chSec = std::max(0.01f, (fdnBaseSamples[c] * stageSize) / (float)sr);
                float gRt = std::pow(10.0f, -3.0f * chSec / rt60);
                // True infinite hold (0.99985) on FREEZE
                float gFinal = gRt * (1.0f - freezeFade) + 0.99985f * freezeFade;
                fdnRead[c] = x * gFinal;
            }

            float shimL = shimmerLpL.process(shimmerL.process(0.25f * (fdnRead[0] + fdnRead[2] + fdnRead[4] + fdnRead[6])));
            float shimR = shimmerLpR.process(shimmerR.process(0.25f * (fdnRead[1] + fdnRead[3] + fdnRead[5] + fdnRead[7])));
            float shimGain = shimmerAmt * 0.28f * (1.0f - freezeFade * 0.85f);

            // Fast 8x8 Orthogonal Hadamard Mixing Matrix
            float h[8];
            float a0 = fdnRead[0] + fdnRead[1], a1 = fdnRead[0] - fdnRead[1];
            float a2 = fdnRead[2] + fdnRead[3], a3 = fdnRead[2] - fdnRead[3];
            float a4 = fdnRead[4] + fdnRead[5], a5 = fdnRead[4] - fdnRead[5];
            float a6 = fdnRead[6] + fdnRead[7], a7 = fdnRead[6] - fdnRead[7];

            float b0 = a0 + a2, b1 = a1 + a3, b2 = a0 - a2, b3 = a1 - a3;
            float b4 = a4 + a6, b5 = a5 + a7, b6 = a4 - a6, b7 = a5 - a7;

            constexpr float invSqrt8 = 0.35355339059f;
            h[0] = (b0 + b4) * invSqrt8;
            h[1] = (b1 + b5) * invSqrt8;
            h[2] = (b2 + b6) * invSqrt8;
            h[3] = (b3 + b7) * invSqrt8;
            h[4] = (b0 - b4) * invSqrt8;
            h[5] = (b1 - b5) * invSqrt8;
            h[6] = (b2 - b6) * invSqrt8;
            h[7] = (b3 - b7) * invSqrt8;

            for (int c = 0; c < 8; ++c)
            {
                float inCh = (c & 1) ? (diffR * 0.36f + shimR * shimGain)
                                     : (diffL * 0.36f + shimL * shimGain);
                float nextVal = h[c] + inCh;
                if (nextVal > 1.7f || nextVal < -1.7f)
                    nextVal = std::tanh(nextVal * 0.58f) * 1.7f;
                fdnDelays[c].push(nextVal);
            }

            // 7. 6 Virtual Stage Mic Mixer Taps (Zero Extra CPU!)
            const float tailScale = (params.wallMaterial == WallOpenAir) ? 0.32f : 1.0f;

            // MIC 2: TREE (Decca Tree: focused center ER + warm early body from FDN ch 0/1)
            float micTreeL = (erTreeL * 0.72f + fdnRead[0] * 0.38f * tailScale);
            float micTreeR = (erTreeR * 0.72f + fdnRead[1] * 0.38f * tailScale);

            // MIC 3: OUTRIG (Wide stereo side walls + extra stereo spread from FDN ch 2/3)
            float outRawL = erOutL * 0.80f + (fdnRead[2] - fdnRead[3] * 0.45f) * 0.42f * tailScale;
            float outRawR = erOutR * 0.80f + (fdnRead[3] - fdnRead[2] * 0.45f) * 0.42f * tailScale;

            // MIC 4: CANOPY (Overhead bright ceiling air - rises with Z-Height!)
            float canGainZ = 0.55f + 0.75f * effZ;
            float micCanL = canopyHpL.process(erCanopyL * 0.65f + fdnRead[4] * 0.34f * tailScale) * canGainZ;
            float micCanR = canopyHpR.process(erCanopyR * 0.65f + fdnRead[5] * 0.34f * tailScale) * canGainZ;

            // MIC 5: AMBIENT (Mid-rear diffuse hall bloom from FDN ch 4,5,6,7)
            float micAmbL = 0.42f * (fdnRead[0] - fdnRead[2] + fdnRead[4] - fdnRead[6]) * tailScale;
            float micAmbR = 0.42f * (fdnRead[1] - fdnRead[3] + fdnRead[5] - fdnRead[7]) * tailScale;

            // MIC 6: GALLERY (Far back balcony - extra 34ms delay + warm LP deep tail)
            float galInL = 0.44f * (fdnRead[4] + fdnRead[6] - fdnRead[2]) * tailScale;
            float galInR = 0.44f * (fdnRead[5] + fdnRead[7] - fdnRead[3]) * tailScale;
            galleryDelayL.push(galInL);
            galleryDelayR.push(galInR);
            float galDelSmp = (float)(sr * 0.034) * std::clamp(stageSize, 0.4f, 1.8f);
            float micGalL = galleryLpL.process(galleryDelayL.readLinear(galDelSmp));
            float micGalR = galleryLpR.process(galleryDelayR.readLinear(galDelSmp));

            // Sum the 5 hall mics with normalized loudness balance
            float hallL = micTreeL * gTree
                        + outRawL  * gOutrig
                        + micCanL  * gCanopy
                        + micAmbL  * gAmbient
                        + micGalL  * gGallery;
            float hallR = micTreeR * gTree
                        + outRawR  * gOutrig
                        + micCanR  * gCanopy
                        + micAmbR  * gAmbient
                        + micGalR  * gGallery;

            // Gentle automatic gain trim so turning on all 6 mics never overloads
            float activeMicWeight = gTree + gOutrig + gCanopy + gAmbient + gGallery;
            float micNorm = (activeMicWeight > 1.45f) ? (1.45f / activeMicWeight) : 1.0f;
            float wetL = hallL * micNorm * 1.55f;
            float wetR = hallR * micNorm * 1.55f;

            // 8. Tone Shape EQ Filter Chain (Low Cut -> High Cut -> Brightness/Tone Shelf)
            wetL = wetBrightShelfL.process(wetHighCutL.process(wetLowCutL.process(wetL)));
            wetR = wetBrightShelfR.process(wetHighCutR.process(wetLowCutR.process(wetR)));

            // 9. Stereo Width (Mid-Side)
            float mid  = 0.5f * (wetL + wetR);
            float side = 0.5f * (wetL - wetR) * (width * 1.65f);
            wetL = mid + side;
            wetR = mid - side;

            // 10. Mono-Safe Bass (<150Hz summed to mono)
            if (params.bassMono)
            {
                float loL = bassMonoLpL.process(wetL);
                float loR = bassMonoLpR.process(wetR);
                float hiL = wetL - loL;
                float hiR = wetR - loR;
                float loMono = 0.5f * (loL + loR);
                wetL = loMono + hiL;
                wetR = loMono + hiR;
            }

            // 11. Smart Ducking + Distance-Coupled Mix (Zero Raw Dry Leak!)
            wetL *= smartDuckGain;
            wetR *= smartDuckGain;

            // As Y moves from Front (0) to Back Wall (1), hall presence grows dramatically!
            // At Y=0: dry/close dominates; at Y=1: wet hall smoothly takes over up to 85%+.
            float yWetPush = effY * 0.55f * (0.35f + 0.65f * mix);
            float effectiveWet = std::clamp(mix * (0.55f + 0.45f * effY) + yWetPush, 0.0f, 1.0f);

            float directGain = std::cos(effectiveWet * kPi * 0.5f) * gClose;
            float wetGain    = std::sin(effectiveWet * kPi * 0.5f) * 1.85f;

            // When MIX=0, still keep full 3D X/Y/Z positioning active on Close Mic!
            left[i]  = closeMicL * directGain + wetL * wetGain;
            right[i] = closeMicR * directGain + wetR * wetGain;
        }

        uiInputLevel.store(std::clamp(meterEnv * 3.5f, 0.0f, 1.0f), std::memory_order_relaxed);
        uiActiveX.store(lastEffX, std::memory_order_relaxed);
        uiActiveY.store(lastEffY, std::memory_order_relaxed);
        uiActiveZ.store(lastEffZ, std::memory_order_relaxed);
        uiMotionPhase.store(motionPhase, std::memory_order_relaxed);
        uiDuckAmount.store(std::clamp(lastDuck * 2.2f, 0.0f, 1.0f), std::memory_order_relaxed);
    }

    float getInputLevel()  const { return uiInputLevel.load(std::memory_order_relaxed); }
    float getActiveX()     const { return uiActiveX.load(std::memory_order_relaxed); }
    float getActiveY()     const { return uiActiveY.load(std::memory_order_relaxed); }
    float getActiveZ()     const { return uiActiveZ.load(std::memory_order_relaxed); }
    float getMotionPhase() const { return uiMotionPhase.load(std::memory_order_relaxed); }
    float getDuckAmount()  const { return uiDuckAmount.load(std::memory_order_relaxed); }

private:
    double sr = 44100.0;
    DSPParams params;

    SmoothParam sPosX, sPosY, sPosZ;
    SmoothParam sMicClose, sMicTree, sMicOutrig, sMicCanopy, sMicAmbient, sMicGallery;
    SmoothParam sDecay, sWidth, sSpread, sTone, sDucking, sMix;
    SmoothParam sDamping, sShimmer, sTailMod, sCrossBounce, sFreezeFade;
    SmoothParam sStageSize, sStageRt60, sWallDamp, sWallEr, sPreDelay;
    SmoothParam sMotionRadius, sMotionChaos;

    FastDelay itdDelayL, itdDelayR;
    AllpassDiffuser spreadApL1, spreadApL2, spreadApR1, spreadApR2;
    FastDelay preDelayL, preDelayR;
    FastDelay erDelayL, erDelayR;
    FastDelay galleryDelayL, galleryDelayR;

    AllpassDiffuser apL[4], apR[4];
    FastDelay fdnDelays[8];
    float fdnBaseSamples[8] = {};
    float fdnLfoPhase[8] = {};
    OnePoleLP fdnLp[8];
    OnePoleHP fdnHp[8];

    OctaveShimmer shimmerL, shimmerR;
    OnePoleLP shimmerLpL, shimmerLpR;

    OnePoleLP headShadowL, headShadowR;
    BiquadFilter airDistL, airDistR;
    OnePoleLP erLpL, erLpR;
    BiquadFilter proxShelfL, proxShelfR;
    BiquadFilter elevShelfL, elevShelfR;
    BiquadFilter wallTiltL, wallTiltR;
    BiquadFilter wetLowCutL, wetLowCutR;
    BiquadFilter wetHighCutL, wetHighCutR;
    BiquadFilter wetBrightShelfL, wetBrightShelfR;
    OnePoleLP bassMonoLpL, bassMonoLpR;
    OnePoleLP galleryLpL, galleryLpR;
    OnePoleHP canopyHpL, canopyHpR;

    float fastAtk = 0.01f, fastRel = 0.001f;
    float slowAtk = 0.002f, slowRel = 0.0005f;
    float duckAtk = 0.01f, duckRel = 0.001f;
    float meterRel = 0.001f;
    float envFast = 0.0f, envSlow = 0.0f, duckEnv = 0.0f, meterEnv = 0.0f;
    float motionPhase = 0.0f;

    std::atomic<float> uiInputLevel  { 0.0f };
    std::atomic<float> uiActiveX     { 0.0f };
    std::atomic<float> uiActiveY     { 0.0f };
    std::atomic<float> uiActiveZ     { 0.0f };
    std::atomic<float> uiMotionPhase { 0.0f };
    std::atomic<float> uiDuckAmount  { 0.0f };
};

} // namespace Vortex
