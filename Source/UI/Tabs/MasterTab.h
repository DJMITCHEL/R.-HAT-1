#pragma once

#include <juce_gui_extra/juce_gui_extra.h>
#include "PluginProcessor.h"

namespace Mhat
{
    class MasterTab  : public juce::Component,
                       public juce::Timer
    {
    public:
        MasterTab (MhatAudioProcessor&);
        ~MasterTab() override;

        void paint (juce::Graphics&) override;
        void resized() override;

        void timerCallback() override;
        void updateMeters();

    private:
        MhatAudioProcessor& processorRef;

        // Master Compressor section
        juce::Component compSection;
        juce::Label compTitle;
        juce::Slider compThreshSlider, compRatioSlider, compAttackSlider, compReleaseSlider;
        juce::Slider compKneeSlider, compMakeupSlider;
        juce::TextButton compBypassButton;
        juce::Component compMeterGR; // Gain reduction meter
        juce::Component compCurveDisplay; // Compression curve

        // Master EQ section
        juce::Component eqSection;
        juce::Label eqTitle;
        struct EQBandUI
        {
            juce::Slider freqSlider, gainSlider, qSlider;
            juce::ComboBox typeCombo;
            juce::TextButton bypassButton;
            juce::Label freqLabel, gainLabel, qLabel;
        };
        EQBandUI eqBands[4];

        // Master Saturation section
        juce::Component satSection;
        juce::Label satTitle;
        juce::Slider satDriveSlider, satMixSlider;
        juce::ComboBox satTypeCombo;
        juce::TextButton satBypassButton;

        // Master Limiter section
        juce::Component limSection;
        juce::Label limTitle;
        juce::Slider limThreshSlider, limReleaseSlider;
        juce::TextButton limBypassButton;

        // Output meters (peak + RMS)
        juce::Component outputMeterL, outputMeterR;
        juce::Label outputMeterLabel;

        // Export section
        juce::Component exportSection;
        juce::TextButton exportWavButton, exportMidiButton;
        juce::ComboBox exportFormatCombo, exportSampleRateCombo, exportBitDepthCombo;

        JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MasterTab)
    };
}