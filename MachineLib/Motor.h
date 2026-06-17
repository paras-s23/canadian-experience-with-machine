/**
 * @file Motor.h
 * @author Paras Sharma
 *
 *
 */

#ifndef CANADIANEXPERIENCE_MOTOR_H
#define CANADIANEXPERIENCE_MOTOR_H

#include "Component.h"
#include "Polygon.h"
#include "IRotationSink.h"

/**
 * Class that represents the motor
 * of the machine
 */
class Motor : public Component
{
private:
    /// The body of the motor
    cse335::Polygon mBody;

    /// The shaft of the motor
    cse335::Polygon mShaft;

    /// The amount of rotation
    double mRotation = 0;

    /// The amount of speed
    double mSpeed = 1;

    /// Sink this source drives
    IRotationSink* mSink = nullptr;
public:
    /// Disable Default Constructor
    Motor() = delete;

    /**
     * Constructor
     * @param imagesDir image directory
     */
    Motor(std::wstring imagesDir);

    /// Copy constructor (disabled)
    Motor(const Motor &) = delete;

    /// Assignment operator (disabled)
    void operator=(const Motor &) = delete;

    Motor(std::wstring imagesDir, int shaftSize, int bodySize);
    void Draw(std::shared_ptr<wxGraphicsContext> graphics) override;

    /**
     * Setter for the motor's speed
     * @param speed speed to set to
     */
    void SetSpeed(double speed) {mSpeed = speed;};

    /**
     * Sets the sink for this motor source
     * @param sink the sink to add
     */
    void AddSink(IRotationSink* sink) { mSink = sink; }
    void SetTime(double time)  override;


};


#endif //CANADIANEXPERIENCE_MOTOR_H