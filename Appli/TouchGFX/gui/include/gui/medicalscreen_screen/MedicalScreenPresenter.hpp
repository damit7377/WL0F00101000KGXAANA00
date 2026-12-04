#ifndef MEDICALSCREENPRESENTER_HPP
#define MEDICALSCREENPRESENTER_HPP

#include <gui/model/ModelListener.hpp>
#include <mvp/Presenter.hpp>

using namespace touchgfx;

class MedicalScreenView;

class MedicalScreenPresenter : public touchgfx::Presenter, public ModelListener
{
public:
    MedicalScreenPresenter(MedicalScreenView& v);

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

    virtual ~MedicalScreenPresenter() {}

private:
    MedicalScreenPresenter();

    MedicalScreenView& view;
};

#endif // MEDICALSCREENPRESENTER_HPP
