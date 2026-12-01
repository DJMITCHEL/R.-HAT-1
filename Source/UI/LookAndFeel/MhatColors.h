#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

namespace MhatColors
{
    // ============================================================
    // PALETA DJ MICHEL — Negro / Amarillo Oro / Grises oscuros
    // ============================================================

    // Fondos
    constexpr juce::Colour backgroundPrimary    = juce::Colour(0xFF0D0D0D);  // Negro profundo
    constexpr juce::Colour backgroundSecondary  = juce::Colour(0xFF1A1A1A);  // Panel principal
    constexpr juce::Colour backgroundTertiary   = juce::Colour(0xFF222222);  // Sub-paneles
    constexpr juce::Colour backgroundHover      = juce::Colour(0xFF2A2A2A);  // Hover estados
    constexpr juce::Colour backgroundPressed    = juce::Colour(0xFF333333);  // Pressed estados

    // Acentos - Amarillo Oro DJ MICHEL
    constexpr juce::Colour accentPrimary        = juce::Colour(0xFFFFD700);  // Oro intenso
    constexpr juce::Colour accentSecondary      = juce::Colour(0xFFF5C800);  // Oro ligeramente más oscuro
    constexpr juce::Colour accentDimmed         = juce::Colour(0xFFB89600);  // Oro atenuado (disabled)
    constexpr juce::Colour accentGlow           = juce::Colour(0x40FFD700);  // Glow 25% alpha

    // Texto
    constexpr juce::Colour textPrimary          = juce::Colour(0xFFFFFFFF);  // Blanco puro
    constexpr juce::Colour textSecondary        = juce::Colour(0xFFAAAAAA);  // Gris medio
    constexpr juce::Colour textDisabled         = juce::Colour(0xFF666666);  // Gris oscuro
    constexpr juce::Colour textOnAccent         = juce::Colour(0xFF0D0D0D);  // Negro sobre amarillo

    // Bordes y separadores
    constexpr juce::Colour borderPrimary        = juce::Colour(0xFF333333);  // Borde sutil
    constexpr juce::Colour borderAccent         = juce::Colour(0xFFFFD700);  // Borde focus/activo
    constexpr juce::Colour separator            = juce::Colour(0xFF2A2A2A);  // Líneas divisorias

    // Estados interactivos
    constexpr juce::Colour knobTrackBg          = juce::Colour(0xFF1A1A1A);  // Track knob fondo
    constexpr juce::Colour knobTrackValue       = juce::Colour(0xFFFFD700);  // Track knob valor
    constexpr juce::Colour knobThumb            = juce::Colour(0xFFFFFFFF);  // Pulgador knob
    constexpr juce::Colour sliderTrackBg        = juce::Colour(0xFF1A1A1A);
    constexpr juce::Colour sliderTrackValue     = juce::Colour(0xFFFFD700);
    constexpr juce::Colour sliderThumb          = juce::Colour(0xFFFFFFFF);

    // Medidores
    constexpr juce::Colour meterGreen           = juce::Colour(0xFF00FF7F);  // Verde nivel bajo
    constexpr juce::Colour meterYellow          = juce::Colour(0xFFFFFF00);  // Amarillo nivel medio
    constexpr juce::Colour meterOrange          = juce::Colour(0xFFFF8800);  // Naranja nivel alto
    constexpr juce::Colour meterRed             = juce::Colour(0xFFFF3333);  // Rojo clip
    constexpr juce::Colour meterPeakHold        = juce::Colour(0xFFFFFFFF);  // Peak hold blanco
    constexpr juce::Colour meterGR              = juce::Colour(0xFFFF4444);  // Gain reduction rojo
    constexpr juce::Colour meterRMS             = juce::Colour(0xFF88CCFF);  // RMS azul claro

    // Estados especiales
    constexpr juce::Colour muteRed              = juce::Colour(0xFFFF3333);
    constexpr juce::Colour soloGreen            = juce::Colour(0xFF33FF33);
    constexpr juce::Colour bypassOrange         = juce::Colour(0xFFFFAA00);
    constexpr juce::Colour recordRed            = juce::Colour(0xFFFF0044);
    constexpr juce::Colour playGreen            = juce::Colour(0xFF00FF7F);

    // Waveform
    constexpr juce::Colour waveformBg           = juce::Colour(0xFF0A0A0A);
    constexpr juce::Colour waveformOutline      = juce::Colour(0xFF333333);
    constexpr juce::Colour waveformFill         = juce::Colour(0x80FFD700);  // 50% alpha
    constexpr juce::Colour waveformCursor       = juce::Colour(0xFFFFD700);
    constexpr juce::Colour waveformSelection    = juce::Colour(0x40FFD700);  // 25% alpha

    // MIDI Grid
    constexpr juce::Colour midiGridLine         = juce::Colour(0xFF222222);
    constexpr juce::Colour midiGridBeat         = juce::Colour(0xFF333333);
    constexpr juce::Colour midiGridBar          = juce::Colour(0xFF444444);
    constexpr juce::Colour midiNoteFill         = juce::Colour(0xFFFFD700);
    constexpr juce::Colour midiNoteOutline      = juce::Colour(0xFFB89600);
    constexpr juce::Colour midiNoteSelected     = juce::Colour(0xFFFFFFFF);
    constexpr juce::Colour midiNoteMuted        = juce::Colour(0xFF666666);
    constexpr juce::Colour midiVelocityLow      = juce::Colour(0xFF00FF7F);
    constexpr juce::Colour midiVelocityMid      = juce::Colour(0xFFFFD700);
    constexpr juce::Colour midiVelocityHigh     = juce::Colour(0xFFFF4444);

    // Pestañas
    constexpr juce::Colour tabBg                = backgroundSecondary;
    constexpr juce::Colour tabActive            = accentPrimary;
    constexpr juce::Colour tabInactive          = textSecondary;
    constexpr juce::Colour tabHover             = textPrimary;
    constexpr juce::Colour tabBarBg             = backgroundPrimary;

    // Tooltips
    constexpr juce::Colour tooltipBg            = juce::Colour(0xFF1A1A1A);
    constexpr juce::Colour tooltipText          = textPrimary;
    constexpr juce::Colour tooltipBorder        = borderAccent;

    // Scrollbars
    constexpr juce::Colour scrollbarBg          = backgroundPrimary;
    constexpr juce::Colour scrollbarThumb       = juce::Colour(0xFF444444);
    constexpr juce::Colour scrollbarThumbHover  = juce::Colour(0xFF666666);

    // ============================================================
    // HELPERS
    // ============================================================

    inline juce::Colour withAlpha(juce::Colour c, float alpha)
    {
        return c.withAlpha(alpha);
    }

    inline juce::Colour interpolate(juce::Colour a, juce::Colour b, float t)
    {
        return a.interpolatedWith(b, t);
    }

    // Gradiente para medidores (verde -> amarillo -> rojo)
    inline juce::Colour meterLevel(float level)  // level 0.0 - 1.0
    {
        if (level < 0.6f)
            return meterGreen.interpolatedWith(meterYellow, level / 0.6f);
        else if (level < 0.85f)
            return meterYellow.interpolatedWith(meterOrange, (level - 0.6f) / 0.25f);
        else
            return meterOrange.interpolatedWith(meterRed, (level - 0.85f) / 0.15f);
    }
}