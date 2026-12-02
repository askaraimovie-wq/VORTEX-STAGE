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
    juce::uint32 inkPrimary;      // High-contrast bright/crisp primary text & strokes
    juce::uint32 inkSecondary;    // High-contrast readable secondary labels
    juce::uint32 gridLine;
    juce::uint32 wallShade;
    juce::uint32 accent;
    juce::uint32 accentGlow;
    juce::uint32 knobFill;
    float noiseIntensity;
    bool  isDark;
};

constexpr int kNumThemes = 10;

inline const std::array<ThemePalette, kNumThemes>& getThemes()
{
    static const std::array<ThemePalette, kNumThemes> themes = {{
        // 1. Sketchbook Cream (Default - crisp jet-black ink on warm cream paper)
        { "Sketchbook Cream", 0xFFF8F3E8, 0xFFFFFDF7, 0xFFFCF9F0, 0xFF14110E, 0xFF3E362D, 0xFFB0A592, 0xFFE2D8C3, 0xFFD98218, 0xFFFFBA49, 0xFFEAE1CE, 0.08f, false },
        // 2. Noise & Paper (Warm paper + tactile ink speckles + slate stage floor)
        { "Noise & Paper",    0xFFF3EDE0, 0xFFF9F4EA, 0xFF8E8A82, 0xFF12100E, 0xFF35302B, 0xFF423F3A, 0xFFD4CBBB, 0xFFE08A1E, 0xFFFFC154, 0xFFE0D8C8, 0.72f, false },
        // 3. Noise Dark (Ultra-bright white typography on charcoal grunge)
        { "Noise Dark",       0xFF141518, 0xFF202226, 0xFF1B1D21, 0xFFFFFFFF, 0xFFD8D5CC, 0xFF525763, 0xFF101114, 0xFFF09B30, 0xFFFFCC66, 0xFF2F333B, 0.85f, true  },
        // 4. Blueprint Indigo (Bright snow-white lines & text on architect blue)
        { "Blueprint Indigo", 0xFF122844, 0xFF19365A, 0xFF153050, 0xFFFFFFFF, 0xFFC5E0FF, 0xFF4A78AC, 0xFF0E2038, 0xFF52D8FF, 0xFFA3EEFF, 0xFF20446E, 0.14f, true  },
        // 5. Charcoal Night (Crisp bright chalk text on dark slate)
        { "Charcoal Night",   0xFF18191D, 0xFF22242A, 0xFF1C1E23, 0xFFFFFFFF, 0xFFD2CFC6, 0xFF505460, 0xFF131418, 0xFFF0A23C, 0xFFFFCB70, 0xFF2D3038, 0.16f, true  },
        // 6. Vintage Parchment (Deep espresso ink on antique parchment)
        { "Vintage Parchment",0xFFEBDCBF, 0xFFF5EBD5, 0xFFEFE2C8, 0xFF24160A, 0xFF523922, 0xFFA68B66, 0xFFD7C19A, 0xFFC04E24, 0xFFE88254, 0xFFE2CEA9, 0.34f, false },
        // 7. Studio Slate (Ultra-clear white labels on modern dark grey)
        { "Studio Slate",     0xFF1E232B, 0xFF272D37, 0xFF222831, 0xFFFFFFFF, 0xFFC8D3E0, 0xFF4F5A6B, 0xFF171B21, 0xFFFF8F38, 0xFFFFBD70, 0xFF323A46, 0.12f, true  },
        // 8. Forest Ink (Bright ivory-gold text on deep emerald)
        { "Forest Ink",       0xFF12241C, 0xFF1A3126, 0xFF152A20, 0xFFFFFBF0, 0xFFC2DEC9, 0xFF3E6854, 0xFF0D1B15, 0xFFE8BF4F, 0xFFFFDE82, 0xFF223D30, 0.15f, true  },
        // 9. Crimson Velvet (Bright cream text on theater maroon)
        { "Crimson Velvet",   0xFF251015, 0xFF32171E, 0xFF2A1319, 0xFFFFF7EE, 0xFFE6C3C6, 0xFF6E3843, 0xFF1B0B0F, 0xFFF2AA5E, 0xFFFFD194, 0xFF421E26, 0.20f, true  },
        // 10. Neon Sketch (Bright cyan-white text on midnight black)
        { "Neon Sketch",      0xFF0D0F14, 0xFF141821, 0xFF11141C, 0xFFFFFFFF, 0xFFB8D4EB, 0xFF38455E, 0xFF080A0E, 0xFF00F0D6, 0xFFFF59B0, 0xFF1D2332, 0.12f, true  }
    }};
    return themes;
}

