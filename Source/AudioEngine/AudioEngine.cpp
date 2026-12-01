#include "AudioEngine.h"

namespace Mhat
{

AudioEngine::AudioEngine (double sr, int maxBlock)
    : sampleRate (sr), maxBlockSize (maxBlock)
{
    prepare (sr, maxBlock);
}

void AudioEngine::prepare (double sr, int maxBlock)
{
    sampleRate = sr;
    maxBlockSize = maxBlock;

    // Pre-allocar buffers temporales
    tempBuffer.setSize (2, maxBlockSize, false, false, true);
    tempMidiBuffer.clear();
}

void AudioEngine::release()
{
    tempBuffer.setSize (0, 0);
    tempMidiBuffer.clear();
}

void AudioEngine::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    // TODO: Implementar flujo de audio real:
    // 1. Obtener eventos MIDI del MidiEngine para este bloque
    // 2. VoiceManager asigna/actualiza voices
    // 3. Para cada voice: sample + pitch + per-hit FX
    // 4. MixerEngine suma canales
    // 5. MasterProcessor procesa bus master

    // Por ahora: passthrough (silencio, ya que el buffer viene limpio)
    // El PluginProcessor genera tono de prueba directamente
}

} // namespace Mhat