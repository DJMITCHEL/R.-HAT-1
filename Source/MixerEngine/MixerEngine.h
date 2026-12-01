#pragma once

#include <juce_audio_basics/juce_audio_basics.h>

namespace Mhat
{

class MixerEngine
{
public:
    struct ChannelParams
    {
        float volumeDb = 0.0f;    // -60 to +6
        float pan = 0.0f;         // -100 to +100
        float pitchSt = 0.0f;     // -24 to +24
        bool mute = false;
        bool solo = false;
    };

    struct MeterData
    {
        float peakLevel = 0.0f;
        float rmsLevel = 0.0f;
    };

    MixerEngine (int numChannels = 10);
    ~MixerEngine() = default;

    void prepare (double sampleRate);
    void reset();

    void setNumChannels (int n);
    int getNumChannels() const { return numChannels; }

    void setChannelParams (int channel, const ChannelParams& params);
    const ChannelParams& getChannelParams (int channel) const;

    // Procesar: suma canales de entrada (cada canal = buffer stereo) a salida stereo
    // inputBuffers: array de punteros a buffers (uno por canal)
    void process (juce::AudioBuffer<float>& output, const juce::Array<const juce::AudioBuffer<float>*>& inputBuffers);

    const MeterData& getMeterData (int channel) const { return meters[channel]; }
    const MeterData& getMasterMeter() const { return masterMeter; }

    // Solo/Mute logic
    bool isChannelAudible (int channel) const;

private:
    int numChannels = 10;
    double sampleRate = 44100.0;

    juce::Array<ChannelParams> channelParams;
    juce::Array<MeterData> meters;
    MeterData masterMeter;

    // Solo state
    juce::Array<bool> soloActive;

    void updateMeters (const juce::AudioBuffer<float>& buffer, int channel);
    void computeMasterMeter (const juce::AudioBuffer<float>& output);

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MixerEngine)
};

} // namespace Mhat