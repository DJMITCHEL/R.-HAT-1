#include "MasterTab.h"
#include "UI/LookAndFeel/MhatColors.h"

using namespace MhatColors;

namespace Mhat
{

MasterTab::MasterTab (MhatAudioProcessor& p)
    : processorRef (p)
{
    // ============================================================
    // MASTER COMPRESSOR SECTION
    // ============================================================
    addAndMakeVisible (compSection);

    compTitle.setText ("MASTER COMPRESSOR", juce::dontSendNotification);
    compTitle.setFont (FontManager::getInstance().getBold (13.0f));
    compTitle.setColour (juce::Label::textColourId, accentPrimary);
    compTitle.setJustificationType (juce::Justification::centredLeft);
    compSection.addAndMakeVisible (compTitle);

    // Threshold
    compThreshSlider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    compThreshSlider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 50, 16);
    compThreshSlider.setRange (-60.0, 0.0, 0.1);
    compThreshSlider.setValue (-12.0);
    compThreshSlider.setTextValueSuffix (" dB");
    compSection.addAndMakeVisible (compThreshSlider);

    // Ratio
    compRatioSlider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    compRatioSlider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 50, 16);
    compRatioSlider.setRange (1.0, 8.0, 1.0); // 2:1 to Inf:1 mapped
    compRatioSlider.setValue (3.0); // 4:1
    compSection.addAndMakeVisible (compRatioSlider);

    // Attack
    compAttackSlider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    compAttackSlider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 50, 16);
    compAttackSlider.setRange (0.1, 200.0, 0.1);
    compAttackSlider.setValue (10.0);
    compAttackSlider.setTextValueSuffix (" ms");
    compSection.addAndMakeVisible (compAttackSlider);

    // Release
    compReleaseSlider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    compReleaseSlider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 50, 16);
    compReleaseSlider.setRange (5.0, 3000.0, 1.0);
    compReleaseSlider.setValue (100.0);
    compReleaseSlider.setTextValueSuffix (" ms");
    compSection.addAndMakeVisible (compReleaseSlider);

    // Knee
    compKneeSlider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    compKneeSlider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 50, 16);
    compKneeSlider.setRange (0.0, 48.0, 0.1);
    compKneeSlider.setValue (6.0);
    compKneeSlider.setTextValueSuffix (" dB");
    compSection.addAndMakeVisible (compKneeSlider);

    // Makeup
    compMakeupSlider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    compMakeupSlider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 50, 16);
    compMakeupSlider.setRange (0.0, 24.0, 0.1);
    compMakeupSlider.setValue (0.0);
    compMakeupSlider.setTextValueSuffix (" dB");
    compSection.addAndMakeVisible (compMakeupSlider);

    // Bypass
    compBypassButton.setButtonText ("BYPASS");
    compBypassButton.setClickingTogglesState (true);
    compSection.addAndMakeVisible (compBypassButton);

    // GR Meter
    compSection.addAndMakeVisible (compMeterGR);

    // Curve display
    compSection.addAndMakeVisible (compCurveDisplay);

    // ============================================================
    // MASTER EQ SECTION (4 bands)
    // ============================================================
    addAndMakeVisible (eqSection);

    eqTitle.setText ("MASTER EQ (4-BAND)", juce::dontSendNotification);
    eqTitle.setFont (FontManager::getInstance().getBold (13.0f));
    eqTitle.setColour (juce::Label::textColourId, accentPrimary);
    eqTitle.setJustificationType (juce::Justification::centredLeft);
    eqSection.addAndMakeVisible (eqTitle);

    double defaultFreqs[4] = {80.0, 320.0, 2500.0, 8000.0};
    int defaultTypes[4] = {1, 0, 0, 2}; // LowShelf, Bell, Bell, HighShelf

    for (int i = 0; i < 4; ++i)
    {
        auto& band = eqBands[i];

        band.freqSlider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
        band.freqSlider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 50, 16);
        band.freqSlider.setRange (20.0, 20000.0, 1.0);
        band.freqSlider.setValue (defaultFreqs[i]);
        band.freqSlider.setTextValueSuffix (" Hz");
        band.freqSlider.setSkewFactorFromMidPoint (1000.0);
        eqSection.addAndMakeVisible (band.freqSlider);

        band.gainSlider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
        band.gainSlider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 50, 16);
        band.gainSlider.setRange (-24.0, 24.0, 0.1);
        band.gainSlider.setValue (0.0);
        band.gainSlider.setTextValueSuffix (" dB");
        eqSection.addAndMakeVisible (band.gainSlider);

        band.qSlider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
        band.qSlider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 50, 16);
        band.qSlider.setRange (0.1, 10.0, 0.01);
        band.qSlider.setValue (1.0);
        band.qSlider.setTextValueSuffix (" Q");
        eqSection.addAndMakeVisible (band.qSlider);

        band.typeCombo.addItemList (juce::StringArray {"Bell", "Low Shelf", "High Shelf", "Low Pass", "High Pass", "Notch"}, 1);
        band.typeCombo.setSelectedItemIndex (defaultTypes[i]);
        eqSection.addAndMakeVisible (band.typeCombo);

        band.bypassButton.setButtonText ("OFF");
        band.bypassButton.setClickingTogglesState (true);
        eqSection.addAndMakeVisible (band.bypassButton);

        band.freqLabel.setText ("FREQ", juce::dontSendNotification);
        band.freqLabel.setFont (FontManager::getInstance().getSmall());
        band.freqLabel.setColour (juce::Label::textColourId, textSecondary);
        band.freqLabel.setJustificationType (juce::Justification::centred);
        eqSection.addAndMakeVisible (band.freqLabel);

        band.gainLabel.setText ("GAIN", juce::dontSendNotification);
        band.gainLabel.setFont (FontManager::getInstance().getSmall());
        band.gainLabel.setColour (juce::Label::textColourId, textSecondary);
        band.gainLabel.setJustificationType (juce::Justification::centred);
        eqSection.addAndMakeVisible (band.gainLabel);

        band.qLabel.setText ("Q", juce::dontSendNotification);
        band.qLabel.setFont (FontManager::getInstance().getSmall());
        band.qLabel.setColour (juce::Label::textColourId, textSecondary);
        band.qLabel.setJustificationType (juce::Justification::centred);
        eqSection.addAndMakeVisible (band.qLabel);
    }

    // ============================================================
    // MASTER SATURATION SECTION
    // ============================================================
    addAndMakeVisible (satSection);

    satTitle.setText ("MASTER SATURATION", juce::dontSendNotification);
    satTitle.setFont (FontManager::getInstance().getBold (13.0f));
    satTitle.setColour (juce::Label::textColourId, accentPrimary);
    satTitle.setJustificationType (juce::Justification::centredLeft);
    satSection.addAndMakeVisible (satTitle);

    satDriveSlider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    satDriveSlider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 50, 16);
    satDriveSlider.setRange (0.0, 48.0, 0.1);
    satDriveSlider.setValue (0.0);
    satDriveSlider.setTextValueSuffix (" dB");
    satSection.addAndMakeVisible (satDriveSlider);

    satMixSlider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    satMixSlider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 50, 16);
    satMixSlider.setRange (0.0, 100.0, 0.1);
    satMixSlider.setValue (0.0);
    satMixSlider.setTextValueSuffix (" %");
    satSection.addAndMakeVisible (satMixSlider);

    satTypeCombo.addItemList (juce::StringArray {"Soft Clip", "Tanh", "Tube", "Tape", "Fold"}, 1);
    satTypeCombo.setSelectedItemIndex (0);
    satSection.addAndMakeVisible (satTypeCombo);

    satBypassButton.setButtonText ("BYPASS");
    satBypassButton.setClickingTogglesState (true);
    satSection.addAndMakeVisible (satBypassButton);

    // ============================================================
    // MASTER LIMITER SECTION
    // ============================================================
    addAndMakeVisible (limSection);

    limTitle.setText ("MASTER LIMITER", juce::dontSendNotification);
    limTitle.setFont (FontManager::getInstance().getBold (13.0f));
    limTitle.setColour (juce::Label::textColourId, accentPrimary);
    limTitle.setJustificationType (juce::Justification::centredLeft);
    limSection.addAndMakeVisible (limTitle);

    limThreshSlider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    limThreshSlider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 50, 16);
    limThreshSlider.setRange (-24.0, 0.0, 0.1);
    limThreshSlider.setValue (-1.0);
    limThreshSlider.setTextValueSuffix (" dB");
    limSection.addAndMakeVisible (limThreshSlider);

    limReleaseSlider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    limReleaseSlider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 50, 16);
    limReleaseSlider.setRange (1.0, 500.0, 0.1);
    limReleaseSlider.setValue (50.0);
    limReleaseSlider.setTextValueSuffix (" ms");
    limSection.addAndMakeVisible (limReleaseSlider);

    limBypassButton.setButtonText ("BYPASS");
    limBypassButton.setClickingTogglesState (true);
    limSection.addAndMakeVisible (limBypassButton);

    // ============================================================
    // OUTPUT METERS
    // ============================================================
    addAndMakeVisible (outputMeterL);
    addAndMakeVisible (outputMeterR);
    addAndMakeVisible (outputMeterLabel);

    outputMeterLabel.setText ("OUTPUT", juce::dontSendNotification);
    outputMeterLabel.setFont (FontManager::getInstance().getSmall());
    outputMeterLabel.setColour (juce::Label::textColourId, textSecondary);
    outputMeterLabel.setJustificationType (juce::Justification::centred);

    // ============================================================
    // EXPORT SECTION
    // ============================================================
    addAndMakeVisible (exportSection);

    exportWavButton.setButtonText ("EXPORT WAV");
    exportWavButton.onClick = [this] { /* TODO */ };
    exportSection.addAndMakeVisible (exportWavButton);

    exportMidiButton.setButtonText ("EXPORT MIDI");
    exportMidiButton.onClick = [this] { /* TODO */ };
    exportSection.addAndMakeVisible (exportMidiButton);

    exportFormatCombo.addItemList (juce::StringArray {"WAV 24-bit", "WAV 16-bit"}, 1);
    exportFormatCombo.setSelectedItemIndex (0);
    exportSection.addAndMakeVisible (exportFormatCombo);

    exportSampleRateCombo.addItemList (juce::StringArray {"44.1 kHz", "48 kHz"}, 1);
    exportSampleRateCombo.setSelectedItemIndex (0);
    exportSection.addAndMakeVisible (exportSampleRateCombo);

    exportBitDepthCombo.addItemList (juce::StringArray {"24-bit", "16-bit"}, 1);
    exportBitDepthCombo.setSelectedItemIndex (0);
    exportSection.addAndMakeVisible (exportBitDepthCombo);
}

