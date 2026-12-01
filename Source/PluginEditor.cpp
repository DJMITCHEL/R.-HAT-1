#include "PluginEditor.h"
#include "UI/Tabs/SamplesTab.h"
#include "UI/Tabs/MidiTab.h"
#include "UI/Tabs/PitchTab.h"
#include "UI/Tabs/MixerTab.h"
#include "UI/Tabs/MasterTab.h"

using namespace MhatColors;

// ============================================================
// CONSTRUCTOR / DESTRUCTOR
// ============================================================
MhatAudioProcessorEditor::MhatAudioProcessorEditor (MhatAudioProcessor& p)
    : AudioProcessorEditor (&p),
      processorRef (p),
      lookAndFeel ()
{
    // Inicializar fuentes
    FontManager::getInstance().initialize();

    // Aplicar LookAndFeel global
    setLookAndFeel (&lookAndFeel);

    // Tamaño ventana inicial
    setSize (1280, 820);
    setResizable (true, true);
    setResizeLimits (1100, 700, 1920, 1200);

    // Crear componentes
    createHeader();
    createTabs();
    createFooter();

    // Timer para medidores (60fps = ~16.67ms)
    startTimerHz (60);

    // Conectar preset combo
    setupPresetComboBox();
    updatePresetComboBox();
}

MhatAudioProcessorEditor::~MhatAudioProcessorEditor()
{
    stopTimer();
    setLookAndFeel (nullptr);
}

// ============================================================
// PAINT
// ============================================================
void MhatAudioProcessorEditor::paint (juce::Graphics& g)
{
    // Fondo principal
    g.fillAll (backgroundPrimary);

    // Línea separadora header/body
    g.setColour (separator);
    g.drawLine (0, 70, getWidth(), 70, 1.0f);

    // Línea separadora body/footer
    g.drawLine (0, getHeight() - 30, getWidth(), getHeight() - 30, 1.0f);
}

// ============================================================
// RESIZED
// ============================================================
void MhatAudioProcessorEditor::resized()
{
    auto bounds = getLocalBounds();

    // Header (70px alto)
    if (headerComponent)
        headerComponent->setBounds (bounds.removeFromTop (70));

    // Footer (30px alto)
    if (footerComponent)
        footerComponent->setBounds (bounds.removeFromBottom (30));

    // Tabs toman el resto
    if (tabbedComponent)
        tabbedComponent->setBounds (bounds);
}

// ============================================================
// TIMER - Actualizar medidores UI
// ============================================================
void MhatAudioProcessorEditor::timerCallback()
{
    // Actualizar medidores en todas las pestañas
    if (samplesTab) samplesTab->updateMeters();
    if (midiTab)    midiTab->updateMeters();
    if (pitchTab)   pitchTab->updateMeters();
    if (mixerTab)   mixerTab->updateMeters();
    if (masterTab)  masterTab->updateMeters();

    // Actualizar CPU y host sync en footer
    updateHostSyncDisplay();

    // CPU
    double cpu = processorRef.getCpuUsage();
    cpuLabel.setText ("CPU: " + juce::String (cpu, 1) + "%", juce::dontSendNotification);

    // Sample rate
    sampleRateLabel.setText ("SR: " + juce::String (processorRef.getSampleRate(), 0) + " Hz", juce::dontSendNotification);
}

