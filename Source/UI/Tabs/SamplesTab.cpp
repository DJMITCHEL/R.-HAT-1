#include "SamplesTab.h"
#include "UI/LookAndFeel/MhatColors.h"

using namespace MhatColors;

namespace Mhat
{

// ============================================================
// SAMPLE SLOT IMPLEMENTATION
// ============================================================
class SampleSlotComponent : public juce::Component,
                            public juce::Button::Listener,
                            public juce::Slider::Listener
{
public:
    SampleSlotComponent (SamplesTab& parent, int index)
        : parentTab (parent), slotIndex (index)
    {
        // Container
        addAndMakeVisible (container);
        container.setBounds (getLocalBounds());

        // Name label
        nameLabel.setText ("Empty", juce::dontSendNotification);
        nameLabel.setFont (FontManager::getInstance().getBold (12.0f));
        nameLabel.setColour (juce::Label::textColourId, textPrimary);
        nameLabel.setJustificationType (juce::Justification::centred);
        container.addAndMakeVisible (nameLabel);

        // Duration label
        durationLabel.setText ("--:--", juce::dontSendNotification);
        durationLabel.setFont (FontManager::getInstance().getSmall());
        durationLabel.setColour (juce::Label::textColourId, textSecondary);
        durationLabel.setJustificationType (juce::Justification::centred);
        container.addAndMakeVisible (durationLabel);

        // Play button
        playButton.setButtonText ("▶");
        playButton.addListener (this);
        playButton.setConnectedEdges (juce::Button::ConnectedOnLeft | juce::Button::ConnectedOnRight);
        container.addAndMakeVisible (playButton);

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

        // Volume slider
        volumeSlider.setSliderStyle (juce::Slider::LinearVertical);
        volumeSlider.setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);
        volumeSlider.setRange (-60.0, 6.0, 0.1);
        volumeSlider.setValue (0.0);
        volumeSlider.addListener (this);
        container.addAndMakeVisible (volumeSlider);

        // Pan slider
        panSlider.setSliderStyle (juce::Slider::LinearVertical);
        panSlider.setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);
        panSlider.setRange (-100.0, 100.0, 0.1);
        panSlider.setValue (0.0);
        panSlider.addListener (this);
        container.addAndMakeVisible (panSlider);

        // Pitch slider
        pitchSlider.setSliderStyle (juce::Slider::LinearVertical);
        pitchSlider.setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);
        pitchSlider.setRange (-24.0, 24.0, 1.0);
        pitchSlider.setValue (0.0);
        pitchSlider.addListener (this);
        container.addAndMakeVisible (pitchSlider);

        // Fine tune slider
        fineTuneSlider.setSliderStyle (juce::Slider::LinearVertical);
        fineTuneSlider.setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);
        fineTuneSlider.setRange (-100.0, 100.0, 0.1);
        fineTuneSlider.setValue (0.0);
        fineTuneSlider.addListener (this);
        container.addAndMakeVisible (fineTuneSlider);

        // Waveform display area
        waveformDisplay.setBounds (0, 0, 1, 1); // placeholder
        container.addAndMakeVisible (waveformDisplay);

        // Resized
        resized();
    }

    void paint (juce::Graphics& g) override
    {
        // Background
        g.setColour (backgroundSecondary);
        g.fillRoundedRectangle (getLocalBounds().toFloat().reduced (2, 2), 6.0f);

        // Border si seleccionado
        if (parentTab.getSelectedSlotIndex() == slotIndex)
        {
            g.setColour (accentPrimary);
            g.drawRoundedRectangle (getLocalBounds().toFloat().reduced (2.5f, 2.5f), 6.0f, 2.0f);
        }
        else
        {
            g.setColour (borderPrimary);
            g.drawRoundedRectangle (getLocalBounds().toFloat().reduced (2.5f, 2.5f), 6.0f, 1.0f);
        }
    }

    void resized() override
    {
        auto b = getLocalBounds().reduced (4, 4);

        // Waveform area (arriba, 60% altura)
        auto waveArea = b.removeFromTop (proportionOfHeight (0.55f));
        waveformDisplay.setBounds (waveArea);

        // Name + duration
        auto infoArea = b.removeFromTop (40);
        nameLabel.setBounds (infoArea.removeFromTop (20));
        durationLabel.setBounds (infoArea);

        // Controls row
        auto ctrlArea = b.removeFromTop (28);
        auto btnW = 28;
        playButton.setBounds (ctrlArea.removeFromLeft (btnW));
        muteButton.setBounds (ctrlArea.removeFromLeft (btnW).reduced (2, 0));
        soloButton.setBounds (ctrlArea.removeFromLeft (btnW).reduced (2, 0));

        // Sliders (abajo)
        auto sliderArea = b;
        int sliderW = sliderArea.getWidth() / 4;
        volumeSlider.setBounds (sliderArea.removeFromLeft (sliderW).reduced (2, 4));
        panSlider.setBounds (sliderArea.removeFromLeft (sliderW).reduced (2, 4));
        pitchSlider.setBounds (sliderArea.removeFromLeft (sliderW).reduced (2, 4));
        fineTuneSlider.setBounds (sliderArea.reduced (2, 4));
    }

    void buttonClicked (juce::Button* btn) override
    {
        if (btn == &playButton)
        {
            parentTab.playPreview (slotIndex);
        }
        else if (btn == &muteButton)
        {
            // TODO: Conectar a APVTS
        }
        else if (btn == &soloButton)
        {
            // TODO: Conectar a APVTS
        }
    }

    void sliderValueChanged (juce::Slider* slider) override
    {
        // TODO: Conectar a APVTS parámetros del sample
    }

    void updateFromProcessor (const juce::String& name, double durationSecs, bool hasSample)
    {
        nameLabel.setText (name.isEmpty() ? "Empty" : name, juce::dontSendNotification);
        if (durationSecs > 0)
        {
            int mins = (int) durationSecs / 60;
            int secs = (int) durationSecs % 60;
            durationLabel.setText (juce::String::formatted ("%d:%02d", mins, secs), juce::dontSendNotification);
        }
        else
        {
            durationLabel.setText ("--:--", juce::dontSendNotification);
        }

        playButton.setEnabled (hasSample);
        waveformDisplay.repaint();
    }

    int getSlotIndex() const { return slotIndex; }

