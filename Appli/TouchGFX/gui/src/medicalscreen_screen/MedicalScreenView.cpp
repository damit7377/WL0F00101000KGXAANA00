#include <gui/medicalscreen_screen/MedicalScreenView.hpp>
#include <touchgfx/Unicode.hpp>
#include <cmath>
#include <cstdlib>
#include "main.h"

// Set to 1 AFTER adding a Text Area named "daysText" (one wildcard) in TouchGFX Designer
// and regenerating code. Leave at 0 until then so the project still compiles.
#define MEDICAL_DAYS_LABEL 1

// ---------------------------------------------------------------------------
// Uptime tracking (milliseconds since boot, survives screen changes, handles
// the 32-bit HAL_GetTick() wrap at ~49.7 days by accumulating into 64 bits)
// ---------------------------------------------------------------------------
#ifdef SIMULATOR
static uint32_t getTickMs()
{
    static uint32_t simMs = 0;
    simMs += 16;                    // roughly one call per 60 Hz frame
    return simMs;
}
#else
extern "C" uint32_t HAL_GetTick(void);
static uint32_t getTickMs()
{
    return HAL_GetTick();
}
#endif

static uint64_t s_uptimeMs     = 0;
static uint32_t s_lastTickMs   = 0;
static bool     s_uptimeInited = false;

