#include "PresetManager.h"
#include "PluginProcessor.h"
#include <juce_core/juce_core.h>

namespace Mhat
{

PresetManager::PresetManager (MhatAudioProcessor* p)
    : processorRef (p)
{
    loadFactoryPresets();
}

void PresetManager::loadFactoryPresets()
{
    presets.clear();

    struct FactoryPreset { const char* name; const char* author; const char* category; };
    FactoryPreset factories[] = {
        {"DJ MICHEL DARK HATS", "DJ MICHEL", "Trap"},
        {"DETROIT TRAP HATS", "DJ MICHEL", "Detroit"},
        {"DRILL HATS", "DJ MICHEL", "Drill"},
        {"FAST ROLLS", "DJ MICHEL", "Speed"},
        {"STREET HATS", "DJ MICHEL", "Street"},
        {"AMERIKANO HATS", "DJ MICHEL", "Hybrid"}
    };

    for (auto& f : factories)
    {
        Preset preset;
        preset.name = f.name;
        preset.author = f.author;
        preset.category = f.category;
        preset.isFactory = true;

        if (processorRef)
            preset.state = processorRef->getAPVTS().copyState();

        presets.add (preset);
    }

    currentIndex = 0;
}

bool PresetManager::loadPreset (int index)
{
    if (index < 0 || index >= presets.size() || !processorRef)
        return false;

    processorRef->getAPVTS().replaceState (presets[index].state);
    currentIndex = index;
    return true;
}

bool PresetManager::loadPreset (const juce::File& file)
{
    if (!file.existsAsFile() || !processorRef)
        return false;

    juce::ValueTree vt;
    if (file.hasFileExtension (".xml"))
    {
        std::unique_ptr<juce::XmlElement> xml (juce::XmlDocument::parse (file));
        if (xml)
            vt = juce::ValueTree::fromXml (*xml);
    }
    else if (file.hasFileExtension (".json"))
    {
        // JSON parsing would go here
    }

    if (vt.isValid())
    {
        processorRef->getAPVTS().replaceState (vt);
        return true;
    }
    return false;
}

bool PresetManager::savePreset (const juce::String& name, const juce::String& author, const juce::String& category)
{
    if (!processorRef)
        return false;

    Preset preset;
    preset.name = name;
    preset.author = author;
    preset.category = category;
    preset.isFactory = false;
    preset.state = processorRef->getAPVTS().copyState();

    presets.add (preset);
    currentIndex = presets.size() - 1;

    // Guardar a disco
    return savePresetToFile (currentIndex, getUserPresetsDir().getChildFile (name + ".mhatpreset"));
}

bool PresetManager::savePresetToFile (int index, const juce::File& file)
{
    if (index < 0 || index >= presets.size())
        return false;

    std::unique_ptr<juce::XmlElement> xml (presets[index].state.createXml());
    if (!xml)
        return false;

    juce::FileOutputStream fos (file);
    if (fos.failedToOpen())
        return false;

    xml->writeTo (fos);
    return true;
}

bool PresetManager::deletePreset (int index)
{
    if (index < 0 || index >= presets.size())
        return false;

    // No permitir borrar factory presets
    if (presets[index].isFactory)
        return false;

    // Borrar archivo si existe
    juce::File file = getUserPresetsDir().getChildFile (presets[index].name + ".mhatpreset");
    if (file.exists())
        file.deleteFile();

    presets.remove (index);

    if (currentIndex >= presets.size())
        currentIndex = presets.size() - 1;

    return true;
}

juce::StringArray PresetManager::getPresetNames() const
{
    juce::StringArray names;
    for (auto& p : presets)
        names.add (p.name + (p.isFactory ? " (Factory)" : ""));
    return names;
}

juce::StringArray PresetManager::getPresetCategories() const
{
    juce::StringArray cats;
    for (auto& p : presets)
        if (!cats.contains (p.category))
            cats.add (p.category);
    return cats;
}

juce::File PresetManager::getUserPresetsDir() const
{
    juce::File dir = juce::File::getSpecialLocation (juce::File::userDocumentsDirectory)
                        .getChildFile ("M-HAT")
                        .getChildFile ("Presets");
    if (!dir.exists())
        dir.createDirectory();
    return dir;
}

juce::File PresetManager::getFactoryPresetsDir() const
{
    // En el bundle del plugin o recursos
    return juce::File::getSpecialLocation (juce::File::currentExecutableFile)
            .getParentDirectory()
            .getChildFile ("Resources")
            .getChildFile ("Presets");
}

} // namespace Mhat