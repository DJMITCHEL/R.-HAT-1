#pragma once

#include <juce_gui_extra/juce_gui_extra.h>
#include "PluginProcessor.h"

namespace Mhat
{
    class SamplesTab  : public juce::Component,
                        public juce::FileDragAndDropTarget,
                        public juce::Timer
    {
    public:
        SamplesTab (MhatAudioProcessor&);
        ~SamplesTab() override;

        void paint (juce::Graphics&) override;
        void resized() override;

        // FileDragAndDropTarget
        bool isInterestedInFileDrag (const juce::StringArray& files) override;
        void filesDropped (const juce::StringArray& files, int x, int y) override;

        // Timer para medidores
        void timerCallback() override;

        void updateMeters();

    private:
        MhatAudioProcessor& processorRef;

        // ------------------------------------------------------------
        // UI COMPONENTS
        // ------------------------------------------------------------
        // Toolbar
        juce::TextButton addSampleButton;
        juce::TextButton clearAllButton;
        juce::TextButton saveBankButton;
        juce::TextButton loadBankButton;
        juce::ComboBox bankComboBox;

        // Grid de 10 sample slots (2 filas x 5)
        struct SampleSlot
        {
            juce::Component container;
            juce::Label nameLabel;
            juce::Label durationLabel;
            juce::TextButton playButton;
            juce::TextButton muteButton;
            juce::TextButton soloButton;
            juce::Slider volumeSlider;
            juce::Slider panSlider;
            juce::Slider pitchSlider;
            juce::Slider fineTuneSlider;
            // Waveform display (placeholder por ahora)
            juce::Component waveformDisplay;
            int sampleIndex = -1;
        };
        juce::OwnedArray<SampleSlot> sampleSlots;

        // Área de detalles del sample seleccionado
        juce::Component detailPanel;
        juce::Label detailNameLabel;
        juce::Label detailPathLabel;
        juce::Label detailDurationLabel;
        juce::Label detailChannelsLabel;
        juce::Label detailSampleRateLabel;
        juce::Component detailWaveform; // Grande

        int selectedSlotIndex = -1;

        // ------------------------------------------------------------
        // HELPERS
        // ------------------------------------------------------------
        void createSampleSlot (int index);
        void updateSlotUI (int index);
        void selectSlot (int index);
        void loadSampleIntoSlot (int slotIndex, const juce::File& file);
        void playPreview (int slotIndex);

        JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (SamplesTab)
    };
}