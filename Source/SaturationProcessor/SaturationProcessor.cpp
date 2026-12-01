#include "SaturationProcessor.h"
#include <cmath>

namespace Mhat
{

void SaturationProcessor::prepare (double sr)
{
    sampleRate = sr;
}

void SaturationProcessor::reset() {}

void SaturationProcessor::setParameters (const Parameters& p)
{
    params = p;
}

float SaturationProcessor::applySaturation (float x) const
{
    float driveLin = std::pow (10.0f, params.driveDb / 20.0f);
    float driven = x * driveLin;
    float saturated = 0.0f;

    switch (params.type)
    {
        case Type::SoftClip:
            // Soft clip: x / (1 + |x|)
            saturated = driven / (1.0f + std::abs (driven));
            break;

        case Type::Tanh:
            saturated = std::tanh (driven);
            break;

        case Type::Tube:
            // Asymmetric tube-like: (x + 0.5*x^2) / (1 + |x|)
            saturated = (driven + 0.5f * driven * std::abs (driven)) / (1.0f + std::abs (driven));
            break;

        case Type::Tape:
            // Tape saturation: atan
            saturated = std::atan (driven * 2.0f) * 0.6366f; // 2/pi normalization
            break;

        case Type::Fold:
            // Wave folding
            saturated = std::sin (driven * 0.5f) * 2.0f;
            break;

        default:
            saturated = driven / (1.0f + std::abs (driven));
            break;
    }

    // Compensar gain aproximado
    saturated *= 1.0f / juce::jmax (0.1f, driveLin * 0.5f + 0.5f);

    // Dry/wet mix
    return x + (saturated - x) * (params.mix / 100.0f);
}

void SaturationProcessor::process (juce::AudioBuffer<float>& buffer)
{
    if (params.bypass || params.driveDb <= 0.0f)
        return;

    const int numChannels = buffer.getNumChannels();
    const int numSamples = buffer.getNumSamples();

    for (int ch = 0; ch < numChannels; ++ch)
    {
        float* data = buffer.getWritePointer (ch);
        for (int i = 0; i < numSamples; ++i)
            data[i] = applySaturation (data[i]);
    }
}

void SaturationProcessor::processMono (float* data, int numSamples)
{
    if (params.bypass || params.driveDb <= 0.0f)
        return;

    for (int i = 0; i < numSamples; ++i)
        data[i] = applySaturation (data[i]);
}

} // namespace Mhat