// ============================================================
// CREAR HEADER
// ============================================================
void MhatAudioProcessorEditor::createHeader()
{
    headerComponent = std::make_unique<juce::Component>();
    addAndMakeVisible (headerComponent.get());

    auto& h = *headerComponent;
    h.setBounds (0, 0, getWidth(), 70);

    // Logo M-HAT
    logoLabel.setText ("M-HAT", juce::dontSendNotification);
    logoLabel.setFont (FontManager::getInstance().getTitle());
    logoLabel.setColour (juce::Label::textColourId, accentPrimary);
    logoLabel.setJustificationType (juce::Justification::centredLeft);
    h.addAndMakeVisible (logoLabel);

    // Subtítulo
    versionLabel.setText ("DJ MICHEL Hi-Hat Studio  v1.0.0", juce::dontSendNotification);
    versionLabel.setFont (FontManager::getInstance().getSmall());
    versionLabel.setColour (juce::Label::textColourId, textSecondary);
    versionLabel.setJustificationType (juce::Justification::centredLeft);
    h.addAndMakeVisible (versionLabel);

    // Preset browser combo
    h.addAndMakeVisible (presetComboBox);
    presetComboBox.setEditableText (false);
    presetComboBox.setJustificationType (juce::Justification::centredLeft);
    presetComboBox.onChange = [this] { onPresetChanged(); };

    // Botones preset
    savePresetButton.setButtonText ("Save");
    savePresetButton.onClick = [this] { onSavePreset(); };
    h.addAndMakeVisible (savePresetButton);

    deletePresetButton.setButtonText ("Delete");
    deletePresetButton.onClick = [this] { onDeletePreset(); };
    h.addAndMakeVisible (deletePresetButton);

    // Master volume (derecha)
    masterVolumeSlider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    masterVolumeSlider.setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);
    masterVolumeSlider.setRange (-60.0, 6.0, 0.1);
    masterVolumeSlider.setValue (0.0);
    h.addAndMakeVisible (masterVolumeSlider);

    masterVolumeAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        processorRef.getAPVTS(), ParameterIDs::masterVolume, masterVolumeSlider);

    masterVolumeLabel.setText ("MASTER", juce::dontSendNotification);
    masterVolumeLabel.setFont (FontManager::getInstance().getSmall());
    masterVolumeLabel.setColour (juce::Label::textColourId, textSecondary);
    masterVolumeLabel.setJustificationType (juce::Justification::centred);
    h.addAndMakeVisible (masterVolumeLabel);

    // Layout header (manual en resized de headerComponent)
    // Se hará en un lambda o subclass, por simplicidad aquí:
    h.resized = [this, &h]() {
        auto b = h.getLocalBounds().reduced (16, 8);

        // Logo area (izquierda)
        auto logoArea = b.removeFromLeft (200);
        logoLabel.setBounds (logoArea.removeFromTop (28));
        versionLabel.setBounds (logoArea.removeFromTop (18));

        // Preset browser (centro)
        auto presetArea = b.removeFromLeft (350);
        presetComboBox.setBounds (presetArea.removeFromTop (30).reduced (0, 4));
        auto btnRow = presetArea.removeFromTop (28);
        savePresetButton.setBounds (btnRow.removeFromLeft (btnRow.getWidth() / 2).reduced (2, 0));
        deletePresetButton.setBounds (btnRow.reduced (2, 0));

        // Master volume (derecha)
        auto masterArea = b.removeFromRight (100);
        masterVolumeSlider.setBounds (masterArea.withTrimmedTop (10).withHeight (50));
        masterVolumeLabel.setBounds (masterArea.removeFromBottom (18));
    };
    h.resized();
}

// ============================================================
// CREAR TABS
// ============================================================
void MhatAudioProcessorEditor::createTabs()
{
    tabbedComponent = std::make_unique<juce::TabbedComponent> (juce::TabbedButtonBar::TabsAtTop);
    addAndMakeVisible (tabbedComponent.get());

    // Instanciar pestañas
    samplesTab = std::make_unique<SamplesTab> (processorRef);
    midiTab    = std::make_unique<MidiTab> (processorRef);
    pitchTab   = std::make_unique<PitchTab> (processorRef);
    mixerTab   = std::make_unique<MixerTab> (processorRef);
    masterTab  = std::make_unique<MasterTab> (processorRef);

    // Añadir al tabbed component
    tabbedComponent->addTab ("SAMPLES", accentPrimary, samplesTab.get(), true);
    tabbedComponent->addTab ("MIDI",    accentPrimary, midiTab.get(),    true);
    tabbedComponent->addTab ("PITCH",   accentPrimary, pitchTab.get(),   true);
    tabbedComponent->addTab ("MIXER",   accentPrimary, mixerTab.get(),   true);
    tabbedComponent->addTab ("MASTER",  accentPrimary, masterTab.get(),  true);

    // Estilo tabs
    tabbedComponent->getTabbedButtonBar().setTabBarDepth (40);
    tabbedComponent->getTabbedButtonBar().setOutline (0);
    tabbedComponent->setOutline (0);
}

