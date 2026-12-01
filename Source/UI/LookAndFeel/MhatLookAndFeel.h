#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include "MhatColors.h"

class MhatLookAndFeel : public juce::LookAndFeel_V4
{
public:
    MhatLookAndFeel();
    ~MhatLookAndFeel() override = default;

    // ============================================================
    // FUENTES
    // ============================================================
    juce::Font getFontForTextComponent (juce::TextComponent&) override;
    juce::Font getLabelFont (juce::Label&) override;
    juce::Font getPopupMenuFont() override;
    juce::Font getTabButtonFont (juce::TabBarButton&, int tabIndex) override;

    // ============================================================
    // KNOBS / SLIDERS ROTATIVOS
    // ============================================================
    void drawRotarySlider (juce::Graphics&, int x, int y, int width, int height,
                           float sliderPosProportional, float rotaryStartAngle, float rotaryEndAngle,
                           juce::Slider&) override;
    juce::Slider::SliderLayout getSliderLayout (juce::Slider&) override;

    // ============================================================
    // SLIDERS LINEALES
    // ============================================================
    void drawLinearSlider (juce::Graphics&, int x, int y, int width, int height,
                           float sliderPos, float minSliderPos, float maxSliderPos,
                           juce::Slider::SliderStyle, juce::Slider&) override;
    void drawLinearSliderBackground (juce::Graphics&, int x, int y, int width, int height,
                                     float sliderPos, float minSliderPos, float maxSliderPos,
                                     juce::Slider::SliderStyle, juce::Slider&) override;
    void drawLinearSliderThumb (juce::Graphics&, int x, int y, int width, int height,
                                float sliderPos, float minSliderPos, float maxSliderPos,
                                juce::Slider::SliderStyle, juce::Slider&) override;

    // ============================================================
    // BOTONES
    // ============================================================
    void drawButtonBackground (juce::Graphics&, juce::Button&, const juce::Colour& backgroundColour,
                               bool shouldDrawButtonAsHighlighted, bool shouldDrawButtonAsDown) override;
    void drawToggleButton (juce::Graphics&, juce::ToggleButton&, bool shouldDrawButtonAsHighlighted,
                           bool shouldDrawButtonAsDown) override;
    void drawTextButton (juce::Graphics&, juce::TextButton&, bool isMouseOver, bool isButtonDown) override;

    // ============================================================
    // COMBO BOX
    // ============================================================
    void drawComboBox (juce::Graphics&, int width, int height, bool isButtonDown,
                       int buttonX, int buttonY, int buttonW, int buttonH,
                       juce::ComboBox&) override;
    void drawPopupMenuItem (juce::Graphics&, const juce::Rectangle<int>&,
                            bool isSeparator, bool isActive, bool isHighlighted,
                            bool isTicked, bool hasSubMenu, const juce::String& text,
                            const juce::String& shortcutKeyText,
                            const juce::Drawable* icon, const juce::Colour* textColour) override;

    // ============================================================
    // TABS
    // ============================================================
    void drawTabButton (juce::TabBarButton&, juce::Graphics&, bool isMouseOver, bool isMouseDown) override;
    juce::TabbedButtonBar::BackgroundColourIds getTabBackgroundColours (juce::TabbedButtonBar&) override;
    int getTabButtonSpaceAroundImage() override { return 8; }
    int getTabButtonOverlap (int tabDepth) override { return 0; }

    // ============================================================
    // LABELS
    // ============================================================
    void drawLabel (juce::Graphics&, juce::Label&) override;

    // ============================================================
    // SCROLLBARS
    // ============================================================
    void drawScrollbar (juce::Graphics&, juce::ScrollBar&, int x, int y, int width, int height,
                        bool isScrollbarVertical, int thumbStartPosition, int thumbSize,
                        bool isMouseOver, bool isMouseDown) override;

    // ============================================================
    // TOOLTIPS
    // ============================================================
    void drawTooltip (juce::Graphics&, const juce::String&, int width, int height) override;

    // ============================================================
    // PROGRESS BAR / METERS
    // ============================================================
    void drawProgressBar (juce::Graphics&, juce::ProgressBar&, int width, int height,
                          double progress, const juce::String& textToShow) override;

    // ============================================================
    // ALERT WINDOW
    // ============================================================
    void drawAlertBox (juce::Graphics&, juce::AlertWindow&, const juce::Rectangle<int>&) override;

    // ============================================================
    // TREEVIEW / LISTBOX
    // ============================================================
    void drawTreeviewPlusMinusBox (juce::Graphics&, const juce::Rectangle<float>&,
                                   const juce::Colour&, bool isOpen, bool isMouseOver) override;

    // ============================================================
    // HELPERS ESPECÍFICOS M-HAT
    // ============================================================
    // Knob iluminado con anillo de valor
    void drawMhatKnob (juce::Graphics&, float cx, float cy, float radius,
                       float value01, float startAngle, float endAngle,
                       bool isMouseOver, bool isMouseDown,
                       const juce::String& label = "", const juce::String& valueText = "");

    // Medidor vertical u horizontal (peak + RMS + GR)
    void drawMhatMeter (juce::Graphics&, const juce::Rectangle<int>& bounds,
                        float peakLevel, float rmsLevel, float grLevel,
                        bool vertical = true);

    // Waveform display
    void drawWaveform (juce::Graphics&, const juce::Rectangle<int>& bounds,
                       const juce::AudioBuffer<float>* buffer,
                       float zoomFactor, float scrollPos,
                       float playheadPos, const juce::Range<float>& selection);

    // MIDI note en grid
    void drawMidiNote (juce::Graphics&, const juce::Rectangle<float>& bounds,
                       float velocity01, bool selected, bool muted,
                       bool isDrumNote = true);

private:
    // Caché de fuentes
    juce::Font fontRegular;
    juce::Font fontBold;
    juce::Font fontMono;
    juce::Font fontSmall;

    // Sombras para knobs
    juce::DropShadow knobShadow;
    juce::DropShadow glowShadow;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MhatLookAndFeel)
};