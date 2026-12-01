#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_gui_extra/juce_gui_extra.h>
#include "PluginProcessor.h"
#include "UI/LookAndFeel/MhatLookAndFeel.h"
#include "UI/LookAndFeel/FontManager.h"

// Forward declarations de pestañas
namespace Mhat
{
    class SamplesTab;
    class MidiTab;
    class PitchTab;
    class MixerTab;
    class MasterTab;
}

class MhatAudioProcessorEditor  : public juce::AudioProcessorEditor,
                                  public juce::Timer
{
public:
    MhatAudioProcessorEditor (MhatAudioProcessor&);
    ~MhatAudioProcessorEditor() override;

    // ============================================================
    // AUDIO PROCESSOR EDITOR OVERRIDES
    // ============================================================
    void paint (juce::Graphics&) override;
    void resized() override;

    // Timer para medidores UI (60fps)
    void timerCallback() override;

    // ============================================================
    // ACCESO A TABS
    // ============================================================
    Mhat::SamplesTab* getSamplesTab() { return samplesTab.get(); }
    Mhat::MidiTab*    getMidiTab()    { return midiTab.get(); }
    Mhat::PitchTab*   getPitchTab()   { return pitchTab.get(); }
    Mhat::MixerTab*   getMixerTab()   { return mixerTab.get(); }
    Mhat::MasterTab*  getMasterTab()  { return masterTab.get(); }

private:
    // Referencia al processor
    MhatAudioProcessor& processorRef;

    // LookAndFeel global
    MhatLookAndFeel lookAndFeel;

    // ------------------------------------------------------------
    // LAYOUT PRINCIPAL
    // ------------------------------------------------------------
    // Header: Logo, nombre, preset browser, global controls
    std::unique_ptr<juce::Component> headerComponent;
    juce::Label logoLabel;
    juce::Label versionLabel;
    juce::ComboBox presetComboBox;
    juce::TextButton savePresetButton;
    juce::TextButton deletePresetButton;
    juce::Slider masterVolumeSlider;
    juce::Label masterVolumeLabel;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> masterVolumeAttachment;

    // TabbedComponent con 5 pestañas
    std::unique_ptr<juce::TabbedComponent> tabbedComponent;

    // Pestañas
    std::unique_ptr<Mhat::SamplesTab> samplesTab;
    std::unique_ptr<Mhat::MidiTab>    midiTab;
    std::unique_ptr<Mhat::PitchTab>   pitchTab;
    std::unique_ptr<Mhat::MixerTab>   mixerTab;
    std::unique_ptr<Mhat::MasterTab>  masterTab;

    // Footer: Status bar, CPU, host sync
    std::unique_ptr<juce::Component> footerComponent;
    juce::Label cpuLabel;
    juce::Label hostSyncLabel;
    juce::Label sampleRateLabel;

    // ============================================================
    // HELPERS
    // ============================================================
    void createHeader();
    void createTabs();
    void createFooter();
    void setupPresetComboBox();
    void updatePresetComboBox();
    void updateHostSyncDisplay();

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MhatAudioProcessorEditor)
};