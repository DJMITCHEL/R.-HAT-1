#include "VoiceManager.h"
#include <algorithm>

namespace Mhat
{

// ============================================================
// VOICE
// ============================================================
void Voice::start (int sampleIdx, const VoiceParams& params, double sr)
{
    currentParams = params;
    currentParams.sampleIndex = sampleIdx;
    sampleRate = sr;
    sourcePosition = (int64_t) (params.startOffset * sr);
    active = true;
    fadeGain = 1.0f;
    fadeSamplesRemaining = 0;
}

void Voice::stop (bool fastFade)
{
    if (fastFade)
    {
        // Fade out rápido (5ms)
        fadeSamplesRemaining = (int) (0.005 * sampleRate);
    }
    else
    {
        active = false;
    }
}

void Voice::render (juce::AudioBuffer<float>& output, int startSample, int numSamples, const juce::AudioBuffer<float>* sourceBuffer)
{
    if (!active || !sourceBuffer || sourceBuffer->getNumSamples() == 0)
        return;

    const int numChannels = output.getNumChannels();
    const int srcChannels = sourceBuffer->getNumChannels();
    const int srcSamples = sourceBuffer->getNumSamples();

    // Calcular pitch ratio combinado
    float pitchRatio = currentParams.pitchRatio * currentParams.fineTuneRatio;

    for (int i = 0; i < numSamples; ++i)
    {
        int64_t pos = sourcePosition + (int64_t) (i * pitchRatio);

        // Verificar fin de sample
        if (pos >= srcSamples)
        {
            if (currentParams.length > 0)
            {
                // Loop o stop según length
                double lenSamples = currentParams.length * sampleRate * pitchRatio;
                if (pos - sourcePosition >= lenSamples)
                {
                    active = false;
                    break;
                }
            }
            else
            {
                active = false;
                break;
            }
        }

        // Reverse
        if (currentParams.reverse)
            pos = srcSamples - 1 - pos;

        pos = juce::jlimit ((int64_t)0, (int64_t)srcSamples - 1, pos);

        // Gain
        float gain = currentParams.volume * currentParams.velocity * fadeGain;

        // Pan
        float pan = currentParams.pan;
        float leftGain = gain * std::cos ((pan + 100.0f) * 0.005f * juce::MathConstants<float>::pi * 0.5f);
        float rightGain = gain * std::sin ((pan + 100.0f) * 0.005f * juce::MathConstants<float>::pi * 0.5f);

        // Mezclar
        if (numChannels >= 2 && srcChannels >= 1)
        {
            float srcVal = sourceBuffer->getReadPointer (0)[(size_t)pos];
            output.addSample (0, startSample + i, srcVal * leftGain);
            output.addSample (1, startSample + i, srcVal * rightGain);
        }
        else if (numChannels == 1 && srcChannels >= 1)
        {
            float srcVal = sourceBuffer->getReadPointer (0)[(size_t)pos];
            output.addSample (0, startSample + i, srcVal * gain);
        }
    }

    // Fade out
    if (fadeSamplesRemaining > 0)
    {
        fadeGain = (float) fadeSamplesRemaining / (float) juce::jmax (1, (int) (0.005 * sampleRate));
        fadeSamplesRemaining -= numSamples;
        if (fadeSamplesRemaining <= 0)
            active = false;
    }

    sourcePosition += (int64_t) (numSamples * pitchRatio);
}

// ============================================================
// VOICE MANAGER
// ============================================================
VoiceManager::VoiceManager (int maxV)
    : maxVoices (maxV)
{
    voicePool.ensureStorageAllocated (maxVoices);
    for (int i = 0; i < maxVoices; ++i)
    {
        voicePool.add (new Voice());
        freeVoices.add (voicePool[i]);
    }
}

void VoiceManager::prepare (double sr)
{
    sampleRate = sr;
    for (auto* v : voicePool)
        v->stop (true); // Reset all
    freeVoices.clear();
    activeVoices.clear();
    for (auto* v : voicePool)
        freeVoices.add (v);
}

void VoiceManager::release()
{
    releaseAllVoices();
}

Voice* VoiceManager::allocateVoice (int sampleIndex, const VoiceParams& params)
{
    Voice* voice = nullptr;

    if (freeVoices.size() > 0)
    {
        voice = freeVoices.removeAndReturn (freeVoices.size() - 1);
    }
    else
    {
        // Voice stealing: LRU
        if (activeVoices.size() > 0)
        {
            voice = activeVoices[0];
            voice->stop (true); // Fast fade
            activeVoices.remove (0);
        }
    }

    if (voice)
    {
        voice->start (sampleIndex, params, sampleRate);
        activeVoices.add (voice);
    }

    return voice;
}

void VoiceManager::releaseVoice (Voice* voice)
{
    if (!voice) return;

    voice->stop (true);
    activeVoices.removeFirstMatchingValue (voice);
    freeVoices.add (voice);
}

void VoiceManager::releaseAllVoices()
{
    for (auto* v : activeVoices)
    {
        v->stop (true);
        freeVoices.add (v);
    }
    activeVoices.clear();
}

void VoiceManager::renderVoices (juce::AudioBuffer<float>& output, int numSamples,
                                 const juce::Array<const juce::AudioBuffer<float>*>& sampleBuffers)
{
    // Limpiar buffer de salida
    output.clear();

    // Render cada voice activa
    for (int i = activeVoices.size() - 1; i >= 0; --i)
    {
        Voice* voice = activeVoices[i];
        if (!voice->isActive())
        {
            releaseVoice (voice);
            continue;
        }

        int sampleIdx = voice->getSampleIndex();
        if (sampleIdx >= 0 && sampleIdx < sampleBuffers.size() && sampleBuffers[sampleIdx])
        {
            voice->render (output, 0, numSamples, sampleBuffers[sampleIdx]);
        }
    }
}

int VoiceManager::getNumActiveVoices() const
{
    return activeVoices.size();
}

} // namespace Mhat