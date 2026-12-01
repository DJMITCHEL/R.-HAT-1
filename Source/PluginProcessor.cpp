#include "PluginProcessor.h"
#include "PluginEditor.h"

// Módulos (forward declarations, implementaciones en sus archivos)
namespace Mhat
{
    class AudioEngine;
    class SampleManager;
    class MidiEngine;
    class VoiceManager;
    class PitchEngine;
    class MixerEngine;
    class MasterProcessor;
    class PresetManager;
    class ExportManager;
}

// ============================================================
// PARAMETER LAYOUT
// ============================================================
std::unique_ptr<juce::AudioProcessorValueTreeState::ParameterLayout>
MhatAudioProcessor::createParameterLayout()
{
    auto layout = std::make_unique<juce::AudioProcessorValueTreeState::ParameterLayout>();

    // ------------------------------------------------------------
    // GLOBAL
    // ------------------------------------------------------------
    layout->add (std::make_unique<juce::AudioParameterFloat> (ParameterIDs::masterVolume,
        "Master Volume", juce::NormalisableRange<float> (-60.0f, 6.0f, 0.1f, 1.0f), 0.0f,
        juce::AudioParameterFloatAttributes().withLabel ("dB")));

    layout->add (std::make_unique<juce::AudioParameterBool> (ParameterIDs::masterBypass,
        "Master Bypass", false));

    layout->add (std::make_unique<juce::AudioParameterFloat> (ParameterIDs::globalBpm,
        "Global BPM", juce::NormalisableRange<float> (20.0f, 300.0f, 0.1f), 120.0f));

    layout->add (std::make_unique<juce::AudioParameterFloat> (ParameterIDs::globalSwing,
        "Global Swing", juce::NormalisableRange<float> (0.0f, 100.0f, 0.1f), 0.0f,
        juce::AudioParameterFloatAttributes().withLabel ("%")));

    layout->add (std::make_unique<juce::AudioParameterFloat> (ParameterIDs::globalHumanize,
        "Global Humanize", juce::NormalisableRange<float> (0.0f, 100.0f, 0.1f), 0.0f,
        juce::AudioParameterFloatAttributes().withLabel ("%")));

    layout->add (std::make_unique<juce::AudioParameterChoice> (ParameterIDs::keyMode,
        "Key Mode", juce::StringArray {"Auto", "Manual"}, 1)); // Default Manual

    layout->add (std::make_unique<juce::AudioParameterChoice> (ParameterIDs::keyRoot,
        "Key Root", juce::StringArray {"C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"}, 0));

    layout->add (std::make_unique<juce::AudioParameterChoice> (ParameterIDs::keyScale,
        "Key Scale", juce::StringArray {"Major", "Minor"}, 0));

    // ------------------------------------------------------------
    // SAMPLE SLOTS (10 iniciales)
    // ------------------------------------------------------------
    constexpr int numInitialSamples = 10;
    for (int i = 0; i < numInitialSamples; ++i)
    {
        layout->add (std::make_unique<juce::AudioParameterString> (paramID (ParameterIDs::samplePath, i),
            "Sample " + juce::String (i + 1) + " Path", "",
            juce::AudioProcessorParameter::genericParameter));

        layout->add (std::make_unique<juce::AudioParameterBool> (paramID (ParameterIDs::sampleEnabled, i),
            "Sample " + juce::String (i + 1) + " Enabled", true));

        layout->add (std::make_unique<juce::AudioParameterFloat> (paramID (ParameterIDs::sampleVolume, i),
            "Sample " + juce::String (i + 1) + " Volume",
            juce::NormalisableRange<float> (-60.0f, 6.0f, 0.1f), 0.0f,
            juce::AudioParameterFloatAttributes().withLabel ("dB")));

        layout->add (std::make_unique<juce::AudioParameterFloat> (paramID (ParameterIDs::samplePan, i),
            "Sample " + juce::String (i + 1) + " Pan",
            juce::NormalisableRange<float> (-100.0f, 100.0f, 0.1f), 0.0f));

        layout->add (std::make_unique<juce::AudioParameterFloat> (paramID (ParameterIDs::samplePitch, i),
            "Sample " + juce::String (i + 1) + " Pitch",
            juce::NormalisableRange<float> (-24.0f, 24.0f, 1.0f), 0.0f,
            juce::AudioParameterFloatAttributes().withLabel ("st")));

        layout->add (std::make_unique<juce::AudioParameterFloat> (paramID (ParameterIDs::sampleFineTune, i),
            "Sample " + juce::String (i + 1) + " Fine Tune",
            juce::NormalisableRange<float> (-100.0f, 100.0f, 0.1f), 0.0f,
            juce::AudioParameterFloatAttributes().withLabel ("cents")));
    }

    // ------------------------------------------------------------
    // MIXER CHANNELS (10)
    // ------------------------------------------------------------
    constexpr int numMixerChannels = 10;
    for (int i = 0; i < numMixerChannels; ++i)
    {
        layout->add (std::make_unique<juce::AudioParameterFloat> (paramID (ParameterIDs::chVolume, i),
            "Ch " + juce::String (i + 1) + " Volume",
            juce::NormalisableRange<float> (-60.0f, 6.0f, 0.1f), 0.0f,
            juce::AudioParameterFloatAttributes().withLabel ("dB")));

        layout->add (std::make_unique<juce::AudioParameterFloat> (paramID (ParameterIDs::chPan, i),
            "Ch " + juce::String (i + 1) + " Pan",
            juce::NormalisableRange<float> (-100.0f, 100.0f, 0.1f), 0.0f));

        layout->add (std::make_unique<juce::AudioParameterFloat> (paramID (ParameterIDs::chPitch, i),
            "Ch " + juce::String (i + 1) + " Pitch",
            juce::NormalisableRange<float> (-24.0f, 24.0f, 1.0f), 0.0f,
            juce::AudioParameterFloatAttributes().withLabel ("st")));

        layout->add (std::make_unique<juce::AudioParameterBool> (paramID (ParameterIDs::chMute, i),
            "Ch " + juce::String (i + 1) + " Mute", false));

        layout->add (std::make_unique<juce::AudioParameterBool> (paramID (ParameterIDs::chSolo, i),
            "Ch " + juce::String (i + 1) + " Solo", false));
    }

    // ------------------------------------------------------------
    // MASTER COMPRESSOR
    // ------------------------------------------------------------
    layout->add (std::make_unique<juce::AudioParameterFloat> (ParameterIDs::masterCompThresh,
        "Master Comp Threshold", juce::NormalisableRange<float> (-60.0f, 0.0f, 0.1f), -12.0f,
        juce::AudioParameterFloatAttributes().withLabel ("dB")));

    layout->add (std::make_unique<juce::AudioParameterChoice> (ParameterIDs::masterCompRatio,
        "Master Comp Ratio", juce::StringArray {"2:1", "3:1", "4:1", "6:1", "8:1", "10:1", "20:1", "Inf:1"}, 2));

    layout->add (std::make_unique<juce::AudioParameterFloat> (ParameterIDs::masterCompAttack,
        "Master Comp Attack", juce::NormalisableRange<float> (0.1f, 200.0f, 0.1f, 0.3f), 10.0f,
        juce::AudioParameterFloatAttributes().withLabel ("ms")));

    layout->add (std::make_unique<juce::AudioParameterFloat> (ParameterIDs::masterCompRelease,
        "Master Comp Release", juce::NormalisableRange<float> (5.0f, 3000.0f, 0.1f, 0.3f), 100.0f,
        juce::AudioParameterFloatAttributes().withLabel ("ms")));

    layout->add (std::make_unique<juce::AudioParameterFloat> (ParameterIDs::masterCompKnee,
        "Master Comp Knee", juce::NormalisableRange<float> (0.0f, 48.0f, 0.1f), 6.0f,
        juce::AudioParameterFloatAttributes().withLabel ("dB")));

    layout->add (std::make_unique<juce::AudioParameterFloat> (ParameterIDs::masterCompMakeup,
        "Master Comp Makeup", juce::NormalisableRange<float> (0.0f, 24.0f, 0.1f), 0.0f,
        juce::AudioParameterFloatAttributes().withLabel ("dB")));

    layout->add (std::make_unique<juce::AudioParameterBool> (ParameterIDs::masterCompBypass,
        "Master Comp Bypass", false));

    // ------------------------------------------------------------
    // MASTER EQ (4 bandas)
    // ------------------------------------------------------------
    constexpr int numEQBands = 4;
    for (int i = 0; i < numEQBands; ++i)
    {
        layout->add (std::make_unique<juce::AudioParameterFloat> (paramID (ParameterIDs::masterEQFreq, i),
            "Master EQ Band " + juce::String (i + 1) + " Freq",
            juce::NormalisableRange<float> (20.0f, 20000.0f, 1.0f, 0.3f),
            (i == 0) ? 80.0f : (i == 1) ? 320.0f : (i == 2) ? 2500.0f : 8000.0f,
            juce::AudioParameterFloatAttributes().withLabel ("Hz")));

        layout->add (std::make_unique<juce::AudioParameterFloat> (paramID (ParameterIDs::masterEQGain, i),
            "Master EQ Band " + juce::String (i + 1) + " Gain",
            juce::NormalisableRange<float> (-24.0f, 24.0f, 0.1f), 0.0f,
            juce::AudioParameterFloatAttributes().withLabel ("dB")));

        layout->add (std::make_unique<juce::AudioParameterFloat> (paramID (ParameterIDs::masterEQQ, i),
            "Master EQ Band " + juce::String (i + 1) + " Q",
            juce::NormalisableRange<float> (0.1f, 10.0f, 0.01f), 1.0f));

        layout->add (std::make_unique<juce::AudioParameterChoice> (paramID (ParameterIDs::masterEQType, i),
            "Master EQ Band " + juce::String (i + 1) + " Type",
            juce::StringArray {"Bell", "Low Shelf", "High Shelf", "Low Pass", "High Pass", "Notch"},
            (i == 0) ? 1 : (i == numEQBands - 1) ? 2 : 0));

        layout->add (std::make_unique<juce::AudioParameterBool> (paramID (ParameterIDs::masterEQBypass, i),
            "Master EQ Band " + juce::String (i + 1) + " Bypass", false));
    }

    // ------------------------------------------------------------
    // MASTER SATURATION
    // ------------------------------------------------------------
    layout->add (std::make_unique<juce::AudioParameterFloat> (ParameterIDs::masterSatDrive,
        "Master Sat Drive", juce::NormalisableRange<float> (0.0f, 48.0f, 0.1f), 0.0f,
        juce::AudioParameterFloatAttributes().withLabel ("dB")));

    layout->add (std::make_unique<juce::AudioParameterFloat> (ParameterIDs::masterSatMix,
        "Master Sat Mix", juce::NormalisableRange<float> (0.0f, 100.0f, 0.1f), 0.0f,
        juce::AudioParameterFloatAttributes().withLabel ("%")));

    layout->add (std::make_unique<juce::AudioParameterChoice> (ParameterIDs::masterSatType,
        "Master Sat Type", juce::StringArray {"Soft Clip", "Tanh", "Tube", "Tape", "Fold"}, 0));

    layout->add (std::make_unique<juce::AudioParameterBool> (ParameterIDs::masterSatBypass,
        "Master Sat Bypass", false));

    // ------------------------------------------------------------
    // MASTER LIMITER
    // ------------------------------------------------------------
    layout->add (std::make_unique<juce::AudioParameterFloat> (ParameterIDs::masterLimThresh,
        "Master Lim Threshold", juce::NormalisableRange<float> (-24.0f, 0.0f, 0.1f), -1.0f,
        juce::AudioParameterFloatAttributes().withLabel ("dB")));

    layout->add (std::make_unique<juce::AudioParameterFloat> (ParameterIDs::masterLimRelease,
        "Master Lim Release", juce::NormalisableRange<float> (1.0f, 500.0f, 0.1f), 50.0f,
        juce::AudioParameterFloatAttributes().withLabel ("ms")));

    layout->add (std::make_unique<juce::AudioParameterBool> (ParameterIDs::masterLimBypass,
        "Master Lim Bypass", false));

    return layout;
}

