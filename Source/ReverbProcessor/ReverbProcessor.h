#pragma once

#include <juce_audio_basics/juce_audio_basics.h>
#include <juce_dsp/juce_dsp.h>

namespace Mhat
{

class ReverbProcessor
{
public:
    struct Parameters
    {
        float roomSize = 0.5f;      // 0-1
        float damping = 0.5f;       // 0-1
        float wetLevel = 0.3f;      // 0-1
        float dryLevel = 1.0f;      // 0-1
        float width = 1.0f;         // 0-1
        float preDelayMs = 20.0f;   // 0-200
        bool bypass = false;
    };

    ReverbProcessor();
    ~ReverbProcessor() = default;

    void prepare (double sampleRate, int maxBlockSize);
    void reset();

    void setParameters (const Parameters& params);
    const Parameters& getParameters() const { return params; }

    void process (juce::AudioBuffer<float>& buffer);

private:
    Parameters params;
    double sampleRate = 44100.0;

    juce::dsp::Reverb reverb;
    juce::dsp::Reverb::Parameters reverbParams;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ReverbProcessor)
};

} // namespace Mhat