#include "SampleManager.h"
#include <juce_audio_formats/juce_audio_formats.h>

namespace Mhat
{

SampleManager::SampleManager (double sr)
    : currentSampleRate (sr)
{
    samples.resize (maxSlots);
}

bool SampleManager::loadSample (int slotIndex, const juce::File& file)
{
    if (slotIndex < 0 || slotIndex >= maxSlots)
        return false;

    if (!file.existsAsFile())
        return false;

    // Usar AudioFormatManager para cargar
    juce::AudioFormatManager formatManager;
    formatManager.registerBasicFormats(); // WAV, AIFF, etc.

    std::unique_ptr<juce::AudioFormatReader> reader (formatManager.createReaderFor (file));
    if (!reader)
        return false;

    // Leer en buffer
    SampleData& data = samples[slotIndex];
    data.numChannels = reader->numChannels;
    data.numSamples = (int) reader->lengthInSamples;
    data.sampleRate = reader->sampleRate;
    data.durationSeconds = reader->lengthInSamples / reader->sampleRate;
    data.fileName = file.getFileNameWithoutExtension();
    data.filePath = file.getFullPathName();

    data.buffer.setSize (data.numChannels, data.numSamples, false, false, true);
    reader->read (&data.buffer, 0, data.numSamples, 0, true, true);

    // Resample si sample rate diferente (placeholder - usar ResamplingAudioSource en producción)
    if (data.sampleRate != currentSampleRate)
    {
        // TODO: Resamplear
    }

    // Generar waveform data
    generateWaveformData (data);

    return true;
}

void SampleManager::unloadSample (int slotIndex)
{
    if (slotIndex >= 0 && slotIndex < maxSlots)
    {
        samples[slotIndex].buffer.setSize (0, 0);
        samples[slotIndex].waveformData.clear();
        samples[slotIndex].numSamples = 0;
    }
}

void SampleManager::unloadAllSamples()
{
    for (int i = 0; i < maxSlots; ++i)
        unloadSample (i);
}

const SampleData* SampleManager::getSample (int slotIndex) const
{
    if (slotIndex >= 0 && slotIndex < maxSlots && samples[slotIndex].numSamples > 0)
        return &samples[slotIndex];
    return nullptr;
}

SampleData* SampleManager::getSample (int slotIndex)
{
    return const_cast<SampleData*> (static_cast<const SampleManager*> (this)->getSample (slotIndex));
}

const juce::Array<float>* SampleManager::getWaveformData (int slotIndex) const
{
    if (slotIndex >= 0 && slotIndex < maxSlots && samples[slotIndex].waveformData.size() > 0)
        return &samples[slotIndex].waveformData;
    return nullptr;
}

void SampleManager::generateWaveformData (SampleData& sample)
{
    // Downsample a ~1024 puntos para display
    const int targetPoints = 1024;
    const int sourceSamples = sample.numSamples;
    const int channels = sample.numChannels;

    if (sourceSamples <= 0)
        return;

    sample.waveformData.setSize (targetPoints);

    int step = juce::jmax (1, sourceSamples / targetPoints);

    for (int i = 0; i < targetPoints; ++i)
    {
        int srcIdx = i * step;
        float maxVal = 0.0f;

        for (int ch = 0; ch < channels; ++ch)
        {
            if (srcIdx < sourceSamples)
                maxVal = juce::jmax (maxVal, std::abs (sample.buffer.getReadPointer (ch)[srcIdx]));
        }

        sample.waveformData.set (i, maxVal);
    }
}

bool SampleManager::saveBank (const juce::File& file, const SampleBank& bank)
{
    // TODO: Serializar a JSON/XML
    return false;
}

bool SampleManager::loadBank (const juce::File& file, SampleBank& bank)
{
    // TODO: Deserializar
    return false;
}

} // namespace Mhat