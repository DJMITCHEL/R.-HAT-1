#include "MhatLookAndFeel.h"

namespace
{
    constexpr float rotaryStart = juce::MathConstants<float>::pi * 1.25f;  // 225°
    constexpr float rotaryEnd   = juce::MathConstants<float>::pi * 2.75f;  // 495° (135° + 360°)
    constexpr float knobRadiusRatio = 0.42f;
}

MhatLookAndFeel::MhatLookAndFeel()
{
    // Configurar colores base
    setColour (juce::ResizableWindow::backgroundColourId, MhatColors::backgroundPrimary);
    setColour (juce::DocumentWindow::backgroundColourId, MhatColors::backgroundPrimary);
    setColour (juce::Label::textColourId, MhatColors::textPrimary);
    setColour (juce::Label::outlineColourId, MhatColors::borderPrimary);
    setColour (juce::TextButton::buttonColourId, MhatColors::backgroundSecondary);
    setColour (juce::TextButton::textColourOnId, MhatColors::textPrimary);
    setColour (juce::TextButton::textColourOffId, MhatColors::textSecondary);
    setColour (juce::ToggleButton::textColourId, MhatColors::textPrimary);
    setColour (juce::ToggleButton::tickColourId, MhatColors::accentPrimary);
    setColour (juce::ToggleButton::tickDisabledColourId, MhatColors::textDisabled);
    setColour (juce::ComboBox::backgroundColourId, MhatColors::backgroundSecondary);
    setColour (juce::ComboBox::textColourId, MhatColors::textPrimary);
    setColour (juce::ComboBox::outlineColourId, MhatColors::borderPrimary);
    setColour (juce::ComboBox::focusedOutlineColourId, MhatColors::accentPrimary);
    setColour (juce::PopupMenu::backgroundColourId, MhatColors::backgroundSecondary);
    setColour (juce::PopupMenu::textColourId, MhatColors::textPrimary);
    setColour (juce::PopupMenu::highlightedBackgroundColourId, MhatColors::backgroundHover);
    setColour (juce::PopupMenu::highlightedTextColourId, MhatColors::textPrimary);
    setColour (juce::Slider::rotarySliderFillColourId, MhatColors::accentPrimary);
    setColour (juce::Slider::rotarySliderOutlineColourId, MhatColors::borderPrimary);
    setColour (juce::Slider::thumbColourId, MhatColors::knobThumb);
    setColour (juce::Slider::trackColourId, MhatColors::knobTrackBg);
    setColour (juce::Slider::backgroundColourId, MhatColors::knobTrackBg);
    setColour (juce::ProgressBar::backgroundColourId, MhatColors::backgroundTertiary);
    setColour (juce::ProgressBar::foregroundColourId, MhatColors::accentPrimary);
    setColour (juce::TabbedButtonBar::backgroundColourId, MhatColors::tabBarBg);
    setColour (juce::TabbedButtonBar::tabOutlineColourId, MhatColors::borderPrimary);
    setColour (juce::TabbedButtonBar::frontOutlineColourId, MhatColors::accentPrimary);
    setColour (juce::TooltipWindow::backgroundColourId, MhatColors::tooltipBg);
    setColour (juce::TooltipWindow::textColourId, MhatColors::tooltipText);
    setColour (juce::TooltipWindow::outlineColourId, MhatColors::tooltipBorder);
    setColour (juce::ScrollBar::backgroundColourId, MhatColors::scrollbarBg);
    setColour (juce::ScrollBar::thumbColourId, MhatColors::scrollbarThumb);
    setColour (juce::AlertWindow::backgroundColourId, MhatColors::backgroundSecondary);
    setColour (juce::AlertWindow::textColourId, MhatColors::textPrimary);
    setColour (juce::AlertWindow::outlineColourId, MhatColors::borderAccent);

    // Fuentes (usaremos system fonts como fallback, se pueden cargar custom después)
    fontRegular = juce::FontOptions (13.0f).withTypefaceStyle ("Regular");
    fontBold    = juce::FontOptions (13.0f).withTypefaceStyle ("Bold");
    fontMono    = juce::FontOptions (12.0f).withTypefaceStyle ("Monospace");
    fontSmall   = juce::FontOptions (11.0f).withTypefaceStyle ("Regular");

    // Sombras
    knobShadow = juce::DropShadow (juce::Colours::black.withAlpha (0.6f), 6, {0, 3});
    glowShadow = juce::DropShadow (MhatColors::accentPrimary.withAlpha (0.4f), 12, {0, 0});
}

