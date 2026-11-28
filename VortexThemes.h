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
    juce::uint32 inkPrimary;
    juce::uint32 inkSecondary;
    juce::uint32 gridLine;
    juce::uint32 wallShade;
    juce::uint32 accent;
    juce::uint32 accentGlow;
    juce::uint32 knobFill;
};

constexpr int kNumThemes = 10;

inline const std::array<ThemePalette, kNumThemes>& getThemes()
{
    static const std::array<ThemePalette, kNumThemes> themes = {{
        // 1. Sketchbook Cream (Default - matches approved blueprint)
        { "Sketchbook Cream", 0xFFF7F2E7, 0xFFFDFBF5, 0xFF23201B, 0xFF6B6256, 0xFFBEB5A4, 0xFFE5DEC9, 0xFFD9821E, 0xFFF2AA4C, 0xFFECE5D5 },
        // 2. Blueprint Indigo
        { "Blueprint Indigo", 0xFF173252, 0xFF1D3D63, 0xFFF0F6FF, 0xFF9AC0E8, 0xFF3E6794, 0xFF122842, 0xFF56D4FF, 0xFF9CE9FF, 0xFF214670 },
        // 3. Charcoal Night
        { "Charcoal Night",   0xFF1E1F22, 0xFF26282C, 0xFFECEAE4, 0xFF9B9890, 0xFF474A52, 0xFF17181B, 0xFFE89B3C, 0xFFFFC16E, 0xFF2E3036 },
        // 4. Vintage Parchment
        { "Vintage Parchment",0xFFEADBC0, 0xFFF2E6CE, 0xFF3A2818, 0xFF7B5E42, 0xFFB89E7A, 0xFFD8C39E, 0xFFB84A24, 0xFFE07A4F, 0xFFE0CCA9 },
        // 5. Studio Slate
        { "Studio Slate",     0xFF242930, 0xFF2C323B, 0xFFE8EDF2, 0xFF8E9AA8, 0xFF454F5E, 0xFF1B1F24, 0xFFFF8833, 0xFFFFB266, 0xFF343C47 },
        // 6. Forest Ink
        { "Forest Ink",       0xFF172B22, 0xFF1E362B, 0xFFEDE8D5, 0xFF9BB5A4, 0xFF355948, 0xFF102019, 0xFFDAB44C, 0xFFF2D479, 0xFF244033 },
        // 7. Crimson Velvet
        { "Crimson Velvet",   0xFF2B1419, 0xFF381A21, 0xFFF5E9DC, 0xFFC29B9E, 0xFF63323C, 0xFF200E12, 0xFFE8A45C, 0xFFFFC98A, 0xFF452028 },
        // 8. Graphite Minimal
        { "Graphite Minimal", 0xFFF4F5F6, 0xFFFFFFFF, 0xFF1F2328, 0xFF6A737D, 0xFFC5CBD3, 0xFFE4E7EB, 0xFF3B6FD8, 0xFF7CA4F0, 0xFFEBEFF3 },
        // 9. Neon Sketch
        { "Neon Sketch",      0xFF101218, 0xFF161922, 0xFFEAF8FF, 0xFF829AB1, 0xFF2E384D, 0xFF0A0C10, 0xFF00E5CC, 0xFFFF4DA6, 0xFF1D2230 },
        // 10. Coffee & Ink
        { "Coffee & Ink",     0xFF36271F, 0xFF423026, 0xFFF3E6D8, 0xFFBFA693, 0xFF6B5041, 0xFF291D16, 0xFFE59A4B, 0xFFFFC27D, 0xFF4D382C }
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
    float proximity, lowCutHz, transientBypass, crossBounce;
    float preDelayMs;
    int preDelaySync;
    float tailMod, shimmer;
    int motionMode;
    float motionSpeed, motionDepth;
    bool headShadow, bassMono, freeze;
};

constexpr int kNumPresets = 12;

inline const std::array<FactoryPreset, kNumPresets>& getFactoryPresets()
{
    static const std::array<FactoryPreset, kNumPresets> presets = {{
        { "Scoring Stage",      StageScoringStage,   WallWood,       0.22f, 0.45f, 0.30f, 0.55f, 0.78f, 0.38f, 0.62f, 0.18f, 0.36f, 0.35f, 140.0f, 0.22f, 0.35f, 18.0f, SyncFree, 0.32f, 0.00f, MotionOff,   0.25f, 0.25f, true, true, false },
        { "Epic Strings Hall",  StageConcertHall,    WallWood,      -0.28f, 0.60f, 0.58f, 0.72f, 0.90f, 0.75f, 0.68f, 0.10f, 0.44f, 0.15f, 160.0f, 0.12f, 0.45f, 26.0f, SyncFree, 0.48f, 0.18f, MotionOff,   0.18f, 0.20f, true, true, false },
        { "Temple Mandapam",    StageTempleMandapam, WallStone,      0.00f, 0.65f, 0.40f, 0.76f, 0.85f, 0.45f, 0.72f, 0.24f, 0.42f, 0.20f, 180.0f, 0.32f, 0.55f, 30.0f, SyncFree, 0.25f, 0.10f, MotionOff,   0.20f, 0.25f, true, true, false },
        { "Tight Vocal Booth",  StageVocalBooth,     WallVelvet,     0.00f, 0.16f, 0.35f, 0.30f, 0.55f, 0.18f, 0.50f, 0.32f, 0.22f, 0.65f, 220.0f, 0.15f, 0.15f, 12.0f, Sync1_32, 0.20f, 0.00f, MotionOff,   0.20f, 0.15f, true, true, false },
        { "Punchy Drum Room",   StageStudioRoom,     WallTileBrick,  0.00f, 0.38f, 0.12f, 0.45f, 0.74f, 0.52f, 0.66f, 0.48f, 0.30f, 0.20f, 210.0f, 0.65f, 0.40f, 10.0f, SyncFree, 0.16f, 0.00f, MotionOff,   0.20f, 0.15f, true, true, false },
        { "Classic Plate Lead", StageChamber,        WallMetalPlate, 0.00f, 0.32f, 0.45f, 0.58f, 0.82f, 0.25f, 0.78f, 0.35f, 0.34f, 0.40f, 240.0f, 0.25f, 0.42f, 22.0f, Sync1_16, 0.42f, 0.06f, MotionOff,   0.20f, 0.20f, true, true, false },
        { "Cinematic Brass",    StageArena,          WallStone,      0.08f, 0.78f, 0.42f, 0.80f, 0.92f, 0.68f, 0.70f, 0.20f, 0.48f, 0.10f, 150.0f, 0.30f, 0.52f, 38.0f, SyncFree, 0.35f, 0.08f, MotionOff,   0.20f, 0.20f, true, true, false },
        { "Divine Shimmer Pad", StageCathedral,      WallMarble,     0.00f, 0.72f, 0.85f, 0.88f, 0.96f, 0.82f, 0.84f, 0.08f, 0.58f, 0.10f, 180.0f, 0.10f, 0.60f, 28.0f, SyncFree, 0.65f, 0.55f, MotionSway,  0.16f, 0.45f, true, true, false },
        { "Glass Pop Shimmer",  StageStudioRoom,     WallGlass,      0.15f, 0.40f, 0.55f, 0.52f, 0.86f, 0.40f, 0.88f, 0.40f, 0.32f, 0.35f, 260.0f, 0.35f, 0.50f, 16.0f, Sync1_16, 0.44f, 0.22f, MotionOff,   0.25f, 0.25f, true, true, false },
        { "Folk Bamboo Stage",  StageChamber,        WallBambooReed,-0.18f, 0.42f, 0.22f, 0.48f, 0.70f, 0.44f, 0.56f, 0.28f, 0.32f, 0.35f, 170.0f, 0.42f, 0.34f, 14.0f, SyncFree, 0.24f, 0.00f, MotionOff,   0.20f, 0.20f, true, true, false },
        { "Dark Cave Suspense", StageCave,           WallConcrete,  -0.12f, 0.82f, 0.18f, 0.86f, 0.88f, 0.60f, 0.36f, 0.12f, 0.52f, 0.10f, 110.0f, 0.15f, 0.48f, 44.0f, SyncFree, 0.40f, 0.00f, MotionOrbit, 0.14f, 0.42f, true, true, false },
        { "Open Air Outdoor",   StageArena,          WallOpenAir,    0.35f, 0.55f, 0.50f, 0.50f, 0.72f, 0.30f, 0.58f, 0.15f, 0.30f, 0.10f, 140.0f, 0.20f, 0.20f, 15.0f, SyncFree, 0.22f, 0.00f, MotionOff,   0.20f, 0.20f, true, true, false }
    }};
    return presets;
}

} // namespace Vortex
