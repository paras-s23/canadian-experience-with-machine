/**
 * @file Particle.h
 * @author Paras Sharma
 *
 *
 */

#ifndef CANADIANEXPERIENCE_PARTICLE_H
#define CANADIANEXPERIENCE_PARTICLE_H

#include "Polygon.h"

/**
 * Class that represents the particle
 * that appears when a rocket has exploded
 */
class Particle
{
private:

    /// X coordinate
    double mX = 0;

    /// Y coordinate
    double mY = 0;

    /// veolcity in x direction
    double mVx = 0;

    /// velocity in y direction
    double mVy = 0;

    /// Duration length of particle
    double mTimeAlive = 0;

    /// Color of this particle
    wxColour mColor;

public:
    /// Assignment operator (disabled)
    void operator=(const Particle &) = delete;

    /// Default constructor (disabled)
    Particle() = delete;

    Particle(double x, double y, double velocityX, double velocityY, wxColor color);

    void Draw(std::shared_ptr<wxGraphicsContext> graphics);

    void Update(double elapsed);

    /**
     * Getter for how much time the particle has
     * @return the time alive
     */
    double GetTimeAlive() {return mTimeAlive;};
};


#endif //CANADIANEXPERIENCE_PARTICLE_H