// ============================================================
// FUENTES
// ============================================================
juce::Font MhatLookAndFeel::getFontForTextComponent (juce::TextComponent&) { return fontRegular; }
juce::Font MhatLookAndFeel::getLabelFont (juce::Label&) { return fontRegular; }
juce::Font MhatLookAndFeel::getPopupMenuFont() { return fontRegular; }
juce::Font MhatLookAndFeel::getTabButtonFont (juce::TabBarButton&, int) { return fontBold; }

// ============================================================
// KNOB ROTATIVO ESTILO M-HAT
// ============================================================
void MhatLookAndFeel::drawRotarySlider (juce::Graphics& g, int x, int y, int width, int height,
                                        float sliderPosProportional, float, float,
                                        juce::Slider& slider)
{
    const float radius = juce::jmin (width, height) * knobRadiusRatio;
    const float cx = x + width * 0.5f;
    const float cy = y + height * 0.5f;

    const bool isMouseOver = slider.isMouseOverOrDragging();
    const bool isMouseDown = slider.isMouseButtonDown();

    drawMhatKnob (g, cx, cy, radius, sliderPosProportional, rotaryStart, rotaryEnd,
                  isMouseOver, isMouseDown);
}

juce::Slider::SliderLayout MhatLookAndFeel::getSliderLayout (juce::Slider& slider)
{
    auto layout = juce::LookAndFeel_V4::getSliderLayout (slider);
    if (slider.getSliderStyle() == juce::Slider::RotaryHorizontalVerticalDrag
        || slider.getSliderStyle() == juce::Slider::RotaryVerticalDrag
        || slider.getSliderStyle() == juce::Slider::RotaryHorizontalDrag)
    {
        layout.textBoxBounds = juce::Rectangle<int> (0, 0, 0, 0); // Sin textbox, usamos tooltip
    }
    return layout;
}

// ============================================================
// SLIDER LINEAL
// ============================================================
void MhatLookAndFeel::drawLinearSlider (juce::Graphics& g, int x, int y, int width, int height,
                                        float sliderPos, float minSliderPos, float maxSliderPos,
                                        juce::Slider::SliderStyle style, juce::Slider& slider)
{
    if (style == juce::Slider::LinearVertical || style == juce::Slider::LinearHorizontal)
    {
        drawLinearSliderBackground (g, x, y, width, height, sliderPos, minSliderPos, maxSliderPos, style, slider);
        drawLinearSliderThumb (g, x, y, width, height, sliderPos, minSliderPos, maxSliderPos, style, slider);
    }
    else
    {
        LookAndFeel_V4::drawLinearSlider (g, x, y, width, height, sliderPos, minSliderPos, maxSliderPos, style, slider);
    }
}

void MhatLookAndFeel::drawLinearSliderBackground (juce::Graphics& g, int x, int y, int width, int height,
                                                  float sliderPos, float minSliderPos, float maxSliderPos,
                                                  juce::Slider::SliderStyle, juce::Slider&)
{
    const bool vertical = (height > width);
    const float trackWidth = vertical ? 6.0f : height * 0.3f;
    const float corner = trackWidth * 0.5f;

    juce::Rectangle<float> trackBounds;
    if (vertical)
        trackBounds = {x + (width - trackWidth) * 0.5f, y + height * 0.1f, trackWidth, height * 0.8f};
    else
        trackBounds = {x + width * 0.1f, y + (height - trackWidth) * 0.5f, width * 0.8f, trackWidth};

    // Background track
    g.setColour (MhatColors::knobTrackBg);
    g.fillRoundedRectangle (trackBounds, corner);

    // Value track
    g.setColour (MhatColors::knobTrackValue);
    juce::Rectangle<float> valueBounds = trackBounds;
    if (vertical)
    {
        valueBounds.setY (sliderPos);
        valueBounds.setHeight (trackBounds.getBottom() - sliderPos);
    }
    else
    {
        valueBounds.setWidth (sliderPos - trackBounds.getX());
    }
    g.fillRoundedRectangle (valueBounds, corner);
}

