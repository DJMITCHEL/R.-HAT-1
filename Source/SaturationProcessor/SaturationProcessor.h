#pragma once

#include <juce_audio_basics/juce_audio_basics.h>

namespace Mhat
{

class SaturationProcessor
{
public:
    enum class Type { SoftClip, Tanh, Tube, Tape, Fold };

    struct Parameters
    {
        float driveDb = 0.0f;     // 0-48 dB
        float mix = 0.0f;         // 0-100%
        Type type = Type::SoftClip;
        bool bypass = false;
    };

    SaturationProcessor() = default;
    ~SaturationProcessor() = default;

    void prepare (double sampleRate);
    void reset();

    void setParameters (const Parameters& params);
    const Parameters& getParameters() const { return params; }

    void process (juce::AudioBuffer<float>& buffer);
    void processMono (float* data, int numSamples);

private:
    Parameters params;
    double sampleRate = 44100.0;

    float applySaturation (float x) const;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (SaturationProcessor)
};

} // namespace Mhat