private:
    SamplesTab& parentTab;
    int slotIndex;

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
    juce::Component waveformDisplay;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (SampleSlotComponent)
};

// ============================================================
// SAMPLES TAB
// ============================================================
SamplesTab::SamplesTab (MhatAudioProcessor& p)
    : processorRef (p)
{
    // Toolbar
    addAndMakeVisible (addSampleButton);
    addSampleButton.setButtonText ("+ Add Sample");
    addSampleButton.onClick = [this] { /* TODO: File chooser */ };

    addAndMakeVisible (clearAllButton);
    clearAllButton.setButtonText ("Clear All");
    clearAllButton.onClick = [this] { /* TODO */ };

    addAndMakeVisible (saveBankButton);
    saveBankButton.setButtonText ("Save Bank");
    saveBankButton.onClick = [this] { /* TODO */ };

    addAndMakeVisible (loadBankButton);
    loadBankButton.setButtonText ("Load Bank");
    loadBankButton.onClick = [this] { /* TODO */ };

    addAndMakeVisible (bankComboBox);
    bankComboBox.addItem ("Default Bank", 1);
    bankComboBox.setSelectedItemIndex (0, juce::dontSendNotification);

    // Crear 10 sample slots
    for (int i = 0; i < 10; ++i)
    {
        auto* slot = new SampleSlotComponent (*this, i);
        sampleSlots.add (slot);
        addAndMakeVisible (slot);
    }

    // Detail panel (abajo)
    addAndMakeVisible (detailPanel);
    detailPanel.setBounds (0, 0, 1, 1);

    detailNameLabel.setFont (FontManager::getInstance().getBold (14.0f));
    detailNameLabel.setColour (juce::Label::textColourId, textPrimary);
    detailPanel.addAndMakeVisible (detailNameLabel);

    detailPathLabel.setFont (FontManager::getInstance().getSmall());
    detailPathLabel.setColour (juce::Label::textColourId, textSecondary);
    detailPanel.addAndMakeVisible (detailPathLabel);

    detailDurationLabel.setFont (FontManager::getInstance().getSmall());
    detailDurationLabel.setColour (juce::Label::textColourId, textSecondary);
    detailPanel.addAndMakeVisible (detailDurationLabel);

    detailChannelsLabel.setFont (FontManager::getInstance().getSmall());
    detailChannelsLabel.setColour (juce::Label::textColourId, textSecondary);
    detailPanel.addAndMakeVisible (detailChannelsLabel);

    detailSampleRateLabel.setFont (FontManager::getInstance().getSmall());
    detailSampleRateLabel.setColour (juce::Label::textColourId, textSecondary);
    detailPanel.addAndMakeVisible (detailSampleRateLabel);

    // Waveform grande
    detailWaveform.setBounds (0, 0, 1, 1);
    detailPanel.addAndMakeVisible (detailWaveform);

    // Timer para medidores (se usa el timer del editor principal)
    // startTimerHz (30); // No necesario si el editor llama updateMeters()
}

SamplesTab::~SamplesTab()
{
    stopTimer();
}

void SamplesTab::paint (juce::Graphics& g)
{
    g.fillAll (backgroundPrimary);

    // Título sección
    g.setColour (textSecondary);
    g.setFont (FontManager::getInstance().getSmall());
    g.drawText ("SAMPLE LIBRARY", getLocalBounds().reduced (16, 8).removeFromTop (24),
                juce::Justification::centredLeft);
}

