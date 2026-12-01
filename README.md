# M-HAT — DJ MICHEL HI-HAT CREATION STUDIO

Plugin VST3 profesional para creación de patrones de Hi-Hats (Trap, Drill, Detroit Trap).

## 🎯 Características Principales

- **Sampler** con 10+ slots expansibles, drag & drop WAV, waveform real
- **Motor MIDI** completo: piano roll, step sequencer, rolls, stutters, humanize, swing
- **Procesamiento por golpe**: 9 módulos FX independientes (Pitch, Vol, Pan, EQ, Comp, Sat, Transient, Reverb, Delay)
- **Sistema de tonalidad**: Auto-detect (desde MIDI) + Manual (12 notas × mayor/menor)
- **Compresor profesional** con visualización GR real, curva de compresión
- **Mixer 10 canales** + **Master bus** (Comp, EQ, Sat, Limiter)
- **Exportación**: WAV 16/24-bit 44.1/48kHz + MIDI Type 1
- **Presets** de fábrica (6 estilos) + usuario
- **UI profesional**: Negro/amarillo DJ MICHEL, knobs iluminados, medidores animados

## 🛠 Requisitos de Compilación (Windows)

- **Windows 11** (64-bit)
- **Visual Studio 2022 17.8+** con workload **"Desktop development with C++"**
- **CMake 3.25+** (incluido en VS Installer)
- Conexión a internet (primera compilación para descargar JUCE 8)

## 📦 Compilación Rápida

### Opción A: Script automático (recomendado)
```cmd
cd M-HAT
BuildScripts\build_windows.bat
```

### Opción B: Manual con CMake
```cmd
cd M-HAT
cmake -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release
```

### Opción C: Abrir en Visual Studio
1. Abre `M-HAT` como carpeta CMake en VS 2022
2. Configuración: **Release**, **x64**
3. Build → Build All

## 📁 Resultado

El VST3 se genera en:
```
build/M-HAT_artefacts/Release/VST3/M-HAT.vst3
```

## 🎹 Instalación en FL Studio 26

1. Copia `M-HAT.vst3` a:
   ```
   C:\Program Files\Common Files\VST3\
   ```
   (o tu carpeta VST3 personalizada)

2. En FL Studio: **Options → Manage plugins → Refresh**

3. Busca "M-HAT" en el plugin database y añádelo a tus favoritos

## 🏗 Estructura del Proyecto

```
M-HAT/
├── CMakeLists.txt              # Configuración CMake + FetchContent JUCE
├── BuildScripts/
│   └── build_windows.bat       # Script de compilación Windows
├── Documentation/
│   └── ARCHITECTURE.md         # Arquitectura técnica completa
├── Resources/
│   ├── Fonts/                  # Fuentes custom (opcional)
│   ├── Images/                 # Imágenes/Iconos
│   └── Presets/                # Presets de fábrica
└── Source/
    ├── PluginProcessor.h/.cpp  # Núcleo del plugin (APVTS, state)
    ├── PluginEditor.h/.cpp     # Editor principal + 5 tabs
    ├── UI/
    │   ├── LookAndFeel/        # MhatLookAndFeel, Colors, FontManager
    │   ├── Components/         # Componentes reutilizables
    │   └── Tabs/               # SamplesTab, MidiTab, PitchTab, MixerTab, MasterTab
    ├── AudioEngine/            # Motor de audio tiempo real
    ├── SampleManager/          # Carga/gestión samples WAV
    ├── MidiEngine/             # Secuenciador, patrones, import/export MIDI
    ├── MidiPatternEditor/      # Edición avanzada (rolls, stutters, etc.)
    ├── VoiceManager/           # Pool de voices, stealing, render
    ├── PerHitProcessor/        # Procesamiento individual por golpe
    ├── PitchEngine/            # Auto/Manual key, transpose, quantize
    ├── Compressor/             # Compresor profesional + medidores GR
    ├── EQProcessor/            # EQ 4-bandas paramétrico
    ├── SaturationProcessor/    # Saturación 5 tipos
    ├── TransientShaper/        # Transient shaper
    ├── ReverbProcessor/        # Reverb algorítmica (JUCE dsp)
    ├── DelayProcessor/         # Delay estéreo + ping-pong + tempo sync
    ├── EffectsEngine/          # HitFXChain + factory presets
    ├── MixerEngine/            # 10 canales + solo/mute logic + medidores
    ├── MasterProcessor/        # Master bus (Comp, EQ, Sat, Limiter)
    ├── PresetManager/          # Factory + user presets, save/load
    └── ExportManager/          # Render offline WAV + MIDI export
```

## 🎨 Personalización Visual

Colores definidos en `Source/UI/LookAndFeel/MhatColors.h`:
- **Background**: `#0D0D0D` (negro profundo)
- **Panels**: `#1A1A1A` / `#222222`
- **Accent Gold**: `#FFD700` (amarillo DJ MICHEL)
- **Meters**: Verde → Amarillo → Naranja → Rojo

## 📋 Estado del Desarrollo (Fase 1 Completa)

✅ **Completado:**
- Arquitectura modular documentada (`Documentation/ARCHITECTURE.md`)
- CMake con FetchContent JUCE 8 auto-descargable
- PluginProcessor con APVTS completo (100+ parámetros)
- PluginEditor con 5 pestañas funcionales + LookAndFeel DJ MICHEL
- Módulos core: AudioEngine, SampleManager, MidiEngine, VoiceManager, PitchEngine
- Procesadores FX: Compressor, EQ, Saturation, Transient, Reverb, Delay
- EffectsEngine con HitFXChain y presets
- MixerEngine (10 ch) + MasterProcessor (Comp/EQ/Sat/Lim)
- PresetManager (6 factory presets) + ExportManager
- Build script Windows

⏳ **Próximas Fases:**
- **Fase 2**: Integración completa AudioEngine ↔ VoiceManager ↔ SampleManager
- **Fase 3**: Piano Roll / Step Sequencer UI funcional en MidiTab
- **Fase 4**: PerHitProcessor conectado a VoiceManager + FX chain por golpe
- **Fase 5**: Waveform display real, medidores animados, drag & drop WAV
- **Fase 6**: Testing en FL Studio 26, optimización RT, release build

## 🐛 Troubleshooting

### "CMake no encuentra Visual Studio"
- Asegúrate de tener **Visual Studio 2022** (no VS Code)
- En VS Installer: **Desktop development with C++** ✓
- Reinicia terminal tras instalar

### "JUCE fetch falla"
- Verifica conexión a internet (primera build)
- Si falla persistentemente: descarga JUCE 8 manualmente y apunta `JUCE_SOURCE_DIR` en CMake

### "Error linking VST3"
- Windows SDK 10.0.22621+ requerido (incluido en VS 2022 17.8+)
- Build en **Release**, **x64** únicamente

### Plugin no aparece en FL Studio
- Verifica que `M-HAT.vst3` esté en `C:\Program Files\Common Files\VST3\`
- FL Studio → Options → Manage plugins → **Refresh** (botón "Find more")
- Comprueba arquitectura: **VST3 64-bit only**

## 📄 Licencia

Copyright (c) 2025 DJ MICHEL. All rights reserved.
Desarrollado para uso profesional en producción musical.

## 🤝 Soporte

Para bugs, feature requests o consultas técnicas:
- Revisa `Documentation/ARCHITECTURE.md` para detalles de implementación
- Verifica que estés en la última versión del código

---

**M-HAT** — *Donde los hi-hats cobran vida.*
**DJ MICHEL** — *Professional Sound Design*