#pragma once

#include <juce_audio_basics/juce_audio_basics.h>
#include <juce_dsp/juce_dsp.h>

namespace Mhat
{

class AudioEngine
{
public:
    AudioEngine (double sampleRate, int maxBlockSize);
    ~AudioEngine() = default;

    void prepare (double sampleRate, int maxBlockSize);
    void release();

    // Procesa un bloque de audio (llamado desde PluginProcessor::processBlock)
    void processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages);

    // Configuración
    void setSampleRate (double sr) { sampleRate = sr; }
    double getSampleRate() const { return sampleRate; }

private:
    double sampleRate = 44100.0;
    int maxBlockSize = 512;

    // Buffers internos reutilizados (evitar allocations)
    juce::AudioBuffer<float> tempBuffer;
    juce::MidiBuffer tempMidiBuffer;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (AudioEngine)
};

} // namespace Mhat