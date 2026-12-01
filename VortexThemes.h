#pragma once

#include <JuceHeader.h>
#include "VortexDSP.h"
#include <array>

namespace Vortex
{
struct ThemePalette
{
    const char* name;
    juce::uint32 paperBg;
    juce::uint32 panelBg;
    juce::uint32 stageFloorBg;
    juce::uint32 inkPrimary;
    juce::uint32 inkSecondary;
    juce::uint32 gridLine;
    juce::uint32 wallShade;
    juce::uint32 accent;
    juce::uint32 accentGlow;
    juce::uint32 knobFill;
    float noiseIntensity; // 0 = crisp sketch paper, >0 = tactile noise/speckle grain
    bool  isDark;
};

constexpr int kNumThemes = 10;

inline const std::array<ThemePalette, kNumThemes>& getThemes()
{
    static const std::array<ThemePalette, kNumThemes> themes = {{
        // 1. Sketchbook Cream (Default - matches approved main & motion photos)
        { "Sketchbook Cream", 0xFFF7F2E7, 0xFFFDFBF4, 0xFFFAF6EC, 0xFF211E19, 0xFF6B6256, 0xFFBBB19F, 0xFFE3DAC6, 0xFFD9831F, 0xFFF7B44A, 0xFFE9E1D0, 0.08f, false },
        // 2. Noise & Paper (Warm paper + gritty ink speckles + dark slate stage floor)
        { "Noise & Paper",    0xFFF2ECE0, 0xFFF7F2E8, 0xFF8C8982, 0xFF1D1B18, 0xFF555049, 0xFF47443F, 0xFFD3CBBC, 0xFFE08B22, 0xFFFFBE55, 0xFFDFD7C8, 0.72f, false },
        // 3. Noise Dark (Charcoal grunge speckle + glowing amber wavefronts)
        { "Noise Dark",       0xFF18191B, 0xFF242629, 0xFF1D1F22, 0xFFEAE8E2, 0xFF9C988F, 0xFF43474F, 0xFF121315, 0xFFE8962E, 0xFFFFC45E, 0xFF31343A, 0.85f, true  },
        // 4. Blueprint Indigo
        { "Blueprint Indigo", 0xFF152E4D, 0xFF1B3A60, 0xFF183457, 0xFFF0F6FF, 0xFF9AC0E8, 0xFF3E6794, 0xFF10243D, 0xFF4CD3FF, 0xFF9BEAFF, 0xFF214670, 0.14f, true  },
        // 5. Charcoal Night
        { "Charcoal Night",   0xFF1D1E22, 0xFF25272C, 0xFF202227, 0xFFECEAE4, 0xFF9A978F, 0xFF464952, 0xFF15161A, 0xFFE89B3C, 0xFFFFC16E, 0xFF2F3238, 0.16f, true  },
        // 6. Vintage Parchment
        { "Vintage Parchment",0xFFEADBC0, 0xFFF2E6CE, 0xFFECDFC5, 0xFF3A2818, 0xFF7B5E42, 0xFFB89E7A, 0xFFD8C39E, 0xFFB84A24, 0xFFE07A4F, 0xFFE0CCA9, 0.34f, false },
        // 7. Studio Slate
        { "Studio Slate",     0xFF232830, 0xFF2B313B, 0xFF262C35, 0xFFE8EDF2, 0xFF8E9AA8, 0xFF454F5E, 0xFF1A1E24, 0xFFFF8833, 0xFFFFB266, 0xFF343C47, 0.12f, true  },
        // 8. Forest Ink
        { "Forest Ink",       0xFF162A21, 0xFF1D352A, 0xFF193025, 0xFFEDE8D5, 0xFF9BB5A4, 0xFF355948, 0xFF0F1E18, 0xFFDAB44C, 0xFFF2D479, 0xFF244033, 0.15f, true  },
        // 9. Crimson Velvet
        { "Crimson Velvet",   0xFF2A1419, 0xFF361A21, 0xFF2F161C, 0xFFF5E9DC, 0xFFC29B9E, 0xFF63323C, 0xFF1E0E12, 0xFFE8A45C, 0xFFFFC98A, 0xFF452028, 0.20f, true  },
        // 10. Neon Sketch
        { "Neon Sketch",      0xFF101218, 0xFF161922, 0xFF13161E, 0xFFEAF8FF, 0xFF829AB1, 0xFF2E384D, 0xFF0A0C10, 0xFF00E5CC, 0xFFFF4DA6, 0xFF1D2230, 0.12f, true  }
    }};
    return themes;
}

struct FactoryPreset
{
    const char* name;
    int stageType;
    int wallMaterial;
    float posX, posY, posZ;
    float depth, width, spread, air, ducking, mix;
    float lowCutHz, highCutHz, damping, brightness;
    int motionType;
    float motionRate, motionRadius, motionChaos, motionPhase;
    float proximity, transientBypass, crossBounce;
    float preDelayMs;
    int preDelaySync;
    float tailMod, shimmer;
    bool headShadow, bassMono, freeze;
};

constexpr int kNumPresets = 12;

inline const std::array<FactoryPreset, kNumPresets>& getFactoryPresets()
{
    static const std::array<FactoryPreset, kNumPresets> presets = {{
        { "Scoring Stage",      StageScoringStage,   WallWood,       0.28f, 0.42f, 0.32f, 0.55f, 0.78f, 0.40f, 0.62f, 0.20f, 0.38f, 130.0f, 12500.0f, 0.42f, 0.56f, MotionOff,    0.30f, 0.42f, 0.20f,   0.0f, 0.35f, 0.24f, 0.36f, 18.0f, SyncFree, 0.32f, 0.00f, true, true, false },
        { "Epic Strings Hall",  StageConcertHall,    WallWood,      -0.28f, 0.60f, 0.58f, 0.72f, 0.90f, 0.75f, 0.68f, 0.10f, 0.44f, 155.0f, 11800.0f, 0.38f, 0.60f, MotionOff,    0.18f, 0.30f, 0.15f,   0.0f, 0.15f, 0.12f, 0.45f, 26.0f, SyncFree, 0.48f, 0.18f, true, true, false },
        { "Temple Mandapam",    StageTempleMandapam, WallStone,      0.00f, 0.65f, 0.40f, 0.76f, 0.85f, 0.45f, 0.72f, 0.24f, 0.42f, 180.0f, 14000.0f, 0.28f, 0.62f, MotionOff,    0.20f, 0.35f, 0.20f,   0.0f, 0.20f, 0.32f, 0.55f, 30.0f, SyncFree, 0.25f, 0.10f, true, true, false },
        { "Tight Vocal Booth",  StageVocalBooth,     WallVelvet,     0.00f, 0.16f, 0.35f, 0.30f, 0.55f, 0.18f, 0.50f, 0.32f, 0.22f, 220.0f,  9000.0f, 0.65f, 0.52f, MotionOff,    0.20f, 0.20f, 0.10f,   0.0f, 0.65f, 0.15f, 0.15f, 12.0f, Sync1_32, 0.20f, 0.00f, true, true, false },
        { "Punchy Drum Room",   StageStudioRoom,     WallTileBrick,  0.00f, 0.38f, 0.12f, 0.45f, 0.74f, 0.52f, 0.66f, 0.48f, 0.30f, 210.0f, 13200.0f, 0.36f, 0.58f, MotionOff,    0.20f, 0.20f, 0.10f,   0.0f, 0.20f, 0.65f, 0.40f, 10.0f, SyncFree, 0.16f, 0.00f, true, true, false },
        { "Classic Plate Lead", StageChamber,        WallMetalPlate, 0.00f, 0.32f, 0.45f, 0.58f, 0.82f, 0.25f, 0.78f, 0.35f, 0.34f, 240.0f, 15500.0f, 0.30f, 0.66f, MotionOff,    0.20f, 0.25f, 0.15f,   0.0f, 0.40f, 0.25f, 0.42f, 22.0f, Sync1_16, 0.42f, 0.06f, true, true, false },
        { "Cinematic Brass",    StageArena,          WallStone,      0.08f, 0.78f, 0.42f, 0.80f, 0.92f, 0.68f, 0.70f, 0.20f, 0.48f, 150.0f, 13000.0f, 0.34f, 0.58f, MotionOff,    0.20f, 0.25f, 0.15f,   0.0f, 0.10f, 0.30f, 0.52f, 38.0f, SyncFree, 0.35f, 0.08f, true, true, false },
        { "Orbit Shimmer Pad",  StageCathedral,      WallMarble,     0.00f, 0.62f, 0.82f, 0.88f, 0.96f, 0.82f, 0.84f, 0.08f, 0.58f, 175.0f, 16500.0f, 0.24f, 0.72f, MotionOrbit,  0.22f, 0.55f, 0.22f,  45.0f, 0.10f, 0.10f, 0.60f, 28.0f, SyncFree, 0.65f, 0.55f, true, true, false },
        { "Glass Pop Shimmer",  StageStudioRoom,     WallGlass,      0.15f, 0.40f, 0.55f, 0.52f, 0.86f, 0.40f, 0.88f, 0.40f, 0.32f, 260.0f, 18000.0f, 0.20f, 0.74f, MotionOff,    0.25f, 0.30f, 0.15f,   0.0f, 0.35f, 0.35f, 0.50f, 16.0f, Sync1_16, 0.44f, 0.22f, true, true, false },
        { "Folk Bamboo Stage",  StageChamber,        WallBambooReed,-0.18f, 0.42f, 0.22f, 0.48f, 0.70f, 0.44f, 0.56f, 0.28f, 0.32f, 170.0f, 10200.0f, 0.52f, 0.48f, MotionOff,    0.20f, 0.25f, 0.15f,   0.0f, 0.35f, 0.42f, 0.34f, 14.0f, SyncFree, 0.24f, 0.00f, true, true, false },
        { "Cave Random Wander", StageCave,           WallConcrete,  -0.12f, 0.74f, 0.24f, 0.86f, 0.88f, 0.60f, 0.36f, 0.12f, 0.52f, 110.0f,  7200.0f, 0.62f, 0.42f, MotionRandom, 0.18f, 0.52f, 0.65f,  90.0f, 0.10f, 0.15f, 0.48f, 44.0f, SyncFree, 0.40f, 0.00f, true, true, false },
        { "360 Spin Atmosphere",StageDeepSpace,      WallOpenAir,    0.00f, 0.50f, 0.55f, 0.82f, 0.94f, 0.62f, 0.70f, 0.10f, 0.50f, 145.0f, 14500.0f, 0.30f, 0.64f, MotionSpin,   0.26f, 0.68f, 0.25f,   0.0f, 0.10f, 0.12f, 0.48f, 24.0f, SyncFree, 0.55f, 0.32f, true, true, false }
    }};
    return presets;
}

} // namespace Vortex
