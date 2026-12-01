#include "DelayProcessor.h"
#include <cmath>

namespace Mhat
{

DelayProcessor::DelayProcessor() {}

void DelayProcessor::prepare (double sr, int maxBlock)
{
    sampleRate = sr;
    maxDelaySamples = (int) (2.0 * sr); // Max 2 seconds
    delayLineL.prepare ({sr, (uint32) maxBlock, 1});
    delayLineR.prepare ({sr, (uint32) maxBlock, 1});
    delayLineL.setMaximumDelayInSamples (maxDelaySamples);
    delayLineR.setMaximumDelayInSamples (maxDelaySamples);
    reset();
}

void DelayProcessor::reset()
{
    delayLineL.clear();
    delayLineR.clear();
    lowCutFilterL.reset();
    lowCutFilterR.reset();
    highCutFilterL.reset();
    highCutFilterR.reset();
    updateFilters();
}

void DelayProcessor::setParameters (const Parameters& p)
{
    params = p;
    updateDelayLine();
    updateFilters();
}

void DelayProcessor::updateDelayLine()
{
    float delayMs = params.timeMs;
    if (params.tempoSync && hostBpm > 0)
    {
        float beatMs = 60000.0f / (float) hostBpm;
        delayMs = beatMs * params.syncValue * 4.0f; // syncValue as fraction of whole note
    }
    delayMs = juce::jlimit (1.0f, 2000.0f, delayMs);

    int delaySamples = (int) (delayMs * 0.001 * sampleRate);
    delaySamples = juce::jlimit (1, maxDelaySamples - 1, delaySamples);

    delayLineL.setDelay (delaySamples);
    delayLineR.setDelay (delaySamples);
}

void DelayProcessor::updateFilters()
{
    using Coeffs = juce::dsp::IIR::Coefficients<float>;
    float fs = (float) sampleRate;

    lowCutFilterL.coefficients = Coeffs::makeHighPass (fs, juce::jlimit (20.0f, 2000.0f, params.lowCut));
    lowCutFilterR.coefficients = Coeffs::makeHighPass (fs, juce::jlimit (20.0f, 2000.0f, params.lowCut));

    highCutFilterL.coefficients = Coeffs::makeLowPass (fs, juce::jlimit (200.0f, 20000.0f, params.highCut));
    highCutFilterR.coefficients = Coeffs::makeLowPass (fs, juce::jlimit (200.0f, 20000.0f, params.highCut));
}

void DelayProcessor::process (juce::AudioBuffer<float>& buffer)
{
    if (params.bypass || params.mix <= 0.0f)
        return;

    const int numChannels = buffer.getNumChannels();
    const int numSamples = buffer.getNumSamples();

    if (numChannels < 2)
        return;

    float* left = buffer.getWritePointer (0);
    float* right = buffer.getWritePointer (1);

    float feedback = juce::jlimit (0.0f, 0.95f, params.feedback);
    float mix = juce::jlimit (0.0f, 1.0f, params.mix);

    for (int i = 0; i < numSamples; ++i)
    {
        float inL = left[i];
        float inR = right[i];

        // Read delayed signals
        float delL = delayLineL.popSample (0);
        float delR = delayLineR.popSample (0);

        // Apply filters to feedback
        float fbL = lowCutFilterL.processSample (0, delL);
        fbL = highCutFilterL.processSample (0, fbL);

        float fbR = lowCutFilterR.processSample (0, delR);
        fbR = highCutFilterR.processSample (0, fbR);

        // Ping-pong
        if (params.pingPong)
        {
            delayLineL.pushSample (0, inL + fbR * feedback);
            delayLineR.pushSample (0, inR + fbL * feedback);
        }
        else
        {
            delayLineL.pushSample (0, inL + fbL * feedback);
            delayLineR.pushSample (0, inR + fbR * feedback);
        }

        // Mix
        left[i] = inL + delL * mix;
        right[i] = inR + delR * mix;
    }
}

} // namespace Mhat