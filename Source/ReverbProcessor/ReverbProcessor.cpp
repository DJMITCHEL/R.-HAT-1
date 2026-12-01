#include "ReverbProcessor.h"

namespace Mhat
{

ReverbProcessor::ReverbProcessor() {}

void ReverbProcessor::prepare (double sr, int maxBlock)
{
    sampleRate = sr;
    reverb.prepare ({sr, (uint32) maxBlock, 2});
    reset();
}

void ReverbProcessor::reset()
{
    reverb.reset();
}

void ReverbProcessor::setParameters (const Parameters& p)
{
    params = p;

    reverbParams.roomSize = p.roomSize;
    reverbParams.damping = p.damping;
    reverbParams.wetLevel = p.wetLevel;
    reverbParams.dryLevel = p.dryLevel;
    reverbParams.width = p.width;
    reverbParams.freezeMode = 0.0f;

    reverb.setParameters (reverbParams);
}

void ReverbProcessor::process (juce::AudioBuffer<float>& buffer)
{
    if (params.bypass)
        return;

    const int numChannels = buffer.getNumChannels();
    const int numSamples = buffer.getNumSamples();

    if (numChannels < 2)
        return; // Reverb necesita stereo

    juce::dsp::AudioBlock<float> block (buffer);
    juce::dsp::ProcessContextReplacing<float> context (block);
    reverb.process (context);
}

} // namespace Mhat