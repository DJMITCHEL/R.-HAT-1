#pragma once

#include <juce_audio_basics/juce_audio_basics.h>
#include <juce_dsp/juce_dsp.h>

namespace Mhat
{

class Compressor
{
public:
    struct Parameters
    {
        float thresholdDb = -12.0f;  // -60 to 0
        float ratio = 4.0f;          // 1 to 20 (Inf)
        float attackMs = 10.0f;      // 0.1 to 200
        float releaseMs = 100.0f;    // 5 to 3000
        float kneeDb = 6.0f;         // 0 to 48
        float makeupGainDb = 0.0f;   // 0 to 24
        bool bypass = false;
    };

    struct MeterData
    {
        float inputLevel = 0.0f;
        float outputLevel = 0.0f;
        float gainReductionDb = 0.0f;
    };

    Compressor();
    ~Compressor() = default;

    void prepare (double sampleRate, int maxBlockSize);
    void reset();

    void setParameters (const Parameters& params);
    const Parameters& getParameters() const { return params; }

    void process (juce::AudioBuffer<float>& buffer);
    void processMono (float* data, int numSamples);

    const MeterData& getMeterData() const { return meters; }

    // Para visualización de curva
    void getCompressionCurve (juce::Array<juce::Point<float>>& points, float minDb = -60.0f, float maxDb = 0.0f);

private:
    Parameters params;
    MeterData meters;

    double sampleRate = 44100.0;
    int maxBlockSize = 512;

    // Detector de envelope
    float envelope = 0.0f;
    float attackCoeff = 0.0f;
    float releaseCoeff = 0.0f;

    // Suavizado de gain reduction para meter
    float smoothedGr = 0.0f;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (Compressor)
};

} // namespace Mhat