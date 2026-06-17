/**
 * @file Rocket.h
 * @author Paras Sharma
 *
 *
 */

#ifndef CANADIANEXPERIENCE_ROCKET_H
#define CANADIANEXPERIENCE_ROCKET_H

#include <random>

#include "Polygon.h"

class Particle;

/**
 * Class that represents
 * a rocket that is inside
 * the rocket launcher of our machine
 */
class Rocket
{
private:
    /// The speed
    double mSpeed;

    /// The polygon of the rocket
    cse335::Polygon mPolygon;

    /// The position of the rocket
    wxPoint mPosition;

    /// The rotation of the rocket;
    double mRotation;

    /// State of the rocket
    enum class State {Idle, Fly, Explode};

    /// Current state of the rocket
    State mState = State::Idle;

    /// Particles this rocket has
    std::vector<std::shared_ptr<Particle>> mParticles;

    /// x coordinate
    double mX = 0;

    /// y coordinate
    double mY = 0;

    /// x direction velocity
    double mVx = 0;

    /// y direction velocity
    double mVy = 0;

    /// rotation offset
    double mRotationOffset = 0;

    /// Whether it's an MSU rocket or not
    bool mIsMsu = false;

    /// Random number
    std::mt19937 mRandom;

public:
    /// Copy constructor (disabled)
    Rocket(const Rocket&) = delete;

    /// Assignment operator (disabled)
    void operator=(const Rocket &) = delete;

    /// Default constructor (disabled)
    Rocket() = delete;

    void Launch(double startX, double startY, double velocityX, double velocityY);

    void Draw(std::shared_ptr<wxGraphicsContext> graphics);

    void Update(double elapsed);

    /**
     * Sets state of rocket to Idle
     */
    void SetIdle() {mState = State::Idle;}

    bool Delete();
    double Random(double fmValue, double toValue);

    Rocket(std::wstring imagesDir, std::wstring filename);

    /**
     * Setter for the rotation offset of our rocket
     * @param offset offset to set to
     */
    void SetRotationOffset (double offset) {mRotationOffset = offset;}

    /**
     * Set msu rocket to be true
     */
    void SetMsuTrue() {mIsMsu = true;}
};


#endif //CANADIANEXPERIENCE_ROCKET_H