MasterTab::~MasterTab()
{
    stopTimer();
}

void MasterTab::paint (juce::Graphics& g)
{
    g.fillAll (backgroundPrimary);

    g.setColour (textSecondary);
    g.setFont (FontManager::getInstance().getSmall());
    g.drawText ("MASTER & EXPORT", getLocalBounds().reduced (16, 8).removeFromTop (24),
                juce::Justification::centredLeft);
}

void MasterTab::resized()
{
    auto bounds = getLocalBounds().reduced (16, 8);

    // Título ya pintado en paint(), aquí solo layout de secciones

    // Compressor section (izquierda, ancho ~450)
    auto compArea = bounds.removeFromLeft (460).reduced (0, 24, 0, 8);
    compSection.setBounds (compArea);

    auto ca = compArea.reduced (12, 12).withTrimmedTop (30);
    compTitle.setBounds (compArea.removeFromTop (30).reduced (12, 0));

    // 6 knobs en 2 filas de 3
    int knobW = (ca.getWidth() - 20) / 3;
    int knobH = 100;
    auto row1 = ca.removeFromTop (knobH + 10);
    compThreshSlider.setBounds (row1.removeFromLeft (knobW).reduced (4, 4));
    compRatioSlider.setBounds (row1.removeFromLeft (knobW).reduced (4, 4));
    compAttackSlider.setBounds (row1.removeFromLeft (knobW).reduced (4, 4));

    auto row2 = ca.removeFromTop (knobH + 10);
    compReleaseSlider.setBounds (row2.removeFromLeft (knobW).reduced (4, 4));
    compKneeSlider.setBounds (row2.removeFromLeft (knobW).reduced (4, 4));
    compMakeupSlider.setBounds (row2.removeFromLeft (knobW).reduced (4, 4));

    // Bypass + GR meter + Curve
    auto bottomComp = ca;
    compBypassButton.setBounds (bottomComp.removeFromTop (30).withTrimmedLeft (10).withTrimmedRight (10));
    bottomComp.removeFromTop (8);
    compMeterGR.setBounds (bottomComp.removeFromTop (80).withTrimmedLeft (10).withTrimmedRight (10));
    compCurveDisplay.setBounds (bottomComp.withTrimmedLeft (10).withTrimmedRight (10));

    // EQ Section (centro, ancho ~460)
    auto eqArea = bounds.removeFromLeft (460).reduced (0, 24, 0, 8);
    eqSection.setBounds (eqArea);

    auto ea = eqArea.reduced (12, 12).withTrimmedTop (30);
    eqTitle.setBounds (eqArea.removeFromTop (30).reduced (12, 0));

    // 4 bandas en fila
    int bandW = (ea.getWidth() - 30) / 4;
    for (int i = 0; i < 4; ++i)
    {
        auto bandArea = ea.removeFromLeft (bandW + (i < 3 ? 10 : 0));
        auto& band = eqBands[i];

        band.typeCombo.setBounds (bandArea.removeFromTop (24).reduced (2, 2));
        bandArea.removeFromTop (4);
        band.freqSlider.setBounds (bandArea.removeFromTop (80).reduced (2, 2));
        band.freqLabel.setBounds (bandArea.removeFromTop (16));
        bandArea.removeFromTop (4);
        band.gainSlider.setBounds (bandArea.removeFromTop (80).reduced (2, 2));
        band.gainLabel.setBounds (bandArea.removeFromTop (16));
        bandArea.removeFromTop (4);
        band.qSlider.setBounds (bandArea.removeFromTop (80).reduced (2, 2));
        band.qLabel.setBounds (bandArea.removeFromTop (16));
        bandArea.removeFromTop (4);
        band.bypassButton.setBounds (bandArea.removeFromTop (24).reduced (2, 2));
    }

    // Right side: Saturation + Limiter + Meters + Export
    auto rightArea = bounds.reduced (0, 24, 0, 8);

    // Saturation
    auto satArea = rightArea.removeFromTop (220).reduced (0, 0, 0, 8);
    satSection.setBounds (satArea);

    auto sa = satArea.reduced (12, 12).withTrimmedTop (30);
    satTitle.setBounds (satArea.removeFromTop (30).reduced (12, 0));

    int satKnobW = (sa.getWidth() - 20) / 2;
    satDriveSlider.setBounds (sa.removeFromLeft (satKnobW).removeFromTop (100).reduced (4, 4));
    satMixSlider.setBounds (sa.removeFromLeft (satKnobW).removeFromTop (100).reduced (4, 4));
    satTypeCombo.setBounds (sa.removeFromTop (28).reduced (2, 2));
    satBypassButton.setBounds (sa.removeFromTop (30).reduced (2, 2));

    // Limiter
    auto limArea = rightArea.removeFromTop (180).reduced (0, 8, 0, 8);
    limSection.setBounds (limArea);

    auto la = limArea.reduced (12, 12).withTrimmedTop (30);
    limTitle.setBounds (limArea.removeFromTop (30).reduced (12, 0));

    limThreshSlider.setBounds (la.removeFromLeft (la.getWidth() / 2).removeFromTop (100).reduced (4, 4));
    limReleaseSlider.setBounds (la.removeFromTop (100).reduced (4, 4));
    limBypassButton.setBounds (la.removeFromTop (30).reduced (2, 2));

    // Output Meters
    auto meterArea = rightArea.removeFromTop (160).reduced (0, 8, 0, 8);
    int meterW = 30;
    outputMeterL.setBounds (meterArea.removeFromLeft (meterW).reduced (4, 4));
    outputMeterR.setBounds (meterArea.removeFromLeft (meterW).reduced (4, 4));
    outputMeterLabel.setBounds (meterArea.removeFromTop (20));

    // Export Section (resto)
    exportSection.setBounds (rightArea.reduced (0, 8, 0, 0));

    auto ex = exportSection.getLocalBounds().reduced (12, 12);
    exportWavButton.setBounds (ex.removeFromTop (40).reduced (2, 2));
    exportMidiButton.setBounds (ex.removeFromTop (40).reduced (2, 2));
    ex.removeFromTop (8);
    exportFormatCombo.setBounds (ex.removeFromTop (30).reduced (2, 2));
    exportSampleRateCombo.setBounds (ex.removeFromTop (30).reduced (2, 2));
    exportBitDepthCombo.setBounds (ex.removeFromTop (30).reduced (2, 2));
}

void MasterTab::timerCallback()
{
    updateMeters();
}

void MasterTab::updateMeters()
{
    // TODO: Leer niveles del master processor
    compMeterGR.repaint();
    compCurveDisplay.repaint();
    outputMeterL.repaint();
    outputMeterR.repaint();
}

} // namespace Mhat