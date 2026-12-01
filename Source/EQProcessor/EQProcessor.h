#pragma once

#include <juce_audio_basics/juce_audio_basics.h>
#include <juce_dsp/juce_dsp.h>

namespace Mhat
{

class EQProcessor
{
public:
    struct BandParams
    {
        float frequency = 1000.0f;  // 20-20000
        float gainDb = 0.0f;        // -24 to +24
        float q = 1.0f;             // 0.1-10
        int type = 0;               // 0=Bell, 1=LowShelf, 2=HighShelf, 3=LowPass, 4=HighPass, 5=Notch
        bool bypass = false;
    };

    struct Parameters
    {
        BandParams bands[4];
        bool globalBypass = false;
    };

    EQProcessor();
    ~EQProcessor() = default;

    void prepare (double sampleRate, int maxBlockSize);
    void reset();

    void setParameters (const Parameters& params);
    const Parameters& getParameters() const { return params; }

    void process (juce::AudioBuffer<float>& buffer);

private:
    Parameters params;
    double sampleRate = 44100.0;

    // Filtros por canal y banda
    juce::OwnedArray<juce::dsp::IIR::Filter<float>> filters;

    void updateFilters();
    void createFilter (juce::dsp::IIR::Filter<float>& filter, const BandParams& bp);

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (EQProcessor)
};

} // namespace Mhat