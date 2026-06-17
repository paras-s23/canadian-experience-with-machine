/**
 * @file MachineSystem.h
 * @author Paras Sharma
 *
 *
 */

#ifndef MACHINELIB_MACHINESYSTEM_H
#define MACHINELIB_MACHINESYSTEM_H


#include "IMachineSystem.h"
#include "Machine.h"

/**
 * Class that represents our machine system
 */
class MachineSystem : public IMachineSystem
{
private:
    /// Machine this system owns
    std::shared_ptr<Machine> mMachine;

    /// The path to the resources directory
    std::wstring mImagesDir;

    /// Location
    wxPoint mLocation = wxPoint(0, 0);

    /// Machine number
    int mMachineNumber = 1;


public:
    /// Default constructor (disabled)
    MachineSystem() = delete;

    /// Copy constructor (disabled)
    MachineSystem(const MachineSystem &) = delete;

    /// Assignment operator (disabled)
    void operator=(const MachineSystem &) = delete;

    /// Constructor
    MachineSystem(std::wstring resourcesDir);

    void SetLocation(wxPoint location) override;

    /**
     *  Getter for the location of the machine
     * @return location of the machine
     */
    wxPoint GetLocation() override {return mMachine->GetLocation();}

    /**
     * The function that draws the machine
     * @param graphics drawing context
     */
    void DrawMachine(std::shared_ptr<wxGraphicsContext> graphics) override {mMachine->Draw(graphics);}

    void SetMachineFrame(int frame) override;

    void ChooseMachine(int machine) override;

    /**
     * Setter for the frame rate
     * @param rate frame rate to set to
     */
    void SetFrameRate(double rate) override {mMachine->SetFrameRate(rate);} ;

    /**
     * Getter for the current time
     * @return the current time
     */
    double GetMachineTime() override {return mMachine->GetTime();}

    /**
     * Setter for the flag
     * @param flag the flag to set to
     */
    void SetFlag(int flag) override {mMachine->SetFlag(flag);}

    /**
     * Getter for hte machine number
     * @return the machine number
     */
    int GetMachineNumber() override { return mMachineNumber; }



};


#endif //MACHINELIB_MACHINESYSTEM_H