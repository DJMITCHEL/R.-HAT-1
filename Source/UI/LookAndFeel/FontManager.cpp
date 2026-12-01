#include "FontManager.h"
#include <juce_core/juce_core.h>

void FontManager::initialize()
{
    if (loadCustomFonts())
    {
        customFontsLoaded = true;
        DBG ("M-HAT: Custom fonts loaded successfully");
    }
    else
    {
        DBG ("M-HAT: Using system fallback fonts");
    }
}

bool FontManager::loadCustomFonts()
{
    // Buscar fuentes en Resources/Fonts/
    // En JUCE, los recursos binarios se acceden via BinaryData si se añaden al proyecto
    // Por ahora usamos system fonts; se puede extender para cargar .ttf desde archivo

    // Ejemplo de cómo cargar desde archivo (para futuro):
    /*
    juce::File fontsDir = juce::File::getSpecialLocation (juce::File::currentExecutableFile)
                            .getParentDirectory()
                            .getChildFile ("Resources/Fonts");

    if (fontsDir.exists())
    {
        auto files = fontsDir.findChildFiles (juce::File::findFiles, true, "*.ttf");
        for (auto& f : files)
        {
            auto tf = juce::Typeface::createSystemTypefaceFor (f.loadFileAsData());
            if (tf)
            {
                // Registrar...
            }
        }
        return true;
    }
    */

    return false; // Por ahora false, usa system fonts
}