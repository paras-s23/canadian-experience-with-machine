/**
 * @file Component.h
 * @author Paras Sharma
 *
 * Decleration of component class
 */

#ifndef CANADIANEXPERIENCE_COMPONENT_H
#define CANADIANEXPERIENCE_COMPONENT_H

class Machine;

/**
 * Class that will represent a component
 * of our machine
 */
class Component
{
private:
    /// Position of component
    wxPoint mPosition;

    /// Machine that this component is in
    Machine* mMachine = nullptr;
public:
    /**
     * Draw function that is pure virtual
     * @param graphics drawing context
     */
    void virtual Draw(std::shared_ptr<wxGraphicsContext> graphics) = 0;
    /**
     * Getter for the position
     * @return the position
     */
    wxPoint GetPosition() { return mPosition; }
    /**
     * Setter for the position
     * @param position position to set to
     */
    void SetPosition(wxPoint position) {mPosition = position;}
    /**
     * Getter for the x coordinate of the position
     * @return x coordinate of position
     */
    int GetX() { return mPosition.x; }
    /**
     * Getter for the y coordinate of the position
     * @return y coordinate of position
     */
    int GetY() { return mPosition.y; }
    /**
     *  Setter for the machine
     * @param machine machine to set to
     */
    void SetMachine(Machine* machine) {mMachine = machine;}
    /**
     * virtual function that is a setter for time
     * @param time time to set to
     */
    virtual void SetTime(double time) {}
};


#endif //CANADIANEXPERIENCE_COMPONENT_H