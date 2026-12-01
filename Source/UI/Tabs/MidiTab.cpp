#include "MidiTab.h"
#include "UI/LookAndFeel/MhatColors.h"

using namespace MhatColors;

namespace Mhat
{

MidiTab::MidiTab (MhatAudioProcessor& p)
    : processorRef (p)
{
    // Toolbar
    addAndMakeVisible (importMidiButton);
    importMidiButton.setButtonText ("Import MIDI");
    importMidiButton.onClick = [this] { /* TODO: File chooser .mid */ };

    addAndMakeVisible (exportMidiButton);
    exportMidiButton.setButtonText ("Export MIDI");
    exportMidiButton.onClick = [this] { /* TODO: File save .mid */ };

    addAndMakeVisible (clearPatternButton);
    clearPatternButton.setButtonText ("Clear");
    clearPatternButton.onClick = [this] { /* TODO */ };

    addAndMakeVisible (duplicatePatternButton);
    duplicatePatternButton.setButtonText ("Duplicate");
    duplicatePatternButton.onClick = [this] { /* TODO */ };

    addAndMakeVisible (patternLengthCombo);
    patternLengthCombo.addItem ("1 Bar", 1);
    patternLengthCombo.addItem ("2 Bars", 2);
    patternLengthCombo.addItem ("4 Bars", 3);
    patternLengthCombo.addItem ("8 Bars", 4);
    patternLengthCombo.setSelectedItemIndex (1, juce::dontSendNotification); // 2 bars default

    // Swing
    addAndMakeVisible (swingSlider);
    swingSlider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    swingSlider.setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);
    swingSlider.setRange (0.0, 100.0, 0.1);
    swingSlider.setValue (0.0);

    addAndMakeVisible (swingLabel);
    swingLabel.setText ("SWING", juce::dontSendNotification);
    swingLabel.setFont (FontManager::getInstance().getSmall());
    swingLabel.setColour (juce::Label::textColourId, textSecondary);
    swingLabel.setJustificationType (juce::Justification::centred);

    // Humanize
    addAndMakeVisible (humanizeSlider);
    humanizeSlider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    humanizeSlider.setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);
    humanizeSlider.setRange (0.0, 100.0, 0.1);
    humanizeSlider.setValue (0.0);

    addAndMakeVisible (humanizeLabel);
    humanizeLabel.setText ("HUMANIZE", juce::dontSendNotification);
    humanizeLabel.setFont (FontManager::getInstance().getSmall());
    humanizeLabel.setColour (juce::Label::textColourId, textSecondary);
    humanizeLabel.setJustificationType (juce::Justification::centred);

    // Piano roll area
    addAndMakeVisible (pianoRollArea);
    pianoRollPlaceholder.setText ("PIANO ROLL / STEP SEQUENCER\n(Implementation in Phase 3)", juce::dontSendNotification);
    pianoRollPlaceholder.setFont (FontManager::getInstance().getRegular (14.0f));
    pianoRollPlaceholder.setColour (juce::Label::textColourId, textSecondary);
    pianoRollPlaceholder.setJustificationType (juce::Justification::centred);
    pianoRollArea.addAndMakeVisible (pianoRollPlaceholder);

    // Pattern info
    addAndMakeVisible (patternInfoLabel);
    patternInfoLabel.setText ("Pattern: 2 Bars | 120 BPM | 1/16 Grid | No MIDI loaded", juce::dontSendNotification);
    patternInfoLabel.setFont (FontManager::getInstance().getSmall());
    patternInfoLabel.setColour (juce::Label::textColourId, textSecondary);
    patternInfoLabel.setJustificationType (juce::Justification::centredLeft);
}

MidiTab::~MidiTab()
{
    stopTimer();
}

void MidiTab::paint (juce::Graphics& g)
{
    g.fillAll (backgroundPrimary);

    // Título
    g.setColour (textSecondary);
    g.setFont (FontManager::getInstance().getSmall());
    g.drawText ("MIDI PATTERN EDITOR", getLocalBounds().reduced (16, 8).removeFromTop (24),
                juce::Justification::centredLeft);
}

void MidiTab::resized()
{
    auto bounds = getLocalBounds();

    // Toolbar
    auto toolbar = bounds.removeFromTop (70).reduced (16, 8);
    int btnW = 110;
    importMidiButton.setBounds (toolbar.removeFromLeft (btnW));
    toolbar.removeFromLeft (8);
    exportMidiButton.setBounds (toolbar.removeFromLeft (btnW));
    toolbar.removeFromLeft (8);
    clearPatternButton.setBounds (toolbar.removeFromLeft (btnW));
    toolbar.removeFromLeft (8);
    duplicatePatternButton.setBounds (toolbar.removeFromLeft (btnW));
    toolbar.removeFromLeft (16);

    patternLengthCombo.setBounds (toolbar.removeFromLeft (120));

    toolbar.removeFromLeft (24);

    // Swing knob
    auto swingArea = toolbar.removeFromLeft (80);
    swingSlider.setBounds (swingArea.removeFromTop (50));
    swingLabel.setBounds (swingArea);

    toolbar.removeFromLeft (16);

    // Humanize knob
    auto humanizeArea = toolbar.removeFromLeft (80);
    humanizeSlider.setBounds (humanizeArea.removeFromTop (50));
    humanizeLabel.setBounds (humanizeArea);

    // Piano roll area (resto)
    auto prArea = bounds.reduced (16, 8);
    pianoRollArea.setBounds (prArea.removeFromTop (prArea.getHeight() - 30));
    pianoRollPlaceholder.setBounds (pianoRollArea.getLocalBounds());

    // Pattern info (bottom)
    patternInfoLabel.setBounds (prArea);
}

void MidiTab::timerCallback()
{
    updateMeters();
}

void MidiTab::updateMeters()
{
    // TODO: Actualizar medidores de notas activas, etc.
}

} // namespace Mhat