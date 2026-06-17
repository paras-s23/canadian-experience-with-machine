/**
 * @file IRotationSink.h
 * @author Paras Sharma
 *
 * Decleration of the sink class
 */

#ifndef CANADIANEXPERIENCE_IROTATIONSINK_H
#define CANADIANEXPERIENCE_IROTATIONSINK_H

/**
 * Class that represents a sink
 * of the machine
 */
class IRotationSink
{
private:

public:
    /// Assignment operator (disabled)
    void operator=(const IRotationSink &) = delete;

    /// Destructor
    virtual ~IRotationSink() = default;

    /**
     * Pure virtual function that rotates the sink
     * @param rotation rotation value to use for rotate
     */
    virtual void Rotate(double rotation) = 0;
};


#endif //CANADIANEXPERIENCE_IROTATIONSINK_H