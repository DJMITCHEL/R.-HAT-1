#pragma once

#include <juce_audio_basics/juce_audio_basics.h>
#include "EffectsEngine/EffectsEngine.h"

namespace Mhat
{

class PerHitProcessor
{
public:
    struct HitContext
    {
        int sampleIndex = 0;
        const juce::AudioBuffer<float>* sampleBuffer = nullptr;
        double sampleRate = 44100.0;
        int numSamples = 0;

        // Parámetros per-hit
        float volume = 1.0f;
        float pan = 0.0f;
        float pitchRatio = 1.0f;
        double startOffset = 0.0;
        double length = -1.0;
        bool reverse = false;
        bool muted = false;
        bool fxBypass = true;

        // FX chain
        EffectsEngine::HitFXChain::Parameters fxParams;
    };

    PerHitProcessor() = default;
    ~PerHitProcessor() = default;

    void prepare (double sampleRate, int maxBlockSize);
    void reset();

    // Procesar un golpe individual
    void processHit (juce::AudioBuffer<float>& output, const HitContext& ctx);

private:
    double sampleRate = 44100.0;
    int maxBlockSize = 512;

    std::unique_ptr<EffectsEngine::HitFXChain> fxChain;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (PerHitProcessor)
};

} // namespace Mhat