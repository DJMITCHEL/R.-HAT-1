#pragma once

#include <juce_gui_extra/juce_gui_extra.h>
#include "PluginProcessor.h"

namespace Mhat
{
    class MixerTab  : public juce::Component,
                      public juce::Timer
    {
    public:
        MixerTab (MhatAudioProcessor&);
        ~MixerTab() override;

        void paint (juce::Graphics&) override;
        void resized() override;

        void timerCallback() override;
        void updateMeters();

    private:
        MhatAudioProcessor& processorRef;

        // 10 Channel strips
        struct ChannelStrip
        {
            juce::Component container;
            juce::Label nameLabel;
            juce::Slider volumeSlider;
            juce::Slider panSlider;
            juce::Slider pitchSlider;
            juce::TextButton muteButton;
            juce::TextButton soloButton;
            juce::Component meterDisplay;
            juce::TextButton fxButton;
            int channelIndex = -1;
        };
        juce::OwnedArray<ChannelStrip> channelStrips;

        // Master fader (pequeño a la derecha)
        juce::Component masterStrip;
        juce::Slider masterFader;
        juce::Label masterLabel;
        juce::Component masterMeter;

        JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MixerTab)
    };
}