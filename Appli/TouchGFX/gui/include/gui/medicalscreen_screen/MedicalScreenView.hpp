#ifndef MEDICALSCREENVIEW_HPP
#define MEDICALSCREENVIEW_HPP

#include <gui_generated/medicalscreen_screen/MedicalScreenViewBase.hpp>
#include <gui/medicalscreen_screen/MedicalScreenPresenter.hpp>

class MedicalScreenView : public MedicalScreenViewBase
{
public:
    MedicalScreenView();
    virtual ~MedicalScreenView() {}
    virtual void setupScreen();
    virtual void tearDownScreen();

    virtual void handleTickEvent() override;

protected:
    uint16_t tickCounter;

    // Baseline physiological values
    int currentHR;
    int currentSpO2;
    int currentRESP;

    // State control flag for start/stop toggle
    bool isGraphRunning;

    // Waveform generators
    float generateECGPoint(uint16_t tick, float factor);
    float generateSpO2Point(uint16_t tick, float factor);
    float generateRESPPoint(uint16_t tick, float factor);

    // Refresh HR / SpO2 / RESP numeric readouts
    void updateReadouts();

    void syncPageIndicator();
    uint8_t lastSelectedPage;

    // Uptime clock (digitalClock1 = HH:MM:SS, optional days label)
    uint32_t lastClockSecond;
    void updateClock(bool force);

    // Callback for all buttons
    touchgfx::Callback<MedicalScreenView, const touchgfx::AbstractButton&> buttonCallbackCustom;
    void buttonCallbackHandler(const touchgfx::AbstractButton& src);

    // Display control functions for buttons
    void showNibpInterval(uint8_t index);
    void showWaveSpeed(uint8_t index);
};

#endif // MEDICALSCREENVIEW_HPP
