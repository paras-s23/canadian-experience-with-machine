/**
 * @file RocketLauncher.h
 * @author Paras Sharma
 *
 *
 */

#ifndef CANADIANEXPERIENCE_ROCKETLAUNCHER_H
#define CANADIANEXPERIENCE_ROCKETLAUNCHER_H

#include <list>
#include <random>
#include "Shape.h"

class Rocket;

/**
 * Class that represents the rocket launcher of
 * our machine
 */
class RocketLauncher : public Shape
{
private:

    /// Random number
    std::mt19937 mRandom;

    /// The rockets this class owns
    std::list<std::shared_ptr<Rocket>> mRockets;

    /// The last rotation amount
    double mLastRotation = 0;

    /// Images directory
    std::wstring mImagesDir;

    /// the accumlated rotation
    double mAcumRotation = 0;



public:
    /// Copy constructor (disabled)
    RocketLauncher(const RocketLauncher &) = delete;

    /// Assignment operator (disabled)
    void operator=(const RocketLauncher &) = delete;

    /// Default constructor (disabled)
    RocketLauncher() = delete;

    void Draw(std::shared_ptr<wxGraphicsContext> graphics) override;

    void Rotate(double rotation) override;

    double Random(double fmValue, double toValue);

    RocketLauncher(std::wstring imagesDir, std::wstring filename, int length, int width);
};


#endif //CANADIANEXPERIENCE_ROCKETLAUNCHER_H