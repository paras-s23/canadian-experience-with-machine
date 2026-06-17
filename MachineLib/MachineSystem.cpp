/**
 * @file MachineSystem.cpp
 * @author Paras Sharma
 */

#include "pch.h"
#include "MachineSystem.h"

#include "Factories/MachineOneFactory.h"
#include "Factories/MachineTwoFactory.h"

/**
 * Constructor
 * @param imagesDir image directory
 */
MachineSystem::MachineSystem(std::wstring imagesDir) : mImagesDir(imagesDir)
{
    ChooseMachine(1);
}


/**
 * Function that chooses the machine we want to create
 * @param machine machine to create
 */
void MachineSystem::ChooseMachine(int machine)
{
    mMachineNumber = machine;

    if (machine == 1)
    {
        MachineOneFactory factory(mImagesDir);
        mMachine = factory.Create();
    }
    else if (machine == 2)
    {
        MachineTwoFactory factory(mImagesDir);
        mMachine = factory.Create();
    }

    if (mMachine != nullptr)
    {
        mMachine->SetNumber(machine);
        mMachine->SetLocation(mLocation);
    }
}

/**
 * Setter for the frame of the machine
 * @param frame frame to set to
 */
void MachineSystem::SetMachineFrame(int frame)
{
    if (mMachine != nullptr)
    {
        mMachine->SetFrame(frame);
    }
}

/**
 * Setter for the machine's location
 * @param location location to set to
 */
void MachineSystem::SetLocation(wxPoint location)
{
    mLocation = location;
    if (mMachine != nullptr) {
        mMachine->SetLocation(location);
    }
}
