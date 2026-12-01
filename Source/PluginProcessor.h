#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_audio_basics/juce_audio_basics.h>
#include <juce_dsp/juce_dsp.h>
#include <juce_midi/juce_midi.h>

// Forward declarations de módulos
namespace Mhat
{
    class AudioEngine;
    class SampleManager;
    class MidiEngine;
    class VoiceManager;
    class PerHitProcessor;
    class PitchEngine;
    class Compressor;
    class EQProcessor;
    class SaturationProcessor;
    class TransientShaper;
    class ReverbProcessor;
    class DelayProcessor;
    class EffectsEngine;
    class MixerEngine;
    class MasterProcessor;
    class PresetManager;
    class ExportManager;
}

// IDs de parámetros centralizados
namespace ParameterIDs
{
    // Global
    constexpr char masterVolume[]      = "masterVolume";
    constexpr char masterBypass[]      = "masterBypass";
    constexpr char globalBpm[]         = "globalBpm";
    constexpr char globalSwing[]       = "globalSwing";
    constexpr char globalHumanize[]    = "globalHumanize";
    constexpr char keyMode[]           = "keyMode";       // 0=Auto, 1=Manual
    constexpr char keyRoot[]           = "keyRoot";       // 0-11
    constexpr char keyScale[]          = "keyScale";      // 0=Major, 1=Minor

    // Sample slots (0-9 iniciales, expansibles)
    constexpr char samplePath[]        = "samplePath";    // base + index
    constexpr char sampleEnabled[]     = "sampleEnabled";
    constexpr char sampleVolume[]      = "sampleVolume";
    constexpr char samplePan[]         = "samplePan";
    constexpr char samplePitch[]       = "samplePitch";
    constexpr char sampleFineTune[]    = "sampleFineTune";

    // Mixer channels (10)
    constexpr char chVolume[]          = "chVolume";
    constexpr char chPan[]             = "chPan";
    constexpr char chPitch[]           = "chPitch";
    constexpr char chMute[]            = "chMute";
    constexpr char chSolo[]            = "chSolo";

    // Master Compressor
    constexpr char masterCompThresh[]  = "masterCompThresh";
    constexpr char masterCompRatio[]   = "masterCompRatio";
    constexpr char masterCompAttack[]  = "masterCompAttack";
    constexpr char masterCompRelease[] = "masterCompRelease";
    constexpr char masterCompKnee[]    = "masterCompKnee";
    constexpr char masterCompMakeup[]  = "masterCompMakeup";
    constexpr char masterCompBypass[]  = "masterCompBypass";

    // Master EQ (4 bandas)
    constexpr char masterEQFreq[]      = "masterEQFreq";
    constexpr char masterEQGain[]      = "masterEQGain";
    constexpr char masterEQQ[]         = "masterEQQ";
    constexpr char masterEQType[]      = "masterEQType";
    constexpr char masterEQBypass[]    = "masterEQBypass";

    // Master Saturation
    constexpr char masterSatDrive[]    = "masterSatDrive";
    constexpr char masterSatMix[]      = "masterSatMix";
    constexpr char masterSatType[]     = "masterSatType";
    constexpr char masterSatBypass[]   = "masterSatBypass";

    // Master Limiter
    constexpr char masterLimThresh[]   = "masterLimThresh";
    constexpr char masterLimRelease[]  = "masterLimRelease";
    constexpr char masterLimBypass[]   = "masterLimBypass";
}

// Helper para generar IDs con índice
inline juce::String paramID (const char* base, int index)
{
    return juce::String (base) + juce::String (index);
}

// ============================================================
// PLUGIN PROCESSOR
// ============================================================
class MhatAudioProcessor  : public juce::AudioProcessor
{
public:
    // Constructor / Destructor
    MhatAudioProcessor();
    ~MhatAudioProcessor() override;

