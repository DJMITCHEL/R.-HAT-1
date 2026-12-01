#pragma once

#include <juce_audio_basics/juce_audio_basics.h>

namespace Mhat
{

enum class KeyMode { Auto, Manual };
enum class ScaleType { Major, Minor };

class PitchEngine
{
public:
    PitchEngine() = default;
    ~PitchEngine() = default;

    void prepare (double sampleRate);
    void release();

    // Modo de tonalidad
    void setKeyMode (KeyMode mode) { keyMode = mode; }
    KeyMode getKeyMode() const { return keyMode; }

    // Manual key
    void setKeyRoot (int root) { keyRoot = juce::jlimit (0, 11, root); }
    int getKeyRoot() const { return keyRoot; }

    void setScaleType (ScaleType scale) { scaleType = scale; }
    ScaleType getScaleType() const { return scaleType; }

    // Transpose global
    void setGlobalTranspose (int semitones) { globalTranspose = juce::jlimit (-24, 24, semitones); }
    int getGlobalTranspose() const { return globalTranspose; }

    void setGlobalFineTune (float cents) { globalFineTune = juce::jlimit (-100.0f, 100.0f, cents); }
    float getGlobalFineTune() const { return globalFineTune; }

    // Auto key detection (best-effort desde MIDI input)
    struct KeyDetectionResult
    {
        int root = 0;           // 0-11
        ScaleType scale = ScaleType::Major;
        float confidence = 0.0f; // 0-1
    };
    KeyDetectionResult detectKeyFromMidi (const juce::Array<int>& midiNotes); // note numbers
    KeyDetectionResult getLastDetection() const { return lastDetection; }

    // Aplicar pitch a una frecuencia base
    float getPitchRatio (int midiNote) const;
    float getFineTuneRatio() const;

    // Quantize nota a escala actual
    int quantizeToScale (int midiNote) const;

private:
    KeyMode keyMode = KeyMode::Manual;
    int keyRoot = 0; // C
    ScaleType scaleType = ScaleType::Major;
    int globalTranspose = 0;
    float globalFineTune = 0.0f;

    KeyDetectionResult lastDetection;
    double sampleRate = 44100.0;

    // Escalas
    static constexpr int majorScale[7] = {0, 2, 4, 5, 7, 9, 11};
    static constexpr int minorScale[7] = {0, 2, 3, 5, 7, 8, 10};

    int getScaleDegree (int midiNote) const;
};

} // namespace Mhat