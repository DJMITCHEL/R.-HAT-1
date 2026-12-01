#pragma once

#include <juce_audio_basics/juce_audio_basics.h>

namespace Mhat
{

class TransientShaper
{
public:
    struct Parameters
    {
        float attack = 0.0f;     // -100 to +100
        float sustain = 0.0f;    // -100 to +100
        bool bypass = false;
    };

    TransientShaper() = default;
    ~TransientShaper() = default;

    void prepare (double sampleRate);
    void reset();

    void setParameters (const Parameters& params);
    const Parameters& getParameters() const { return params; }

    void process (juce::AudioBuffer<float>& buffer);

private:
    Parameters params;
    double sampleRate = 44100.0;

    // Simple envelope follower for transient detection
    float envelope = 0.0f;
    float prevEnvelope = 0.0f;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (TransientShaper)
};

} // namespace Mhat