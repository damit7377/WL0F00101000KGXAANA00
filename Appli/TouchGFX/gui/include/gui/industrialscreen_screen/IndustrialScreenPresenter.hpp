#ifndef INDUSTRIALSCREENPRESENTER_HPP
#define INDUSTRIALSCREENPRESENTER_HPP

#include <gui/model/ModelListener.hpp>
#include <mvp/Presenter.hpp>

using namespace touchgfx;

class IndustrialScreenView;

class IndustrialScreenPresenter : public touchgfx::Presenter, public ModelListener
{
public:
    IndustrialScreenPresenter(IndustrialScreenView& v);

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

    virtual ~IndustrialScreenPresenter() {}

private:
    IndustrialScreenPresenter();

    IndustrialScreenView& view;
};

#endif // INDUSTRIALSCREENPRESENTER_HPP
