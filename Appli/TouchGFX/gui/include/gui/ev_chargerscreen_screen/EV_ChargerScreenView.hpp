#ifndef EV_CHARGERSCREENVIEW_HPP
#define EV_CHARGERSCREENVIEW_HPP

#include <gui_generated/ev_chargerscreen_screen/EV_ChargerScreenViewBase.hpp>
#include <gui/ev_chargerscreen_screen/EV_ChargerScreenPresenter.hpp>

// ---------------------------------------------------------------------------
// Diagnostic: 1 = hide image5 / image2 (the "cover" images) so that anything
// hidden underneath them becomes visible. If a needle sweeps around while
// charging, the gauge's needle is being rendered every step (see notes).
// Leave at 0 for normal operation.
// ---------------------------------------------------------------------------
#ifndef FLICKER_TEST_REVEAL_NEEDLE
#define FLICKER_TEST_REVEAL_NEEDLE 0
#endif

// ---------------------------------------------------------------------------
// 0 = the ring is the Designer Gauge widget named gauge1 (current layout)
// 1 = the ring is a Designer Circle Progress widget named circleProgress1
//     (no needle). Do the Designer change first, then set this to 1.
// ---------------------------------------------------------------------------
#ifndef CHARGE_RING_IS_CIRCLEPROGRESS
#define CHARGE_RING_IS_CIRCLEPROGRESS 0
#endif

#if CHARGE_RING_IS_CIRCLEPROGRESS
#define CHARGE_RING circleProgress1
#else
#define CHARGE_RING gauge1
#endif

class EV_ChargerScreenView : public EV_ChargerScreenViewBase
{
public:
    EV_ChargerScreenView();
    virtual ~EV_ChargerScreenView() {}
    virtual void setupScreen() override;
    virtual void tearDownScreen() override;
    virtual void handleTickEvent() override;

protected:
    // Virtual handler for toggleButton1
    virtual void chargingToggleHandler() override;

    // Virtual handler for slider1
    virtual void sliderValueChangeHandler(int value) override;

    // Helper function to update the wildcard text area directly
    void updateSliderValueText(int value);

    void syncPageIndicator();
    uint8_t lastSelectedPage;

private:
    // Pushes a charge value to the ring + percentage text, in the same frame, only if it changed
    void applyChargeValue(uint8_t value);
    void updatePercentText(uint8_t value);

    // Drop the two full-screen underlay boxes (__background, box1) at runtime.
    // Only safe while EV_Charger_image is fully opaque and covers 1280x800.
    static const bool REMOVE_UNDERLAY_BOXES = true;

    static const uint16_t TICKS_PER_STEP = 10;
    static const int SLIDER_MIN_VALUE = 6;
    static const int SLIDER_MAX_VALUE = 32;

    // Buffer for sliderValue_textArea wildcard string
    static const uint16_t SLIDER_VALUE_BUFFER_SIZE = 10;
    touchgfx::Unicode::UnicodeChar sliderValueBuffer[SLIDER_VALUE_BUFFER_SIZE];

    bool charging;
    uint16_t tickCounter;
    uint8_t chargePercentage;
    uint8_t lastChargePercentage;  // Last value pushed to the widgets (0xFF = nothing pushed yet)
};

#endif // EV_CHARGERSCREENVIEW_HPP
