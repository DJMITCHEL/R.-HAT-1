#pragma once

#include <juce_audio_basics/juce_audio_basics.h>
#include "Compressor/Compressor.h"
#include "EQProcessor/EQProcessor.h"
#include "SaturationProcessor/SaturationProcessor.h"

namespace Mhat
{

class Limiter
{
public:
    struct Parameters
    {
        float thresholdDb = -1.0f;   // -24 to 0
        float releaseMs = 50.0f;     // 1-500
        bool bypass = false;
    };

    Limiter() = default;
    ~Limiter() = default;

    void prepare (double sampleRate);
    void reset();

    void setParameters (const Parameters& params);
    const Parameters& getParameters() const { return params; }

    void process (juce::AudioBuffer<float>& buffer);

    float getGainReductionDb() const { return gainReductionDb; }

private:
    Parameters params;
    double sampleRate = 44100.0;
    float envelope = 0.0f;
    float releaseCoeff = 0.0f;
    float gainReductionDb = 0.0f;

    void updateCoefficients();
};

class MasterProcessor
{
public:
    struct Parameters
    {
        Compressor::Parameters compParams;
        EQProcessor::Parameters eqParams;
        SaturationProcessor::Parameters satParams;
        Limiter::Parameters limParams;
        float masterVolumeDb = 0.0f;
        bool globalBypass = false;
    };

    struct MeterData
    {
        float inputPeak = 0.0f;
        float inputRms = 0.0f;
        float outputPeak = 0.0f;
        float outputRms = 0.0f;
        float compGr = 0.0f;
        float limGr = 0.0f;
    };

    MasterProcessor();
    ~MasterProcessor() = default;

    void prepare (double sampleRate, int maxBlockSize);
    void reset();

    void setParameters (const Parameters& params);
    const Parameters& getParameters() const { return params; }

    void process (juce::AudioBuffer<float>& buffer);

    const MeterData& getMeterData() const { return meters; }
    const Compressor::MeterData& getCompMeterData() const { return comp.getMeterData(); }
    float getLimGr() const { return limiter.getGainReductionDb(); }

private:
    Parameters params;
    double sampleRate = 44100.0;
    int maxBlockSize = 512;

    Compressor comp;
    EQProcessor eq;
    SaturationProcessor sat;
    Limiter limiter;

    MeterData meters;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MasterProcessor)
};

} // namespace Mhat