void SamplesTab::resized()
{
    auto bounds = getLocalBounds();

    // Toolbar (40px)
    auto toolbar = bounds.removeFromTop (44).reduced (16, 4);
    int btnW = 110;
    addSampleButton.setBounds (toolbar.removeFromLeft (btnW));
    toolbar.removeFromLeft (8);
    clearAllButton.setBounds (toolbar.removeFromLeft (btnW));
    toolbar.removeFromLeft (8);
    saveBankButton.setBounds (toolbar.removeFromLeft (btnW));
    toolbar.removeFromLeft (8);
    loadBankButton.setBounds (toolbar.removeFromLeft (btnW));
    toolbar.removeFromLeft (16);
    bankComboBox.setBounds (toolbar.removeFromLeft (200));

    // Grid 2x5 de sample slots
    const int slotW = 230;
    const int slotH = 260;
    const int gap = 12;
    const int cols = 5;
    const int rows = 2;

    auto gridArea = bounds.removeFromTop (rows * (slotH + gap) - gap + 20).reduced (16, 8);

    for (int i = 0; i < sampleSlots.size(); ++i)
    {
        int col = i % cols;
        int row = i / cols;
        int x = gridArea.getX() + col * (slotW + gap);
        int y = gridArea.getY() + row * (slotH + gap);
        sampleSlots[i]->setBounds (x, y, slotW, slotH);
    }

    // Detail panel (resto)
    auto detailArea = bounds.reduced (16, 8);
    detailPanel.setBounds (detailArea);

    // Layout detail panel
    auto d = detailArea.reduced (16, 12);
    detailNameLabel.setBounds (d.removeFromTop (28));
    auto infoRow = d.removeFromTop (20);
    detailPathLabel.setBounds (infoRow.removeFromLeft (infoRow.getWidth() * 0.5f));
    detailDurationLabel.setBounds (infoRow.removeFromLeft (infoRow.getWidth() * 0.3f));
    detailChannelsLabel.setBounds (infoRow.removeFromLeft (infoRow.getWidth() * 0.1f));
    detailSampleRateLabel.setBounds (infoRow);
    detailWaveform.setBounds (d);
}

bool SamplesTab::isInterestedInFileDrag (const juce::StringArray& files)
{
    for (auto& f : files)
    {
        juce::File file (f);
        if (file.hasFileExtension (".wav") || file.hasFileExtension (".wave"))
            return true;
    }
    return false;
}

void SamplesTab::filesDropped (const juce::StringArray& files, int x, int y)
{
    // Encontrar slot bajo el cursor
    for (int i = 0; i < sampleSlots.size(); ++i)
    {
        if (sampleSlots[i]->getBounds().contains (x, y))
        {
            for (auto& f : files)
            {
                juce::File file (f);
                if (file.hasFileExtension (".wav") || file.hasFileExtension (".wave"))
                {
                    loadSampleIntoSlot (i, file);
                    break; // Uno a la vez
                }
            }
            break;
        }
    }
}

void SamplesTab::timerCallback()
{
    updateMeters();
}

void SamplesTab::updateMeters()
{
    // TODO: Leer niveles del processor y actualizar UI
    // Por ahora solo repaint para animaciones
    for (auto* slot : sampleSlots)
        slot->repaint();
}

void SamplesTab::createSampleSlot (int index)
{
    // Ya se crean en constructor
}

void SamplesTab::updateSlotUI (int index)
{
    if (index >= 0 && index < sampleSlots.size())
    {
        // TODO: Leer estado del processor
        // sampleSlots[index]->updateFromProcessor (name, duration, hasSample);
    }
}

void SamplesTab::selectSlot (int index)
{
    if (index >= 0 && index < sampleSlots.size())
    {
        selectedSlotIndex = index;
        repaint(); // Para borde de selección

        // Actualizar detail panel
        // TODO: Leer info completa del sample
    }
}

void SamplesTab::loadSampleIntoSlot (int slotIndex, const juce::File& file)
{
    // TODO: Cargar sample via SampleManager
    // processorRef.getSampleManager()->loadSample (slotIndex, file);

    // Actualizar UI temporal
    if (slotIndex >= 0 && slotIndex < sampleSlots.size())
    {
        sampleSlots[slotIndex]->updateFromProcessor (file.getFileNameWithoutExtension(), 2.5, true);
    }
}

void SamplesTab::playPreview (int slotIndex)
{
    // TODO: Trigger preview via processor
    DBG ("Preview sample slot " + juce::String (slotIndex));
}

int SamplesTab::getSelectedSlotIndex() const
{
    return selectedSlotIndex;
}

} // namespace Mhat