#pragma once

#include <juce_audio_basics/juce_audio_basics.h>
#include "MidiEngine/MidiEngine.h"

namespace Mhat
{

class MidiPatternEditor
{
public:
    MidiPatternEditor() = default;
    ~MidiPatternEditor() = default;

    // Operaciones de edición sobre un patrón
    static void createRoll (MidiEngine::MidiPattern& pattern,
                            int startNote, int endNote,
                            double startTime, double endTime,
                            int subdivision);

    static void createStutter (MidiEngine::MidiPattern& pattern,
                               int noteIndex, int repeats, double interval);

    static void applyHumanize (MidiEngine::MidiPattern& pattern, float amount);
    static void applySwing (MidiEngine::MidiPattern& pattern, float amount);
    static void transpose (MidiEngine::MidiPattern& pattern, int semitones);
    static void quantize (MidiEngine::MidiPattern& pattern, double gridResolution);

    // Copiar/pegar notas
    static juce::Array<MidiEngine::MidiNote> copyNotes (const MidiEngine::MidiPattern& pattern,
                                                        double startTime, double endTime);
    static void pasteNotes (MidiEngine::MidiPattern& pattern,
                            const juce::Array<MidiEngine::MidiNote>& notes,
                            double startTime);

    // Duplicar patrón
    static void duplicatePattern (MidiEngine::MidiPattern& pattern);

    // Combinar patrones
    static void mergePattern (MidiEngine::MidiPattern& dest, const MidiEngine::MidiPattern& src, double offset);

private:
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MidiPatternEditor)
};

} // namespace Mhat