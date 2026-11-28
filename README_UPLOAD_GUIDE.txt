====================================================================
  [N6] VORTEX STAGE v1.0.0 — GitHub Upload & Version Update Guide
====================================================================

1. FLAT FILES (NO CODE SUB-FOLDERS!)
   இந்த ZIP-ல இருக்குற எல்லா கோட் ஃபைல்களும் ஒரே இடத்துல (Flat) இருக்கும்:
   - CMakeLists.txt
   - VortexDSP.h
   - VortexThemes.h
   - PluginProcessor.h
   - PluginProcessor.cpp
   - PluginEditor.h
   - PluginEditor.cpp

   இதை அனைத்தையும் நேரடியாக உங்கள் GitHub Repository-யின்
   மெயின் பக்கத்தில் (Root) அப்லோட் பண்ணிடலாம். எந்த ஃபோல்டரும் உருவாக்கத் தேவையில்லை!

2. GITHUB ACTIONS AUTO-BUILD (build.yml):
   GitHub Actions தானாக Windows & macOS .vst3 பில்ட் செய்ய:
   - நீங்கள் ZIP-ஐ Extract செய்து Git/Desktop மூலம் Push செய்தால்,
     உள்ளே இருக்கும் `.github/workflows/build.yml` தானாக வேலை செய்யும்.
   - மொபைல் / பிரவுசரில் மட்டும் அப்லோட் செய்கிறீர்கள் என்றால்:
     1) GitHub Repo-வில் "Add file" -> "Create new file" கிளிக் செய்யுங்கள்.
     2) File name இடத்தில் அப்படியே:
        .github/workflows/build.yml
        என்று டைப் செய்தால் GitHub தானாகவே ஃபோல்டரை உருவாக்கிவிடும்!
     3) இந்த ZIP-ல் வெளியிலேயே கொடுத்திருக்கும் `build.yml` கோப்பின்
        உள்ளடக்கத்தை Copy-Paste செய்து "Commit changes" அழுத்துங்கள்.
     4) "Actions" டேபில் Windows & macOS `.vst3` ஃபைல்கள் ரெடியாகிவிடும்!

3. HOW TO UPDATE VERSION (v1.0.0 -> v1.0.1 / v1.1.0):
   `CMakeLists.txt` கோப்பில் 6-வது வரியில் உள்ள:
       set(VORTEX_VERSION "1.0.0")
   இதை மட்டும் மாற்றினால் போதும்!
   UI-யில் உள்ள வெர்ஷன் நம்பர், VST3 பைனரி வெர்ஷன், மற்றும்
   GitHub Actions Zip பெயர் மூன்றும் தானாகவே அப்டேட் ஆகிவிடும்!