// ============================================================
// CONSTRUCTOR / DESTRUCTOR
// ============================================================
MhatAudioProcessor::MhatAudioProcessor()
    : AudioProcessor (BusesProperties()
                        .withInput  ("Input",  juce::AudioChannelSet::stereo(), false)
                        .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      apvts (*this, nullptr, "M-HAT_STATE", createParameterLayout()),
      currentSampleRate (44100.0)
{
    // Inicializar módulos (se crean en prepareToPlay cuando sabemos sample rate)
    // Pero el APVTS ya está listo
}

MhatAudioProcessor::~MhatAudioProcessor()
{
    // Cleanup
}

// ============================================================
// PREPARE / RELEASE / PROCESS
// ============================================================
void MhatAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    currentSampleRate = sampleRate;

    // TODO: Instanciar módulos reales aquí
    // audioEngine = std::make_unique<Mhat::AudioEngine> (sampleRate, samplesPerBlock);
    // sampleManager = std::make_unique<Mhat::SampleManager> (sampleRate);
    // midiEngine = std::make_unique<Mhat::MidiEngine> (sampleRate);
    // voiceManager = std::make_unique<Mhat::VoiceManager> ();
    // pitchEngine = std::make_unique<Mhat::PitchEngine> ();
    // mixerEngine = std::make_unique<Mhat::MixerEngine> (numMixerChannels);
    // masterProcessor = std::make_unique<Mhat::MasterProcessor> (sampleRate);
    // presetManager = std::make_unique<Mhat::PresetManager> (this);
    // exportManager = std::make_unique<Mhat::ExportManager> (this);

    // Cargar presets de fábrica
    loadFactoryPresets();

    DBG ("M-HAT: prepareToPlay @ " + juce::String (sampleRate) + " Hz, block " + juce::String (samplesPerBlock));
}