struct WallVisual
{
    juce::uint32 backFill;
    juce::uint32 sideFill;
    juce::uint32 grainStroke;
    int patternType; // 0=Wood, 1=Stone, 2=Velvet, 3=Glass, 4=Brick, 5=Metal, 6=OpenAir, 7=Marble, 8=Concrete, 9=Bamboo
};

inline const std::array<WallVisual, NumWallMaterials>& getWallVisuals()
{
    static const std::array<WallVisual, NumWallMaterials> visuals = {{
        { 0xFFB67F4A, 0xFF9F6B3B, 0xFF5A3718, 0 }, // Wood (Warm Teak Brown)
        { 0xFF8C8E92, 0xFF787A7E, 0xFF3E4044, 1 }, // Stone (Granite Grey)
        { 0xFF7A2636, 0xFF641D2B, 0xFF380D16, 2 }, // Velvet (Theater Maroon)
        { 0xFFA5D8EC, 0xFF8AC8E2, 0xFFFFFFFF, 3 }, // Glass (Ice Sky Blue)
        { 0xFFB55D42, 0xFF9E4D35, 0xFF5C2819, 4 }, // Tile / Brick (Terracotta Brick)
        { 0xFF8EA0B2, 0xFF798C9F, 0xFFDDE8F2, 5 }, // Metal / Plate (Brushed Steel)
        { 0xFFD6EBF7, 0xFFC4E2F5, 0xFF6BA6CC, 6 }, // Open Air (Faded Sky Horizon)
        { 0xFFEAE8E3, 0xFFDCD9D2, 0xFF969188, 7 }, // Marble (Pearl White + Veins)
        { 0xFF6B6E70, 0xFF5A5D5F, 0xFF2D2F31, 8 }, // Concrete (Raw Industrial)
        { 0xFFB8A96A, 0xFFA29356, 0xFF5E5327, 9 }  // Bamboo / Reed (Golden Olive)
    }};
    return visuals;
}

struct FactoryPreset
{
    const char* category;
    const char* name;
    int stageType;
    int wallMaterial;
    float posX, posY, posZ;
    // 6 Virtual Mics (Level + On)
    float mClose, mTree, mOutrig, mCanopy, mAmbient, mGallery;
    bool  onClose, onTree, onOutrig, onCanopy, onAmbient, onGallery;
    // Bottom 6 Knobs
    float decay, width, spread, tone, ducking, mix;
    // Tone EQ
    float lowCutHz, highCutHz, damping, brightness;
    // Motion
    int motionType;
    float motionRate, motionRadius, motionChaos, motionPhase;
    // Space & FX
    float proximity, transientBypass, crossBounce;
    float preDelayMs;
    int preDelaySync;
    float tailMod, shimmer;
    bool headShadow, bassMono, freeze;
};

constexpr int kNumPresets = 42;

