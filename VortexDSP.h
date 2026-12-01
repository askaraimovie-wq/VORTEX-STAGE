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
        { "Scoring Stage",   1.00f, 1.90f, 0.88f, 0.80f, 0.75f, 20.0f, 0.10f },
        { "Concert Hall",    1.36f, 2.75f, 0.78f, 0.85f, 0.85f, 28.0f, 0.14f },
        { "Cathedral",       1.85f, 5.20f, 0.72f, 0.90f, 1.00f, 42.0f, 0.20f },
        { "Temple Mandapam", 1.54f, 3.60f, 1.05f, 0.72f, 0.60f, 32.0f, 0.36f },
        { "Arena / Stadium", 2.10f, 4.10f, 0.68f, 0.82f, 0.90f, 58.0f, 0.18f },
        { "Cave / Canyon",   1.92f, 4.70f, 0.82f, 0.70f, 0.75f, 48.0f, 0.42f },
        { "Deep Space",      2.35f, 9.80f, 0.35f, 0.96f, 1.25f, 65.0f, 0.25f }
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
    // Main 3D Stage
    float posX = 0.28f;             // -1..1
    float posY = 0.42f;             // 0 (mic) .. 1 (back wall)
    float posZ = 0.32f;             // 0 (floor) .. 1 (ceiling)
    int   stageType = StageScoringStage;
    int   wallMaterial = WallWood;

    // Main 6 Knobs + Freeze
    float depth = 0.55f;            // 0..1
    float width = 0.78f;            // 0..1
    float spread = 0.40f;           // 0..1
    float air = 0.62f;              // 0..1
    float ducking = 0.20f;          // 0..1
    float mix = 0.38f;              // 0..1
    bool  freeze = false;

    // Tone Shape & EQ Filter (Tone & Motion Control Page)
    float lowCutHz = 130.0f;        // 20..600 Hz (Abbey Road mud cleaner)
    float highCutHz = 12500.0f;     // 1500..20000 Hz (smooth wet roll-off)
    float damping = 0.42f;          // 0..1 (reverb tail HF decay damping)
    float brightness = 0.56f;       // 0..1 (0.5 = neutral, presence shelf)

    // 3D Motion Section (Tone & Motion Control Page)
    int   motionType = MotionOff;   // Off / Orbit / Spin / Random
    float motionRate = 0.30f;       // 0.05..2.5 Hz
    float motionRadius = 0.42f;     // 0..1
    float motionChaos = 0.22f;      // 0..1 (organic wander modulation)
    float motionPhase = 0.0f;       // 0..360 degrees

    // Space & Pro FX Controls
    float proximity = 0.35f;        // 0..1 (warm mic bass when close)
    float transientBypass = 0.24f;  // 0..1 (punch saver)
    float crossBounce = 0.36f;      // 0..1 (opposite wall cross-stage bounce)
    float preDelayMs = 18.0f;       // 0..150 ms
    int   preDelaySync = SyncFree;  // BPM sync division
    float tailMod = 0.32f;          // 0..1 (Valhalla-style lush chorus tail)
    float shimmer = 0.0f;           // 0..1 (+1 octave shimmer)
    bool  headShadow = true;        // binaural contralateral LP + ITD
    bool  bassMono = true;          // <120Hz wet summed to mono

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

        sPosX.setSampleRate(sr, 22.0f);
        sPosY.setSampleRate(sr, 22.0f);
        sPosZ.setSampleRate(sr, 22.0f);
        sDepth.setSampleRate(sr, 25.0f);
        sWidth.setSampleRate(sr, 25.0f);
        sSpread.setSampleRate(sr, 25.0f);
        sAir.setSampleRate(sr, 25.0f);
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
        spreadDelayL.init((int)(sr * 0.035));
        spreadDelayR.init((int)(sr * 0.035));
        preDelayL.init((int)(sr * 0.65));
        preDelayR.init((int)(sr * 0.65));
        erDelayL.init((int)(sr * 0.30));
        erDelayR.init((int)(sr * 0.30));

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
            fdnHp[c].setCutoff(45.0f, sr);
        }

        shimmerL.init(sr);
        shimmerR.init(sr);
        shimmerLpL.setCutoff(6500.0f, sr);
        shimmerLpR.setCutoff(6500.0f, sr);

        bassMonoLpL.setCutoff(120.0f, sr);
        bassMonoLpR.setCutoff(120.0f, sr);

        fastAtk = 1.0f - std::exp(-1.0f / (float)(sr * 0.0015));
        fastRel = 1.0f - std::exp(-1.0f / (float)(sr * 0.035));
        slowAtk = 1.0f - std::exp(-1.0f / (float)(sr * 0.045));
        slowRel = 1.0f - std::exp(-1.0f / (float)(sr * 0.140));
        duckAtk = 1.0f - std::exp(-1.0f / (float)(sr * 0.004));
        duckRel = 1.0f - std::exp(-1.0f / (float)(sr * 0.180));
        meterRel = 1.0f - std::exp(-1.0f / (float)(sr * 0.080));

        reset();
    }

    void reset()
    {
        itdDelayL.clear(); itdDelayR.clear();
        spreadDelayL.clear(); spreadDelayR.clear();
        preDelayL.clear(); preDelayR.clear();
        erDelayL.clear(); erDelayR.clear();
        for (int i = 0; i < 4; ++i) { apL[i].clear(); apR[i].clear(); }
        for (int c = 0; c < 8; ++c) { fdnDelays[c].clear(); fdnLp[c].reset(); fdnHp[c].reset(); }
        shimmerL.clear(); shimmerR.clear();
        shimmerLpL.reset(); shimmerLpR.reset();
        headShadowL.reset(); headShadowR.reset();
        airLpL.reset(); airLpR.reset();
        erLpL.reset(); erLpR.reset();
        proxShelfL.reset(); proxShelfR.reset();
        elevShelfL.reset(); elevShelfR.reset();
        wallTiltL.reset(); wallTiltR.reset();
        wetLowCutL.reset(); wetLowCutR.reset();
        wetHighCutL.reset(); wetHighCutR.reset();
        wetBrightShelfL.reset(); wetBrightShelfR.reset();
        bassMonoLpL.reset(); bassMonoLpR.reset();

        envFast = envSlow = duckEnv = meterEnv = 0.0f;
        motionPhase = 0.0f;

        sPosX.reset(params.posX);
        sPosY.reset(params.posY);
        sPosZ.reset(params.posZ);
        sDepth.reset(params.depth);
        sWidth.reset(params.width);
        sSpread.reset(params.spread);
        sAir.reset(params.air);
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
        sDepth.setTarget(std::clamp(p.depth, 0.0f, 1.0f));
        sWidth.setTarget(std::clamp(p.width, 0.0f, 1.0f));
        sSpread.setTarget(std::clamp(p.spread, 0.0f, 1.0f));
        sAir.setTarget(std::clamp(p.air, 0.0f, 1.0f));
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
            pdMs = pdMs + st.basePreDelayMs * (1.0f - 0.55f * p.posY);
        }
        sPreDelay.setTarget(std::clamp(pdMs, 0.5f, 550.0f));

        // Tone Shape EQ Biquads (Low Cut + High Cut + Brightness Shelf)
        wetLowCutL.setHighPass(p.lowCutHz, 0.7071f, sr);
        wetLowCutR.setHighPass(p.lowCutHz, 0.7071f, sr);

        wetHighCutL.setLowPass(p.highCutHz, 0.7071f, sr);
        wetHighCutR.setLowPass(p.highCutHz, 0.7071f, sr);

        float brightDb = (std::clamp(p.brightness, 0.0f, 1.0f) - 0.5f) * 12.0f; // -6dB .. +6dB
        wetBrightShelfL.setHighShelf(3600.0f, brightDb, sr);
        wetBrightShelfR.setHighShelf(3600.0f, brightDb, sr);

        // Proximity warm bass boost when close to front mic
        float closeAmt = std::max(0.0f, 1.0f - (p.posY * 1.9f));
        float proxDb = closeAmt * p.proximity * 6.5f;
        proxShelfL.setLowShelf(145.0f, proxDb, sr);
        proxShelfR.setLowShelf(145.0f, proxDb, sr);

        // Z-Height elevation high shelf
        float elevDb = (p.posZ - 0.35f) * 5.0f;
        elevShelfL.setHighShelf(5200.0f, elevDb, sr);
        elevShelfR.setHighShelf(5200.0f, elevDb, sr);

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

        static const float erTimesL[4] = { 7.3f, 14.9f, 23.1f, 34.7f };
        static const float erTimesR[4] = { 9.1f, 17.3f, 26.9f, 38.3f };
        static const float erGains[4]  = { 0.42f, 0.32f, 0.24f, 0.16f };

        float lastEffX = params.posX;
        float lastEffY = params.posY;
        float lastEffZ = params.posZ;

        for (int i = 0; i < numSamples; ++i)
        {
            const float dryL = left[i];
            const float dryR = right[i];
            const float absIn = 0.5f * (std::abs(dryL) + std::abs(dryR));

            float pX = sPosX.next();
            float pY = sPosY.next();
            float pZ = sPosZ.next();
            float depth = sDepth.next();
            float width = sWidth.next();
            float spread = sSpread.next();
            float air = sAir.next();
            float duckAmt = sDucking.next();
            float mix = sMix.next();
            float dampKnob = sDamping.next();
            float shimmerAmt = sShimmer.next();
            float modAmt = sTailMod.next();
            float crossAmt = sCrossBounce.next();
            float freezeFade = sFreezeFade.next();
            float stageSize = sStageSize.next();
            float stageRt60 = sStageRt60.next();
            float wallDampHz = sWallDamp.next();
            float wallErGain = sWallEr.next();
            float preDelayMs = sPreDelay.next();
            float mRadius = sMotionRadius.next();
            float mChaos  = sMotionChaos.next();

            // 1. 3D Motion Engine (Off / Orbit / Spin / Random with Rate, Radius, Chaos, Phase)
            float effX = pX;
            float effY = pY;
            float effZ = pZ;
            if (params.motionType != MotionOff)
            {
                motionPhase += motionInc;
                if (motionPhase >= kTwoPi * 64.0f) motionPhase -= kTwoPi * 64.0f;

                float ph = motionPhase + phaseRad;
                // Organic chaos perturbation (irrational harmonic ratios)
                float chaosX = mChaos * 0.28f * (std::sin(ph * 1.732f) * 0.6f + std::cos(ph * 2.618f) * 0.4f);
                float chaosY = mChaos * 0.20f * (std::cos(ph * 1.414f) * 0.6f + std::sin(ph * 2.236f) * 0.4f);
                float chaosZ = mChaos * 0.16f * std::sin(ph * 1.272f);

                if (params.motionType == MotionOrbit)
                {
                    float rx = mRadius * 0.68f;
                    float ry = mRadius * 0.34f;
                    effX = std::clamp(pX + std::cos(ph) * rx + chaosX, -0.98f, 0.98f);
                    effY = std::clamp(pY + std::sin(ph) * ry + chaosY,  0.04f, 0.96f);
                    effZ = std::clamp(pZ + chaosZ, 0.0f, 1.0f);
                }
                else if (params.motionType == MotionSpin)
                {
                    float r = mRadius * 0.78f;
                    effX = std::clamp(std::cos(ph) * r + chaosX, -0.98f, 0.98f);
                    effY = std::clamp(0.50f + std::sin(ph) * (r * 0.56f) + chaosY, 0.05f, 0.95f);
                    effZ = std::clamp(pZ + std::sin(ph * 0.5f) * (mRadius * 0.25f) + chaosZ, 0.0f, 1.0f);
                }
                else if (params.motionType == MotionRandom)
                {
                    float r = mRadius * 0.72f;
                    float wx = 0.50f * std::sin(ph * 0.71f) + 0.32f * std::cos(ph * 1.37f) + 0.18f * std::sin(ph * 2.43f);
                    float wy = 0.50f * std::cos(ph * 0.89f) + 0.32f * std::sin(ph * 1.63f) + 0.18f * std::cos(ph * 2.11f);
                    effX = std::clamp(pX + wx * r + chaosX, -0.98f, 0.98f);
                    effY = std::clamp(pY + wy * (r * 0.52f) + chaosY, 0.04f, 0.96f);
                    effZ = std::clamp(pZ + (0.5f * std::sin(ph * 0.97f) * mRadius * 0.3f) + chaosZ, 0.0f, 1.0f);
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
            float smartDuckGain = 1.0f / (1.0f + duckEnv * duckAmt * 14.0f);
            meterEnv += (absIn > meterEnv ? fastAtk : meterRel) * (absIn - meterEnv);

            // 3. Direct Path 3D Spatializer
            float panNorm = (effX + 1.0f) * 0.5f;
            float panL = std::cos(panNorm * kPi * 0.5f);
            float panR = std::sin(panNorm * kPi * 0.5f);

            float monoIn = 0.5f * (dryL + dryR);
            float focusedL = monoIn * panL * 1.4142f;
            float focusedR = monoIn * panR * 1.4142f;

            spreadDelayL.push(dryL);
            spreadDelayR.push(dryR);
            float wideL = dryL * 0.72f + spreadDelayR.readLinear((float)(sr * 0.0042)) * 0.28f;
            float wideR = dryR * 0.72f + spreadDelayL.readLinear((float)(sr * 0.0057)) * 0.28f;

            float directL = focusedL * (1.0f - spread) + (wideL * (0.45f + 0.55f * panL)) * spread;
            float directR = focusedR * (1.0f - spread) + (wideR * (0.45f + 0.55f * panR)) * spread;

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

            directL = elevShelfL.process(proxShelfL.process(directL));
            directR = elevShelfR.process(proxShelfR.process(directR));

            float dist = std::clamp(effY * (0.55f + 0.45f * depth), 0.0f, 1.0f);
            if ((i & 7) == 0)
            {
                float airCut = 2600.0f + air * 16500.0f - dist * (9500.0f * (1.15f - 0.55f * air));
                airLpL.setCutoff(std::clamp(airCut, 1200.0f, 19500.0f), sr);
                airLpR.setCutoff(std::clamp(airCut, 1200.0f, 19500.0f), sr);

                float erCut = std::clamp(wallDampHz * (0.45f + 0.75f * air) * (1.25f - 0.55f * dampKnob), 850.0f, 18500.0f);
                erLpL.setCutoff(erCut, sr);
                erLpR.setCutoff(erCut, sr);
            }
            directL = airLpL.process(directL);
            directR = airLpR.process(directR);
            float distGain = 1.0f - (dist * 0.32f);
            directL *= distGain;
            directR *= distGain;

            // 4. Pre-Delay + Transient Bypass Send
            float sendScale = transientDuck * (1.0f - freezeFade);
            preDelayL.push(directL * sendScale);
            preDelayR.push(directR * sendScale);

            float pdSamples = preDelayMs * (float)(sr * 0.001);
            float revInL = preDelayL.readLinear(pdSamples);
            float revInR = preDelayR.readLinear(pdSamples);

            // 5. Early Reflections (10 Wall Materials + Z-Height + Cross-Stage Bounce)
            erDelayL.push(revInL);
            erDelayR.push(revInR);

            float erSumL = 0.0f;
            float erSumR = 0.0f;
            float zErShift = 0.85f + 0.30f * effZ;
            float erScale = (float)(sr * 0.001) * std::clamp(stageSize, 0.35f, 1.9f) * zErShift;
            float leftWallShift  = 1.0f + effX * 0.25f;
            float rightWallShift = 1.0f - effX * 0.25f;

            for (int t = 0; t < 4; ++t)
            {
                float tapL = erDelayL.readLinear(erTimesL[t] * erScale * leftWallShift);
                float tapR = erDelayR.readLinear(erTimesR[t] * erScale * rightWallShift);
                float resSign = (t & 1) ? -1.0f : 1.0f;
                erSumL += tapL * erGains[t] * (1.0f + st.modalRes * 0.25f * resSign);
                erSumR += tapR * erGains[t] * (1.0f - st.modalRes * 0.25f * resSign);
            }

            float erRawL = (erSumL * (1.0f - crossAmt * 0.45f) + erSumR * (crossAmt * 0.65f)) * wallErGain;
            float erRawR = (erSumR * (1.0f - crossAmt * 0.45f) + erSumL * (crossAmt * 0.65f)) * wallErGain;
            float erOutL = wallTiltL.process(erLpL.process(erRawL));
            float erOutR = wallTiltR.process(erLpR.process(erRawR));

            // 6. Allpass Diffusers + 8-Channel Modulated Hadamard FDN
            float diffL = revInL + erOutL * 0.35f;
            float diffR = revInR + erOutR * 0.35f;
            for (int a = 0; a < 4; ++a)
            {
                diffL = apL[a].process(diffL, apGain);
                diffR = apR[a].process(diffR, apGain);
            }

            float rt60 = std::clamp(stageRt60 * (0.35f + depth * 1.45f), 0.18f, 18.0f);
            if ((i & 15) == 0)
            {
                // Combine Wall Material damping, AIR knob, and dedicated DAMPING knob
                float dampFactor = std::clamp(1.38f - dampKnob * 0.92f, 0.22f, 1.38f);
                float fdnDamp = std::clamp(wallDampHz * (0.38f + air * 0.92f) * dampFactor, 650.0f, 18500.0f);
                fdnDamp = fdnDamp * (1.0f - freezeFade) + 17000.0f * freezeFade;
                for (int c = 0; c < 8; ++c)
                    fdnLp[c].setCutoff(fdnDamp, sr);
            }

            float fdnRead[8];
            const float modExcursion = modAmt * st.modDepthScale * 14.0f * (float)(sr / 44100.0);
            const float baseModRate = (0.28f + modAmt * 0.65f) * kTwoPi / (float)sr;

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
                float gFinal = gRt * (1.0f - freezeFade) + 0.9992f * freezeFade;
                fdnRead[c] = x * gFinal;
            }

            float shimL = shimmerLpL.process(shimmerL.process(0.25f * (fdnRead[0] + fdnRead[2] + fdnRead[4] + fdnRead[6])));
            float shimR = shimmerLpR.process(shimmerR.process(0.25f * (fdnRead[1] + fdnRead[3] + fdnRead[5] + fdnRead[7])));
            float shimGain = shimmerAmt * 0.28f * (1.0f - freezeFade * 0.7f);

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
                if (nextVal > 1.8f || nextVal < -1.8f)
                    nextVal = std::tanh(nextVal * 0.55f) * 1.8f;
                fdnDelays[c].push(nextVal);
            }

            float tailL = 0.34f * (fdnRead[0] - fdnRead[2] + fdnRead[4] - fdnRead[6]);
            float tailR = 0.34f * (fdnRead[1] - fdnRead[3] + fdnRead[5] - fdnRead[7]);

            float tailScale = (params.wallMaterial == WallOpenAir) ? 0.32f : 1.0f;
            float wetL = erOutL * 0.65f + tailL * tailScale;
            float wetR = erOutR * 0.65f + tailR * tailScale;

            // 7. Tone Shape EQ Filter Chain (Low Cut -> High Cut -> Brightness Shelf)
            wetL = wetBrightShelfL.process(wetHighCutL.process(wetLowCutL.process(wetL)));
            wetR = wetBrightShelfR.process(wetHighCutR.process(wetLowCutR.process(wetR)));

            // 8. Stereo Width (Mid-Side)
            float mid  = 0.5f * (wetL + wetR);
            float side = 0.5f * (wetL - wetR) * (width * 1.65f);
            wetL = mid + side;
            wetR = mid - side;

            // 9. Mono-Safe Bass (<120Hz)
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

            // 10. Smart Ducking + Distance-Coupled Mix
            wetL *= smartDuckGain;
            wetR *= smartDuckGain;

            float effectiveWet = std::clamp(mix + (effY * 0.25f * depth * mix), 0.0f, 1.0f);
            float dryGain = std::cos(effectiveWet * kPi * 0.5f);
            float wetGain = std::sin(effectiveWet * kPi * 0.5f);

            float posBlend = 0.85f * std::min(1.0f, mix * 2.5f);
            float positionedL = dryL * (1.0f - posBlend) + directL * posBlend;
            float positionedR = dryR * (1.0f - posBlend) + directR * posBlend;

            left[i]  = positionedL * dryGain + wetL * wetGain * 1.15f;
            right[i] = positionedR * dryGain + wetR * wetGain * 1.15f;
        }

        uiInputLevel.store(std::clamp(meterEnv * 3.5f, 0.0f, 1.0f), std::memory_order_relaxed);
        uiActiveX.store(lastEffX, std::memory_order_relaxed);
        uiActiveY.store(lastEffY, std::memory_order_relaxed);
        uiActiveZ.store(lastEffZ, std::memory_order_relaxed);
        uiMotionPhase.store(motionPhase, std::memory_order_relaxed);
        uiDuckAmount.store(std::clamp(duckEnv * params.ducking * 8.0f, 0.0f, 1.0f), std::memory_order_relaxed);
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

    SmoothParam sPosX, sPosY, sPosZ, sDepth, sWidth, sSpread, sAir, sDucking, sMix;
    SmoothParam sDamping, sShimmer, sTailMod, sCrossBounce, sFreezeFade;
    SmoothParam sStageSize, sStageRt60, sWallDamp, sWallEr, sPreDelay;
    SmoothParam sMotionRadius, sMotionChaos;

    FastDelay itdDelayL, itdDelayR;
    FastDelay spreadDelayL, spreadDelayR;
    FastDelay preDelayL, preDelayR;
    FastDelay erDelayL, erDelayR;

    AllpassDiffuser apL[4], apR[4];
    FastDelay fdnDelays[8];
    float fdnBaseSamples[8] = {};
    float fdnLfoPhase[8] = {};
    OnePoleLP fdnLp[8];
    OnePoleHP fdnHp[8];

    OctaveShimmer shimmerL, shimmerR;
    OnePoleLP shimmerLpL, shimmerLpR;

    OnePoleLP headShadowL, headShadowR;
    OnePoleLP airLpL, airLpR;
    OnePoleLP erLpL, erLpR;
    BiquadFilter proxShelfL, proxShelfR;
    BiquadFilter elevShelfL, elevShelfR;
    BiquadFilter wallTiltL, wallTiltR;
    BiquadFilter wetLowCutL, wetLowCutR;
    BiquadFilter wetHighCutL, wetHighCutR;
    BiquadFilter wetBrightShelfL, wetBrightShelfR;
    OnePoleLP bassMonoLpL, bassMonoLpR;

    float fastAtk = 0.01f, fastRel = 0.001f;
    float slowAtk = 0.002f, slowRel = 0.0005f;
    float duckAtk = 0.01f, duckRel = 0.001f;
    float meterRel = 0.001f;
    float envFast = 0.0f, envSlow = 0.0f, duckEnv = 0.0f, meterEnv = 0.0f;
    float motionPhase = 0.0f;

    std::atomic<float> uiInputLevel  { 0.0f };
    std::atomic<float> uiActiveX     { 0.28f };
    std::atomic<float> uiActiveY     { 0.42f };
    std::atomic<float> uiActiveZ     { 0.32f };
    std::atomic<float> uiMotionPhase { 0.0f };
    std::atomic<float> uiDuckAmount  { 0.0f };
};

} // namespace Vortex