#if defined(FRAME_RATE_GPIO_Port) && defined(FRAME_RATE_Pin)
static void transitionProfileMarkerPulse()
{
    HAL_GPIO_WritePin(FRAME_RATE_GPIO_Port, FRAME_RATE_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(FRAME_RATE_GPIO_Port, FRAME_RATE_Pin, GPIO_PIN_SET);
}
#else
static void transitionProfileMarkerPulse()
{
}
#endif

static uint32_t getUptimeSeconds()
{
    uint32_t now = getTickMs();
    if (!s_uptimeInited)
    {
        s_uptimeInited = true;
        s_uptimeMs = now;                               // time since boot
    }
    else
    {
        s_uptimeMs += (uint32_t)(now - s_lastTickMs);   // wrap-safe delta
    }
    s_lastTickMs = now;
    return (uint32_t)(s_uptimeMs / 1000U);
}

MedicalScreenView::MedicalScreenView()
    : tickCounter(0), currentHR(60), currentSpO2(98), currentRESP(15), isGraphRunning(true),
      lastSelectedPage(255),
      lastClockSecond(0xFFFFFFFFU),
      buttonCallbackCustom(this, &MedicalScreenView::buttonCallbackHandler)
{
    transitionProfileMarkerPulse(); // Marker 1: derived ctor body reached
}

void MedicalScreenView::setupScreen()
{
    transitionProfileMarkerPulse(); // Marker 2: setupScreen start
    MedicalScreenViewBase::setupScreen();

    // Render-time A/B test: use one-pixel graph lines instead of the generated width of two.
    dynamicGraph1Line1.setLineWidth(1);
    dynamicGraph2Line1.setLineWidth(1);
    dynamicGraph3Line1.setLineWidth(1);
    dynamicGraph1.setAlpha(255);
    dynamicGraph2.setAlpha(255);
    dynamicGraph3.setAlpha(255);

    // Clear generated graph points for render-time A/B testing.
    dynamicGraph1.clear();
    dynamicGraph2.clear();
    dynamicGraph3.clear();

    // Initial dot synchronization on launch
    syncPageIndicator();

    // Start in whatever state the toggle button is in
    isGraphRunning = toggleButton1.getState();

    // Show initial readouts
    textProgress1.setValue(currentHR);
    textProgress1_1.setValue(currentSpO2);
    textProgress1_2.setValue(currentRESP);

    // Hook up all buttons with custom callback
    button3.setAction(buttonCallbackCustom);
    button3_1.setAction(buttonCallbackCustom);
    button3_2.setAction(buttonCallbackCustom);
    button4.setAction(buttonCallbackCustom);
    button4_1.setAction(buttonCallbackCustom);
    button4_2.setAction(buttonCallbackCustom);
    toggleButton1.setAction(buttonCallbackCustom);

    // Default selection matches the Designer layout (middle state visible)
    showNibpInterval(1);
    showWaveSpeed(1);

    // Clock shows uptime as HH:MM:SS (24-hour, no AM/PM)
    digitalClock1.setDisplayMode(touchgfx::DigitalClock::DISPLAY_24_HOUR);
    updateClock(true);
    transitionProfileMarkerPulse(); // Marker 3: setupScreen end
}

void MedicalScreenView::updateClock(bool force)
{
    uint32_t totalSec = getUptimeSeconds();

    if (!force && totalSec == lastClockSecond)
    {
        return;     // only redraw once per second
    }
    lastClockSecond = totalSec;

    uint32_t days = totalSec / 86400U;
    uint8_t  hh   = (uint8_t)((totalSec / 3600U) % 24U);
    uint8_t  mm   = (uint8_t)((totalSec / 60U) % 60U);
    uint8_t  ss   = (uint8_t)(totalSec % 60U);

    if (digitalClock1.isVisible())
    {
        digitalClock1.setTime24Hour(hh, mm, ss);
        digitalClock1.invalidate();
    }

#if MEDICAL_DAYS_LABEL
    if (daysText.isVisible())
    {
        touchgfx::Unicode::snprintf(daysTextBuffer, DAYSTEXT_SIZE, "%u", (unsigned int)days);
        daysText.invalidate();
    }
#else
    (void)days;
#endif
}

void MedicalScreenView::buttonCallbackHandler(const touchgfx::AbstractButton& src)
{
    // Handle button3, button3_1, button3_2 for NIBP interval selection
    if (&src == &button3)        { showNibpInterval(0); }
    else if (&src == &button3_1) { showNibpInterval(1); }
    else if (&src == &button3_2) { showNibpInterval(2); }
    // Handle button4, button4_1, button4_2 for wave speed selection
    else if (&src == &button4)   { showWaveSpeed(0); }
    else if (&src == &button4_1) { showWaveSpeed(1); }
    else if (&src == &button4_2) { showWaveSpeed(2); }
    // Handle toggleButton1 for graph start/stop
    else if (&src == &toggleButton1)
    {
        isGraphRunning = toggleButton1.getState();
        if (isGraphRunning)
        {
            updateReadouts();
        }
    }
}

void MedicalScreenView::showNibpInterval(uint8_t index)
{
    image6.setVisible(index == 0);
    image6_1.setVisible(index == 1);
    image6_2.setVisible(index == 2);

    image6.invalidate();
    image6_1.invalidate();
    image6_2.invalidate();
}

void MedicalScreenView::showWaveSpeed(uint8_t index)
{
    image7.setVisible(index == 0);
    image7_1.setVisible(index == 1);
    image7_2.setVisible(index == 2);

    image7.invalidate();
    image7_1.invalidate();
    image7_2.invalidate();
}

void MedicalScreenView::syncPageIndicator()
{
    uint8_t page = swipeContainer1.getSelectedPage();

    if (page == lastSelectedPage)
    {
        return;
    }
    lastSelectedPage = page;

    // Page 1 (Quick Control - image5)
    Active_dot_image.setVisible(page == 1);
    Inactive_dot_image.setVisible(page == 1);
    Active_dot_image.invalidate();
    Inactive_dot_image.invalidate();

    // Page 0 (Patient Info - image2)
    Active_dot_image_1.setVisible(page == 0);
    Inactive_dot_image_1.setVisible(page == 0);
    Active_dot_image_1.invalidate();
    Inactive_dot_image_1.invalidate();
}

void MedicalScreenView::tearDownScreen()
{
    MedicalScreenViewBase::tearDownScreen();
}

void MedicalScreenView::updateReadouts()
{
    // HR: 60 +/- 3
    currentHR = 60 + (rand() % 7 - 3);
    if (textProgress1.isVisible())
    {
        textProgress1.setValue(currentHR);
        textProgress1.invalidate();
    }

    // SpO2: 98 +/- 2 (capped at 100)
    currentSpO2 = 98 + (rand() % 5 - 2);
    if (currentSpO2 > 100) currentSpO2 = 100;
    if (textProgress1_1.isVisible())
    {
        textProgress1_1.setValue(currentSpO2);
        textProgress1_1.invalidate();
    }

    // RESP: 15 +/- 1
    currentRESP = 15 + (rand() % 3 - 1);
    if (textProgress1_2.isVisible())
    {
        textProgress1_2.setValue(currentRESP);
        textProgress1_2.invalidate();
    }
}

void MedicalScreenView::handleTickEvent()
{
    MedicalScreenViewBase::handleTickEvent();

    // Dynamically update dots when the swipe container changes pages
    syncPageIndicator();

    // Clock keeps running even when the graphs are stopped
    updateClock(false);

    // Detect toggle changes (start/stop)
    bool running = toggleButton1.getState();
    if (running != isGraphRunning)
    {
        isGraphRunning = running;
        if (isGraphRunning)
        {
            // Refresh numbers immediately on START
            updateReadouts();
        }
    }

    // STOP: freeze graphs and readouts exactly where they are
    if (!isGraphRunning)
    {
        return;
    }

    tickCounter++;

    if (tickCounter % 2 == 0)
    {
        if (dynamicGraph1.isVisible() ||
            dynamicGraph2.isVisible() ||
            dynamicGraph3.isVisible())
        {
            // Continuous variation factor (+/-5%)
            float variation1 = 1.0f + 0.05f * sinf(tickCounter * 0.02f);
            float variation2 = 1.0f + 0.05f * cosf(tickCounter * 0.015f);
            float variation3 = 1.0f + 0.05f * sinf(tickCounter * 0.01f);

            // Add points only while at least one graph is visible.
            dynamicGraph1.addDataPoint(generateECGPoint(tickCounter, variation1));
            dynamicGraph2.addDataPoint(generateSpO2Point(tickCounter, variation2));
            dynamicGraph3.addDataPoint(generateRESPPoint(tickCounter, variation3));
        }

        // Periodically update numerical readouts
        if (tickCounter % 60 == 0)
        {
            updateReadouts();
        }
    }
}

// ECG Generator
float MedicalScreenView::generateECGPoint(uint16_t tick, float factor)
{
    uint16_t phase = tick % 60;
    float ecg = 50.0f;

    if (phase >= 6 && phase <= 12) {
        ecg += (8.0f * factor) * sinf((phase - 6) * 3.14159f / 6.0f);
    } else if (phase == 15) {
        ecg -= (8.0f * factor);
    } else if (phase == 16) {
        ecg += (42.0f * factor);
    } else if (phase == 17) {
        ecg -= (16.0f * factor);
    } else if (phase >= 25 && phase <= 37) {
        ecg += (10.0f * factor) * sinf((phase - 25) * 3.14159f / 12.0f);
    }

    return ecg;
}

// SpO2 Generator
float MedicalScreenView::generateSpO2Point(uint16_t tick, float factor)
{
    uint16_t phase = tick % 60;
    float spo2 = 20.0f;

    if (phase < 20) {
        spo2 += (65.0f * factor) * sinf(phase * 3.14159f / 20.0f);
    } else if (phase >= 20 && phase <= 32) {
        spo2 += (22.0f * factor) * sinf((phase - 20) * 3.14159f / 12.0f);
    }

    return spo2;
}

// RESP Generator
float MedicalScreenView::generateRESPPoint(uint16_t tick, float factor)
{
    float phase = (tick % 240) * (2.0f * 3.14159f / 240.0f);
    return 50.0f + (25.0f * factor) * sinf(phase);
}
