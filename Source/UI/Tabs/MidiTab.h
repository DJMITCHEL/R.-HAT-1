#pragma once

#include <juce_gui_extra/juce_gui_extra.h>
#include "PluginProcessor.h"

namespace Mhat
{
    class MidiTab  : public juce::Component,
                     public juce::Timer
    {
    public:
        MidiTab (MhatAudioProcessor&);
        ~MidiTab() override;

        void paint (juce::Graphics&) override;
        void resized() override;

        void timerCallback() override;
        void updateMeters();

    private:
        MhatAudioProcessor& processorRef;

        // Toolbar
        juce::TextButton importMidiButton;
        juce::TextButton exportMidiButton;
        juce::TextButton clearPatternButton;
        juce::TextButton duplicatePatternButton;
        juce::ComboBox patternLengthCombo;
        juce::Slider swingSlider;
        juce::Label swingLabel;
        juce::Slider humanizeSlider;
        juce::Label humanizeLabel;

        // Piano Roll / Step Sequencer area (placeholder)
        juce::Component pianoRollArea;
        juce::Label pianoRollPlaceholder;

        // Pattern info
        juce::Label patternInfoLabel;

        JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MidiTab)
    };
}