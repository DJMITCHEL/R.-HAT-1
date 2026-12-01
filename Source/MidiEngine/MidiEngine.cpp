#include "MidiEngine.h"
#include <juce_core/juce_core.h>

namespace Mhat
{

// ============================================================
// MIDI NOTE SERIALIZATION
// ============================================================
juce::ValueTree MidiNote::toValueTree() const
{
    juce::ValueTree vt ("MidiNote");
    vt.setProperty ("noteNumber", noteNumber, nullptr);
    vt.setProperty ("velocity", velocity, nullptr);
    vt.setProperty ("sampleIndex", sampleIndex, nullptr);
    vt.setProperty ("startTime", startTime, nullptr);
    vt.setProperty ("duration", duration, nullptr);
    vt.setProperty ("muted", muted, nullptr);
    vt.setProperty ("solo", solo, nullptr);
    vt.setProperty ("reverse", reverse, nullptr);
    vt.setProperty ("volumeDb", volumeDb, nullptr);
    vt.setProperty ("pan", pan, nullptr);
    vt.setProperty ("pitchSt", pitchSt, nullptr);
    vt.setProperty ("fineTuneCents", fineTuneCents, nullptr);
    vt.setProperty ("fxBypass", fxBypass, nullptr);
    // FX params se podrían serializar aquí también
    return vt;
}

MidiNote MidiNote::fromValueTree (const juce::ValueTree& vt)
{
    MidiNote note;
    if (vt.hasType ("MidiNote"))
    {
        note.noteNumber = vt.getProperty ("noteNumber", 60);
        note.velocity = vt.getProperty ("velocity", 1.0f);
        note.sampleIndex = vt.getProperty ("sampleIndex", 0);
        note.startTime = vt.getProperty ("startTime", 0.0);
        note.duration = vt.getProperty ("duration", 0.5);
        note.muted = vt.getProperty ("muted", false);
        note.solo = vt.getProperty ("solo", false);
        note.reverse = vt.getProperty ("reverse", false);
        note.volumeDb = vt.getProperty ("volumeDb", 0.0f);
        note.pan = vt.getProperty ("pan", 0.0f);
        note.pitchSt = vt.getProperty ("pitchSt", 0.0f);
        note.fineTuneCents = vt.getProperty ("fineTuneCents", 0.0f);
        note.fxBypass = vt.getProperty ("fxBypass", false);
    }
    return note;
}

// ============================================================
// MIDI PATTERN
// ============================================================
MidiPattern::MidiPattern() {}

void MidiPattern::clear() { notes.clear(); }

void MidiPattern::addNote (const MidiNote& note) { notes.add (note); }

void MidiPattern::removeNote (int index)
{
    if (index >= 0 && index < notes.size())
        notes.remove (index);
}

void MidiPattern::setNote (int index, const MidiNote& note)
{
    if (index >= 0 && index < notes.size())
        notes.set (index, note);
}

juce::ValueTree MidiPattern::toValueTree() const
{
    juce::ValueTree vt ("MidiPattern");
    vt.setProperty ("loopLengthBeats", loopLengthBeats, nullptr);
    vt.setProperty ("bpm", bpm, nullptr);
    vt.setProperty ("swing", swing, nullptr);
    vt.setProperty ("humanize", humanize, nullptr);

    for (auto& note : notes)
        vt.addChild (note.toValueTree(), -1, nullptr);

    return vt;
}

MidiPattern MidiPattern::fromValueTree (const juce::ValueTree& vt)
{
    MidiPattern pattern;
    if (vt.hasType ("MidiPattern"))
    {
        pattern.loopLengthBeats = vt.getProperty ("loopLengthBeats", 4.0);
        pattern.bpm = vt.getProperty ("bpm", 120.0);
        pattern.swing = vt.getProperty ("swing", 0.0f);
        pattern.humanize = vt.getProperty ("humanize", 0.0f);

        for (auto& child : vt)
            pattern.notes.add (MidiNote::fromValueTree (child));
    }
    return pattern;
}

void MidiPattern::createRoll (int startNote, int endNote, double startTime, double endTime, int subdivision)
{
    // TODO: Implementar roll generation
}

void MidiPattern::createStutter (int noteIndex, int repeats, double interval)
{
    // TODO: Implementar stutter
}

void MidiPattern::applyHumanize (float amount)
{
    // TODO: Aplicar humanización a timing y velocity
}

void MidiPattern::applySwing (float amount)
{
    // TODO: Aplicar swing
}

void MidiPattern::transpose (int semitones)
{
    for (auto& note : notes)
        note.noteNumber = juce::jlimit (0, 127, note.noteNumber + semitones);
}

void MidiPattern::quantize (double gridResolution)
{
    // TODO: Quantize note start times
}

// ============================================================
// MIDI ENGINE
// ============================================================
MidiEngine::MidiEngine (double sr)
    : sampleRate (sr)
{
    currentPattern = std::make_unique<MidiPattern>();
}

void MidiEngine::prepare (double sr, int maxBlock)
{
    sampleRate = sr;
    maxBlockSize = maxBlock;
}

void MidiEngine::release() {}

void MidiEngine::processBlock (juce::MidiBuffer& outputMidi, const juce::AudioPlayHead::PositionInfo& hostPos)
{
    if (!hostPlaying || !currentPattern)
        return;

    // Calcular posición PPQ del bloque
    double blockStartPpq = hostPos.ppqPositionOrDefault (lastPpqPosition);
    double blockEndPpq = blockStartPpq + (maxBlockSize / sampleRate) * (hostBpm / 60.0) * 4.0; // 4 beats per bar

    generateMidiForBlock (outputMidi, blockStartPpq, blockEndPpq);
    lastPpqPosition = blockEndPpq;
}

void MidiEngine::setPattern (std::unique_ptr<MidiPattern> pattern)
{
    currentPattern = std::move (pattern);
    if (currentPattern)
        currentPattern->setBpm (hostBpm);
}

void MidiEngine::play() {}
void MidiEngine::stop() {}

void MidiEngine::setPosition (double ppq)
{
    lastPpqPosition = ppq;
    patternPositionBeats = ppq;
}

bool MidiEngine::importMidiFile (const juce::File& file)
{
    // TODO: Usar juce::MidiFile para importar
    return false;
}

bool MidiEngine::exportMidiFile (const juce::File& file) const
{
    // TODO: Usar juce::MidiFile para exportar
    return false;
}

void MidiEngine::generateMidiForBlock (juce::MidiBuffer& output, double blockStartPpq, double blockEndPpq)
{
    if (!currentPattern)
        return;

    const double beatsPerSecond = hostBpm / 60.0;
    const double secondsPerBeat = 1.0 / beatsPerSecond;
    const double ppqPerBeat = 960.0; // JUCE default

    // Convertir tiempos de notas a PPQ
    for (int i = 0; i < currentPattern->getNumNotes(); ++i)
    {
        const auto& note = currentPattern->getNote (i);
        if (note.muted) continue;

        double noteStartPpq = note.startTime * beatsPerSecond * ppqPerBeat;
        double noteEndPpq = (note.startTime + note.duration) * beatsPerSecond * ppqPerBeat;

        // Verificar si la nota cae en este bloque
        if (noteEndPpq >= blockStartPpq && noteStartPpq < blockEndPpq)
        {
            // Calcular sample offset dentro del bloque
            int startSample = juce::jmax (0, (int) ((noteStartPpq - blockStartPpq) / ppqPerBeat * beatsPerSecond * sampleRate));
            int endSample = juce::jmin (maxBlockSize, (int) ((noteEndPpq - blockStartPpq) / ppqPerBeat * beatsPerSecond * sampleRate));

            // Note on
            juce::MidiMessage noteOn (0x90, note.noteNumber, (uint8) (note.velocity * 127));
            noteOn.setTimeStamp (startSample);
            output.addEvent (noteOn, startSample);

            // Note off
            juce::MidiMessage noteOff (0x80, note.noteNumber, 0);
            noteOff.setTimeStamp (endSample);
            output.addEvent (noteOff, endSample);
        }
    }
}

} // namespace Mhat