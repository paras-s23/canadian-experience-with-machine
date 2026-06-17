/**
 * @file Pulley.h
 * @author Paras Sharma
 *
 *
 */

#ifndef CANADIANEXPERIENCE_PULLEY_H
#define CANADIANEXPERIENCE_PULLEY_H

#include "Shape.h"
#include "IRotationSink.h"

/**
 * Class that represents our pulley
 * of the machine
 */
class Pulley : public Shape
{
private:
    /// The radius of pulley
    double mRadius;

    /// The speed
    double mSpeed = 1;

    /// The sinks this pulley has
    std::vector<IRotationSink*> mSinks;

    /// Pulley that is driven by a belt
    Pulley* mBeltSink = nullptr;


public:
    /// Copy constructor (disabled)
    Pulley(const Pulley &) = delete;

    /// Assignment operator (disabled)
    void operator=(const Pulley &) = delete;

    /// Default constructor (disabled)
    Pulley() = delete;

    Pulley(std::wstring imagesDir, std::wstring filename, double radius);

    void Draw(std::shared_ptr<wxGraphicsContext> graphics) override;

    void Rotate(double rotate) override;

    /**
     * Setter for the pulley sink this pulley has
     * @param sink sink to set to
     */
    void SetBeltSink(Pulley* sink) { mBeltSink = sink; }

    /**
     * Adds a sink to this pulley source
     * @param sink sink to add
     */
    void AddSink(IRotationSink* sink) { mSinks.push_back(sink); }

    /**
     * Getter for the radius of this pulley
     * @return the radius of this pulley
     */
    double GetRadius() { return mRadius; }
};


#endif //CANADIANEXPERIENCE_PULLEY_H