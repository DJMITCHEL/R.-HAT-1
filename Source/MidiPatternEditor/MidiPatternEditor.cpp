#include "MidiPatternEditor.h"
#include <algorithm>
#include <random>

namespace Mhat
{

void MidiPatternEditor::createRoll (MidiEngine::MidiPattern& pattern,
                                    int startNote, int endNote,
                                    double startTime, double endTime,
                                    int subdivision)
{
    if (subdivision <= 0) return;

    double step = (endTime - startTime) / subdivision;
    int noteRange = endNote - startNote;

    for (int i = 0; i < subdivision; ++i)
    {
        double t = startTime + i * step;
        int note = startNote + (i % (noteRange + 1));

        MidiEngine::MidiNote n;
        n.noteNumber = juce::jlimit (0, 127, note);
        n.velocity = 1.0f - (float)i / subdivision * 0.3f; // Fade out velocity
        n.sampleIndex = 0;
        n.startTime = t;
        n.duration = step * 0.8;
        n.muted = false;

        pattern.addNote (n);
    }
}

void MidiPatternEditor::createStutter (MidiEngine::MidiPattern& pattern,
                                       int noteIndex, int repeats, double interval)
{
    if (noteIndex < 0 || noteIndex >= pattern.getNumNotes() || repeats <= 0)
        return;

    auto originalNote = pattern.getNote (noteIndex);
    double startTime = originalNote.startTime + originalNote.duration;

    for (int i = 0; i < repeats; ++i)
    {
        MidiEngine::MidiNote n = originalNote;
        n.startTime = startTime + i * interval;
        n.duration = juce::jmin (n.duration, interval * 0.9);
        n.velocity *= 1.0f - (float)i / repeats * 0.5f; // Fade velocity
        pattern.addNote (n);
    }
}

void MidiPatternEditor::applyHumanize (MidiEngine::MidiPattern& pattern, float amount)
{
    if (amount <= 0.0f) return;
    amount = juce::jlimit (0.0f, 1.0f, amount);

    std::random_device rd;
    std::mt19937 gen (rd());
    std::uniform_real_distribution<float> timeDist (-1.0f, 1.0f);
    std::uniform_real_distribution<float> velDist (-1.0f, 1.0f);

    for (int i = 0; i < pattern.getNumNotes(); ++i)
    {
        auto note = pattern.getNote (i);

        // Humanize timing (max ±10ms * amount)
        float timeOffset = timeDist (gen) * 0.01f * amount;
        note.startTime = juce::jmax (0.0, note.startTime + timeOffset);

        // Humanize velocity (max ±20% * amount)
        float velOffset = velDist (gen) * 0.2f * amount;
        note.velocity = juce::jlimit (0.0f, 1.0f, note.velocity + velOffset);

        pattern.setNote (i, note);
    }
}

void MidiPatternEditor::applySwing (MidiEngine::MidiPattern& pattern, float amount)
{
    if (amount <= 0.0f) return;
    amount = juce::jlimit (0.0f, 1.0f, amount);

    // Swing: delay off-beat notes (every other 16th note)
    double gridResolution = 0.25; // 16th note = 0.25 beats

    for (int i = 0; i < pattern.getNumNotes(); ++i)
    {
        auto note = pattern.getNote (i);

        // Calcular posición en grid de 16ths
        double posInBeats = note.startTime * pattern.getBpm() / 60.0; // convertir a beats
        double sixteenths = posInBeats / gridResolution;
        int sixteenthIndex = (int) std::round (sixteenths);

        // Si es off-beat (16th impar), aplicar delay
        if (sixteenthIndex % 2 == 1)
        {
            double swingDelay = gridResolution * (amount * 0.5); // Max 50% de 16th
            note.startTime += swingDelay / (pattern.getBpm() / 60.0); // convertir a segundos
        }

        pattern.setNote (i, note);
    }
}

void MidiPatternEditor::transpose (MidiEngine::MidiPattern& pattern, int semitones)
{
    for (int i = 0; i < pattern.getNumNotes(); ++i)
    {
        auto note = pattern.getNote (i);
        note.noteNumber = juce::jlimit (0, 127, note.noteNumber + semitones);
        pattern.setNote (i, note);
    }
}

void MidiPatternEditor::quantize (MidiEngine::MidiPattern& pattern, double gridResolution)
{
    if (gridResolution <= 0.0) return;

    for (int i = 0; i < pattern.getNumNotes(); ++i)
    {
        auto note = pattern.getNote (i);

        // Quantize start time
        double beats = note.startTime * pattern.getBpm() / 60.0;
        double quantizedBeats = std::round (beats / gridResolution) * gridResolution;
        note.startTime = quantizedBeats / (pattern.getBpm() / 60.0);

        // Quantize duration
        double durBeats = note.duration * pattern.getBpm() / 60.0;
        double quantizedDur = std::max (gridResolution, std::round (durBeats / gridResolution) * gridResolution);
        note.duration = quantizedDur / (pattern.getBpm() / 60.0);

        pattern.setNote (i, note);
    }
}

juce::Array<MidiEngine::MidiNote> MidiPatternEditor::copyNotes (const MidiEngine::MidiPattern& pattern,
                                                                 double startTime, double endTime)
{
    juce::Array<MidiEngine::MidiNote> copied;

    for (int i = 0; i < pattern.getNumNotes(); ++i)
    {
        auto note = pattern.getNote (i);
        if (note.startTime >= startTime && note.startTime < endTime)
            copied.add (note);
    }

    return copied;
}

void MidiPatternEditor::pasteNotes (MidiEngine::MidiPattern& pattern,
                                    const juce::Array<MidiEngine::MidiNote>& notes,
                                    double startTime)
{
    // Encontrar el tiempo mínimo de las notas copiadas
    double minTime = startTime;
    if (notes.size() > 0)
    {
        minTime = notes[0].startTime;
        for (auto& n : notes)
            minTime = juce::jmin (minTime, n.startTime);
    }

    double offset = startTime - minTime;

    for (auto& note : notes)
    {
        MidiEngine::MidiNote n = note;
        n.startTime += offset;
        pattern.addNote (n);
    }
}

void MidiPatternEditor::duplicatePattern (MidiEngine::MidiPattern& pattern)
{
    double loopLength = pattern.getLoopLengthBeats() * 60.0 / pattern.getBpm(); // en segundos
    int originalCount = pattern.getNumNotes();

    for (int i = 0; i < originalCount; ++i)
    {
        auto note = pattern.getNote (i);
        note.startTime += loopLength;
        pattern.addNote (note);
    }

    // Extender loop length
    pattern.setLoopLengthBeats (pattern.getLoopLengthBeats() * 2);
}

void MidiPatternEditor::mergePattern (MidiEngine::MidiPattern& dest, const MidiEngine::MidiPattern& src, double offset)
{
    for (int i = 0; i < src.getNumNotes(); ++i)
    {
        auto note = src.getNote (i);
        note.startTime += offset;
        dest.addNote (note);
    }
}

} // namespace Mhat