void MhatLookAndFeel::drawLinearSliderThumb (juce::Graphics& g, int x, int y, int width, int height,
                                             float sliderPos, float minSliderPos, float maxSliderPos,
                                             juce::Slider::SliderStyle, juce::Slider& slider)
{
    const bool vertical = (height > width);
    const float thumbSize = vertical ? width * 1.5f : height * 1.5f;

    juce::Rectangle<float> thumbBounds;
    if (vertical)
        thumbBounds = {x + (width - thumbSize) * 0.5f, sliderPos - thumbSize * 0.5f, thumbSize, thumbSize};
    else
        thumbBounds = {sliderPos - thumbSize * 0.5f, y + (height - thumbSize) * 0.5f, thumbSize, thumbSize};

    // Sombra
    g.setColour (juce::Colours::black.withAlpha (0.4f));
    g.fillEllipse (thumbBounds.translated (0, 2));

    // Thumb
    g.setColour (slider.isEnabled() ? MhatColors::sliderThumb : MhatColors::textDisabled);
    g.fillEllipse (thumbBounds);

    // Borde accent si hover
    if (slider.isMouseOverOrDragging())
    {
        g.setColour (MhatColors::accentPrimary);
        g.drawEllipse (thumbBounds, 2.0f);
    }
}

// ============================================================
// BOTONES
// ============================================================
void MhatLookAndFeel::drawButtonBackground (juce::Graphics& g, juce::Button& button,
                                            const juce::Colour& backgroundColour,
                                            bool shouldDrawButtonAsHighlighted, bool shouldDrawButtonAsDown)
{
    auto bounds = button.getLocalBounds().toFloat();
    const float corner = 4.0f;

    juce::Colour bg = backgroundColour;
    if (shouldDrawButtonAsDown) bg = MhatColors::backgroundPressed;
    else if (shouldDrawButtonAsHighlighted) bg = MhatColors::backgroundHover;

    g.setColour (bg);
    g.fillRoundedRectangle (bounds, corner);

    // Borde
    if (button.isMouseOverOrDragging())
        g.setColour (MhatColors::accentPrimary);
    else
        g.setColour (MhatColors::borderPrimary);

    g.drawRoundedRectangle (bounds.reduced (0.5f), corner, 1.5f);
}

