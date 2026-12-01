#pragma once

#include <juce_audio_basics/juce_audio_basics.h>

namespace Mhat
{

struct VoiceParams
{
    int sampleIndex = -1;
    float volume = 1.0f;
    float pan = 0.0f;
    float pitchRatio = 1.0f;
    float fineTuneRatio = 1.0f;
    float velocity = 1.0f;
    double startOffset = 0.0;
    double length = -1.0; // -1 = full sample
    bool reverse = false;
    bool muted = false;
    bool fxBypass = true;
};

class Voice
{
public:
    Voice() = default;
    ~Voice() = default;

    void start (int sampleIdx, const VoiceParams& params, double sampleRate);
    void stop (bool fastFade = false);
    void render (juce::AudioBuffer<float>& output, int startSample, int numSamples, const juce::AudioBuffer<float>* sourceBuffer);
    bool isActive() const { return active; }
    int getSampleIndex() const { return currentParams.sampleIndex; }

private:
    bool active = false;
    VoiceParams currentParams;
    double sampleRate = 44100.0;
    int64_t sourcePosition = 0;
    float fadeGain = 1.0f;
    int fadeSamplesRemaining = 0;
};

class VoiceManager
{
public:
    VoiceManager (int maxVoices = 128);
    ~VoiceManager() = default;

    void prepare (double sampleRate);
    void release();

    // Asignar voice para una nota
    Voice* allocateVoice (int sampleIndex, const VoiceParams& params);
    void releaseVoice (Voice* voice);
    void releaseAllVoices();

    // Procesar todas las voices activas
    void renderVoices (juce::AudioBuffer<float>& output, int numSamples,
                       const juce::Array<const juce::AudioBuffer<float>*>& sampleBuffers);

    int getNumActiveVoices() const;
    int getMaxVoices() const { return maxVoices; }

private:
    int maxVoices = 128;
    double sampleRate = 44100.0;
    juce::OwnedArray<Voice> voicePool;
    juce::Array<Voice*> freeVoices;
    juce::Array<Voice*> activeVoices;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (VoiceManager)
};

} // namespace Mhat