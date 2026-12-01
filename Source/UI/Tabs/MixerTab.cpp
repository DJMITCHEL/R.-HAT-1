#include "MixerTab.h"
#include "UI/LookAndFeel/MhatColors.h"

using namespace MhatColors;

namespace Mhat
{

// ============================================================
// CHANNEL STRIP COMPONENT
// ============================================================
class ChannelStripComponent : public juce::Component,
                              public juce::Button::Listener,
                              public juce::Slider::Listener
{
public:
    ChannelStripComponent (MixerTab& parent, int index)
        : parentTab (parent), channelIndex (index)
    {
        // Container
        addAndMakeVisible (container);
        container.setBounds (getLocalBounds());

        // Name label
        nameLabel.setText ("CH " + juce::String (index + 1), juce::dontSendNotification);
        nameLabel.setFont (FontManager::getInstance().getBold (11.0f));
        nameLabel.setColour (juce::Label::textColourId, textPrimary);
        nameLabel.setJustificationType (juce::Justification::centred);
        container.addAndMakeVisible (nameLabel);

        // Volume fader (vertical)
        volumeSlider.setSliderStyle (juce::Slider::LinearVertical);
        volumeSlider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 40, 16);
        volumeSlider.setRange (-60.0, 6.0, 0.1);
        volumeSlider.setValue (0.0);
        volumeSlider.addListener (this);
        volumeSlider.setTextValueSuffix (" dB");
        container.addAndMakeVisible (volumeSlider);

        // Pan knob
        panSlider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
        panSlider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 40, 16);
        panSlider.setRange (-100.0, 100.0, 0.1);
        panSlider.setValue (0.0);
        panSlider.addListener (this);
        container.addAndMakeVisible (panSlider);

        // Pitch knob
        pitchSlider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
        pitchSlider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 40, 16);
        pitchSlider.setRange (-24.0, 24.0, 1.0);
        pitchSlider.setValue (0.0);
        pitchSlider.addListener (this);
        pitchSlider.setTextValueSuffix (" st");
        container.addAndMakeVisible (pitchSlider);

        // Mute button
        muteButton.setButtonText ("M");
        muteButton.setClickingTogglesState (true);
        muteButton.addListener (this);
        container.addAndMakeVisible (muteButton);

        // Solo button
        soloButton.setButtonText ("S");
        soloButton.setClickingTogglesState (true);
        soloButton.addListener (this);
        container.addAndMakeVisible (soloButton);

        // Meter display
        container.addAndMakeVisible (meterDisplay);

        // FX button
        fxButton.setButtonText ("FX");
        fxButton.addListener (this);
        container.addAndMakeVisible (fxButton);

        resized();
    }

    void paint (juce::Graphics& g) override
    {
        g.setColour (backgroundSecondary);
        g.fillRoundedRectangle (getLocalBounds().toFloat().reduced (2, 2), 6.0f);

        g.setColour (borderPrimary);
        g.drawRoundedRectangle (getLocalBounds().toFloat().reduced (2.5f, 2.5f), 6.0f, 1.0f);
    }

    void resized() override
    {
        auto b = getLocalBounds().reduced (4, 4);

        // Name
        nameLabel.setBounds (b.removeFromTop (20));

        // Meter (arriba del fader)
        meterDisplay.setBounds (b.removeFromTop (80).withTrimmedLeft (12).withTrimmedRight (12));

        // Volume fader
        volumeSlider.setBounds (b.removeFromTop (180).withTrimmedLeft (8).withTrimmedRight (8));

        // Pan / Pitch knobs
        auto knobArea = b.removeFromTop (70);
        panSlider.setBounds (knobArea.removeFromLeft (knobArea.getWidth() / 2).reduced (4, 4));
        pitchSlider.setBounds (knobArea.reduced (4, 4));

        // Mute / Solo / FX
        auto btnArea = b.removeFromTop (30);
        int btnW = btnArea.getWidth() / 3;
        muteButton.setBounds (btnArea.removeFromLeft (btnW).reduced (2, 2));
        soloButton.setBounds (btnArea.removeFromLeft (btnW).reduced (2, 2));
        fxButton.setBounds (btnArea.reduced (2, 2));
    }

    void buttonClicked (juce::Button* btn) override
    {
        if (btn == &muteButton)
        {
            // TODO: Conectar a APVTS
        }
        else if (btn == &soloButton)
        {
            // TODO: Conectar a APVTS
        }
        else if (btn == &fxButton)
        {
            // TODO: Abrir panel FX para este canal
        }
    }

    void sliderValueChanged (juce::Slider* slider) override
    {
        // TODO: Conectar a APVTS
    }

    void updateMeter (float peakLevel, float rmsLevel)
    {
        // Trigger repaint del meter display
        meterDisplay.repaint();
    }

    int getChannelIndex() const { return channelIndex; }

