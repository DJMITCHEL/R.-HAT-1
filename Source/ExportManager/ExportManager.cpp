#include "ExportManager.h"
#include "PluginProcessor.h"
#include <juce_audio_formats/juce_audio_formats.h>

namespace Mhat
{

ExportManager::ExportManager (MhatAudioProcessor* p)
    : processorRef (p)
{}

ExportManager::ExportResult ExportManager::exportAudio (const ExportOptions& options)
{
    if (!processorRef)
        return {false, "Processor not available", {}, 0.0};

    if (options.outputFile == juce::File())
        return {false, "No output file specified", {}, 0.0};

    if (progressCallback)
        progressCallback (0.0f, "Preparing render...");

    // TODO: Implementar render offline real
    // Por ahora crear archivo WAV silencioso de prueba

    juce::AudioFormatManager formatManager;
    formatManager.registerBasicFormats();

    std::unique_ptr<juce::AudioFormatWriter> writer (
        formatManager.findFormatForFileExtension ("wav")->createWriterFor (
            new juce::FileOutputStream (options.outputFile),
            (unsigned int) options.sampleRate,
            2, // stereo
            (options.format == ExportOptions::Format::WAV_24bit) ? 24 : 16,
            {}, 0
        )
    );

    if (!writer)
        return {false, "Failed to create writer", {}, 0.0};

    // Duración estimada
    double bpm = 120.0;
    if (auto* me = processorRef->getMidiEngine())
    {
        if (auto* pattern = me->getPattern())
            bpm = pattern->getBpm();
    }

    double beatsPerSecond = bpm / 60.0;
    double secondsPerBar = 4.0 / beatsPerSecond;
    double totalSeconds = options.renderFullPattern ? secondsPerBar * 4.0 : secondsPerBar * options.numBarsToRender;
    int totalSamples = (int) (totalSeconds * options.sampleRate);

    // Generar silencio por ahora
    juce::AudioBuffer<float> renderBuffer (2, totalSamples);
    renderBuffer.clear();

    if (progressCallback)
        progressCallback (0.5f, "Rendering...");

    // TODO: Aquí iría el render offline real llamando a processBlock repetidamente
    // con el motor de audio completo

    writer->writeFromAudioSampleBuffer (renderBuffer, 0, totalSamples);
    writer.reset(); // Cierra el archivo

    if (options.normalize && progressCallback)
    {
        progressCallback (0.8f, "Normalizing...");
        normalizeFile (options.outputFile, options.normalizeTargetDb);
    }

    if (progressCallback)
        progressCallback (1.0f, "Complete");

    return {true, "", options.outputFile, totalSeconds};
}

bool ExportManager::exportMidi (const juce::File& file, const MidiEngine::MidiPattern* pattern)
{
    if (!pattern)
        return false;

    // TODO: Usar juce::MidiFile para exportar
    return false;
}

ExportManager::ExportResult ExportManager::renderOffline (const ExportOptions& options)
{
    // Placeholder para implementación completa
    return exportAudio (options);
}

bool ExportManager::normalizeFile (const juce::File& file, float targetDb)
{
    // TODO: Implementar normalización true peak
    return true;
}

} // namespace Mhat