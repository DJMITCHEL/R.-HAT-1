#pragma once

#include <juce_audio_basics/juce_audio_basics.h>
#include <juce_midi/juce_midi.h>

namespace Mhat
{

struct MidiNote
{
    int noteNumber = 60;
    float velocity = 1.0f;
    int sampleIndex = 0;          // Qué sample reproducir
    double startTime = 0.0;       // En segundos desde inicio del patrón
    double duration = 0.5;        // En segundos
    bool muted = false;
    bool solo = false;
    bool reverse = false;

    // Parámetros per-hit
    float volumeDb = 0.0f;        // -60 a +6 dB
    float pan = 0.0f;             // -100 a +100
    float pitchSt = 0.0f;         // -24 a +24 semitonos
    float fineTuneCents = 0.0f;   // -100 a +100 cents
    bool fxBypass = false;

    // FX chain parameters (simplificado)
    struct FXParams
    {
        // Pitch
        bool pitchEnabled = false;
        float pitchCoarse = 0.0f;
        float pitchFine = 0.0f;

        // Volume
        bool volumeEnabled = false;
        float gainDb = 0.0f;

        // Pan
        bool panEnabled = false;
        float panValue = 0.0f;

        // EQ
        bool eqEnabled = false;
        float eqFreq[4] = {80, 320, 2500, 8000};
        float eqGain[4] = {0, 0, 0, 0};
        float eqQ[4] = {1, 1, 1, 1};
        int eqType[4] = {1, 0, 0, 2}; // LowShelf, Bell, Bell, HighShelf

        // Compressor
        bool compEnabled = false;
        float compThresh = -12.0f;
        float compRatio = 4.0f;
        float compAttack = 10.0f;
        float compRelease = 100.0f;
        float compKnee = 6.0f;
        float compMakeup = 0.0f;

        // Saturation
        bool satEnabled = false;
        float satDrive = 0.0f;
        float satMix = 0.0f;
        int satType = 0;

        // Transient
        bool transEnabled = false;
        float transAttack = 0.0f;
        float transSustain = 0.0f;

        // Reverb
        bool revEnabled = false;
        float revSize = 0.5f;
        float revDamp = 0.5f;
        float revMix = 0.0f;

        // Delay
        bool delEnabled = false;
        float delTime = 0.25f;
        float delFeedback = 0.3f;
        float delMix = 0.0f;
    } fx;

    // Serialización
    juce::ValueTree toValueTree() const;
    static MidiNote fromValueTree (const juce::ValueTree& vt);
};

class MidiPattern
{
public:
    MidiPattern();
    ~MidiPattern() = default;

    void clear();
    void addNote (const MidiNote& note);
    void removeNote (int index);
    void setNote (int index, const MidiNote& note);
    int getNumNotes() const { return notes.size(); }
    const MidiNote& getNote (int index) const { return notes[index]; }
    MidiNote& getNote (int index) { return notes[index]; }

    // Loop length en beats
    void setLoopLengthBeats (double beats) { loopLengthBeats = beats; }
    double getLoopLengthBeats() const { return loopLengthBeats; }

    // BPM
    void setBpm (double b) { bpm = b; }
    double getBpm() const { return bpm; }

    // Swing (0-100%)
    void setSwing (float s) { swing = s; }
    float getSwing() const { return swing; }

    // Humanize (0-100%)
    void setHumanize (float h) { humanize = h; }
    float getHumanize() const { return humanize; }

    // Serialización
    juce::ValueTree toValueTree() const;
    static MidiPattern fromValueTree (const juce::ValueTree& vt);

    // Edición avanzada
    void createRoll (int startNote, int endNote, double startTime, double endTime, int subdivision);
    void createStutter (int noteIndex, int repeats, double interval);
    void applyHumanize (float amount);
    void applySwing (float amount);
    void transpose (int semitones);
    void quantize (double gridResolution);

private:
    juce::Array<MidiNote> notes;
    double loopLengthBeats = 4.0; // 1 bar default
    double bpm = 120.0;
    float swing = 0.0f;
    float humanize = 0.0f;
};

// Motor MIDI principal
class MidiEngine
{
public:
    MidiEngine (double sampleRate);
    ~MidiEngine() = default;

    void prepare (double sampleRate, int maxBlockSize);
    void release();

    // Procesar: genera eventos MIDI para el bloque actual basado en pattern + host sync
    void processBlock (juce::MidiBuffer& outputMidi, const juce::AudioPlayHead::PositionInfo& hostPos);

    // Control de patrón
    void setPattern (std::unique_ptr<MidiPattern> pattern);
    MidiPattern* getPattern() { return currentPattern.get(); }
    const MidiPattern* getPattern() const { return currentPattern.get(); }

    // Transport
    void play();
    void stop();
    void setPosition (double ppqPosition);

    // Import/Export MIDI file
    bool importMidiFile (const juce::File& file);
    bool exportMidiFile (const juce::File& file) const;

    // Sync con host
    void setHostBpm (double bpm) { hostBpm = bpm; }
    void setHostPlaying (bool playing) { hostPlaying = playing; }

private:
    double sampleRate = 44100.0;
    int maxBlockSize = 512;

    std::unique_ptr<MidiPattern> currentPattern;

    // Host sync
    double hostBpm = 120.0;
    bool hostPlaying = false;
    double lastPpqPosition = 0.0;
    double patternPositionBeats = 0.0;

    // Para generar notas en el bloque actual
    void generateMidiForBlock (juce::MidiBuffer& output, double blockStartPpq, double blockEndPpq);

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MidiEngine)
};

} // namespace Mhat