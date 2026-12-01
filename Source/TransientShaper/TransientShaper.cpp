#include "TransientShaper.h"
#include <cmath>

namespace Mhat
{

void TransientShaper::prepare (double sr)
{
    sampleRate = sr;
    reset();
}

void TransientShaper::reset()
{
    envelope = 0.0f;
    prevEnvelope = 0.0f;
}

void TransientShaper::setParameters (const Parameters& p)
{
    params = p;
}

void TransientShaper::process (juce::AudioBuffer<float>& buffer)
{
    if (params.bypass || (params.attack == 0.0f && params.sustain == 0.0f))
        return;

    const int numChannels = buffer.getNumChannels();
    const int numSamples = buffer.getNumSamples();

    // Coeficientes para envelope follower (attack/release rápido para transientes)
    const float attackCoeff = std::exp (-1.0f / (0.001f * sampleRate));  // 1ms attack
    const float releaseCoeff = std::exp (-1.0f / (0.01f * sampleRate));  // 10ms release

    for (int ch = 0; ch < numChannels; ++ch)
    {
        float* data = buffer.getWritePointer (ch);

        for (int i = 0; i < numSamples; ++i)
        {
            float input = data[i];
            float absInput = std::abs (input);

            // Envelope follower
            if (absInput > envelope)
                envelope = absInput + (envelope - absInput) * attackCoeff;
            else
                envelope = absInput + (envelope - absInput) * releaseCoeff;

            // Diferencial para detectar transiente (ataque)
            float transient = envelope - prevEnvelope;
            prevEnvelope = envelope;

            // Aplicar shaping
            float gain = 1.0f;

            if (transient > 0)
            {
                // Ataque: boost/cut basado en params.attack
                gain += transient * (params.attack / 100.0f) * 10.0f;
            }
            else
            {
                // Sustain: boost/cut basado en params.sustain
                gain += envelope * (params.sustain / 100.0f) * 2.0f;
            }

            gain = juce::jlimit (0.0f, 10.0f, gain);
            data[i] = input * gain;
        }
    }
}

} // namespace Mhat