void MhatAudioProcessor::releaseResources()
{
    // TODO: Limpiar módulos
    DBG ("M-HAT: releaseResources");
}

void MhatAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    const int numSamples = buffer.getNumSamples();
    const int numChannels = buffer.getNumChannels();

    // Clear output buffer (plugin es instrumento, no procesa input)
    buffer.clear();

    // TODO: Flujo de audio real:
    // 1. Obtener eventos MIDI del motor de secuenciación para este bloque
    // 2. VoiceManager asigna/actualiza voices
    // 3. Para cada voice: sample + pitch + per-hit FX
    // 4. MixerEngine suma canales
    // 5. MasterProcessor procesa bus master
    // 6. Medidores actualizan valores para UI (lock-free)

    // Placeholder: generar tono de prueba si hay notas MIDI entrantes (para testing)
    for (const auto metadata : midiMessages)
    {
        if (metadata.numBytes >= 3 && metadata.getMessage().isNoteOn())
        {
            // Generar sine wave simple para test
            const float freq = juce::MidiMessage::getMidiNoteInHertz (metadata.getMessage().getNoteNumber());
            const float velocity = metadata.getMessage().getVelocity() / 127.0f;
            const int startSample = metadata.samplePosition;

            for (int ch = 0; ch < numChannels; ++ch)
            {
                float* data = buffer.getWritePointer (ch);
                for (int i = startSample; i < numSamples; ++i)
                {
                    float t = (i - startSample) / (float) getSampleRate();
                    data[i] += velocity * 0.1f * std::sin (2.0f * juce::MathConstants<float>::pi * freq * t);
                }
            }
        }
    }

    // Actualizar host info
    if (auto* playHead = getPlayHead())
    {
        juce::AudioPlayHead::PositionInfo posInfo;
        if (playHead->getPosition (posInfo))
            updateHostInfo (posInfo);
    }

    // Evitar denormals
    for (int ch = 0; ch < numChannels; ++ch)
        juce::FloatVectorOperations::add (buffer.getWritePointer (ch), 0.0f, numSamples);
}

