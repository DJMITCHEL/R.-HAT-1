# M-HAT — DJ MICHEL HI-HAT CREATION STUDIO
## Documento de Arquitectura Técnica

---

### 1. VISIÓN GENERAL

**M-HAT** es un instrumento virtual VST3 especializado en la creación y manipulación de patrones de Hi-Hats para Trap, Drill y Detroit Trap. Combina sampler, motor MIDI, procesamiento por golpe y mezcla/mastering en una sola interfaz profesional.

**Host objetivo**: FL Studio 26 (Windows 11 x64)
**Framework**: JUCE 8.x (C++17)
**Formato**: VST3
**Build system**: CMake + FetchContent (JUCE auto-descargable)

---

### 2. ARQUITECTURA DE MÓDULOS

```
M-HAT/
├── PluginProcessor.cpp/h        # Núcleo: AudioProcessor, estado, parámetros APVTS
├── PluginEditor.cpp/h           # UI principal: 5 pestañas, LookAndFeel global
│
├── AudioEngine/                 # Motor de audio tiempo real
│   ├── AudioEngine.h/cpp        # Procesamiento por bloques, voice management
│   └── Voice.h/cpp              # Voice individual (un golpe = una voice)
│
├── SampleManager/               # Gestión de samples WAV
│   ├── SampleManager.h/cpp      # Carga, banks, waveform cache, drag&drop
│   ├── Sample.h/cpp             # Metadata + AudioBuffer + waveform data
│   └── SampleBank.h/cpp         # Colección serializable de samples
│
├── MidiEngine/                  # Motor MIDI + patrones
│   ├── MidiEngine.h/cpp         # Secuenciador, sync host, playback
│   ├── MidiPattern.h/cpp        # Patrón: notas, tiempo, loop, BPM
│   ├── MidiNote.h/cpp           # Nota individual + parámetros por golpe
│   ├── MidiFileLoader.h/cpp     # Import/export .mid (JUCE MidiFile)
│   └── MidiPatternEditor.h/cpp  # Edición: rolls, stutters, humanize, swing
│
├── VoiceManager/                # Asignación voices → samples + parámetros
│   ├── VoiceManager.h/cpp       # Pool de voices, stealing, allocation
│   └── VoiceParams.h            # Struct parámetros por golpe (POD, thread-safe)
│
├── PerHitProcessor/             # Cadena FX por golpe
│   ├── PerHitProcessor.h/cpp    # Pipeline: Pitch→Vol→Pan→EQ→Comp→Sat→Trans→Rev→Delay
│   ├── HitFXChain.h/cpp         # Contenedor módulos FX con bypass individual
│   └── HitFXParams.h            # Parámetros por módulo (APVTS-friendly)
│
├── PitchEngine/                 # Motor de tonalidad
│   ├── PitchEngine.h/cpp        # Auto/Manual key, transpose, scale mapping
│   ├── KeyDetector.h/cpp        # Detección tonalidad desde MIDI (best-effort)
│   └── ScaleMapper.h/cpp        # Quantize notas a escala
│
├── Compressor/                  # Compresor profesional (por golpe + master)
│   ├── Compressor.h/cpp         # Peak/RMS detect, soft-knee, makeup, GR meter
│   └── CompressorVisualizer.h/cpp # Curva, medidores GR in/out (para UI)
│
├── EQProcessor/                 # EQ paramétrico (3-4 bandas)
│   ├── EQProcessor.h/cpp        # Biquad filters, spectrum analyzer data
│   └── EQBand.h                 # Freq, Gain, Q, Type, Bypass
│
├── SaturationProcessor/         # Saturación/Drive
│   └── SaturationProcessor.h/cpp # Tanh, soft clip, waveshaping, mix
│
├── TransientShaper/             # Transient shaper
│   └── TransientShaper.h/cpp    # Attack/Sustain, detection envelope
│
├── ReverbProcessor/             # Reverb algorítmica
│   └── ReverbProcessor.h/cpp    # Freeverb-based, predelay, damp, size, mix
│
├── DelayProcessor/              # Delay estéreo
│   └── DelayProcessor.h/cpp     # Time, feedback, filter, ping-pong, mix
│
├── EffectsEngine/               # Router/fábrica de FX
│   ├── EffectsEngine.h/cpp      # Crea cadenas, gestiona bypass global, preset FX
│   └── FXFactory.h/cpp          # Registro de tipos de efecto
│
├── MixerEngine/                 # Mezcla 10 canales + master
│   ├── MixerEngine.h/cpp        # Summing, per-channel vol/pan/pitch/mute/solo
│   ├── MixerChannel.h/cpp       # Canal individual + medidor
│   └── MeterBridge.h/cpp        # Peak/RMS meters thread-safe para UI
│
├── MasterProcessor/             # Bus master
│   ├── MasterProcessor.h/cpp    # Comp→EQ→Sat→Limiter, medidores out
│   └── Limiter.h/cpp            # True peak limiter opcional
│
├── PresetManager/               # Sistema de presets completo
│   ├── PresetManager.h/cpp      # Load/save/delete, factory presets
│   ├── Preset.h/cpp             # Estructura JSON serializable
│   └── FactoryPresets.h         # DJ MICHEL DARK HATS, DETROIT TRAP, etc.
│
├── ExportManager/               # Exportación audio/MIDI
│   ├── ExportManager.h/cpp      # Render offline, WAV 16/24-bit, 44.1/48k, MIDI
│   └── ExportOptions.h          # Configuración exportación
│
└── UI/                          # Interfaz gráfica
    ├── LookAndFeel/
    │   ├── MhatLookAndFeel.h/cpp    # Knobs, sliders, colors negro/amarillo
    │   ├── MhatColors.h             # Paleta DJ MICHEL
    │   └── FontManager.h/cpp        # Carga fuentes custom
    ├── Components/
    │   ├── WaveformDisplay.h/cpp    # Forma de onda real con cursor play
    │   ├── Knob.h/cpp               # Knob iluminado, value tooltip
    │   ├── Meter.h/cpp              # Medidor animado peak/RMS/GR
    │   ├── MidiGrid.h/cpp           # Piano roll / step sequencer
    │   ├── SampleSlot.h/cpp         # Slot sample con drag&drop
    │   ├── FXModule.h/cpp           # Panel módulo FX con controles
    │   ├── MixerChannelStrip.h/cpp  # Strip canal mixer
    │   └── PresetBrowser.h/cpp      # Browser presets con categorías
    └── Tabs/
        ├── SamplesTab.h/cpp         # Pestaña 1: Sampler, banks, waveform
        ├── MidiTab.h/cpp            # Pestaña 2: Secuenciador, editor MIDI
        ├── PitchTab.h/cpp           # Pestaña 3: Key detect, transpose, scale
        ├── MixerTab.h/cpp           # Pestaña 4: 10 canales + medidores
        └── MasterTab.h/cpp          # Pestaña 5: Master bus, export
```

