/**
 * @file Machine.h
 * @author Paras Sharma
 *
 *
 */

#ifndef CANADIANEXPERIENCE_MACHINE_H
#define CANADIANEXPERIENCE_MACHINE_H

class Component;

/**
 * Class that represents our machine
 */
class Machine
{
private:
    /// Location of machine
    wxPoint mLocation;

    /// Machine number
    int mNumber = 0;

    /// The frame number
    int mFrame = 0;

    /// The frame rate
    double mFrameRate = 30.0;

    /// Flag number
    int mFlag = 0;

    /// The components of this machine
    std::vector<std::shared_ptr<Component>> mComponents;

public:
    Machine();
    /// Copy constructor (disabled)
    Machine(const Machine &) = delete;

    /// Assignment operator (disabled)
    void operator=(const Machine &) = delete;

    /**
     * Setter for the location of the Machine
     * @param location location to set to
     */
    void SetLocation(wxPoint location){ mLocation = location; }

    /**
     * Getter for the location of the machine
     * @return the location
     */
    wxPoint GetLocation() {return mLocation; };

    void Draw(std::shared_ptr<wxGraphicsContext> graphics);

    /**
     * Setter for the frame rate
     * @param rate the frame rate to set to
     */
    void SetFrameRate(double rate) { mFrameRate = rate; }

    /**
     * Setter for the machine number
     * @param number the machine number to set to
     */
    void SetNumber(int number){ mNumber = number; }

    /**
     * Getter for the machine number
     * @return the machine number
     */
    int GetNumber() {return mNumber;};


    void SetFrame(int frame);

    /**
     * Getter for the current time
     * @return the current time
     */
    double GetTime() {return  (double)mFrame / mFrameRate;};

    /**
     * Setter for the flag
     * @param flag flag to set to
     */
    void SetFlag(int flag) {mFlag = flag;};

    void AddComponent(std::shared_ptr<Component> component);

    /**
     * Setter for the time
     * @param time time to set to
     */
    void SetTime(double time);


};


#endif //CANADIANEXPERIENCE_MACHINE_H