// ============================================================
// STATE MANAGEMENT
// ============================================================
void MhatAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    // Serializar APVTS + estado de módulos
    auto state = apvts.copyState();
    std::unique_ptr<juce::XmlElement> xml (state.createXml());
    if (xml)
    {
        juce::MemoryOutputStream mo (destData, false);
        xml->writeTo (mo);
    }
}

void MhatAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xml (juce::parseXml (static_cast<const char*> (data), sizeInBytes));
    if (xml && xml->hasTagName (apvts.state.getType()))
    {
        apvts.replaceState (juce::ValueTree::fromXml (*xml));
    }
}

// ============================================================
// EDITOR
// ============================================================
juce::AudioProcessorEditor* MhatAudioProcessor::createEditor()
{
    return new MhatAudioProcessorEditor (*this);
}

// ============================================================
// PROGRAMS / PRESETS
// ============================================================
void MhatAudioProcessor::changeProgramName (int index, const juce::String& newName)
{
    if (index >= 0 && index < presets.size())
    {
        presets.getReference (index).name = newName;
    }
}

// ============================================================
// HOST SYNC
// ============================================================
void MhatAudioProcessor::updateHostInfo (const juce::AudioPlayHead::PositionInfo& posInfo)
{
    if (posInfo.bpm.hasValue())
        hostInfo.bpm = *posInfo.bpm;

    if (posInfo.ppqPosition.hasValue())
        hostInfo.ppqPosition = *posInfo.ppqPosition;

    if (posInfo.timeSignature.hasValue())
    {
        hostInfo.timeSigNumerator = posInfo.timeSignature->numerator;
        hostInfo.timeSigDenominator = posInfo.timeSignature->denominator;
    }

    hostInfo.isPlaying = posInfo.isPlaying;
    hostInfo.isRecording = posInfo.isRecording;

    // Sync BPM al parámetro global si no estamos en modo manual
    // (El editor decidirá cuándo aplicar)
}