---

### 3. FLUJO DE AUDIO (REAL-TIME THREAD)

```
processBlock (PluginProcessor)
├── 1. MidiEngine::getNextMidiEvents()  → notas activas este bloque
├── 2. VoiceManager::allocateVoices()   → crea/actualiza voices
├── 3. Para cada voice activa:
│   ├── SampleManager::getSampleData()  → puntero buffer + metadata
│   ├── PitchEngine::process()          → transpose, fine tune
│   ├── PerHitProcessor::process()      → cadena FX completa (9 módulos)
│   └── Voice::render()                 → escribe en buffer salida
├── 4. MixerEngine::process()           → summing 10 canales → stereo
├── 5. MasterProcessor::process()       → bus master (comp/eq/sat/limiter)
├── 6. MeterBridge::update()            → copia peak/RMS/GR para UI (lock-free)
└── 7. Output buffer listo
```

**Reglas tiempo real**:
- **Cero allocations** en processBlock (pools pre-reservados)
- **Cero locks** en audio thread (atomic + lock-free ring buffers para UI)
- **Sample-accurate** timing via sample offsets en MidiNote
- **Voice stealing** LRU con fade-out rápido (5ms) para evitar clicks

---

### 4. ESTADO Y PARÁMETROS (APVTS)

**AudioProcessorValueTreeState** con IDs estructurados:

```
Global:
  - masterVolume, masterBypass
  - globalBpm (sync host), globalSwing, globalHumanize
  - keyMode (Auto/Manual), keyRoot, keyScale (Major/Minor)

Per-Sample (10 iniciales, expansibles):
  - sample_{i}_path, sample_{i}_enabled
  - sample_{i}_volume, pan, pitch, fineTune

Per-Hit (máx 128 voces simultáneas, serializado en pattern):
  - hit_{n}_sampleIndex, hit_{n}_volume, pan, pitch, fineTune
  - hit_{n}_velocity, startOffset, length, reverse, mute, solo, fxBypass
  - hit_{n}_fx_{module}_enabled + parámetros módulo

Mixer (10 canales):
  - ch_{i}_volume, pan, pitch, mute, solo
  - ch_{i}_fx_enabled + parámetros

Master:
  - masterComp_{thresh,ratio,attack,release,knee,makeup,bypass}
  - masterEQ_{band1..4}_{freq,gain,q,type,bypass}
  - masterSat_{drive,mix,type,bypass}
  - masterLim_{threshold,release,bypass}
```

**Persistencia**: `getStateInformation` / `setStateInformation` → JSON binario (juce::ValueTree → MemoryBlock). Presets = mismo formato + metadatos (nombre, autor, tags, versión).

---

### 5. MIDI Y SINCRONIZACIÓN HOST

- **MidiInput**: recibe notas del host para preview/trigger manual
- **MidiOutput**: **NO** emitimos MIDI (FL Studio no lo enruta bien desde VST3i). El plugin es **generador de audio**, no generador MIDI.
- **Host Sync**: `AudioPlayHead::getPosition()` → BPM, timeSig, ppqPosition, isPlaying, isRecording
- **Patrón interno**: `MidiPattern` con resolución 960 PPQ, loop length en beats
- **Export MIDI**: `MidiFile` de JUCE → .mid estándar (Type 1, tracks por canal)

> **Nota crítica**: FL Studio 26 **no** recibe MIDI saliente de VST3 instruments de forma usable. La especificación VST3 lo permite, pero el host no lo expone en el Piano Roll. Por tanto: **el patrón vive dentro del plugin**, se exporta a .mid si el usuario quiere arrastrarlo a FL.

---

### 6. DETECCIÓN TONALIDAD (AUTO KEY)

**Realista**: No hay API estándar VST3/FL para "tonalidad del proyecto".
Implementación honesta:

1. **Análisis MIDI entrante**: Si el host envía notas en el track (modo "detectar desde MIDI entrante"), analizamos las últimas N notas y estimamos key (algoritmo Krumhansl-Schmuckler simplificado).
2. **Entrada manual**: Usuario selecciona root + scale.
3. **Host chord track (futuro)**: Si FL añade VST3 `IChordTrack` o similar, nos suscribimos.

**Auto Key = best-effort**, nunca "mágico". UI muestra confianza (%). Manual siempre disponible y prioritario.

---

### 7. INTERFAZ — ESPECIFICACIÓN VISUAL

**Tema DJ MICHEL**:
- Fondo: `#0D0D0D` (negro profundo)
- Panel: `#1A1A1A` (gris oscuro)
- Borde/Accent: `#FFD700` (amarillo intenso / gold)
- Knob track: `#2A2A2A` → `#FFD700` (valor)
- Texto principal: `#FFFFFF`
- Texto secundario: `#AAAAAA`
- Mute/Solo: Rojo `#FF3333` / Verde `#33FF33`
- Medidores: Verde → Amarillo → Rojo (peak hold 2s)

**Tipografía**: Inter / Roboto (cargada desde Resources/Fonts/, fallback system)
**Tamaño ventana**: 1280×820 mínimo, redimensionable (mantiene aspect ratio opcional)
**Pestañas**: Superiores, icono + texto, estado activo amarillo

