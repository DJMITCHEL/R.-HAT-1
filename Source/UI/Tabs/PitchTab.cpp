#include "PitchTab.h"
#include "UI/LookAndFeel/MhatColors.h"

using namespace MhatColors;

namespace Mhat
{

PitchTab::PitchTab (MhatAudioProcessor& p)
    : processorRef (p)
{
    // Key Mode
    addAndMakeVisible (keyModeCombo);
    keyModeCombo.addItem ("Auto Detect", 1);
    keyModeCombo.addItem ("Manual", 2);
    keyModeCombo.setSelectedItemIndex (1, juce::dontSendNotification); // Manual default
    keyModeCombo.onChange = [this] { updateKeyModeUI(); };

    addAndMakeVisible (keyModeLabel);
    keyModeLabel.setText ("KEY MODE", juce::dontSendNotification);
    keyModeLabel.setFont (FontManager::getInstance().getSmall());
    keyModeLabel.setColour (juce::Label::textColourId, textSecondary);
    keyModeLabel.setJustificationType (juce::Justification::centred);

    // Manual Key - Root
    addAndMakeVisible (keyRootCombo);
    juce::StringArray notes {"C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"};
    keyRootCombo.addItemList (notes, 1);
    keyRootCombo.setSelectedItemIndex (0, juce::dontSendNotification);

    addAndMakeVisible (keyRootLabel);
    keyRootLabel.setText ("ROOT", juce::dontSendNotification);
    keyRootLabel.setFont (FontManager::getInstance().getSmall());
    keyRootLabel.setColour (juce::Label::textColourId, textSecondary);
    keyRootLabel.setJustificationType (juce::Justification::centred);

    // Manual Key - Scale
    addAndMakeVisible (keyScaleCombo);
    keyScaleCombo.addItem ("Major", 1);
    keyScaleCombo.addItem ("Minor", 2);
    keyScaleCombo.setSelectedItemIndex (0, juce::dontSendNotification);

    addAndMakeVisible (keyScaleLabel);
    keyScaleLabel.setText ("SCALE", juce::dontSendNotification);
    keyScaleLabel.setFont (FontManager::getInstance().getSmall());
    keyScaleLabel.setColour (juce::Label::textColourId, textSecondary);
    keyScaleLabel.setJustificationType (juce::Justification::centred);

    // Transpose buttons
    addAndMakeVisible (transposeUpButton);
    transposeUpButton.setButtonText ("▲ +1st");
    transposeUpButton.onClick = [this] { /* TODO */ };

    addAndMakeVisible (transposeDownButton);
    transposeDownButton.setButtonText ("▼ -1st");
    transposeDownButton.onClick = [this] { /* TODO */ };

    addAndMakeVisible (transposeLabel);
    transposeLabel.setText ("TRANSPOSE", juce::dontSendNotification);
    transposeLabel.setFont (FontManager::getInstance().getSmall());
    transposeLabel.setColour (juce::Label::textColourId, textSecondary);
    transposeLabel.setJustificationType (juce::Justification::centred);

    // Auto Key display
    addAndMakeVisible (autoKeyLabel);
    autoKeyLabel.setText ("AUTO KEY DETECTION", juce::dontSendNotification);
    autoKeyLabel.setFont (FontManager::getInstance().getBold (13.0f));
    autoKeyLabel.setColour (juce::Label::textColourId, accentPrimary);
    autoKeyLabel.setJustificationType (juce::Justification::centred);

    addAndMakeVisible (detectedKeyLabel);
    detectedKeyLabel.setText ("--", juce::dontSendNotification);
    detectedKeyLabel.setFont (FontManager::getInstance().getTitle());
    detectedKeyLabel.setColour (juce::Label::textColourId, textPrimary);
    detectedKeyLabel.setJustificationType (juce::Justification::centred);

    addAndMakeVisible (confidenceLabel);
    confidenceLabel.setText ("Confidence: --%", juce::dontSendNotification);
    confidenceLabel.setFont (FontManager::getInstance().getSmall());
    confidenceLabel.setColour (juce::Label::textColourId, textSecondary);
    confidenceLabel.setJustificationType (juce::Justification::centred);

    addAndMakeVisible (detectButton);
    detectButton.setButtonText ("Detect from MIDI Input");
    detectButton.onClick = [this] { /* TODO */ };

    // Global pitch controls
    addAndMakeVisible (globalPitchSlider);
    globalPitchSlider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    globalPitchSlider.setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);
    globalPitchSlider.setRange (-24.0, 24.0, 1.0);
    globalPitchSlider.setValue (0.0);

    addAndMakeVisible (globalPitchLabel);
    globalPitchLabel.setText ("PITCH (st)", juce::dontSendNotification);
    globalPitchLabel.setFont (FontManager::getInstance().getSmall());
    globalPitchLabel.setColour (juce::Label::textColourId, textSecondary);
    globalPitchLabel.setJustificationType (juce::Justification::centred);