inline const std::array<FactoryPreset, kNumPresets>& getFactoryPresets()
{
    static const std::array<FactoryPreset, kNumPresets> presets = {{
        // ==================== 1. STRINGS & ORCHESTRA (6) ====================
        // Default Preset #0: Zero-start (X=0, Y=0, Z=0) Scoring Stage Wood
        { "Strings & Orchestra", "Scoring Stage",        StageScoringStage,   WallWood,        0.00f, 0.00f, 0.00f,  0.85f,0.72f,0.52f,0.42f,0.48f,0.35f,  true,true,true,true,true,false,   0.52f,0.78f,0.35f,0.58f,0.18f,0.42f,  130.f,13000.f,0.40f,0.54f,  MotionOff,   0.30f,0.40f,0.20f,  0.f,  0.35f,0.22f,0.36f, 16.f,SyncFree,0.32f,0.00f, true,true,false },
        { "Strings & Orchestra", "Solo Violin Close",    StageChamber,        WallWood,       -0.18f, 0.14f, 0.20f,  0.92f,0.68f,0.35f,0.30f,0.34f,0.20f,  true,true,true,false,true,false,  0.46f,0.64f,0.18f,0.62f,0.15f,0.34f,  160.f,14500.f,0.36f,0.60f,  MotionOff,   0.20f,0.25f,0.15f,  0.f,  0.50f,0.15f,0.28f, 14.f,SyncFree,0.28f,0.00f, true,true,false },
        { "Strings & Orchestra", "Chamber Strings Wood", StageChamber,        WallWood,       -0.10f, 0.34f, 0.30f,  0.76f,0.82f,0.62f,0.45f,0.48f,0.28f,  true,true,true,true,true,false,   0.55f,0.82f,0.62f,0.56f,0.12f,0.45f,  150.f,12200.f,0.42f,0.56f,  MotionOff,   0.20f,0.25f,0.15f,  0.f,  0.25f,0.12f,0.40f, 18.f,SyncFree,0.38f,0.04f, true,true,false },
        { "Strings & Orchestra", "Lyndhurst Hall Style", StageConcertHall,    WallWood,        0.00f, 0.48f, 0.45f,  0.65f,0.88f,0.78f,0.66f,0.72f,0.54f,  true,true,true,true,true,true,    0.72f,0.92f,0.74f,0.64f,0.10f,0.52f,  140.f,13200.f,0.34f,0.60f,  MotionOff,   0.18f,0.25f,0.15f,  0.f,  0.15f,0.10f,0.50f, 26.f,SyncFree,0.48f,0.08f, true,true,false },
        { "Strings & Orchestra", "Tight Spiccato Stage", StageScoringStage,   WallWood,       -0.22f, 0.24f, 0.25f,  0.88f,0.76f,0.58f,0.36f,0.32f,0.20f,  true,true,true,true,false,false,  0.38f,0.78f,0.54f,0.66f,0.32f,0.36f,  190.f,14800.f,0.32f,0.62f,  MotionOff,   0.20f,0.25f,0.15f,  0.f,  0.22f,0.45f,0.38f, 14.f,SyncFree,0.24f,0.00f, true,true,false },
        { "Strings & Orchestra", "Lush Symphonic Swell", StageCathedral,      WallMarble,      0.00f, 0.62f, 0.68f,  0.55f,0.82f,0.84f,0.74f,0.85f,0.76f,  true,true,true,true,true,true,    0.84f,0.96f,0.82f,0.70f,0.08f,0.60f,  150.f,15000.f,0.28f,0.66f,  MotionOff,   0.16f,0.30f,0.15f,  0.f,  0.10f,0.08f,0.55f, 30.f,SyncFree,0.58f,0.24f, true,true,false },

        // ==================== 2. DRUMS & PERCUSSION (6) ====================
        { "Drums & Percussion",  "Tight Snare Room",     StageStudioRoom,     WallTileBrick,   0.00f, 0.22f, 0.15f,  0.90f,0.76f,0.62f,0.48f,0.35f,0.20f,  true,true,true,true,false,false,  0.34f,0.76f,0.32f,0.66f,0.45f,0.32f,  210.f,13800.f,0.34f,0.60f,  MotionOff,   0.20f,0.20f,0.10f,  0.f,  0.25f,0.65f,0.42f, 10.f,SyncFree,0.15f,0.00f, true,true,false },
        { "Drums & Percussion",  "Punchy Drum Kit",      StageStudioRoom,     WallWood,        0.00f, 0.30f, 0.32f,  0.86f,0.80f,0.74f,0.62f,0.44f,0.24f,  true,true,true,true,true,false,   0.42f,0.84f,0.52f,0.62f,0.42f,0.35f,  195.f,12800.f,0.38f,0.58f,  MotionOff,   0.20f,0.20f,0.10f,  0.f,  0.20f,0.58f,0.46f, 12.f,SyncFree,0.18f,0.00f, true,true,false },
        { "Drums & Percussion",  "Cajon Live Wood",      StageVocalBooth,     WallBambooReed,  0.00f, 0.16f, 0.08f,  0.94f,0.72f,0.44f,0.30f,0.28f,0.15f,  true,true,true,false,false,false, 0.30f,0.68f,0.24f,0.54f,0.38f,0.28f,  175.f,10800.f,0.46f,0.52f,  MotionOff,   0.20f,0.20f,0.10f,  0.f,  0.48f,0.52f,0.30f,  8.f,SyncFree,0.14f,0.00f, true,true,false },
        { "Drums & Percussion",  "Big Cinematic Toms",   StageScoringStage,   WallStone,       0.00f, 0.56f, 0.25f,  0.74f,0.82f,0.84f,0.58f,0.72f,0.64f,  true,true,true,true,true,true,    0.70f,0.92f,0.68f,0.56f,0.36f,0.48f,  160.f,11500.f,0.38f,0.54f,  MotionOff,   0.20f,0.20f,0.10f,  0.f,  0.15f,0.54f,0.56f, 22.f,SyncFree,0.24f,0.00f, true,true,false },
        { "Drums & Percussion",  "Thavil Folk Mandapam", StageTempleMandapam, WallStone,      -0.12f, 0.45f, 0.20f,  0.82f,0.86f,0.76f,0.52f,0.68f,0.55f,  true,true,true,true,true,true,    0.66f,0.88f,0.48f,0.68f,0.40f,0.44f,  185.f,14200.f,0.28f,0.64f,  MotionOff,   0.20f,0.20f,0.10f,  0.f,  0.22f,0.50f,0.58f, 24.f,SyncFree,0.22f,0.00f, true,true,false },
        { "Drums & Percussion",  "Epic Trailer Perc",    StageArena,          WallConcrete,    0.00f, 0.72f, 0.35f,  0.66f,0.80f,0.90f,0.68f,0.84f,0.82f,  true,true,true,true,true,true,    0.82f,0.96f,0.78f,0.60f,0.44f,0.54f,  145.f,12400.f,0.34f,0.58f,  MotionOff,   0.20f,0.20f,0.10f,  0.f,  0.10f,0.60f,0.64f, 34.f,SyncFree,0.30f,0.00f, true,true,false },

        // ==================== 3. VOCALS (6) ====================
        { "Vocals",              "Tight Vocal Booth",    StageVocalBooth,     WallVelvet,      0.00f, 0.08f, 0.25f,  0.96f,0.64f,0.30f,0.25f,0.22f,0.10f,  true,true,false,false,false,false,0.26f,0.56f,0.14f,0.52f,0.34f,0.22f,  230.f, 9200.f,0.62f,0.52f,  MotionOff,   0.20f,0.20f,0.10f,  0.f,  0.65f,0.18f,0.18f, 12.f,Sync1_32,0.18f,0.00f, true,true,false },
        { "Vocals",              "Modern Pop Plate",     StageChamber,        WallMetalPlate,  0.00f, 0.22f, 0.35f,  0.90f,0.74f,0.66f,0.48f,0.54f,0.24f,  true,true,true,true,true,false,   0.56f,0.86f,0.26f,0.76f,0.44f,0.34f,  260.f,16000.f,0.26f,0.68f,  MotionOff,   0.20f,0.20f,0.10f,  0.f,  0.38f,0.26f,0.42f, 20.f,Sync1_16,0.42f,0.08f, true,true,false },
        { "Vocals",              "Intimate Warm Vox",    StageStudioRoom,     WallWood,        0.00f, 0.12f, 0.22f,  0.94f,0.70f,0.42f,0.32f,0.40f,0.18f,  true,true,true,false,true,false,  0.42f,0.70f,0.20f,0.48f,0.32f,0.28f,  200.f,10200.f,0.50f,0.48f,  MotionOff,   0.20f,0.20f,0.10f,  0.f,  0.72f,0.16f,0.28f, 16.f,SyncFree,0.30f,0.00f, true,true,false },
        { "Vocals",              "Wide Dreamy Vox",      StageConcertHall,    WallGlass,       0.00f, 0.42f, 0.65f,  0.76f,0.72f,0.86f,0.78f,0.76f,0.58f,  true,true,true,true,true,true,    0.76f,0.96f,0.58f,0.80f,0.38f,0.48f,  250.f,17200.f,0.22f,0.70f,  MotionOrbit, 0.14f,0.28f,0.15f,  0.f,  0.22f,0.20f,0.54f, 28.f,Sync1_8, 0.56f,0.28f, true,true,false },
        { "Vocals",              "Film Lead Vocal Hall", StageScoringStage,   WallWood,        0.00f, 0.28f, 0.38f,  0.88f,0.82f,0.68f,0.52f,0.62f,0.42f,  true,true,true,true,true,true,    0.62f,0.84f,0.30f,0.64f,0.40f,0.38f,  240.f,13800.f,0.34f,0.62f,  MotionOff,   0.20f,0.20f,0.10f,  0.f,  0.40f,0.24f,0.44f, 24.f,Sync1_16,0.38f,0.06f, true,true,false },
        { "Vocals",              "Arena Chorus",         StageArena,          WallMarble,      0.00f, 0.55f, 0.55f,  0.72f,0.78f,0.88f,0.72f,0.82f,0.74f,  true,true,true,true,true,true,    0.78f,0.96f,0.72f,0.72f,0.30f,0.50f,  220.f,15200.f,0.28f,0.66f,  MotionOff,   0.20f,0.20f,0.10f,  0.f,  0.15f,0.22f,0.56f, 36.f,Sync1_8, 0.48f,0.14f, true,true,false },

        // ==================== 4. PIANO & KEYS (4) ====================
        { "Piano & Keys",        "Intimate Studio Piano",StageStudioRoom,     WallWood,        0.00f, 0.20f, 0.25f,  0.90f,0.78f,0.56f,0.44f,0.38f,0.20f,  true,true,true,true,false,false,  0.46f,0.76f,0.48f,0.56f,0.16f,0.34f,  150.f,12400.f,0.42f,0.54f,  MotionOff,   0.20f,0.20f,0.10f,  0.f,  0.42f,0.14f,0.34f, 14.f,SyncFree,0.28f,0.00f, true,true,false },
        { "Piano & Keys",        "Concert Grand Hall",   StageConcertHall,    WallMarble,      0.00f, 0.40f, 0.42f,  0.78f,0.86f,0.76f,0.62f,0.68f,0.52f,  true,true,true,true,true,true,    0.70f,0.88f,0.62f,0.66f,0.12f,0.46f,  140.f,14600.f,0.30f,0.62f,  MotionOff,   0.20f,0.20f,0.10f,  0.f,  0.22f,0.12f,0.46f, 24.f,SyncFree,0.42f,0.06f, true,true,false },
        { "Piano & Keys",        "Warm Rhodes Chamber",  StageChamber,        WallVelvet,      0.00f, 0.30f, 0.30f,  0.84f,0.74f,0.64f,0.42f,0.56f,0.28f,  true,true,true,false,true,false,  0.54f,0.82f,0.58f,0.44f,0.18f,0.38f,  160.f, 9600.f,0.54f,0.46f,  MotionOrbit, 0.16f,0.32f,0.18f,  0.f,  0.38f,0.10f,0.42f, 18.f,SyncFree,0.52f,0.00f, true,true,false },
        { "Piano & Keys",        "Ethereal Shimmer Keys",StageCathedral,      WallGlass,       0.00f, 0.58f, 0.78f,  0.64f,0.72f,0.84f,0.82f,0.86f,0.78f,  true,true,true,true,true,true,    0.88f,0.96f,0.76f,0.82f,0.14f,0.58f,  180.f,17500.f,0.20f,0.74f,  MotionOrbit, 0.14f,0.45f,0.24f, 45.f,  0.12f,0.10f,0.58f, 28.f,SyncFree,0.66f,0.54f, true,true,false },

        // ==================== 5. GUITAR & ACOUSTIC (4) ====================
        { "Guitar & Acoustic",   "Acoustic Wood Room",   StageStudioRoom,     WallWood,        0.08f, 0.22f, 0.20f,  0.90f,0.76f,0.54f,0.38f,0.40f,0.18f,  true,true,true,true,false,false,  0.40f,0.74f,0.34f,0.60f,0.22f,0.32f,  175.f,13200.f,0.38f,0.58f,  MotionOff,   0.20f,0.20f,0.10f,  0.f,  0.46f,0.24f,0.34f, 12.f,SyncFree,0.24f,0.00f, true,true,false },
        { "Guitar & Acoustic",   "Clean Stereo Pluck",   StageChamber,        WallTileBrick,  -0.14f, 0.28f, 0.30f,  0.86f,0.72f,0.72f,0.46f,0.48f,0.22f,  true,true,true,true,true,false,   0.48f,0.86f,0.46f,0.68f,0.28f,0.36f,  210.f,14800.f,0.32f,0.64f,  MotionOff,   0.20f,0.20f,0.10f,  0.f,  0.30f,0.34f,0.48f, 16.f,Sync1_16,0.34f,0.05f, true,true,false },
        { "Guitar & Acoustic",   "Ambient Swell Guitar", StageDeepSpace,      WallGlass,       0.00f, 0.64f, 0.72f,  0.58f,0.70f,0.86f,0.80f,0.88f,0.84f,  true,true,true,true,true,true,    0.90f,0.98f,0.78f,0.76f,0.12f,0.62f,  170.f,16800.f,0.22f,0.70f,  MotionSpin,  0.14f,0.50f,0.28f,  0.f,  0.10f,0.10f,0.60f, 30.f,SyncFree,0.64f,0.46f, true,true,false },
        { "Guitar & Acoustic",   "Warm Nylon Stage",     StageChamber,        WallBambooReed,  0.12f, 0.26f, 0.24f,  0.88f,0.78f,0.52f,0.36f,0.44f,0.22f,  true,true,true,false,true,false,  0.46f,0.72f,0.30f,0.50f,0.18f,0.34f,  165.f,10800.f,0.48f,0.50f,  MotionOff,   0.20f,0.20f,0.10f,  0.f,  0.45f,0.18f,0.34f, 15.f,SyncFree,0.26f,0.00f, true,true,false },

        // ==================== 6. FLUTE & WOODWINDS (4) ====================
        { "Flute & Woodwinds",   "Solo Flute Bamboo",    StageChamber,        WallBambooReed,  0.00f, 0.24f, 0.35f,  0.90f,0.78f,0.56f,0.48f,0.48f,0.24f,  true,true,true,true,true,false,   0.52f,0.76f,0.24f,0.62f,0.22f,0.38f,  220.f,14200.f,0.36f,0.60f,  MotionOff,   0.20f,0.20f,0.10f,  0.f,  0.45f,0.16f,0.38f, 16.f,SyncFree,0.32f,0.04f, true,true,false },
        { "Flute & Woodwinds",   "Bansuri Nadaswaram",   StageTempleMandapam, WallStone,       0.00f, 0.42f, 0.42f,  0.82f,0.84f,0.74f,0.58f,0.70f,0.56f,  true,true,true,true,true,true,    0.70f,0.88f,0.34f,0.68f,0.26f,0.46f,  230.f,14800.f,0.28f,0.64f,  MotionOff,   0.20f,0.20f,0.10f,  0.f,  0.30f,0.20f,0.54f, 26.f,SyncFree,0.34f,0.10f, true,true,false },
        { "Flute & Woodwinds",   "Orchestral Woodwinds", StageScoringStage,   WallWood,        0.00f, 0.46f, 0.36f,  0.76f,0.84f,0.68f,0.54f,0.60f,0.38f,  true,true,true,true,true,true,    0.58f,0.82f,0.48f,0.60f,0.16f,0.44f,  190.f,13400.f,0.36f,0.58f,  MotionOff,   0.20f,0.20f,0.10f,  0.f,  0.20f,0.14f,0.42f, 20.f,SyncFree,0.34f,0.00f, true,true,false },
        { "Flute & Woodwinds",   "Airy Canopy Winds",    StageConcertHall,    WallMarble,      0.00f, 0.38f, 0.78f,  0.78f,0.74f,0.72f,0.90f,0.64f,0.44f,  true,true,true,true,true,true,    0.66f,0.90f,0.44f,0.78f,0.18f,0.46f,  240.f,16800.f,0.24f,0.70f,  MotionOff,   0.20f,0.20f,0.10f,  0.f,  0.18f,0.14f,0.46f, 22.f,SyncFree,0.44f,0.18f, true,true,false },

        // ==================== 7. BRASS (4) ====================
        { "Brass",               "Studio Punch Horns",   StageStudioRoom,     WallTileBrick,   0.12f, 0.28f, 0.25f,  0.88f,0.78f,0.66f,0.48f,0.42f,0.20f,  true,true,true,true,false,false,  0.40f,0.80f,0.46f,0.66f,0.36f,0.34f,  175.f,13600.f,0.34f,0.60f,  MotionOff,   0.20f,0.20f,0.10f,  0.f,  0.24f,0.42f,0.42f, 14.f,SyncFree,0.20f,0.00f, true,true,false },
        { "Brass",               "Scoring Stage Brass",  StageScoringStage,   WallWood,        0.10f, 0.56f, 0.38f,  0.72f,0.86f,0.80f,0.62f,0.70f,0.54f,  true,true,true,true,true,true,    0.66f,0.88f,0.62f,0.62f,0.22f,0.48f,  155.f,13000.f,0.36f,0.58f,  MotionOff,   0.20f,0.20f,0.10f,  0.f,  0.14f,0.30f,0.50f, 24.f,SyncFree,0.32f,0.00f, true,true,false },
        { "Brass",               "Epic Arena Fanfare",   StageArena,          WallStone,       0.00f, 0.68f, 0.48f,  0.66f,0.82f,0.90f,0.70f,0.82f,0.78f,  true,true,true,true,true,true,    0.80f,0.94f,0.74f,0.68f,0.26f,0.52f,  150.f,13800.f,0.30f,0.62f,  MotionOff,   0.20f,0.20f,0.10f,  0.f,  0.10f,0.32f,0.58f, 36.f,SyncFree,0.36f,0.08f, true,true,false },
        { "Brass",               "Cathedral Low Brass",  StageCathedral,      WallStone,       0.00f, 0.72f, 0.22f,  0.64f,0.84f,0.82f,0.56f,0.84f,0.82f,  true,true,true,true,true,true,    0.86f,0.90f,0.66f,0.46f,0.18f,0.54f,  120.f, 9400.f,0.48f,0.46f,  MotionOff,   0.20f,0.20f,0.10f,  0.f,  0.12f,0.24f,0.54f, 34.f,SyncFree,0.34f,0.00f, true,true,false },

        // ==================== 8. POP & EDM (4) ====================
        { "Pop & EDM",           "Glass Pop Shimmer",    StageStudioRoom,     WallGlass,       0.00f, 0.30f, 0.55f,  0.84f,0.72f,0.80f,0.72f,0.64f,0.36f,  true,true,true,true,true,false,   0.56f,0.92f,0.48f,0.86f,0.48f,0.36f,  270.f,18500.f,0.18f,0.76f,  MotionOff,   0.25f,0.30f,0.15f,  0.f,  0.25f,0.38f,0.52f, 16.f,Sync1_16,0.44f,0.24f, true,true,false },
        { "Pop & EDM",           "Wide Future Bass",     StageConcertHall,    WallMetalPlate,  0.00f, 0.44f, 0.62f,  0.76f,0.74f,0.94f,0.76f,0.80f,0.62f,  true,true,true,true,true,true,    0.72f,0.98f,0.74f,0.78f,0.62f,0.46f,  260.f,16800.f,0.24f,0.70f,  MotionOff,   0.25f,0.35f,0.15f,  0.f,  0.18f,0.44f,0.62f, 20.f,Sync1_16,0.52f,0.20f, true,true,false },
        { "Pop & EDM",           "Pumping Ducking Hall", StageArena,          WallGlass,       0.00f, 0.52f, 0.50f,  0.78f,0.76f,0.88f,0.68f,0.84f,0.74f,  true,true,true,true,true,true,    0.78f,0.96f,0.60f,0.80f,0.82f,0.50f,  250.f,17200.f,0.22f,0.72f,  MotionOff,   0.25f,0.30f,0.15f,  0.f,  0.15f,0.52f,0.58f, 24.f,Sync1_8, 0.48f,0.18f, true,true,false },
        { "Pop & EDM",           "360 Orbit Synth Pad",  StageDeepSpace,      WallMarble,      0.00f, 0.48f, 0.65f,  0.66f,0.72f,0.88f,0.78f,0.86f,0.76f,  true,true,true,true,true,true,    0.84f,0.98f,0.72f,0.74f,0.22f,0.54f,  210.f,15800.f,0.26f,0.68f,  MotionSpin,  0.28f,0.68f,0.24f,  0.f,  0.12f,0.15f,0.56f, 22.f,Sync1_8, 0.58f,0.34f, true,true,false },

        // ==================== 9. CINEMATIC & SFX (4) ====================
        { "Cinematic & SFX",     "Temple Mandapam Epic", StageTempleMandapam, WallStone,       0.00f, 0.60f, 0.45f,  0.72f,0.88f,0.84f,0.66f,0.82f,0.74f,  true,true,true,true,true,true,    0.78f,0.90f,0.56f,0.68f,0.24f,0.50f,  165.f,14000.f,0.28f,0.62f,  MotionOff,   0.20f,0.30f,0.18f,  0.f,  0.18f,0.28f,0.58f, 30.f,SyncFree,0.28f,0.12f, true,true,false },
        { "Cinematic & SFX",     "Dark Cave Suspense",   StageCave,           WallConcrete,    0.00f, 0.76f, 0.20f,  0.60f,0.80f,0.82f,0.52f,0.86f,0.88f,  true,true,true,true,true,true,    0.88f,0.90f,0.64f,0.34f,0.12f,0.58f,  110.f, 7000.f,0.64f,0.40f,  MotionRandom,0.16f,0.54f,0.68f, 90.f,  0.10f,0.14f,0.52f, 44.f,SyncFree,0.42f,0.00f, true,true,false },
        { "Cinematic & SFX",     "Deep Space Freeze",    StageDeepSpace,      WallGlass,       0.00f, 0.68f, 0.85f,  0.52f,0.68f,0.86f,0.86f,0.92f,0.90f,  true,true,true,true,true,true,    0.95f,1.00f,0.82f,0.78f,0.08f,0.68f,  160.f,16800.f,0.20f,0.72f,  MotionOrbit, 0.12f,0.60f,0.36f,  0.f,  0.10f,0.08f,0.64f, 36.f,SyncFree,0.68f,0.50f, true,true,false },
        { "Cinematic & SFX",     "Open Air Outdoor",     StageArena,          WallOpenAir,     0.00f, 0.50f, 0.50f,  0.88f,0.55f,0.48f,0.40f,0.38f,0.20f,  true,true,true,true,true,false,   0.48f,0.76f,0.34f,0.56f,0.16f,0.34f,  140.f,11200.f,0.46f,0.52f,  MotionOff,   0.20f,0.25f,0.15f,  0.f,  0.10f,0.20f,0.22f, 16.f,SyncFree,0.22f,0.00f, true,true,false }
    }};
    return presets;
}

} // namespace Vortex
