#pragma once

#include <juce_gui_extra/juce_gui_extra.h>
#include "PluginProcessor.h"

namespace Mhat
{
    class PitchTab  : public juce::Component,
                      public juce::Timer
    {
    public:
        PitchTab (MhatAudioProcessor&);
        ~PitchTab() override;

        void paint (juce::Graphics&) override;
        void resized() override;

        void timerCallback() override;
        void updateMeters();

    private:
        MhatAudioProcessor& processorRef;

        // Key Mode selector
        juce::ComboBox keyModeCombo;
        juce::Label keyModeLabel;

        // Manual Key controls
        juce::ComboBox keyRootCombo;
        juce::Label keyRootLabel;
        juce::ComboBox keyScaleCombo;
        juce::Label keyScaleLabel;
        juce::TextButton transposeUpButton;
        juce::TextButton transposeDownButton;
        juce::Label transposeLabel;

        // Auto Key display
        juce::Label autoKeyLabel;
        juce::Label detectedKeyLabel;
        juce::Label confidenceLabel;
        juce::TextButton detectButton;

        // Per-hit pitch controls (global offsets)
        juce::Slider globalPitchSlider;
        juce::Label globalPitchLabel;
        juce::Slider globalFineTuneSlider;
        juce::Label globalFineTuneLabel;

        // Scale visualization
        juce::Component scaleDisplayArea;

        JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (PitchTab)
    };
}