    addAndMakeVisible (globalFineTuneSlider);
    globalFineTuneSlider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    globalFineTuneSlider.setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);
    globalFineTuneSlider.setRange (-100.0, 100.0, 0.1);
    globalFineTuneSlider.setValue (0.0);

    addAndMakeVisible (globalFineTuneLabel);
    globalFineTuneLabel.setText ("FINE (cents)", juce::dontSendNotification);
    globalFineTuneLabel.setFont (FontManager::getInstance().getSmall());
    globalFineTuneLabel.setColour (juce::Label::textColourId, textSecondary);
    globalFineTuneLabel.setJustificationType (juce::Justification::centred);

    // Scale display
    addAndMakeVisible (scaleDisplayArea);
}

PitchTab::~PitchTab()
{
    stopTimer();
}

void PitchTab::paint (juce::Graphics& g)
{
    g.fillAll (backgroundPrimary);

    g.setColour (textSecondary);
    g.setFont (FontManager::getInstance().getSmall());
    g.drawText ("PITCH & KEY", getLocalBounds().reduced (16, 8).removeFromTop (24),
                juce::Justification::centredLeft);
}

void PitchTab::resized()
{
    auto bounds = getLocalBounds();

    // Key Mode selector (top)
    auto topArea = bounds.removeFromTop (60).reduced (16, 8);
    keyModeCombo.setBounds (topArea.removeFromLeft (200).withTrimmedTop (8));
    keyModeLabel.setBounds (topArea.removeFromLeft (200).withTrimmedTop (8).removeFromBottom (18));

    topArea.removeFromLeft (40);

    // Manual key controls
    auto manualArea = topArea.removeFromLeft (300);
    keyRootCombo.setBounds (manualArea.removeFromLeft (90).withTrimmedTop (8));
    keyRootLabel.setBounds (manualArea.removeFromLeft (90).removeFromBottom (18));

    manualArea.removeFromLeft (10);

    keyScaleCombo.setBounds (manualArea.removeFromLeft (90).withTrimmedTop (8));
    keyScaleLabel.setBounds (manualArea.removeFromLeft (90).removeFromBottom (18));

    manualArea.removeFromLeft (20);

    transposeUpButton.setBounds (manualArea.removeFromLeft (70).withTrimmedTop (8).removeFromTop (28));
    transposeDownButton.setBounds (manualArea.removeFromLeft (70).withTrimmedTop (8).removeFromTop (28));
    transposeLabel.setBounds (manualArea.removeFromLeft (70).removeFromBottom (18));

    // Main area split: Auto key (izq) | Global pitch (der) | Scale display (abajo)
    auto mainArea = bounds.reduced (16, 8);

    // Left: Auto key detection
    auto leftArea = mainArea.removeFromLeft (mainArea.getWidth() / 2).reduced (0, 0, 8, 0);
    autoKeyLabel.setBounds (leftArea.removeFromTop (30));
    detectedKeyLabel.setBounds (leftArea.removeFromTop (60));
    confidenceLabel.setBounds (leftArea.removeFromTop (24));
    detectButton.setBounds (leftArea.removeFromTop (36).withTrimmedTop (12));

    // Right: Global pitch
    auto rightArea = mainArea.reduced (8, 0, 0, 0);
    auto pitchArea = rightArea.removeFromTop (140);
    globalPitchSlider.setBounds (pitchArea.removeFromLeft (pitchArea.getWidth() / 2).withTrimmedTop (20).withHeight (80));
    globalPitchLabel.setBounds (pitchArea.removeFromLeft (pitchArea.getWidth()).removeFromBottom (18));

    pitchArea = rightArea.removeFromTop (140);
    globalFineTuneSlider.setBounds (pitchArea.removeFromLeft (pitchArea.getWidth() / 2).withTrimmedTop (20).withHeight (80));
    globalFineTuneLabel.setBounds (pitchArea.removeFromLeft (pitchArea.getWidth()).removeFromBottom (18));

    // Bottom: Scale display
    scaleDisplayArea.setBounds (bounds.removeFromBottom (160).reduced (16, 8));
}

void PitchTab::timerCallback()
{
    updateMeters();
}

void PitchTab::updateMeters()
{
    // TODO
}

void PitchTab::updateKeyModeUI()
{
    bool isAuto = (keyModeCombo.getSelectedItemIndex() == 0);
    keyRootCombo.setEnabled (!isAuto);
    keyScaleCombo.setEnabled (!isAuto);
    transposeUpButton.setEnabled (!isAuto);
    transposeDownButton.setEnabled (!isAuto);

    autoKeyLabel.setColour (juce::Label::textColourId, isAuto ? accentPrimary : textSecondary);
    detectedKeyLabel.setColour (juce::Label::textColourId, isAuto ? textPrimary : textDisabled);
    detectButton.setEnabled (isAuto);

    // TODO: Conectar a APVTS ParameterIDs::keyMode, keyRoot, keyScale
}

} // namespace Mhat