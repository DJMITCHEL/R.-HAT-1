#include "Compressor.h"
#include <cmath>

namespace Mhat
{

Compressor::Compressor() {}

void Compressor::prepare (double sr, int maxBlock)
{
    sampleRate = sr;
    maxBlockSize = maxBlock;
    reset();
}

void Compressor::reset()
{
    envelope = 0.0f;
    smoothedGr = 0.0f;
    meters = {};

    // Pre-calcular coeficientes
    updateCoefficients();
}

void Compressor::updateCoefficients()
{
    // Attack/release en segundos
    float attackSec = params.attackMs / 1000.0f;
    float releaseSec = params.releaseMs / 1000.0f;

    attackCoeff = std::exp (-1.0f / (attackSec * sampleRate));
    releaseCoeff = std::exp (-1.0f / (releaseSec * sampleRate));
}

void Compressor::setParameters (const Parameters& p)
{
    params = p;
    updateCoefficients();
}

void Compressor::process (juce::AudioBuffer<float>& buffer)
{
    if (params.bypass)
        return;

    const int numChannels = buffer.getNumChannels();
    const int numSamples = buffer.getNumSamples();

    float peakInput = 0.0f;
    float peakOutput = 0.0f;
    float totalGr = 0.0f;

    for (int ch = 0; ch < numChannels; ++ch)
    {
        float* data = buffer.getWritePointer (ch);

        for (int i = 0; i < numSamples; ++i)
        {
            float input = data[i];
            float absInput = std::abs (input);

            // Peak input meter
            peakInput = std::max (peakInput, absInput);

            // Envelope follower (RMS-ish)
            if (absInput > envelope)
                envelope = absInput + (envelope - absInput) * attackCoeff;
            else
                envelope = absInput + (envelope - absInput) * releaseCoeff;

            // Convertir a dB
            float envDb = (envelope > 0.0f) ? 20.0f * std::log10 (envelope) : -96.0f;

            // Compresión con soft knee
            float gainDb = 0.0f;
            if (envDb > params.thresholdDb)
            {
                float overThresh = envDb - params.thresholdDb;

                if (params.kneeDb > 0.0f && overThresh < params.kneeDb)
                {
                    // Soft knee
                    float kneeRatio = overThresh / params.kneeDb;
                    float ratio = 1.0f + (params.ratio - 1.0f) * kneeRatio * kneeRatio; // Quadratic
                    gainDb = -overThresh * (1.0f - 1.0f / ratio);
                }
                else
                {
                    // Hard knee / above knee
                    gainDb = -overThresh * (1.0f - 1.0f / params.ratio);
                }
            }

            // Aplicar makeup gain
            gainDb += params.makeupGainDb;

            // Convertir gain a linear
            float gainLin = std::pow (10.0f, gainDb / 20.0f);

            // Aplicar
            float output = input * gainLin;
            data[i] = output;

            // Meters
            peakOutput = std::max (peakOutput, std::abs (output));
            totalGr += -gainDb; // GR es positivo cuando hay reducción
        }
    }

    // Promediar GR entre canales
    meters.gainReductionDb = totalGr / numChannels;
    meters.inputLevel = peakInput;
    meters.outputLevel = peakOutput;

    // Suavizar GR para display
    smoothedGr = smoothedGr * 0.95f + meters.gainReductionDb * 0.05f;
    meters.gainReductionDb = smoothedGr;
}

void Compressor::processMono (float* data, int numSamples)
{
    if (params.bypass)
        return;

    float peakInput = 0.0f;
    float peakOutput = 0.0f;
    float totalGr = 0.0f;

    for (int i = 0; i < numSamples; ++i)
    {
        float input = data[i];
        float absInput = std::abs (input);

        peakInput = std::max (peakInput, absInput);

        if (absInput > envelope)
            envelope = absInput + (envelope - absInput) * attackCoeff;
        else
            envelope = absInput + (envelope - absInput) * releaseCoeff;

        float envDb = (envelope > 0.0f) ? 20.0f * std::log10 (envelope) : -96.0f;

        float gainDb = 0.0f;
        if (envDb > params.thresholdDb)
        {
            float overThresh = envDb - params.thresholdDb;

            if (params.kneeDb > 0.0f && overThresh < params.kneeDb)
            {
                float kneeRatio = overThresh / params.kneeDb;
                float ratio = 1.0f + (params.ratio - 1.0f) * kneeRatio * kneeRatio;
                gainDb = -overThresh * (1.0f - 1.0f / ratio);
            }
            else
            {
                gainDb = -overThresh * (1.0f - 1.0f / params.ratio);
            }
        }

        gainDb += params.makeupGainDb;
        float gainLin = std::pow (10.0f, gainDb / 20.0f);

        float output = input * gainLin;
        data[i] = output;

        peakOutput = std::max (peakOutput, std::abs (output));
        totalGr += -gainDb;
    }

    meters.gainReductionDb = totalGr;
    meters.inputLevel = peakInput;
    meters.outputLevel = peakOutput;

    smoothedGr = smoothedGr * 0.95f + meters.gainReductionDb * 0.05f;
    meters.gainReductionDb = smoothedGr;
}

void Compressor::getCompressionCurve (juce::Array<juce::Point<float>>& points, float minDb, float maxDb)
{
    points.clear();

    const int numPoints = 100;
    for (int i = 0; i <= numPoints; ++i)
    {
        float t = (float) i / numPoints;
        float inputDb = minDb + t * (maxDb - minDb);

        float outputDb = inputDb;

        if (inputDb > params.thresholdDb)
        {
            float overThresh = inputDb - params.thresholdDb;

            if (params.kneeDb > 0.0f && overThresh < params.kneeDb)
            {
                float kneeRatio = overThresh / params.kneeDb;
                float ratio = 1.0f + (params.ratio - 1.0f) * kneeRatio * kneeRatio;
                outputDb = params.thresholdDb + overThresh / ratio;
            }
            else
            {
                outputDb = params.thresholdDb + overThresh / params.ratio;
            }
        }

        outputDb += params.makeupGainDb;

        // Normalizar a 0-1 para dibujo
        float x = (inputDb - minDb) / (maxDb - minDb);
        float y = 1.0f - (outputDb - minDb) / (maxDb - minDb);
        y = juce::jlimit (0.0f, 1.0f, y);

        points.add ({x, y});
    }
}

} // namespace Mhat