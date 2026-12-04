#include <gui/industrialscreen_screen/IndustrialScreenView.hpp>

IndustrialScreenView::IndustrialScreenView()
    : controlCallback(this, &IndustrialScreenView::controlButtonHandler),
      sliderCallback(this, &IndustrialScreenView::sliderValueChanged),
      progressRunning(false),
      resetAnimating(false),
      progressValue(0.0f),
      resetStepPerTick(0.0f),
      resetTicksRemaining(0),
      lastSelectedPage(255) // force sync on first tick
{

}

void IndustrialScreenView::setupScreen()
{
    IndustrialScreenViewBase::setupScreen();

    // Re-point these buttons at our own handler, overriding the
    // Designer-generated actions set in IndustrialScreenViewBase's constructor.
    ValveOpen_button.setAction(controlCallback);
    ValveClose_button.setAction(controlCallback);
    Reset_button.setAction(controlCallback);
    button1.setAction(controlCallback);
    button1_1.setAction(controlCallback);
    button1_2.setAction(controlCallback);

    // Mirror each slider's live value into its paired TextProgress widget.
    slider1.setNewValueCallback(sliderCallback);         // -> textProgress2_1
    slider1_1.setNewValueCallback(sliderCallback);        // -> textProgress2
    slider1_2.setNewValueCallback(sliderCallback);        // -> textProgress2_1_1
    slider1_1_1.setNewValueCallback(sliderCallback);      // -> textProgress2_2
    slider1_2_1.setNewValueCallback(sliderCallback);      // -> textProgress2_1_1_1
    slider1_1_1_1.setNewValueCallback(sliderCallback);    // -> textProgress2_2_1

    syncIndicators();
    syncPageIndicator();
}

void IndustrialScreenView::tearDownScreen()
{
    IndustrialScreenViewBase::tearDownScreen();
}

void IndustrialScreenView::handleTickEvent()
{
    IndustrialScreenViewBase::handleTickEvent();

    if (progressRunning)
    {
        progressValue += 1.0f; // increment rate; tune to taste
        if (progressValue > 100.0f)
        {
            progressValue = 100.0f; // clamp; use "= 0.0f" instead to wrap/loop
        }
    }
    else if (resetAnimating)
    {
        progressValue += resetStepPerTick;
        resetTicksRemaining--;
        if (resetTicksRemaining <= 0)
        {
            progressValue = 0.0f;
            resetAnimating = false;
        }
    }

    syncIndicators();
    syncPageIndicator();
}

void IndustrialScreenView::syncIndicators()
{
    int v = (int)(progressValue + 0.5f);

    imageProgress1.setValue(v);
    imageProgress1.invalidate();

    textProgress1.setValue(v);
    textProgress1.invalidate();

    // y=516 at value 0, y=280 at value 100 (matches original Designer targets)
    int16_t y = (int16_t)(516.0f - (2.40f * progressValue) + 0.5f);
    image5.setXY(498, y);
    image5.invalidate();
}

void IndustrialScreenView::syncPageIndicator()
{
    uint8_t page = swipeContainer1.getSelectedPage();

    if (page == lastSelectedPage)
    {
        return; // nothing changed, skip redundant invalidates
    }
    lastSelectedPage = page;

    // Default visibility updates when switching pages
    image3.setVisible(page == 0);
    image3.invalidate();
    image6.setVisible(page == 0);
    image6_1.setVisible(page == 0);
    image6_2.setVisible(page == 0);
    image6.invalidate();
    image6_1.invalidate();
    image6_2.invalidate();

    image3_1.setVisible(page == 1);
    image3_1.invalidate();
    image6_3.setVisible(page == 1);
    image6_1_1.setVisible(page == 1);
    image6_2_1.setVisible(page == 1);
    image6_3.invalidate();
    image6_1_1.invalidate();
    image6_2_1.invalidate();

    image3_2.setVisible(page == 2);
    image3_2.invalidate();
    image6_4.setVisible(page == 2);
    image6_1_2.setVisible(page == 2);
    image6_2_2.setVisible(page == 2);
    image6_4.invalidate();
    image6_1_2.invalidate();
    image6_2_2.invalidate();
}

void IndustrialScreenView::controlButtonHandler(const touchgfx::AbstractButton& src)
{
    uint8_t page = swipeContainer1.getSelectedPage();

    if (&src == &ValveOpen_button)
    {
        resetAnimating = false;
        progressRunning = true;
    }
    else if (&src == &ValveClose_button)
    {
        progressRunning = false;
    }
    else if (&src == &Reset_button)
    {
        progressRunning = false;
        resetAnimating = true;
        resetTicksRemaining = 60;
        resetStepPerTick = (0.0f - progressValue) / 60.0f;
    }
    else if (&src == &button1)
    {
        swipeContainer1.setSelectedPage(0);

        if (page == 0)
        {
            image3.setVisible(true);
            image3.invalidate();

            image6.setVisible(true);
            image6.invalidate();
        }
    }
    else if (&src == &button1_1)
    {
        swipeContainer1.setSelectedPage(1);

        if (page == 1)
        {
            image3_1.setVisible(true);
            image3_1.invalidate();

            image6_1.setVisible(true);
            image6_1.invalidate();
        }
    }
    else if (&src == &button1_2)
    {
        swipeContainer1.setSelectedPage(2);

        if (page == 2)
        {
            image3_2.setVisible(true); // image3_2 is the member variable name in IndustrialScreenViewBase
            image3_2.invalidate();

            image6_2.setVisible(true);
            image6_2.invalidate();
        }
    }
}

void IndustrialScreenView::sliderValueChanged(const touchgfx::Slider& src, int value)
{
    if (&src == &slider1)
    {
        textProgress2_1.setValue(value);
        textProgress2_1.invalidate();
    }
    else if (&src == &slider1_1)
    {
        textProgress2.setValue(value);
        textProgress2.invalidate();
    }
    else if (&src == &slider1_2)
    {
        textProgress2_1_1.setValue(value);
        textProgress2_1_1.invalidate();
    }
    else if (&src == &slider1_1_1)
    {
        textProgress2_2.setValue(value);
        textProgress2_2.invalidate();
    }
    else if (&src == &slider1_2_1)
    {
        textProgress2_1_1_1.setValue(value);
        textProgress2_1_1_1.invalidate();
    }
    else if (&src == &slider1_1_1_1)
    {
        textProgress2_2_1.setValue(value);
        textProgress2_2_1.invalidate();
    }
}