private:
    MixerTab& parentTab;
    int channelIndex;

    juce::Component container;
    juce::Label nameLabel;
    juce::Slider volumeSlider;
    juce::Slider panSlider;
    juce::Slider pitchSlider;
    juce::TextButton muteButton;
    juce::TextButton soloButton;
    juce::Component meterDisplay;
    juce::TextButton fxButton;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ChannelStripComponent)
};

// ============================================================
// MIXER TAB
// ============================================================
MixerTab::MixerTab (MhatAudioProcessor& p)
    : processorRef (p)
{
    // Crear 10 channel strips
    for (int i = 0; i < 10; ++i)
    {
        auto* strip = new ChannelStripComponent (*this, i);
        channelStrips.add (strip);
        addAndMakeVisible (strip);
    }

    // Master strip
    addAndMakeVisible (masterStrip);

    masterFader.setSliderStyle (juce::Slider::LinearVertical);
    masterFader.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 50, 18);
    masterFader.setRange (-60.0, 6.0, 0.1);
    masterFader.setValue (0.0);
    masterFader.setTextValueSuffix (" dB");
    masterStrip.addAndMakeVisible (masterFader);

    masterLabel.setText ("MASTER", juce::dontSendNotification);
    masterLabel.setFont (FontManager::getInstance().getBold (11.0f));
    masterLabel.setColour (juce::Label::textColourId, accentPrimary);
    masterLabel.setJustificationType (juce::Justification::centred);
    masterStrip.addAndMakeVisible (masterLabel);

    masterStrip.addAndMakeVisible (masterMeter);
}

MixerTab::~MixerTab()
{
    stopTimer();
}

void MixerTab::paint (juce::Graphics& g)
{
    g.fillAll (backgroundPrimary);

    g.setColour (textSecondary);
    g.setFont (FontManager::getInstance().getSmall());
    g.drawText ("MIXER", getLocalBounds().reduced (16, 8).removeFromTop (24),
                juce::Justification::centredLeft);
}

void MixerTab::resized()
{
    auto bounds = getLocalBounds();

    // Channel strips area (horizontal scroll si hace falta)
    const int stripW = 110;
    const int gap = 8;
    int totalW = 10 * (stripW + gap) - gap + 32;

    auto mixerArea = bounds.reduced (16, 8).removeFromTop (bounds.getHeight() - 40);

    for (int i = 0; i < channelStrips.size(); ++i)
    {
        int x = mixerArea.getX() + i * (stripW + gap);
        channelStrips[i]->setBounds (x, mixerArea.getY(), stripW, mixerArea.getHeight());
    }

    // Master strip a la derecha
    int masterW = 100;
    int masterX = mixerArea.getX() + totalW + gap;
    masterStrip.setBounds (masterX, mixerArea.getY(), masterW, mixerArea.getHeight());

    // Layout master strip
    auto ms = masterStrip.getLocalBounds().reduced (4, 4);
    masterLabel.setBounds (ms.removeFromTop (20));
    masterMeter.setBounds (ms.removeFromTop (80).withTrimmedLeft (12).withTrimmedRight (12));
    masterFader.setBounds (ms.withTrimmedLeft (8).withTrimmedRight (8));
}

void MixerTab::timerCallback()
{
    updateMeters();
}

void MixerTab::updateMeters()
{
    // TODO: Leer niveles del processor y actualizar channel strips
    for (auto* strip : channelStrips)
        strip->repaint();

    masterMeter.repaint();
}

} // namespace Mhat