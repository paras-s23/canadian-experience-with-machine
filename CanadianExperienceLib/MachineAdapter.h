/**
 * @file MachineAdapter.h
 * @author Paras Sharma
 *
 *
 */

#ifndef CANADIANEXPERIENCE_MACHINEADAPTER_H
#define CANADIANEXPERIENCE_MACHINEADAPTER_H
#include "Drawable.h"
#include <machine-api.h>

/**
 * Class that represents our machine Adapter
 */
class MachineAdapter : public Drawable
{
private:
    /// The machine system
    std::shared_ptr<IMachineSystem> mMachineSystem;

    /// The frame the machine starts on
    int mStartFrame = 0;

    /// Pointer to current timeline
    Timeline* mTimeline = nullptr;


public:
    MachineAdapter(const std::wstring& name, const std::wstring& imageDir);
    void Draw(std::shared_ptr<wxGraphicsContext> graphics) override;

    /// Not needed for this adapter, but we have to override it
    bool HitTest(wxPoint pos) override;

    /**
     * Setter for the start frame
     * @param frame frame to set to
     */
    void SetStartFrame(int frame) { mStartFrame = frame; }

    /**
     * Getter for the start frame
     * @return the start frame
     */
    int GetStartFrame() const { return mStartFrame; }

    void ShowMachineDialog(wxWindow* parent);

    void SetTimeline(Timeline* timeline) override;



    /**
   * Sets the machine number (chooses the machine)
   * @param number machine number to set
   */
    void SetMachineNumber(int number) { mMachineSystem->ChooseMachine(number); }

    /**
     * Getter for the machine number
     * @return machine number
     */
    int GetMachineNumber() { return mMachineSystem->GetMachineNumber();}

};


#endif //CANADIANEXPERIENCE_MACHINEADAPTER_H