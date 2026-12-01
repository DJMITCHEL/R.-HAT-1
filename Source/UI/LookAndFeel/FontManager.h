#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

class FontManager
{
public:
    static FontManager& getInstance()
    {
        static FontManager instance;
        return instance;
    }

    // Inicializar (llamar al arrancar la app/plugin)
    void initialize();

    // Obtener fuentes
    const juce::Font& getRegular() const { return regularFont; }
    const juce::Font& getBold() const { return boldFont; }
    const juce::Font& getMono() const { return monoFont; }
    const juce::Font& getSmall() const { return smallFont; }
    const juce::Font& getTitle() const { return titleFont; }

    // Crear fuentes con tamaño específico
    juce::Font getRegular (float height) const { return regularFont.withHeight (height); }
    juce::Font getBold (float height) const { return boldFont.withHeight (height); }
    juce::Font getMono (float height) const { return monoFont.withHeight (height); }
    juce::Font getSmall (float height) const { return smallFont.withHeight (height); }
    juce::Font getTitle (float height) const { return titleFont.withHeight (height); }

    // Verificar si se cargaron fuentes custom
    bool areCustomFontsLoaded() const { return customFontsLoaded; }

private:
    FontManager() = default;
    ~FontManager() = default;

    // Fuentes por defecto (system)
    juce::Font regularFont {juce::FontOptions (13.0f).withTypefaceStyle ("Regular")};
    juce::Font boldFont    {juce::FontOptions (13.0f).withTypefaceStyle ("Bold")};
    juce::Font monoFont    {juce::FontOptions (12.0f).withTypefaceStyle ("Monospace")};
    juce::Font smallFont   {juce::FontOptions (11.0f).withTypefaceStyle ("Regular")};
    juce::Font titleFont   {juce::FontOptions (20.0f).withTypefaceStyle ("Bold")};

    bool customFontsLoaded = false;

    // Cargar desde Resources/Fonts/
    bool loadCustomFonts();

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (FontManager)
};