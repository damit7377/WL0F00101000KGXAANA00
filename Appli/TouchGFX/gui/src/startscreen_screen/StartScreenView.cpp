#include <gui/startscreen_screen/StartScreenView.hpp>

StartScreenView::StartScreenView()
{

}

void StartScreenView::setupScreen()
{
    StartScreenViewBase::setupScreen();
    tickCounter = 0;
}

void StartScreenView::tearDownScreen()
{
    StartScreenViewBase::tearDownScreen();
}

void StartScreenView::handleTickEvent()
{
	tickCounter++;
	if (tickCounter >= SWITCH_DELAY_TICKS)
	{
		application().gotoMenuScreenScreenNoTransition();
	}
}
