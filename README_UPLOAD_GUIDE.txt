====================================================================
  [N6] VORTEX STAGE v1.0.0 — Full Edition Upload & Testing Guide
====================================================================

1. FLAT FILES (NO CODE SUB-FOLDERS!)
   இந்த ZIP-ல் உள்ள அனைத்து கோட் ஃபைல்களும் நேரடியாக வெளியிலேயே இருக்கும்:
   - CMakeLists.txt
   - VortexDSP.h
   - VortexThemes.h
   - PluginProcessor.h
   - PluginProcessor.cpp
   - PluginEditor.h
   - PluginEditor.cpp

   இவை அனைத்தையும் நேரடியாக உங்கள் GitHub Repository-யின்
   மெயின் பக்கத்தில் (Root) அப்லோட் செய்துவிடுங்கள்.

2. GITHUB ACTIONS AUTO-BUILD (Windows Fix Included!):
   - முன்பு வந்த Visual Studio 2022 எர்ரர் சரி செய்யப்பட்டு,
     `cmake -B build -A x64` என அப்டேட் செய்யப்பட்டுள்ளது.
   - மொபைல் / பிரவுசரில் அப்லோட் செய்தால்:
     1) GitHub-ல் "Add file" -> "Create new file" கிளிக் செய்யுங்கள்.
     2) பெயர் இடத்தில்: .github/workflows/build.yml என்று டைப் செய்யுங்கள்.
     3) இந்த ZIP-ல் வெளியிலேயே இருக்கும் `build.yml` வரிகளை Copy-Paste செய்து
        "Commit changes" கொடுங்கள்.
     4) "Actions" டேபில் Windows & macOS `.vst3` ஃபைல்கள் ரெடியாகிவிடும்!

3. UI PAGES & FEATURES TO TEST:
   - Main Stage View: [N6] VORTEX STAGE v1.0.0, 10 Stages, 10 Wall Materials
     (Live 3D Wall Reflection Animation), Orch/Band Guides, Draggable X/Y Orb,
     Z-Height Slider (+Mouse Scroll), 6 Knobs + FREEZE.
   - THEME Icon: Left-click to cycle 10 themes (Sketchbook Cream, Noise & Paper,
     Noise Dark, Blueprint Indigo, etc.) | Right-click for instant 10-theme menu.
   - TONE / MOTION Pill Toggle:
     * Tone & Motion Page: Live EQ Tone Shape Graph + LOW CUT, HIGH CUT,
       DAMPING, BRIGHTNESS + 3D Motion Path Preview + OFF/ORBIT/SPIN/RANDOM +
       RATE, RADIUS, CHAOS, PHASE + Z-HEIGHT + animated wander wave!
     * SPACE & FX Sub-Tab: PROXIMITY, PUNCH SAVE, CROSS-BOUNCE, PRE-DELAY +
       BPM SYNC, TAIL MOD, SHIMMER (+1 Oct), HEAD SHADOW, BASS MONO (<120Hz),
       WALL ANIMATION toggle, 10-Theme Selector.

4. VERSION UPDATE (v1.0.0 -> v1.0.1 / v1.1.0):
   `CMakeLists.txt` கோப்பில் 6-வது வரியில் உள்ள:
       set(VORTEX_VERSION "1.0.0")
   இதை மட்டும் மாற்றினால் UI, VST3 மற்றும் GitHub Zip பெயர் தானாக மாறும்!
