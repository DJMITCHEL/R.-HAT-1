#pragma once

#include <juce_audio_basics/juce_audio_basics.h>
#include <juce_core/juce_core.h>
#include "MidiEngine/MidiEngine.h"

namespace Mhat
{

class MhatAudioProcessor; // Forward

class ExportManager
{
public:
    struct ExportOptions
    {
        enum class Format { WAV_24bit, WAV_16bit };
        enum class SampleRate { SR_44100 = 44100, SR_48000 = 48000 };

        Format format = Format::WAV_24bit;
        SampleRate sampleRate = SampleRate::SR_44100;
        juce::File outputFile;
        bool renderFullPattern = true;
        int numBarsToRender = 4; // Si no full pattern
        bool normalize = true;
        float normalizeTargetDb = -1.0f;
    };

    struct ExportResult
    {
        bool success = false;
        juce::String errorMessage;
        juce::File outputFile;
        double durationSeconds = 0.0;
    };

    ExportManager (MhatAudioProcessor* processor);
    ~ExportManager() = default;

    // Exportar audio (offline render)
    ExportResult exportAudio (const ExportOptions& options);

    // Exportar MIDI
    bool exportMidi (const juce::File& file, const MidiEngine::MidiPattern* pattern);

    // Progreso callback
    using ProgressCallback = std::function<void (float progress, const juce::String& status)>;
    void setProgressCallback (ProgressCallback cb) { progressCallback = cb; }

private:
    MhatAudioProcessor* processorRef = nullptr;
    ProgressCallback progressCallback;

    // Render offline
    ExportResult renderOffline (const ExportOptions& options);

    // Normalizar archivo
    bool normalizeFile (const juce::File& file, float targetDb);

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ExportManager)
};

} // namespace Mhat