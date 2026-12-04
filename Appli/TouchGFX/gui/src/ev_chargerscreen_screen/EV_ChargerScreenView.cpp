#include <gui/ev_chargerscreen_screen/EV_ChargerScreenView.hpp>
#include <touchgfx/Unicode.hpp>

EV_ChargerScreenView::EV_ChargerScreenView() :
    lastSelectedPage(0xFF),
    charging(false),
    tickCounter(0),
    chargePercentage(0),
    lastChargePercentage(0xFF)   // 0xFF forces the first applyChargeValue() to go through
{
    sliderValueBuffer[0] = 0;
}

void EV_ChargerScreenView::setupScreen()
{
    EV_ChargerScreenViewBase::setupScreen();

    if (REMOVE_UNDERLAY_BOXES)
    {
        // Both are fully hidden by EV_Charger_image anyway; removing them cuts
        // framebuffer writes on every redraw.
        remove(box1);
        remove(__background);
    }

#if FLICKER_TEST_REVEAL_NEEDLE
    image5.setVisible(false);
    image2.setVisible(false);
#endif

    // Attach buffer to sliderValue_textArea
    sliderValue_textArea.setWildcard(sliderValueBuffer);

    // Reset charging simulation values
    charging = false;
    chargePercentage = 0;
    tickCounter = 0;
    lastChargePercentage = 0xFF;

    // Synchronize starting values of the ring and the percentage text
    applyChargeValue(0);

    // Display slider1's initial value (24) directly
    updateSliderValueText(slider1.getValue());

    // Force the page dots to be evaluated once
    lastSelectedPage = 0xFF;
    syncPageIndicator();
}

void EV_ChargerScreenView::tearDownScreen()
{
    EV_ChargerScreenViewBase::tearDownScreen();
}

void EV_ChargerScreenView::applyChargeValue(uint8_t value)
{
    // Skip redundant updates
    if (value == lastChargePercentage)
    {
        return;
    }
    lastChargePercentage = value;

    // Ring and text change in the SAME frame, so TouchGFX merges them into one
    // redraw pass instead of two. setValue() already invalidates what changed.
    CHARGE_RING.setValue(value);
    updatePercentText(value);
}

void EV_ChargerScreenView::updatePercentText(uint8_t value)
{
    // Uses the buffer that Designer already attached to percentText_textArea
    Unicode::snprintf(percentText_textAreaBuffer, PERCENTTEXT_TEXTAREA_SIZE, "%d", value);
    percentText_textArea.invalidate();
}

void EV_ChargerScreenView::chargingToggleHandler()
{
    charging = toggleButton1.getState();
    tickCounter = 0;

    if (charging)
    {
        // Restart from zero if the previous run finished
        if (chargePercentage >= 100)
        {
            chargePercentage = 0;
            applyChargeValue(0);
        }
    }
}

void EV_ChargerScreenView::sliderValueChangeHandler(int value)
{
    if (value < SLIDER_MIN_VALUE)
    {
        value = SLIDER_MIN_VALUE;
    }
    else if (value > SLIDER_MAX_VALUE)
    {
        value = SLIDER_MAX_VALUE;
    }

    updateSliderValueText(value);
}

void EV_ChargerScreenView::updateSliderValueText(int value)
{
    // Write raw integer directly to string buffer with no percentage scaling
    Unicode::snprintf(sliderValueBuffer, SLIDER_VALUE_BUFFER_SIZE, "%d", value);
    sliderValue_textArea.invalidate();
}

void EV_ChargerScreenView::syncPageIndicator()
{
    uint8_t page = swipeContainer1.getSelectedPage();

    if (page == lastSelectedPage)
    {
        return;
    }
    lastSelectedPage = page;

    Active_dot_image.setVisible(page == 1);
    Inactive_dot_image.setVisible(page == 1);
    Active_dot_image.invalidate();
    Inactive_dot_image.invalidate();

    Active_dot_image_1.setVisible(page == 0);
    Inactive_dot_image_1.setVisible(page == 0);
    Active_dot_image_1.invalidate();
    Inactive_dot_image_1.invalidate();
}

void EV_ChargerScreenView::handleTickEvent()
{
    // Cheap (no invalidate unless the page really changed), so it runs every tick
    syncPageIndicator();

    if (!charging)
    {
        return;
    }

    tickCounter++;
    if (tickCounter < TICKS_PER_STEP)
    {
        return;
    }
    tickCounter = 0;

    if (chargePercentage >= 100)
    {
        charging = false;
        toggleButton1.forceState(false);
        toggleButton1.invalidate();
        return;
    }

    chargePercentage++;
    applyChargeValue(chargePercentage);
}
