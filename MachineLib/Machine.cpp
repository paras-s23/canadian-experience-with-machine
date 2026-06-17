/**
 * @file Machine.cpp
 * @author Paras Sharma
 */

#include "pch.h"
#include "Machine.h"
#include "Component.h"

///  Constructor
Machine::Machine()
{
}

/**
 * Draws the machine
 * @param graphics drawing context
 */
void Machine::Draw(std::shared_ptr<wxGraphicsContext> graphics)
{
    graphics->PushState();

    graphics->Translate(mLocation.x, mLocation.y);


    for (auto component : mComponents)
    {
        component->Draw(graphics);
    }

    graphics->PopState();
}


/**
     * Adds a component to our machine
     * @param component component to add
*/
void Machine::AddComponent(std::shared_ptr<Component> component)
{
    mComponents.push_back(component);

    component->SetMachine(this);
}

/**
     * Setter for the machine frame
     * @param frame the frame to set to
     */
void Machine::SetFrame(int frame)
{
    mFrame = frame;
    double time = (double)frame / mFrameRate;

    for (auto& component : mComponents)
    {
        component->SetTime(time);
    }
}
