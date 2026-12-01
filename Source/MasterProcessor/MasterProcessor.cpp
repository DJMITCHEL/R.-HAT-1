#include "MasterProcessor.h"
#include <cmath>

namespace Mhat
{

// ============================================================
// LIMITER
// ============================================================
void Limiter::prepare (double sr)
{
    sampleRate = sr;
    updateCoefficients();
    reset();
}

void Limiter::reset()
{
    envelope = 0.0f;
    gainReductionDb = 0.0f;
}

void Limiter::updateCoefficients()
{
    releaseCoeff = std::exp (-1.0f / (params.releaseMs / 1000.0f * sampleRate));
}

void Limiter::setParameters (const Parameters& p)
{
    params = p;
    updateCoefficients();
}

void Limiter::process (juce::AudioBuffer<float>& buffer)
{
    if (params.bypass)
        return;

    const int numChannels = buffer.getNumChannels();
    const int numSamples = buffer.getNumSamples();

    float thresholdLin = std::pow (10.0f, params.thresholdDb / 20.0f);

    for (int ch = 0; ch < numChannels; ++ch)
    {
        float* data = buffer.getWritePointer (ch);

        for (int i = 0; i < numSamples; ++i)
        {
            float input = data[i];
            float absInput = std::abs (input);

            // Envelope follower (peak)
            if (absInput > envelope)
                envelope = absInput;
            else
                envelope = envelope * releaseCoeff + absInput * (1.0f - releaseCoeff);

            // Limiting
            if (envelope > thresholdLin)
            {
                float gain = thresholdLin / envelope;
                data[i] = input * gain;
                float gr = 20.0f * std::log10 (gain);
                gainReductionDb = gainReductionDb * 0.9f + (-gr) * 0.1f;
            }
            else
            {
                gainReductionDb *= 0.95f;
            }
        }
    }
}

// ============================================================
// MASTER PROCESSOR
// ============================================================
MasterProcessor::MasterProcessor() {}

void MasterProcessor::prepare (double sr, int maxBlock)
{
    sampleRate = sr;
    maxBlockSize = maxBlock;

    comp.prepare (sr, maxBlock);
    eq.prepare (sr, maxBlock);
    sat.prepare (sr);
    limiter.prepare (sr);
}

void MasterProcessor::reset()
{
    comp.reset();
    eq.reset();
    sat.reset();
    limiter.reset();
    meters = {};
}

void MasterProcessor::setParameters (const Parameters& p)
{
    params = p;
    comp.setParameters (p.compParams);
    eq.setParameters (p.eqParams);
    sat.setParameters (p.satParams);
    limiter.setParameters (p.limParams);
}

void MasterProcessor::process (juce::AudioBuffer<float>& buffer)
{
    if (params.globalBypass)
        return;

    const int numSamples = buffer.getNumSamples();

    // Input meters
    float inPeak = 0.0f, inRmsSum = 0.0f;
    for (int ch = 0; ch < buffer.getNumChannels(); ++ch)
    {
        const float* data = buffer.getReadPointer (ch);
        for (int i = 0; i < numSamples; ++i)
        {
            float absVal = std::abs (data[i]);
            inPeak = std::max (inPeak, absVal);
            inRmsSum += absVal * absVal;
        }
    }
    meters.inputPeak = inPeak;
    meters.inputRms = std::sqrt (inRmsSum / (numSamples * buffer.getNumChannels()));

    // Chain: Comp -> EQ -> Sat -> Limiter
    if (!params.compParams.bypass)
        comp.process (buffer);

    if (!params.eqParams.globalBypass)
        eq.process (buffer);

    if (!params.satParams.bypass)
        sat.process (buffer);

    if (!params.limParams.bypass)
        limiter.process (buffer);

    // Master volume
    if (params.masterVolumeDb != 0.0f)
    {
        float gain = std::pow (10.0f, params.masterVolumeDb / 20.0f);
        buffer.applyGain (gain);
    }

    // Output meters
    float outPeak = 0.0f, outRmsSum = 0.0f;
    for (int ch = 0; ch < buffer.getNumChannels(); ++ch)
    {
        const float* data = buffer.getReadPointer (ch);
        for (int i = 0; i < numSamples; ++i)
        {
            float absVal = std::abs (data[i]);
            outPeak = std::max (outPeak, absVal);
            outRmsSum += absVal * absVal;
        }
    }
    meters.outputPeak = outPeak;
    meters.outputRms = std::sqrt (outRmsSum / (numSamples * buffer.getNumChannels()));

    meters.compGr = comp.getMeterData().gainReductionDb;
    meters.limGr = limiter.getGainReductionDb();
}

} // namespace Mhat