    // ============================================================
    // AUDIO PROCESSOR OVERRIDES
    // ============================================================
    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    // ============================================================
    // STATE MANAGEMENT
    // ============================================================
    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    // ============================================================
    // PLUGIN INFO
    // ============================================================
    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return "M-HAT"; }
    bool acceptsMidi() const override { return true; }
    bool producesMidi() const override { return false; }  // No MIDI out (ver arquitectura)
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 0.0; }

    // ============================================================
    // PROGRAMS / PRESETS
    // ============================================================
    int getNumPrograms() override { return presets.size(); }
    int getCurrentProgram() override { return currentPresetIndex; }
    void setCurrentProgram (int index) override { loadPreset (index); }
    const juce::String getProgramName (int index) override { return presets[index].name; }
    void changeProgramName (int index, const juce::String& newName) override;

    // ============================================================
    // APVTS - Parameter access
    // ============================================================
    juce::AudioProcessorValueTreeState& getAPVTS() { return apvts; }
    const juce::AudioProcessorValueTreeState& getAPVTS() const { return apvts; }

    // ============================================================
    // MÓDULOS - Accessors para Editor
    // ============================================================
    Mhat::AudioEngine*     getAudioEngine()     { return audioEngine.get(); }
    Mhat::SampleManager*   getSampleManager()   { return sampleManager.get(); }
    Mhat::MidiEngine*      getMidiEngine()      { return midiEngine.get(); }
    Mhat::VoiceManager*    getVoiceManager()    { return voiceManager.get(); }
    Mhat::PitchEngine*     getPitchEngine()     { return pitchEngine.get(); }
    Mhat::MixerEngine*     getMixerEngine()     { return mixerEngine.get(); }
    Mhat::MasterProcessor* getMasterProcessor() { return masterProcessor.get(); }
    Mhat::PresetManager*   getPresetManager()   { return presetManager.get(); }
    Mhat::ExportManager*   getExportManager()   { return exportManager.get(); }

    // ============================================================
    // HOST SYNC
    // ============================================================
    void updateHostInfo (const juce::AudioPlayHead::PositionInfo& posInfo);

    // Sample rate actual
    double getSampleRate() const { return currentSampleRate; }

private:
    // ============================================================
    // APVTS Y PARÁMETROS
    // ============================================================
    juce::AudioProcessorValueTreeState apvts;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ParameterLayout> createParameterLayout();

    // ============================================================
    // MÓDULOS CORE
    // ============================================================
    std::unique_ptr<Mhat::AudioEngine>     audioEngine;
    std::unique_ptr<Mhat::SampleManager>   sampleManager;
    std::unique_ptr<Mhat::MidiEngine>      midiEngine;
    std::unique_ptr<Mhat::VoiceManager>    voiceManager;
    std::unique_ptr<Mhat::PitchEngine>     pitchEngine;
    std::unique_ptr<Mhat::MixerEngine>     mixerEngine;
    std::unique_ptr<Mhat::MasterProcessor> masterProcessor;
    std::unique_ptr<Mhat::PresetManager>   presetManager;
    std::unique_ptr<Mhat::ExportManager>   exportManager;

    // ============================================================
    // ESTADO
    // ============================================================
    double currentSampleRate = 44100.0;
    int currentPresetIndex = 0;

    struct PresetInfo
    {
        juce::String name;
        juce::String author;
        juce::String category;
        juce::ValueTree data;
    };
    juce::Array<PresetInfo> presets;

    // Host sync info
    struct HostInfo
    {
        double bpm = 120.0;
        double ppqPosition = 0.0;
        int timeSigNumerator = 4;
        int timeSigDenominator = 4;
        bool isPlaying = false;
        bool isRecording = false;
    } hostInfo;

    // ============================================================
    // PRESETS
    // ============================================================
    void loadPreset (int index);
    void loadFactoryPresets();
    void saveUserPreset (const juce::String& name, const juce::String& author, const juce::String& category);

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MhatAudioProcessor)
};