void MhatLookAndFeel::drawToggleButton (juce::Graphics& g, juce::ToggleButton& button,
                                        bool shouldDrawButtonAsHighlighted, bool shouldDrawButtonAsDown)
{
    auto bounds = button.getLocalBounds().toFloat();
    const float tickSize = juce::jmin (bounds.getWidth(), bounds.getHeight()) * 0.6f;
    const float corner = 3.0f;

    juce::Rectangle<float> tickBounds (bounds.getX() + 4, bounds.getCentreY() - tickSize * 0.5f, tickSize, tickSize);

    // Fondo del tick
    juce::Colour bg = button.getToggleState() ? MhatColors::accentPrimary : MhatColors::backgroundTertiary;
    if (shouldDrawButtonAsDown) bg = bg.darker (0.2f);
    else if (shouldDrawButtonAsHighlighted) bg = bg.brighter (0.1f);

    g.setColour (bg);
    g.fillRoundedRectangle (tickBounds, corner);

    // Borde
    g.setColour (button.isMouseOverOrDragging() ? MhatColors::accentPrimary : MhatColors::borderPrimary);
    g.drawRoundedRectangle (tickBounds.reduced (0.5f), corner, 1.5f);

    // Checkmark
    if (button.getToggleState())
    {
        g.setColour (MhatColors::textOnAccent);
        juce::Path check;
        check.startNewSubPath (tickBounds.getX() + tickSize * 0.25f, tickBounds.getCentreY());
        check.lineTo (tickBounds.getX() + tickSize * 0.45f, tickBounds.getBottom() - tickSize * 0.2f);
        check.lineTo (tickBounds.getRight() - tickSize * 0.2f, tickBounds.getY() + tickSize * 0.2f);
        g.strokePath (check, juce::PathStrokeType (tickSize * 0.18f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
    }

    // Texto
    if (!button.getButtonText().isEmpty())
    {
        g.setColour (button.findColour (juce::ToggleButton::textColourId));
        g.setFont (fontRegular);
        g.drawFittedText (button.getButtonText(),
                          bounds.translated (tickSize + 8, 0).reduced (4, 0),
                          juce::Justification::centredLeft, 1);
    }
}

void MhatLookAndFeel::drawTextButton (juce::Graphics& g, juce::TextButton& button,
                                      bool isMouseOver, bool isButtonDown)
{
    drawButtonBackground (g, button, button.findColour (juce::TextButton::buttonColourId), isMouseOver, isButtonDown);

    auto bounds = button.getLocalBounds().toFloat().reduced (2, 2);
    g.setColour (button.findColour (button.getToggleState() ? juce::TextButton::textColourOnId : juce::TextButton::textColourOffId)
                     .withMultipliedAlpha (button.isEnabled() ? 1.0f : 0.5f));
    g.setFont (fontBold);
    g.drawFittedText (button.getButtonText(), bounds, juce::Justification::centred, 1);
}

// ============================================================
// COMBO BOX
// ============================================================
void MhatLookAndFeel::drawComboBox (juce::Graphics& g, int width, int height, bool isButtonDown,
                                    int buttonX, int buttonY, int buttonW, int buttonH,
                                    juce::ComboBox& box)
{
    const float corner = 4.0f;
    juce::Rectangle<float> bounds (0, 0, width, height);

    // Background
    g.setColour (MhatColors::backgroundSecondary);
    g.fillRoundedRectangle (bounds, corner);

    // Borde
    g.setColour (box.hasKeyboardFocus (true) ? MhatColors::accentPrimary : MhatColors::borderPrimary);
    g.drawRoundedRectangle (bounds.reduced (0.5f), corner, isButtonDown ? 2.0f : 1.5f);

    // Flecha
    juce::Rectangle<float> arrowBounds (buttonX, buttonY, buttonW, buttonH);
    juce::Path arrow;
    arrow.startNewSubPath (arrowBounds.getCentreX() - 4, arrowBounds.getCentreY() - 2);
    arrow.lineTo (arrowBounds.getCentreX() + 4, arrowBounds.getCentreY() - 2);
    arrow.lineTo (arrowBounds.getCentreX(), arrowBounds.getCentreY() + 3);
    arrow.closeSubPath();

    g.setColour (MhatColors::textPrimary);
    g.fillPath (arrow);
}

void MhatLookAndFeel::drawPopupMenuItem (juce::Graphics& g, const juce::Rectangle<int>& area,
                                         bool isSeparator, bool isActive, bool isHighlighted,
                                         bool isTicked, bool hasSubMenu, const juce::String& text,
                                         const juce::String&, const juce::Drawable*, const juce::Colour* textColour)
{
    if (isSeparator)
    {
        g.setColour (MhatColors::separator);
        g.drawLine (area.getX() + 10, area.getCentreY(), area.getRight() - 10, area.getCentreY(), 1.0f);
        return;
    }

    juce::Rectangle<float> r (area);
    if (isHighlighted && isActive)
    {
        g.setColour (MhatColors::backgroundHover);
        g.fillRect (r);
    }

    g.setColour (textColour ? *textColour : (isActive ? MhatColors::textPrimary : MhatColors::textDisabled));
    g.setFont (fontRegular);

    float textX = r.getX() + 10;
    if (isTicked)
    {
        // Checkmark
        juce::Path check;
        check.startNewSubPath (textX, r.getCentreY());
        check.lineTo (textX + 5, r.getCentreY() + 5);
        check.lineTo (textX + 12, r.getCentreY() - 5);
        g.setColour (MhatColors::accentPrimary);
        g.strokePath (check, juce::PathStrokeType (2.0f));
        textX += 18;
    }

    g.drawFittedText (text, juce::Rectangle<int> (textX, r.getY(), r.getWidth() - textX - 20, r.getHeight()),
                      juce::Justification::centredLeft, 1);

    if (hasSubMenu)
    {
        // Flecha submenu
        juce::Path arrow;
        arrow.startNewSubPath (r.getRight() - 16, r.getCentreY() - 4);
        arrow.lineTo (r.getRight() - 8, r.getCentreY());
        arrow.lineTo (r.getRight() - 16, r.getCentreY() + 4);
        g.setColour (MhatColors::textSecondary);
        g.strokePath (arrow, juce::PathStrokeType (1.5f));
    }
}

// ============================================================
// TABS
// ============================================================
void MhatLookAndFeel::drawTabButton (juce::TabBarButton& button, juce::Graphics& g,
                                     bool isMouseOver, bool isMouseDown)
{
    auto bounds = button.getActiveTabArea().toFloat();
    const bool active = button.getTabIndex() == button.getTabbedButtonBar().getCurrentTabIndex();

    // Background
    if (active)
        g.setColour (MhatColors::backgroundSecondary);
    else if (isMouseOver)
        g.setColour (MhatColors::backgroundHover);
    else
        g.setColour (MhatColors::tabBarBg);

    g.fillRect (bounds);

    // Línea inferior accent para tab activo
    if (active)
    {
        g.setColour (MhatColors::accentPrimary);
        g.drawLine (bounds.getX(), bounds.getBottom(), bounds.getRight(), bounds.getBottom(), 3.0f);
    }

    // Texto
    g.setColour (active ? MhatColors::accentPrimary : (isMouseOver ? MhatColors::textPrimary : MhatColors::textSecondary));
    g.setFont (getTabButtonFont (button, button.getTabIndex()));
    g.drawFittedText (button.getButtonText(), bounds.reduced (16, 4), juce::Justification::centred, 1);
}

juce::TabbedButtonBar::BackgroundColourIds MhatLookAndFeel::getTabBackgroundColours (juce::TabbedButtonBar&)
{
    return {MhatColors::tabBarBg, MhatColors::backgroundSecondary, MhatColors::borderPrimary, MhatColors::accentPrimary};
}

// ============================================================
// LABELS
// ============================================================
void MhatLookAndFeel::drawLabel (juce::Graphics& g, juce::Label& label)
{
    g.setColour (label.findColour (juce::Label::textColourId).withMultipliedAlpha (label.isEnabled() ? 1.0f : 0.5f));
    g.setFont (getLabelFont (label));
    g.drawFittedText (label.getText(), label.getLocalBounds(), label.getJustificationType(),
                      juce::jmax (1, (int) (label.getHeight() / getLabelFont (label).getHeight())));
}

// ============================================================
// SCROLLBARS
// ============================================================
void MhatLookAndFeel::drawScrollbar (juce::Graphics& g, juce::ScrollBar&, int x, int y, int width, int height,
                                     bool isScrollbarVertical, int thumbStartPosition, int thumbSize,
                                     bool isMouseOver, bool isMouseDown)
{
    juce::Rectangle<int> bounds (x, y, width, height);
    g.setColour (MhatColors::scrollbarBg);
    g.fillRect (bounds);

    juce::Rectangle<int> thumbBounds;
    if (isScrollbarVertical)
        thumbBounds = {x, thumbStartPosition, width, thumbSize};
    else
        thumbBounds = {thumbStartPosition, y, thumbSize, height};

    g.setColour (isMouseDown ? MhatColors::accentPrimary : (isMouseOver ? MhatColors::scrollbarThumbHover : MhatColors::scrollbarThumb));
    g.fillRoundedRectangle (thumbBounds.toFloat().reduced (2, 2), 3.0f);
}

// ============================================================
// TOOLTIP
// ============================================================
void MhatLookAndFeel::drawTooltip (juce::Graphics& g, const juce::String& text, int width, int height)
{
    juce::Rectangle<float> bounds (0, 0, width, height);
    const float corner = 6.0f;

    g.setColour (MhatColors::tooltipBg);
    g.fillRoundedRectangle (bounds, corner);

    g.setColour (MhatColors::tooltipBorder);
    g.drawRoundedRectangle (bounds.reduced (0.5f), corner, 1.0f);

    g.setColour (MhatColors::tooltipText);
    g.setFont (fontSmall);
    g.drawFittedText (text, bounds.reduced (8, 4), juce::Justification::centred, 2);
}

// ============================================================
// PROGRESS BAR
// ============================================================
void MhatLookAndFeel::drawProgressBar (juce::Graphics& g, juce::ProgressBar&, int width, int height,
                                       double progress, const juce::String&)
{
    const float corner = 3.0f;
    juce::Rectangle<float> bounds (0, 0, width, height);

    // Background
    g.setColour (MhatColors::backgroundTertiary);
    g.fillRoundedRectangle (bounds, corner);

    // Foreground
    if (progress > 0)
    {
        juce::Rectangle<float> fillBounds = bounds.reduced (1);
        fillBounds.setWidth (fillBounds.getWidth() * (float) progress);
        g.setColour (MhatColors::accentPrimary);
        g.fillRoundedRectangle (fillBounds, corner);
    }
}

// ============================================================
// ALERT WINDOW
// ============================================================
void MhatLookAndFeel::drawAlertBox (juce::Graphics& g, juce::AlertWindow&, const juce::Rectangle<int>& bounds)
{
    const float corner = 8.0f;
    g.setColour (MhatColors::backgroundSecondary);
    g.fillRoundedRectangle (bounds.toFloat(), corner);
    g.setColour (MhatColors::borderAccent);
    g.drawRoundedRectangle (bounds.toFloat().reduced (0.5f), corner, 2.0f);
}

// ============================================================
// TREEVIEW
// ============================================================
void MhatLookAndFeel::drawTreeviewPlusMinusBox (juce::Graphics& g, const juce::Rectangle<float>& area,
                                                const juce::Colour&, bool isOpen, bool isMouseOver)
{
    g.setColour (isMouseOver ? MhatColors::accentPrimary : MhatColors::textSecondary);
    juce::Path p;
    float half = area.getWidth() * 0.3f;
    float cx = area.getCentreX();
    float cy = area.getCentreY();

    if (isOpen)
    {
        p.startNewSubPath (cx - half, cy);
        p.lineTo (cx + half, cy);
    }
    else
    {
        p.startNewSubPath (cx, cy - half);
        p.lineTo (cx, cy + half);
        p.moveTo (cx - half, cy);
        p.lineTo (cx + half, cy);
    }
    g.strokePath (p, juce::PathStrokeType (2.0f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
}

// ============================================================
// HELPERS M-HAT
// ============================================================
void MhatLookAndFeel::drawMhatKnob (juce::Graphics& g, float cx, float cy, float radius,
                                    float value01, float startAngle, float endAngle,
                                    bool isMouseOver, bool isMouseDown,
                                    const juce::String& label, const juce::String& valueText)
{
    const float trackWidth = radius * 0.18f;
    const float innerRadius = radius - trackWidth * 0.5f;
    const float angle = startAngle + value01 * (endAngle - startAngle);

    // Sombra del knob
    if (!isMouseDown)
    {
        g.setColour (juce::Colours::black.withAlpha (0.5f));
        g.fillEllipse (cx - radius - 2, cy - radius + 2, radius * 2, radius * 2);
    }

    // Track background (círculo completo)
    g.setColour (MhatColors::knobTrackBg);
    g.drawEllipse (cx - radius, cy - radius, radius * 2, radius * 2, trackWidth);

    // Track value (arco)
    g.setColour (isMouseDown ? MhatColors::accentSecondary : MhatColors::knobTrackValue);
    juce::Path valueArc;
    valueArc.addCentredArc (cx, cy, radius, radius, 0, startAngle, angle, true);
    g.strokePath (valueArc, juce::PathStrokeType (trackWidth, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

    // Glow en el track value si hover
    if (isMouseOver && !isMouseDown)
    {
        g.setColour (MhatColors::accentGlow);
        g.strokePath (valueArc, juce::PathStrokeType (trackWidth * 1.5f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
    }

    // Indicador (línea radial)
    const float indicatorLen = radius * 0.85f;
    const float ix1 = cx + std::cos (angle) * (radius * 0.15f);
    const float iy1 = cy + std::sin (angle) * (radius * 0.15f);
    const float ix2 = cx + std::cos (angle) * indicatorLen;
    const float iy2 = cy + std::sin (angle) * indicatorLen;

    g.setColour (MhatColors::accentPrimary);
    g.drawLine (ix1, iy1, ix2, iy2, trackWidth * 0.7f);

    // Centro del knob
    g.setColour (MhatColors::backgroundSecondary);
    g.fillEllipse (cx - innerRadius, cy - innerRadius, innerRadius * 2, innerRadius * 2);

    // Anillo central
    g.setColour (MhatColors::borderPrimary);
    g.drawEllipse (cx - innerRadius, cy - innerRadius, innerRadius * 2, innerRadius * 2, 1.0f);

    // Label (nombre parámetro) - opcional
    if (label.isNotEmpty())
    {
        g.setColour (MhatColors::textSecondary);
        g.setFont (fontSmall);
        juce::Rectangle<float> labelBounds (cx - radius, cy + radius + 4, radius * 2, 16);
        g.drawFittedText (label, labelBounds, juce::Justification::centred, 1);
    }

    // Value text - opcional
    if (valueText.isNotEmpty())
    {
        g.setColour (MhatColors::accentPrimary);
        g.setFont (fontBold);
        juce::Rectangle<float> valueBounds (cx - radius, cy + radius + 18, radius * 2, 20);
        g.drawFittedText (valueText, valueBounds, juce::Justification::centred, 1);
    }
}

void MhatLookAndFeel::drawMhatMeter (juce::Graphics& g, const juce::Rectangle<int>& bounds,
                                     float peakLevel, float rmsLevel, float grLevel,
                                     bool vertical)
{
    const float corner = 2.0f;
    juce::Rectangle<float> b (bounds.toFloat().reduced (1, 1));

    // Background
    g.setColour (MhatColors::waveformBg);
    g.fillRoundedRectangle (b, corner);

    if (vertical)
    {
        const float h = b.getHeight();
        // RMS
        float rmsY = b.getBottom() - h * rmsLevel;
        g.setColour (MhatColors::meterRMS);
        g.fillRoundedRectangle (b.getX(), rmsY, b.getWidth(), h * rmsLevel, corner);

        // Peak
        float peakY = b.getBottom() - h * peakLevel;
        float peakH = 3.0f;
        g.setColour (MhatColors::meterLevel (peakLevel));
        g.fillRoundedRectangle (b.getX(), peakY - peakH * 0.5f, b.getWidth(), peakH, corner);

        // GR overlay (desde arriba hacia abajo)
        if (grLevel > 0)
        {
            float grH = h * grLevel;
            g.setColour (MhatColors::meterGR.withAlpha (0.6f));
            g.fillRoundedRectangle (b.getX(), b.getY(), b.getWidth(), grH, corner);
        }
    }
    else
    {
        const float w = b.getWidth();
        // RMS
        g.setColour (MhatColors::meterRMS);
        g.fillRoundedRectangle (b.getX(), b.getY(), w * rmsLevel, b.getHeight(), corner);

        // Peak
        float peakX = b.getX() + w * peakLevel;
        float peakW = 3.0f;
        g.setColour (MhatColors::meterLevel (peakLevel));
        g.fillRoundedRectangle (peakX - peakW * 0.5f, b.getY(), peakW, b.getHeight(), corner);

        // GR
        if (grLevel > 0)
        {
            float grW = w * grLevel;
            g.setColour (MhatColors::meterGR.withAlpha (0.6f));
            g.fillRoundedRectangle (b.getRight() - grW, b.getY(), grW, b.getHeight(), corner);
        }
    }

    // Borde
    g.setColour (MhatColors::borderPrimary);
    g.drawRoundedRectangle (b, corner, 1.0f);
}

void MhatLookAndFeel::drawWaveform (juce::Graphics& g, const juce::Rectangle<int>& bounds,
                                    const juce::AudioBuffer<float>* buffer,
                                    float zoomFactor, float scrollPos,
                                    float playheadPos, const juce::Range<float>& selection)
{
    const float corner = 2.0f;
    juce::Rectangle<float> b (bounds.toFloat().reduced (1, 1));

    // Background
    g.setColour (MhatColors::waveformBg);
    g.fillRoundedRectangle (b, corner);

    // Grid lines (opcional)
    g.setColour (MhatColors::waveformOutline.withAlpha (0.3f));
    for (int i = 1; i < 4; ++i)
    {
        float y = b.getY() + b.getHeight() * i * 0.25f;
        g.drawLine (b.getX(), y, b.getRight(), y, 0.5f);
    }

    if (buffer != nullptr && buffer->getNumSamples() > 0)
    {
        const int numChannels = buffer->getNumChannels();
        const int numSamples = buffer->getNumSamples();
        const int samplesPerPixel = juce::jmax (1, (int) (numSamples / (b.getWidth() * zoomFactor)));
        const int startSample = (int) (scrollPos * numSamples);

        // Waveform path
        juce::Path waveformPath;
        waveformPath.startNewSubPath (b.getX(), b.getCentreY());

        for (int x = 0; x < b.getWidth(); ++x)
        {
            const int sampleIdx = startSample + (int) (x * samplesPerPixel * zoomFactor);
            if (sampleIdx >= numSamples) break;

            float maxVal = 0.0f;
            for (int ch = 0; ch < numChannels; ++ch)
                maxVal = juce::jmax (maxVal, std::abs (buffer->getReadPointer (ch)[sampleIdx]));

            float y = b.getCentreY() - maxVal * b.getHeight() * 0.45f;
            waveformPath.lineTo (b.getX() + x, y);
        }

        // Mirror below center
        juce::Path mirroredPath = waveformPath;
        mirroredPath.scale (1.0f, -1.0f, b.getCentreX(), b.getCentreY());

        // Fill
        juce::Path fillPath = waveformPath;
        fillPath.addPath (mirroredPath);
        fillPath.closeSubPath();

        g.setColour (MhatColors::waveformFill);
        g.fillPath (fillPath);

        // Outline
        g.setColour (MhatColors::accentPrimary);
        g.strokePath (waveformPath, juce::PathStrokeType (1.5f));
        g.strokePath (mirroredPath, juce::PathStrokeType (1.5f));
    }

    // Selection
    if (selection.getLength() > 0)
    {
        float selX = b.getX() + b.getWidth() * selection.getStart();
        float selW = b.getWidth() * selection.getLength();
        g.setColour (MhatColors::waveformSelection);
        g.fillRect (selX, b.getY(), selW, b.getHeight());
    }

    // Playhead
    if (playheadPos >= 0 && playheadPos <= 1)
    {
        float phX = b.getX() + b.getWidth() * playheadPos;
        g.setColour (MhatColors::waveformCursor);
        g.drawLine (phX, b.getY(), phX, b.getBottom(), 2.0f);
        // Triángulo arriba
        juce::Path tri;
        tri.startNewSubPath (phX, b.getY());
        tri.lineTo (phX - 4, b.getY() + 8);
        tri.lineTo (phX + 4, b.getY() + 8);
        tri.closeSubPath();
        g.fillPath (tri);
    }

    // Border
    g.setColour (MhatColors::waveformOutline);
    g.drawRoundedRectangle (b, corner, 1.0f);
}

void MhatLookAndFeel::drawMidiNote (juce::Graphics& g, const juce::Rectangle<float>& bounds,
                                    float velocity01, bool selected, bool muted,
                                    bool isDrumNote)
{
    juce::Rectangle<float> noteBounds = bounds.reduced (1, 1);
    const float corner = isDrumNote ? 2.0f : 3.0f;

    // Color por velocity
    juce::Colour noteColor;
    if (velocity01 < 0.4f) noteColor = MhatColors::midiVelocityLow;
    else if (velocity01 < 0.75f) noteColor = MhatColors::midiVelocityMid;
    else noteColor = MhatColors::midiVelocityHigh;

    if (muted) noteColor = MhatColors::midiNoteMuted;
    if (selected) noteColor = MhatColors::midiNoteSelected;

    // Fill
    g.setColour (noteColor.withAlpha (muted ? 0.5f : 0.9f));
    g.fillRoundedRectangle (noteBounds, corner);

    // Outline
    if (selected)
        g.setColour (MhatColors::accentPrimary);
    else
        g.setColour (noteColor.darker (0.3f).withAlpha (0.8f));
    g.drawRoundedRectangle (noteBounds, corner, selected ? 2.0f : 1.0f);

    // Velocity indicator (pequeña barra abajo)
    if (!muted && velocity01 > 0)
    {
        float velH = 2.0f;
        float velW = noteBounds.getWidth() * velocity01;
        g.setColour (noteColor.brighter (0.2f));
        g.fillRect (noteBounds.getX(), noteBounds.getBottom() - velH, velW, velH);
    }
}