#pragma once

#include <juce_audio_basics/juce_audio_basics.h>
#include <juce_core/juce_core.h>

namespace Mhat
{

struct SampleData
{
    juce::AudioBuffer<float> buffer;
    double sampleRate = 44100.0;
    int numChannels = 0;
    int numSamples = 0;
    double durationSeconds = 0.0;
    juce::String fileName;
    juce::String filePath;
    juce::Array<float> waveformData; // Downsampled para display
};

class SampleManager
{
public:
    SampleManager (double sampleRate);
    ~SampleManager() = default;

    void setSampleRate (double sr) { currentSampleRate = sr; }

    // Cargar sample en slot (async en thread pool)
    bool loadSample (int slotIndex, const juce::File& file);
    void unloadSample (int slotIndex);
    void unloadAllSamples();

    // Acceso a datos
    const SampleData* getSample (int slotIndex) const;
    SampleData* getSample (int slotIndex);
    int getNumSlots() const { return maxSlots; }
    void setMaxSlots (int n) { maxSlots = n; samples.resize (n); }

    // Waveform data para UI (downsampled)
    const juce::Array<float>* getWaveformData (int slotIndex) const;

    // Banks
    struct SampleBank
    {
        juce::String name;
        juce::Array<juce::String> samplePaths; // relative paths
        juce::Array<double> sampleGains;
        juce::Array<int> samplePitches;
    };
    bool saveBank (const juce::File& file, const SampleBank& bank);
    bool loadBank (const juce::File& file, SampleBank& bank);

private:
    double currentSampleRate = 44100.0;
    int maxSlots = 10;
    juce::Array<SampleData> samples;

    // Generar waveform downsampled para display
    void generateWaveformData (SampleData& sample);

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (SampleManager)
};

} // namespace Mhat