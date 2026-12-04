#ifndef INDUSTRIALSCREENVIEW_HPP
#define INDUSTRIALSCREENVIEW_HPP

#include <gui_generated/industrialscreen_screen/IndustrialScreenViewBase.hpp>
#include <gui/industrialscreen_screen/IndustrialScreenPresenter.hpp>

class IndustrialScreenView : public IndustrialScreenViewBase
{
public:
    IndustrialScreenView();
    virtual ~IndustrialScreenView() {}
    virtual void setupScreen();
    virtual void tearDownScreen();
    virtual void handleTickEvent();

protected:
    void controlButtonHandler(const touchgfx::AbstractButton& src);
    void syncIndicators();
    void syncPageIndicator();
    void sliderValueChanged(const touchgfx::Slider& src, int value);

    touchgfx::Callback<IndustrialScreenView, const touchgfx::AbstractButton&> controlCallback;
    touchgfx::Callback<IndustrialScreenView, const touchgfx::Slider&, int> sliderCallback;

    bool  progressRunning;   // true while continuously counting up (valve open)
    bool  resetAnimating;    // true while ramping down to 0 on reset
    float progressValue;     // single source of truth, 0..100
    float resetStepPerTick;
    int   resetTicksRemaining;

    uint8_t lastSelectedPage;
};

#endif // INDUSTRIALSCREENVIEW_HPP
