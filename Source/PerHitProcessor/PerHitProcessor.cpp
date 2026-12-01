#include "PerHitProcessor.h"

namespace Mhat
{

PerHitProcessor::PerHitProcessor() {}

void PerHitProcessor::prepare (double sr, int maxBlock)
{
    sampleRate = sr;
    maxBlockSize = maxBlock;
    fxChain = std::make_unique<EffectsEngine::HitFXChain>();
    fxChain->prepare (sr, maxBlock);
}

void PerHitProcessor::reset()
{
    if (fxChain)
        fxChain->reset();
}

void PerHitProcessor::processHit (juce::AudioBuffer<float>& output, const HitContext& ctx)
{
    if (ctx.muted || !ctx.sampleBuffer || ctx.sampleBuffer->getNumSamples() == 0)
        return;

    const int srcSamples = ctx.sampleBuffer->getNumSamples();
    const int srcChannels = ctx.sampleBuffer->getNumChannels();
    const int outSamples = output.getNumSamples();
    const int outChannels = output.getNumChannels();

    // Calcular posición inicial en el sample
    int64_t srcPos = (int64_t) (ctx.startOffset * sampleRate);
    float pitchRatio = ctx.pitchRatio;

    // Render loop
    for (int i = 0; i < outSamples; ++i)
    {
        int64_t pos = srcPos + (int64_t) (i * pitchRatio);

        // Verificar límites
        if (pos >= srcSamples)
        {
            if (ctx.length > 0)
            {
                double lenSamples = ctx.length * sampleRate * pitchRatio;
                if (pos - srcPos >= lenSamples)
                    break;
            }
            else
            {
                break; // Fin del sample
            }
        }

        // Reverse
        if (ctx.reverse)
            pos = srcSamples - 1 - pos;

        pos = juce::jlimit ((int64_t)0, (int64_t)srcSamples - 1, pos);

        // Gain y pan
        float gain = ctx.volume;
        float pan = ctx.pan / 100.0f; // -1 to 1
        float leftGain = gain * std::cos ((pan + 1.0f) * 0.25f * juce::MathConstants<float>::pi);
        float rightGain = gain * std::sin ((pan + 1.0f) * 0.25f * juce::MathConstants<float>::pi);

        // Mezclar
        if (outChannels >= 2 && srcChannels >= 1)
        {
            float srcVal = ctx.sampleBuffer->getReadPointer (0)[(size_t)pos];
            output.addSample (0, i, srcVal * leftGain);
            output.addSample (1, i, srcVal * rightGain);
        }
        else if (outChannels == 1 && srcChannels >= 1)
        {
            float srcVal = ctx.sampleBuffer->getReadPointer (0)[(size_t)pos];
            output.addSample (0, i, srcVal * gain);
        }
    }

    // Aplicar FX chain si no bypass
    if (!ctx.fxBypass && fxChain)
    {
        fxChain->setParameters (ctx.fxParams);
        fxChain->process (output);
    }
}

} // namespace Mhat