#include "PitchEngine.h"
#include <algorithm>
#include <cmath>

namespace Mhat
{

void PitchEngine::prepare (double sr)
{
    sampleRate = sr;
}

void PitchEngine::release() {}

PitchEngine::KeyDetectionResult PitchEngine::detectKeyFromMidi (const juce::Array<int>& midiNotes)
{
    KeyDetectionResult result;

    if (midiNotes.size() < 3)
    {
        result.confidence = 0.0f;
        lastDetection = result;
        return result;
    }

    // Krumhansl-Schmuckler simplified: count pitch classes
    int pitchClassCounts[12] = {0};

    for (int note : midiNotes)
    {
        int pc = (note % 12 + 12) % 12;
        pitchClassCounts[pc]++;
    }

    // Perfiles de escala (Krumhansl-Kessler)
    const float majorProfile[12] = {6.35, 2.23, 3.48, 2.33, 4.38, 4.09, 2.52, 5.19, 2.39, 3.66, 2.29, 2.88};
    const float minorProfile[12] = {6.33, 2.68, 3.52, 5.38, 2.60, 3.53, 2.54, 4.75, 3.98, 2.69, 3.34, 3.17};

    float bestCorrelation = -1.0f;
    int bestRoot = 0;
    ScaleType bestScale = ScaleType::Major;

    // Probar todas las 12 tonalidades x 2 modos
    for (int root = 0; root < 12; ++root)
    {
        // Major
        float corr = 0.0f;
        for (int i = 0; i < 12; ++i)
        {
            int pc = (root + i) % 12;
            corr += pitchClassCounts[pc] * majorProfile[i];
        }
        if (corr > bestCorrelation)
        {
            bestCorrelation = corr;
            bestRoot = root;
            bestScale = ScaleType::Major;
        }

        // Minor
        corr = 0.0f;
        for (int i = 0; i < 12; ++i)
        {
            int pc = (root + i) % 12;
            corr += pitchClassCounts[pc] * minorProfile[i];
        }
        if (corr > bestCorrelation)
        {
            bestCorrelation = corr;
            bestRoot = root;
            bestScale = ScaleType::Minor;
        }
    }

    // Normalizar confidence (0-1)
    float totalNotes = (float) midiNotes.size();
    result.confidence = juce::jlimit (0.0f, 1.0f, bestCorrelation / (totalNotes * 5.0f));
    result.root = bestRoot;
    result.scale = bestScale;

    lastDetection = result;
    return result;
}

float PitchEngine::getPitchRatio (int midiNote) const
{
    // Transpose global
    int transposedNote = midiNote + globalTranspose;

    // Si modo manual y quantize activado, quantizar a escala
    if (keyMode == KeyMode::Manual)
    {
        transposedNote = quantizeToScale (transposedNote);
    }

    // Fine tune en cents
    float fineTuneRatio = std::pow (2.0f, globalFineTune / 1200.0f);

    // Ratio base desde nota de referencia (C4 = 60 = 261.63 Hz)
    float semitoneRatio = std::pow (2.0f, (transposedNote - 60) / 12.0f);

    return semitoneRatio * fineTuneRatio;
}

float PitchEngine::getFineTuneRatio() const
{
    return std::pow (2.0f, globalFineTune / 1200.0f);
}

int PitchEngine::quantizeToScale (int midiNote) const
{
    int pc = (midiNote % 12 + 12) % 12;
    int octave = midiNote / 12;

    const int* scale = (scaleType == ScaleType::Major) ? majorScale : minorScale;

    // Encontrar grado de escala más cercano
    int bestDegree = 0;
    int bestDist = 12;

    for (int d = 0; d < 7; ++d)
    {
        int scalePc = (keyRoot + scale[d]) % 12;
        int dist = std::abs (pc - scalePc);
        dist = std::min (dist, 12 - dist); // Distancia circular
        if (dist < bestDist)
        {
            bestDist = dist;
            bestDegree = d;
        }
    }

    int targetPc = (keyRoot + scale[bestDegree]) % 12;
    return octave * 12 + targetPc;
}

int PitchEngine::getScaleDegree (int midiNote) const
{
    int pc = (midiNote % 12 + 12) % 12;
    const int* scale = (scaleType == ScaleType::Major) ? majorScale : minorScale;

    for (int d = 0; d < 7; ++d)
    {
        if ((keyRoot + scale[d]) % 12 == pc)
            return d;
    }
    return -1; // Nota fuera de escala
}

} // namespace Mhat