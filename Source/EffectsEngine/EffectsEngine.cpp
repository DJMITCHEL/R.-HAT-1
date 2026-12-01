#include "EffectsEngine.h"

namespace Mhat
{

// ============================================================
// HIT FX CHAIN
// ============================================================
HitFXChain::HitFXChain() {}

void HitFXChain::prepare (double sr, int maxBlock)
{
    sampleRate = sr;
    eq.prepare (sr, maxBlock);
    comp.prepare (sr, maxBlock);
    sat.prepare (sr);
    trans.prepare (sr);
    rev.prepare (sr, maxBlock);
    del.prepare (sr, maxBlock);
}

void HitFXChain::reset()
{
    eq.reset();
    comp.reset();
    sat.reset();
    trans.reset();
    rev.reset();
    del.reset();
}

void HitFXChain::setParameters (const Parameters& p)
{
    params = p;

    eq.setParameters (p.eqParams);
    comp.setParameters (p.compParams);
    sat.setParameters (p.satParams);
    trans.setParameters (p.transParams);
    rev.setParameters (p.revParams);
    del.setParameters (p.delParams);
}

void HitFXChain::setSampleRate (double sr)
{
    sampleRate = sr;
    eq.prepare (sr, 512);
    comp.prepare (sr, 512);
    sat.prepare (sr);
    trans.prepare (sr);
    rev.prepare (sr, 512);
    del.prepare (sr, 512);
}

void HitFXChain::setBpm (double b)
{
    bpm = b;
    del.setBpm (b);
}

void HitFXChain::process (juce::AudioBuffer<float>& buffer)
{
    if (params.bypass)
        return;

    // Orden: Pitch -> Volume -> Pan -> EQ -> Comp -> Sat -> Trans -> Rev -> Delay
    // Pitch/Volume/Pan se aplican en VoiceManager antes de llamar a process()

    if (params.eqEnabled)
        eq.process (buffer);

    if (params.compEnabled)
        comp.process (buffer);

    if (params.satEnabled)
        sat.process (buffer);

    if (params.transEnabled)
        trans.process (buffer);

    if (params.revEnabled)
        rev.process (buffer);

    if (params.delEnabled)
        del.process (buffer);
}

// ============================================================
// EFFECTS ENGINE
// ============================================================
void EffectsEngine::prepare (double sr, int maxBlock)
{
    sampleRate = sr;
    maxBlockSize = maxBlock;
}

void EffectsEngine::reset() {}

std::unique_ptr<HitFXChain> EffectsEngine::createHitFXChain()
{
    auto chain = std::make_unique<HitFXChain>();
    chain->prepare (sampleRate, maxBlockSize);
    return chain;
}

EffectsEngine::FXPreset EffectsEngine::getPreset (const juce::String& name)
{
    FXPreset preset;
    preset.name = name;

    if (name == "Clean")
    {
        // Sin efectos
    }
    else if (name == "Trap Hat")
    {
        preset.params.compEnabled = true;
        preset.params.compParams.thresholdDb = -12.0f;
        preset.params.compParams.ratio = 4.0f;
        preset.params.compParams.attackMs = 5.0f;
        preset.params.compParams.releaseMs = 50.0f;

        preset.params.satEnabled = true;
        preset.params.satParams.driveDb = 6.0f;
        preset.params.satParams.mix = 30.0f;
        preset.params.satParams.type = SaturationProcessor::Type::Tanh;
    }
    else if (name == "Drill Hat")
    {
        preset.params.transEnabled = true;
        preset.params.transParams.attack = 50.0f;
        preset.params.transParams.sustain = -30.0f;

        preset.params.satEnabled = true;
        preset.params.satParams.driveDb = 12.0f;
        preset.params.satParams.mix = 50.0f;
        preset.params.satParams.type = SaturationProcessor::Type::SoftClip;
    }
    else if (name == "Detroit Hat")
    {
        preset.params.revEnabled = true;
        preset.params.revParams.roomSize = 0.4f;
        preset.params.revParams.wetLevel = 0.25f;
        preset.params.revParams.preDelayMs = 15.0f;

        preset.params.delEnabled = true;
        preset.params.delParams.timeMs = 125.0f; // 1/16 @ 120 BPM
        preset.params.delParams.feedback = 0.2f;
        preset.params.delParams.mix = 0.2f;
        preset.params.delParams.pingPong = true;
    }
    else if (name == "Heavy Compression")
    {
        preset.params.compEnabled = true;
        preset.params.compParams.thresholdDb = -6.0f;
        preset.params.compParams.ratio = 8.0f;
        preset.params.compParams.attackMs = 1.0f;
        preset.params.compParams.releaseMs = 200.0f;
        preset.params.compParams.makeupGainDb = 6.0f;
    }

    return preset;
}

juce::Array<EffectsEngine::FXPreset> EffectsEngine::getAllPresets()
{
    juce::Array<FXPreset> presets;
    presets.add (getPreset ("Clean"));
    presets.add (getPreset ("Trap Hat"));
    presets.add (getPreset ("Drill Hat"));
    presets.add (getPreset ("Detroit Hat"));
    presets.add (getPreset ("Heavy Compression"));
    return presets;
}

} // namespace Mhat