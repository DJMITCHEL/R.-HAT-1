#include "MixerEngine.h"
#include <cmath>

namespace Mhat
{

MixerEngine::MixerEngine (int numCh)
    : numChannels (numCh)
{
    channelParams.resize (numChannels);
    meters.resize (numChannels);
    soloActive.resize (numChannels, false);
}

void MixerEngine::prepare (double sr)
{
    sampleRate = sr;
    reset();
}

void MixerEngine::reset()
{
    for (auto& m : meters)
    {
        m.peakLevel = 0.0f;
        m.rmsLevel = 0.0f;
    }
    masterMeter.peakLevel = 0.0f;
    masterMeter.rmsLevel = 0.0f;
}

void MixerEngine::setNumChannels (int n)
{
    numChannels = n;
    channelParams.resize (numChannels);
    meters.resize (numChannels);
    soloActive.resize (numChannels, false);
}

void MixerEngine::setChannelParams (int channel, const ChannelParams& params)
{
    if (channel >= 0 && channel < numChannels)
        channelParams.set (channel, params);
}

const MixerEngine::ChannelParams& MixerEngine::getChannelParams (int channel) const
{
    static ChannelParams dummy;
    if (channel >= 0 && channel < numChannels)
        return channelParams[channel];
    return dummy;
}

bool MixerEngine::isChannelAudible (int channel) const
{
    if (channel < 0 || channel >= numChannels)
        return false;

    // Mute
    if (channelParams[channel].mute)
        return false;

    // Solo logic: si algún canal está en solo, solo se escuchan los que tienen solo=true
    bool anySolo = false;
    for (bool s : soloActive)
        if (s) { anySolo = true; break; }

    if (anySolo && !soloActive[channel])
        return false;

    return true;
}

void MixerEngine::process (juce::AudioBuffer<float>& output, const juce::Array<const juce::AudioBuffer<float>*>& inputBuffers)
{
    const int numSamples = output.getNumSamples();

    // Limpiar salida
    output.clear();

    // Verificar si hay solo activo
    bool anySolo = false;
    for (bool s : soloActive)
        if (s) { anySolo = true; break; }

    // Procesar cada canal
    for (int ch = 0; ch < numChannels; ++ch)
    {
        if (!isChannelAudible (ch))
        {
            meters[ch].peakLevel *= 0.95f; // Decay
            meters[ch].rmsLevel *= 0.95f;
            continue;
        }

        const auto* inputBuf = (ch < inputBuffers.size()) ? inputBuffers[ch] : nullptr;
        if (!inputBuf || inputBuf->getNumSamples() == 0)
        {
            meters[ch].peakLevel *= 0.95f;
            meters[ch].rmsLevel *= 0.95f;
            continue;
        }

        const auto& params = channelParams[ch];

        // Gain linear
        float gain = std::pow (10.0f, params.volumeDb / 20.0f);

        // Pan
        float pan = params.pan / 100.0f; // -1 to 1
        float leftGain = gain * std::cos ((pan + 1.0f) * 0.25f * juce::MathConstants<float>::pi);
        float rightGain = gain * std::sin ((pan + 1.0f) * 0.25f * juce::MathConstants<float>::pi);

        // Pitch (simplificado - solo gain adjustment aquí, pitch real en VoiceManager)
        // TODO: aplicar pitch shift si se necesita en mixer

        // Mezclar
        const int inCh = juce::jmin (inputBuf->getNumChannels(), 2);
        float* outL = output.getWritePointer (0);
        float* outR = output.getWritePointer (1);

        if (inCh >= 2)
        {
            const float* inL = inputBuf->getReadPointer (0);
            const float* inR = inputBuf->getReadPointer (1);
            for (int i = 0; i < numSamples; ++i)
            {
                outL[i] += inL[i] * leftGain;
                outR[i] += inR[i] * rightGain;
            }
        }
        else if (inCh == 1)
        {
            const float* inM = inputBuf->getReadPointer (0);
            for (int i = 0; i < numSamples; ++i)
            {
                outL[i] += inM[i] * leftGain;
                outR[i] += inM[i] * rightGain;
            }
        }

        // Actualizar medidores
        updateMeters (*inputBuf, ch);
    }

    computeMasterMeter (output);
}

void MixerEngine::updateMeters (const juce::AudioBuffer<float>& buffer, int channel)
{
    float peak = 0.0f;
    float rmsSum = 0.0f;
    int numSamples = buffer.getNumSamples();

    for (int ch = 0; ch < buffer.getNumChannels(); ++ch)
    {
        const float* data = buffer.getReadPointer (ch);
        for (int i = 0; i < numSamples; ++i)
        {
            float absVal = std::abs (data[i]);
            peak = std::max (peak, absVal);
            rmsSum += absVal * absVal;
        }
    }

    float rms = (numSamples > 0) ? std::sqrt (rmsSum / numSamples) : 0.0f;

    // Suavizado exponencial
    meters[channel].peakLevel = meters[channel].peakLevel * 0.9f + peak * 0.1f;
    meters[channel].rmsLevel = meters[channel].rmsLevel * 0.9f + rms * 0.1f;
}

void MixerEngine::computeMasterMeter (const juce::AudioBuffer<float>& output)
{
    float peak = 0.0f;
    float rmsSum = 0.0f;
    int numSamples = output.getNumSamples();

    for (int ch = 0; ch < output.getNumChannels(); ++ch)
    {
        const float* data = output.getReadPointer (ch);
        for (int i = 0; i < numSamples; ++i)
        {
            float absVal = std::abs (data[i]);
            peak = std::max (peak, absVal);
            rmsSum += absVal * absVal;
        }
    }

    float rms = (numSamples > 0) ? std::sqrt (rmsSum / numSamples) : 0.0f;

    masterMeter.peakLevel = masterMeter.peakLevel * 0.9f + peak * 0.1f;
    masterMeter.rmsLevel = masterMeter.rmsLevel * 0.9f + rms * 0.1f;
}

} // namespace Mhat