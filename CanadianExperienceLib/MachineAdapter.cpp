/**
 * @file MachineAdapter.cpp
 * @author Paras Sharma
 */

#include "pch.h"
#include "MachineAdapter.h"
#include <machine-api.h>
#include "Actor.h"
#include "Picture.h"
#include "Timeline.h"

/**
 * Constructor
 * @param name name of the adapter
 * @param imageDir image directory
 */
MachineAdapter::MachineAdapter(const std::wstring& name, const std::wstring& imageDir)
    : Drawable(name)
{
    MachineSystemFactory factory(imageDir);
    mMachineSystem = factory.CreateMachineSystem();
}

/**
 * Will draw our machine in canadian experience
 * @param graphics drawing context
 */
void MachineAdapter::Draw(std::shared_ptr<wxGraphicsContext> graphics)
{
    int currentFrame = 0;
    if (mTimeline != nullptr)
        currentFrame = mTimeline->GetCurrentFrame();

    int machineFrame = currentFrame - mStartFrame;
    if (machineFrame < 0)
        machineFrame = 0;

    mMachineSystem->SetMachineFrame(machineFrame);
    mMachineSystem->SetLocation(mPlacedPosition);
    mMachineSystem->DrawMachine(graphics);
}

/**
 * Check if we hit the machine or not
 * @param pos position to check
 * @return true if we hit the machine, false otherwise
 */
bool MachineAdapter::HitTest(wxPoint pos)
{
    double x = pos.x;
    double y = pos.y;

    x -= mPlacedPosition.x;
    y -= mPlacedPosition.y;

    double sn = sin(-mPlacedR);
    double cs = cos(-mPlacedR);

    double x1 = cs * x - sn * y;
    double y1 = sn * x + cs * y;

    x = x1 + 300;
    y = y1 + 500;

    double wid = 600;
    double hit = 500;

    if (x < 0 || y < 0 || x >= wid || y >= hit)
    {
        return false;
    }

    return true;
}

/**
 * Pop up for machine settings
 * @param parent parent window
 */
void MachineAdapter::ShowMachineDialog(wxWindow* parent)
{
    MachineDialog dialog(parent, mMachineSystem);
    if (dialog.ShowModal() == wxID_OK)
    {
    }
}

/**
 * Setter for the timeline
 * @param timeline timeline to set
 */
void MachineAdapter::SetTimeline(Timeline* timeline)
{
    Drawable::SetTimeline(timeline);
    mTimeline = timeline;
}


