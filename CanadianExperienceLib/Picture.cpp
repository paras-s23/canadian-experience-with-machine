/**
 * @file Picture.cpp
 * @author Charles B. Owen
 */
#include "pch.h"
#include <wx/stdpaths.h>

#include "Picture.h"
#include "PictureObserver.h"
#include "Actor.h"


/**
 * Constructor
*/
Picture::Picture()
{
}


/**
 * Set the current animation time
 *
 * This forces the animation of all
 * objects to the current animation location.
 * @param time The new time.
 */
void Picture::SetAnimationTime(double time)
{
    mTimeline.SetCurrentTime(time);
    UpdateObservers();

    for (auto actor : mActors)
    {
        actor->GetKeyframe();
    }
}

/**
 * Get the current animation time.
 * @return The current animation time
 */
double Picture::GetAnimationTime()
{
    return mTimeline.GetCurrentTime();
}

/**
 * Add an observer to this picture.
 * @param observer The observer to add
 */
void Picture::AddObserver(PictureObserver* observer)
{
    mObservers.push_back(observer);
}

/**
 * Remove an observer from this picture
 * @param observer The observer to remove
 */
void Picture::RemoveObserver(PictureObserver* observer)
{
    auto loc = find(std::begin(mObservers), std::end(mObservers), observer);
    if (loc != std::end(mObservers))
    {
        mObservers.erase(loc);
    }
}

/**
 * Update all observers to indicate the picture has changed.
 */
void Picture::UpdateObservers()
{
    for (auto observer : mObservers)
    {
        observer->UpdateObserver();
    }
}

/**
 * Draw this picture on a device context
 * @param graphics The device context to draw on
 */
void Picture::Draw(std::shared_ptr<wxGraphicsContext> graphics)
{
    for (auto actor : mActors)
    {
        actor->Draw(graphics);
    }
}

/**
 * Add an actor to this drawable.
 * @param actor Actor to add
 */
void Picture::AddActor(std::shared_ptr<Actor> actor)
{
    mActors.push_back(actor);
    actor->SetPicture(this);
}


/**
* Save the picture animation to a file
* @param filename File to save to.
*/
void Picture::Save(const wxString& filename)
{
    wxXmlDocument xmlDoc;

    auto root = new wxXmlNode(wxXML_ELEMENT_NODE, L"anim");
    xmlDoc.SetRoot(root);

    // Save the timeline animation into the XML
    mTimeline.Save(root);


    if (mMachine1 != nullptr)
    {
        root->AddAttribute(L"machine1-number",
            wxString::Format(L"%d", mMachine1->GetMachineNumber()));
        root->AddAttribute(L"machine1-start-frame",
            wxString::Format(L"%d", mMachine1->GetStartFrame()));
    }

    if (mMachine2 != nullptr)
    {
        root->AddAttribute(L"machine2-number",
            wxString::Format(L"%d", mMachine2->GetMachineNumber()));
        root->AddAttribute(L"machine2-start-frame",
            wxString::Format(L"%d", mMachine2->GetStartFrame()));
    }
    //
    // It is possible to add attributes to the root node here
    //
    //root->AddAttribute(L"something", mSomething);

    if(!xmlDoc.Save(filename, wxXML_NO_INDENTATION))
    {
        wxMessageBox(L"Write to XML failed");
        return;
    }
}



/**
* Load a picture animation from a file
* @param filename file to load from
*/
void Picture::Load(const wxString& filename)
{
    wxXmlDocument xmlDoc;
    if(!xmlDoc.Load(filename))
    {
        wxMessageBox(L"Unable to load Animation file");
        return;
    }

    auto root = xmlDoc.GetRoot();

    mTimeline.Load(root);

    if (mMachine1 != nullptr)
    {
        long machine1Number = 1;
        root->GetAttribute(L"machine1-number", L"1").ToLong(&machine1Number);
        mMachine1->SetMachineNumber((int)machine1Number);

        long machine1StartFrame = 0;
        root->GetAttribute(L"machine1-start-frame", L"0").ToLong(&machine1StartFrame);
        mMachine1->SetStartFrame((int)machine1StartFrame);
    }

    if (mMachine2 != nullptr)
    {
        long machine2Number = 1;
        root->GetAttribute(L"machine2-number", L"1").ToLong(&machine2Number);
        mMachine2->SetMachineNumber((int)machine2Number);

        long machine2StartFrame = 0;
        root->GetAttribute(L"machine2-start-frame", L"0").ToLong(&machine2StartFrame);
        mMachine2->SetStartFrame((int)machine2StartFrame);
    }

    //
    // It is possible to load attributes from the root node here
    //
    // mSomething = root->GetAttribute(L"something", L"default");

    SetAnimationTime(0);
    UpdateObservers();
}

