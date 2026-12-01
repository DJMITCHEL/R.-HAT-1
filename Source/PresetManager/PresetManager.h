#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_core/juce_core.h>

namespace Mhat
{

class MhatAudioProcessor; // Forward

class PresetManager
{
public:
    struct Preset
    {
        juce::String name;
        juce::String author;
        juce::String category;
        juce::String description;
        juce::ValueTree state; // APVTS state + custom data
        bool isFactory = false;
    };

    PresetManager (MhatAudioProcessor* processor);
    ~PresetManager() = default;

    // Presets de fábrica
    void loadFactoryPresets();

    // Gestión de presets
    int getNumPresets() const { return presets.size(); }
    const Preset& getPreset (int index) const { return presets[index]; }
    const Preset& getCurrentPreset() const { return presets[currentIndex]; }
    int getCurrentIndex() const { return currentIndex; }

    // Cargar preset (aplica al APVTS)
    bool loadPreset (int index);
    bool loadPreset (const juce::File& file);

    // Guardar preset de usuario
    bool savePreset (const juce::String& name, const juce::String& author, const juce::String& category);
    bool savePresetToFile (int index, const juce::File& file);

    // Borrar preset de usuario
    bool deletePreset (int index);

    // Obtener lista para UI
    juce::StringArray getPresetNames() const;
    juce::StringArray getPresetCategories() const;

private:
    MhatAudioProcessor* processorRef = nullptr;
    juce::Array<Preset> presets;
    int currentIndex = 0;

    juce::File getUserPresetsDir() const;
    juce::File getFactoryPresetsDir() const;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (PresetManager)
};

} // namespace Mhat