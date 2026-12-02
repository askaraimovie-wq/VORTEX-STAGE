====================================================================
  [N6] VORTEXSTAGE v1.0.1 — Windows VST3 Upload & Testing Guide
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
   மெயின் பக்கத்தில் (Root) அப்லோட் செய்து Replace செய்யுங்கள்.

2. GITHUB ACTIONS AUTO-BUILD (Windows VST3 ONLY!):
   - இப்போது Windows VST3 (`VORTEXSTAGE.vst3`) மட்டும் வேகமாக பில்ட் ஆகும்
     (macOS & Standalone நீக்கப்பட்டுள்ளது).
   - GitHub Repo-வில் `.github/workflows/build.yml` கோப்பைத் திறந்து,
     இந்த ZIP-ல் உள்ள `build.yml` வரிகளை Copy-Paste செய்து Commit செய்யுங்கள்.
   - "Actions" டேபில் `VORTEXSTAGE_v1.0.1_Windows_VST3` டவுன்லோட் ஆகிவிடும்!

3. NEW FEATURES IN VORTEXSTAGE v1.0.1:
   - ALL-CAPS Naming: VORTEXSTAGE.vst3 & VORTEXSTAGE_v1.0.1_Windows_VST3.
   - Compact UI (780x520) + 75% / 100% / 125% / 150% Window Scale (in SPACE & FX).
   - High-Contrast Bright Typography across all 10 Themes.
   - True Front-to-Back (Y-Axis) 3D Depth + Zero-Start Default (X=0, Y=0, Z=0).
   - Separate Horizontal X (PAN) Fader, Vertical Y Fader, Vertical Z Fader
     (Double-Click each to reset ONLY that axis to 0!).
   - GRID: SNAP / GRID: FREE Toggle Button on Stage Panel
     (SNAP ON = snaps cleanly to grid lines/dots; FREE = smooth free movement).
   - 6 Virtual Stage Mics (CLOSE, TREE, OUTRIG, CANOPY, AMBIENT, GALLERY)
     with ON/OFF power buttons, vertical faders & live glowing Mic Dots inside the 3D hall!
   - 10 Wall Material Colors & Hand-Drawn Textures (Wood, Stone, Velvet, Glass, etc.).
   - 6-Knob Live Visual Effects in 3D Stage (DECAY, WIDTH, SPREAD, TONE, DUCKING, MIX + FREEZE).
   - 42 Categorized Instrument Presets with Sub-Menu arrows (Drums, Strings, Vocals,
     Piano, Guitar, Flute, Brass, Pop/EDM, Cinematic) + < > quick buttons.
   - BASS MONO (<150Hz) & Phase-Safe SPREAD & True Infinite FREEZE.

4. NEXT VERSION UPDATE:
   `CMakeLists.txt` கோப்பில் 6-வது வரியில் உள்ள:
       set(VORTEX_VERSION "1.0.1")
   இதை மட்டும் மாற்றினால் UI, VORTEXSTAGE.vst3 & ZIP பெயர் தானாக அப்டேட் ஆகும்!