**Componentes clave**:
- `WaveformDisplay`: Shader-style o Path, zoom horizontal, cursor playhead, selección start/end
- `MidiGrid`: Piano roll (teclado vertical + grid temporal), step-seq toggle, multi-select, drag velocity
- `Knob`: Rotary con anillo LED, double-click = reset, shift = fine, tooltip valor
- `Meter`: Vertical/Horizontal, peak + RMS, GR overlay (compresor), 60fps UI timer

---

### 8. EXPORTACIÓN

**Audio (Offline Render)**:
- `AudioProcessor::renderNextBlock` en hilo background (no RT)
- Formatos: WAV PCM 16-bit / 24-bit, 44.1 / 48 kHz, Stereo
- Opciones: Render pattern completo / Render loop (BPM-sync, N barras)
- Normalización opcional (-1 dBFS true peak)

**MIDI**:
- `MidiFile` Type 1, 1 track por canal mixer (10 tracks)
- Resolución 960 PPQ
- Incluye: notas, CC (volume/pan/pitch), tempo map

---

### 9. PRESETS DE FÁBRICA (6 iniciales)

| Preset | Estilo | Características |
|--------|--------|-----------------|
| DJ MICHEL DARK HATS | Trap oscuro | Samples cerrados, rolls 1/32, comp agresivo, reverb corta |
| DETROIT TRAP HATS | Detroit | Abiertos + cerrados, swing 60%, saturación tube, delay ping-pong |
| DRILL HATS | UK Drill | Triplets, stutters, pitch-down rolls, transient shaper agresivo |
| FAST ROLLS | Speed | Rolls 1/64, humanize bajo, compressor fast attack |
| STREET HATS | Street | Crudos, poca procesamiento, EQ mid-boost, dry |
| AMERIKANO HATS | Híbrido | Mix cerrado/abierto, reverb larga, saturation tape |

---

### 10. COMPILACIÓN Y DESPLIEGUE

**Requisitos Windows**:
- Visual Studio 2022 17.8+ con "Desktop development with C++"
- Windows 11 SDK (10.0.22621+)
- CMake 3.25+ (incluido en VS Installer)

**CMake (FetchContent)**:
```cmake
# Descarga JUCE 8.x automáticamente desde GitHub
FetchContent_Declare(juce
  GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
  GIT_TAG        8.0.0  # o latest stable
)
```

**Build**:
```bash
cmake -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release
# Resultado: build/M-HAT_artefacts/Release/VST3/M-HAT.vst3
```

**Instalación FL Studio**: Copiar `.vst3` a `C:\Program Files\Common Files\VST3\` o ruta custom de FL → Refresh plugins.

---

### 11. PRÓXIMOS PASOS (FASES)

| Fase | Entregable |
|------|------------|
| 1 | Estructura, CMake, PluginProcessor/Editor base, LookAndFeel, 5 tabs vacías, build OK |
| 2 | AudioEngine + VoiceManager + SampleManager (carga WAV, waveform, drag&drop) |
| 3 | MidiEngine + MidiPattern + MidiPatternEditor (grid, rolls, humanize, export .mid) |
| 4 | PerHitProcessor + 9 módulos FX + PitchEngine (Auto/Manual key) |
| 5 | Compressor profesional + visualización GR real |
| 6 | MixerEngine (10 ch) + MasterProcessor (comp/eq/sat/limiter) + medidores |
| 7 | PresetManager (factory + user) + ExportManager (WAV/MIDI) |
| 8 | UI completa: waveform, midi grid, knobs, meters, preset browser, tabs funcionales |
| 9 | Integración, testing FL Studio 26, bugfix, optimización RT, release build |

---

### 12. RIESGOS Y MITIGACIONES

| Riesgo | Mitigación |
|--------|------------|
| FL Studio no recibe MIDI out | Documentado: patrón interno + export .mid |
| JUCE 8 breaking changes | Pinnear tag estable (8.0.x), tests CI |
| Performance: 128 voices × 9 FX | Pool voices, bypass early-out, SIMD biquads |
| Drag&Drop WAV en Windows | `FileDragAndDropTarget` + async load (thread pool) |
| Estado grande (presets) | ValueTree → JSON binario, lazy-load samples |
| Auto Key poco fiable | Honest UI: "Detected: F# Minor (72% confidence)" |

---

*Documento vivo — se actualiza cada fase.*