// ============================================================
// CREAR FOOTER
// ============================================================
void MhatAudioProcessorEditor::createFooter()
{
    footerComponent = std::make_unique<juce::Component>();
    addAndMakeVisible (footerComponent.get());

    auto& f = *footerComponent;
    f.setBounds (0, getHeight() - 30, getWidth(), 30);

    cpuLabel.setText ("CPU: 0.0%", juce::dontSendNotification);
    cpuLabel.setFont (FontManager::getInstance().getSmall());
    cpuLabel.setColour (juce::Label::textColourId, textSecondary);
    cpuLabel.setJustificationType (juce::Justification::centredLeft);
    f.addAndMakeVisible (cpuLabel);

    hostSyncLabel.setText ("Host: -- BPM | 4/4 | Stopped", juce::dontSendNotification);
    hostSyncLabel.setFont (FontManager::getInstance().getSmall());
    hostSyncLabel.setColour (juce::Label::textColourId, textSecondary);
    hostSyncLabel.setJustificationType (juce::Justification::centred);
    f.addAndMakeVisible (hostSyncLabel);

    sampleRateLabel.setText ("SR: 44100 Hz", juce::dontSendNotification);
    sampleRateLabel.setFont (FontManager::getInstance().getSmall());
    sampleRateLabel.setColour (juce::Label::textColourId, textSecondary);
    sampleRateLabel.setJustificationType (juce::Justification::centredRight);
    f.addAndMakeVisible (sampleRateLabel);

    f.resized = [this, &f]() {
        auto b = f.getLocalBounds().reduced (16, 2);
        cpuLabel.setBounds (b.removeFromLeft (120));
        sampleRateLabel.setBounds (b.removeFromRight (120));
        hostSyncLabel.setBounds (b);
    };
    f.resized();
}

// ============================================================
// PRESET COMBO BOX
// ============================================================
void MhatAudioProcessorEditor::setupPresetComboBox()
{
    // Se llena en updatePresetComboBox
}

void MhatAudioProcessorEditor::updatePresetComboBox()
{
    presetComboBox.clear (juce::dontSendNotification);

    // Factory presets
    presetComboBox.addSectionHeading ("Factory Presets");
    for (int i = 0; i < processorRef.getNumPrograms(); ++i)
    {
        presetComboBox.addItem (processorRef.getProgramName (i), i + 1);
    }

    // User presets (si hay)
    // TODO: Cargar desde presetManager

    // Seleccionar actual
    presetComboBox.setSelectedItemIndex (processorRef.getCurrentProgram(), juce::dontSendNotification);
}

void MhatAudioProcessorEditor::onPresetChanged()
{
    int idx = presetComboBox.getSelectedItemIndex();
    if (idx >= 0 && idx < processorRef.getNumPrograms())
    {
        processorRef.setCurrentProgram (idx);
    }
}

void MhatAudioProcessorEditor::onSavePreset()
{
    // TODO: Abrir dialog para nombre, autor, categoría
    // processorRef.getPresetManager()->saveUserPreset(...);
    // updatePresetComboBox();
}

void MhatAudioProcessorEditor::onDeletePreset()
{
    int idx = presetComboBox.getSelectedItemIndex();
    if (idx >= 0)
    {
        // Solo permitir borrar user presets (índice >= 6)
        if (idx >= 6)
        {
            // TODO: processorRef.getPresetManager()->deleteUserPreset(idx);
            updatePresetComboBox();
        }
    }
}

// ============================================================
// HOST SYNC DISPLAY
// ============================================================
void MhatAudioProcessorEditor::updateHostSyncDisplay()
{
    auto& proc = processorRef;
    auto& hi = proc.getHostInfo(); // Necesitamos exponer hostInfo o hacer getter

    juce::String text = "Host: ";
    text << juce::String (hi.bpm, 1) << " BPM | "
         << hi.timeSigNumerator << "/" << hi.timeSigDenominator << " | "
         << (hi.isPlaying ? "Playing" : "Stopped");

    if (hi.isRecording)
        text << " ● REC";

    hostSyncLabel.setText (text, juce::dontSendNotification);
}