// ============================================================
// PRESETS
// ============================================================
void MhatAudioProcessor::loadPreset (int index)
{
    if (index >= 0 && index < presets.size())
    {
        currentPresetIndex = index;
        // TODO: Aplicar preset al APVTS y módulos
        DBG ("M-HAT: Loading preset " + presets[index].name);
    }
}

void MhatAudioProcessor::loadFactoryPresets()
{
    presets.clear();

    struct FactoryPreset { const char* name; const char* author; const char* category; };
    FactoryPreset factories[] = {
        {"DJ MICHEL DARK HATS", "DJ MICHEL", "Trap"},
        {"DETROIT TRAP HATS", "DJ MICHEL", "Detroit"},
        {"DRILL HATS", "DJ MICHEL", "Drill"},
        {"FAST ROLLS", "DJ MICHEL", "Speed"},
        {"STREET HATS", "DJ MICHEL", "Street"},
        {"AMERIKANO HATS", "DJ MICHEL", "Hybrid"}
    };

    for (auto& f : factories)
    {
        PresetInfo pi;
        pi.name = f.name;
        pi.author = f.author;
        pi.category = f.category;
        pi.data = apvts.copyState(); // Base state
        presets.add (pi);
    }

    DBG ("M-HAT: Loaded " + juce::String (presets.size()) + " factory presets");
}

void MhatAudioProcessor::saveUserPreset (const juce::String& name, const juce::String& author, const juce::String& category)
{
    PresetInfo pi;
    pi.name = name;
    pi.author = author;
    pi.category = category;
    pi.data = apvts.copyState();
    presets.add (pi);
    currentPresetIndex = presets.size() - 1;
    DBG ("M-HAT: Saved user preset " + name);
}