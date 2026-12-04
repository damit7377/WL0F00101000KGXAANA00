#ifndef EV_CHARGERSCREENPRESENTER_HPP
#define EV_CHARGERSCREENPRESENTER_HPP

#include <gui/model/ModelListener.hpp>
#include <mvp/Presenter.hpp>

using namespace touchgfx;

class EV_ChargerScreenView;

class EV_ChargerScreenPresenter : public touchgfx::Presenter, public ModelListener
{
public:
    EV_ChargerScreenPresenter(EV_ChargerScreenView& v);

    /**
     * The activate function is called automatically when this screen is "switched in"
     * (ie. made active). Initialization logic can be placed here.
     */
    virtual void activate();

    /**
     * The deactivate function is called automatically when this screen is "switched out"
     * (ie. made inactive). Teardown functionality can be placed here.
     */
    virtual void deactivate();

    virtual ~EV_ChargerScreenPresenter() {}

private:
    EV_ChargerScreenPresenter();

    EV_ChargerScreenView& view;
};

#endif // EV_CHARGERSCREENPRESENTER_HPP
