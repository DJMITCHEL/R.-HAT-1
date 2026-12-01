#pragma once

#include <juce_audio_basics/juce_audio_basics.h>
#include "Compressor/Compressor.h"
#include "EQProcessor/EQProcessor.h"
#include "SaturationProcessor/SaturationProcessor.h"
#include "TransientShaper/TransientShaper.h"
#include "ReverbProcessor/ReverbProcessor.h"
#include "DelayProcessor/DelayProcessor.h"

namespace Mhat
{

// Cadena de efectos completa por golpe
class HitFXChain
{
public:
    struct Parameters
    {
        // Pitch
        bool pitchEnabled = false;
        float pitchCoarse = 0.0f;   // -24 a +24
        float pitchFine = 0.0f;     // -100 a +100 cents

        // Volume
        bool volumeEnabled = false;
        float gainDb = 0.0f;

        // Pan
        bool panEnabled = false;
        float pan = 0.0f;           // -100 a +100

        // EQ
        bool eqEnabled = false;
        EQProcessor::Parameters eqParams;

        // Compressor
        bool compEnabled = false;
        Compressor::Parameters compParams;

        // Saturation
        bool satEnabled = false;
        SaturationProcessor::Parameters satParams;

        // Transient
        bool transEnabled = false;
        TransientShaper::Parameters transParams;

        // Reverb
        bool revEnabled = false;
        ReverbProcessor::Parameters revParams;

        // Delay
        bool delEnabled = false;
        DelayProcessor::Parameters delParams;

        // Global bypass
        bool bypass = false;
    };

    HitFXChain();
    ~HitFXChain() = default;

    void prepare (double sampleRate, int maxBlockSize);
    void reset();

    void setParameters (const Parameters& params);
    const Parameters& getParameters() const { return params; }

    void setSampleRate (double sr);
    void setBpm (double bpm);

    // Procesar un buffer (puede ser mono o stereo)
    void process (juce::AudioBuffer<float>& buffer);

private:
    Parameters params;
    double sampleRate = 44100.0;
    double bpm = 120.0;

    // Módulos FX
    EQProcessor eq;
    Compressor comp;
    SaturationProcessor sat;
    TransientShaper trans;
    ReverbProcessor rev;
    DelayProcessor del;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (HitFXChain)
};

// Factory/Manager para efectos
class EffectsEngine
{
public:
    EffectsEngine() = default;
    ~EffectsEngine() = default;

    void prepare (double sampleRate, int maxBlockSize);
    void reset();

    // Crear cadena FX para un golpe
    std::unique_ptr<HitFXChain> createHitFXChain();

    // Presets de cadenas FX
    struct FXPreset
    {
        juce::String name;
        HitFXChain::Parameters params;
    };

    static FXPreset getPreset (const juce::String& name);
    static juce::Array<FXPreset> getAllPresets();

private:
    double sampleRate = 44100.0;
    int maxBlockSize = 512;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (EffectsEngine)
};

} // namespace Mhat