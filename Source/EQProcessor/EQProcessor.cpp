#include "EQProcessor.h"
#include <juce_dsp/juce_dsp.h>

namespace Mhat
{

EQProcessor::EQProcessor()
{
    // Pre-allocar filtros (max 2 canales * 4 bandas)
    for (int i = 0; i < 8; ++i)
        filters.add (new juce::dsp::IIR::Filter<float>());
}

void EQProcessor::prepare (double sr, int maxBlock)
{
    sampleRate = sr;
    reset();
}

void EQProcessor::reset()
{
    for (auto* f : filters)
        f->reset();
}

void EQProcessor::setParameters (const Parameters& p)
{
    params = p;
    updateFilters();
}

void EQProcessor::updateFilters()
{
    int filterIdx = 0;
    for (int ch = 0; ch < 2; ++ch)
    {
        for (int b = 0; b < 4; ++b)
        {
            if (filterIdx < filters.size())
                createFilter (*filters[filterIdx], params.bands[b]);
            filterIdx++;
        }
    }
}

void EQProcessor::createFilter (juce::dsp::IIR::Filter<float>& filter, const BandParams& bp)
{
    filter.reset();

    if (bp.bypass)
    {
        filter.coefficients = juce::dsp::IIR::Coefficients<float>::makeIdentity();
        return;
    }

    using Coeffs = juce::dsp::IIR::Coefficients<float>;
    float fs = (float) sampleRate;
    float freq = juce::jlimit (20.0f, 20000.0f, bp.frequency);
    float q = juce::jlimit (0.1f, 10.0f, bp.q);
    float gain = juce::jlimit (-24.0f, 24.0f, bp.gainDb);

    switch (bp.type)
    {
        case 0: // Bell
            filter.coefficients = Coeffs::makePeakFilter (fs, freq, q, juce::Decibels::decibelsToGain (gain));
            break;
        case 1: // Low Shelf
            filter.coefficients = Coeffs::makeLowShelf (fs, freq, q, juce::Decibels::decibelsToGain (gain));
            break;
        case 2: // High Shelf
            filter.coefficients = Coeffs::makeHighShelf (fs, freq, q, juce::Decibels::decibelsToGain (gain));
            break;
        case 3: // Low Pass
            filter.coefficients = Coeffs::makeLowPass (fs, freq, q);
            break;
        case 4: // High Pass
            filter.coefficients = Coeffs::makeHighPass (fs, freq, q);
            break;
        case 5: // Notch
            filter.coefficients = Coeffs::makeNotch (fs, freq, q);
            break;
        default:
            filter.coefficients = Coeffs::makeIdentity();
            break;
    }
}

void EQProcessor::process (juce::AudioBuffer<float>& buffer)
{
    if (params.globalBypass)
        return;

    const int numChannels = buffer.getNumChannels();
    const int numSamples = buffer.getNumSamples();

    juce::dsp::AudioBlock<float> block (buffer);
    juce::dsp::ProcessContextReplacing<float> context (block);

    int filterIdx = 0;
    for (int ch = 0; ch < numChannels; ++ch)
    {
        for (int b = 0; b < 4; ++b)
        {
            if (filterIdx < filters.size())
            {
                auto* channelBlock = block.getSingleChannelBlock (ch);
                juce::dsp::ProcessContextReplacing<float> chContext (channelBlock);
                filters[filterIdx]->process (chContext);
            }
            filterIdx++;
        }
    }
}

} // namespace Mhat