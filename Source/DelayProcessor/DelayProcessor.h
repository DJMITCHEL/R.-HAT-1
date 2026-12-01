#pragma once

#include <juce_audio_basics/juce_audio_basics.h>
#include <juce_dsp/juce_dsp.h>

namespace Mhat
{

class DelayProcessor
{
public:
    struct Parameters
    {
        float timeMs = 250.0f;      // 1-2000 ms
        float feedback = 0.3f;      // 0-0.95
        float mix = 0.0f;           // 0-1
        float lowCut = 20.0f;       // 20-2000
        float highCut = 20000.0f;   // 200-20000
        bool pingPong = false;
        bool tempoSync = false;     // Sync to host BPM
        float syncValue = 0.25f;    // 1/4, 1/8, 1/16, etc.
        bool bypass = false;
    };

    DelayProcessor();
    ~DelayProcessor() = default;

    void prepare (double sampleRate, int maxBlockSize);
    void reset();

    void setParameters (const Parameters& params);
    const Parameters& getParameters() const { return params; }

    void setSampleRate (double sr) { sampleRate = sr; updateDelayLine(); }
    void setBpm (double bpm) { hostBpm = bpm; updateDelayLine(); }

    void process (juce::AudioBuffer<float>& buffer);

private:
    Parameters params;
    double sampleRate = 44100.0;
    double hostBpm = 120.0;

    juce::dsp::DelayLine<float> delayLineL, delayLineR;
    juce::dsp::IIR::Filter<float> lowCutFilterL, lowCutFilterR;
    juce::dsp::IIR::Filter<float> highCutFilterL, highCutFilterR;

    int maxDelaySamples = 0;

    void updateDelayLine();
    void updateFilters();

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (DelayProcessor)
};

} // namespace Mhat