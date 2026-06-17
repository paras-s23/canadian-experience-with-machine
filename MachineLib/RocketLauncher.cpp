/**
 * @file RocketLauncher.cpp
 * @author Paras Sharma
 */

#include "pch.h"
#include "RocketLauncher.h"
#include "Shape.h"
#include "Rocket.h"

/// Rockets per rotation
const double RocketsPerRotation = 5;

/// The variance of the rocket each second
const double RocketVariancePerSecond = 10;

/// The variance of the angle of the rocket each second
const double RocketAngleVariance = 0.1;

/// The angle range of the rocket launcher
const double RocketLauncherAngleRange = 0.1;

/// The offset for the rocket launcher
const double RocketLauncherOffset = 100;

/// The variance of the offset of the rocket launcher each second
const double RocketLauncherOffsetVariance = 5;

/// Minimum velocity of the rocket
const double RocketMinimumVelocity = 130;

/// Maximum velocity of the rocket
const double RocketMaximumVelocity = 230;

/// Chance it is a msu rocket
const double MSURocketProbability = 0.2;

/**
 * Construtor
 * @param imagesDir image directory
 * @param filename filename in the image directory
 * @param length length of the launcher
 * @param width width of the launcher
 */
RocketLauncher::RocketLauncher(std::wstring imagesDir, std::wstring filename, int length, int width)
    : Shape(imagesDir, filename), mImagesDir(imagesDir)
{
    GetPolygon()->Rectangle(-width/2, 0, width, -length);
    SetRotationOffset(0.5);
    std::random_device rd;
    mRandom.seed(rd());
}

/**
 * Draws our rocket
 * @param graphics drawing context
 */
void RocketLauncher::Draw(std::shared_ptr<wxGraphicsContext> graphics)
{
    Shape::Draw(graphics);


    for (auto rocket = mRockets.begin(); rocket != mRockets.end(); )
    {
        (*rocket)->Update(1.0 / 30.0);
        (*rocket)->Draw(graphics);

        if ((*rocket)->Delete())
        {
            rocket = mRockets.erase(rocket);
        }
        else
        {
            ++rocket;
        }
    }
}

/**
 * Rotates our launcher on a sin curve
 * @param rotation rotation to set our launcher to
 */
void RocketLauncher::Rotate(double rotation)
{
    double delta = rotation - mLastRotation;
    mLastRotation = rotation;

    double sweepSpd = M_PI;
    double osc = sin(rotation * sweepSpd) * RocketLauncherAngleRange;
    SetRotation(osc);

    if (delta <= 0)
    {
        return;
    }

    double frameRockets = delta * (RocketsPerRotation + Random(-RocketVariancePerSecond, RocketVariancePerSecond));

    mAcumRotation += frameRockets;

    if (mAcumRotation >= 1.0)
    {
        mAcumRotation -= 1.0;

        std::shared_ptr<Rocket> rocket;
        if (Random(0, 1) < MSURocketProbability)
        {
            rocket = std::make_shared<Rocket>(mImagesDir, L"/images/rocketMSU.png");
            rocket->SetMsuTrue();
        }
        else
        {
            rocket = std::make_shared<Rocket>(mImagesDir, L"/images/rocket.png");
        }


        double angle = GetRotation() * 2 * M_PI + Random(-RocketAngleVariance, RocketAngleVariance);
        double offset = RocketLauncherOffset + Random(-RocketLauncherOffsetVariance, RocketLauncherOffsetVariance);

        double startX = GetX() + offset * std::sin(angle);
        double startY = GetY() - offset * std::cos(angle);

        double burstSpeed = Random(RocketMinimumVelocity, RocketMaximumVelocity);
        double vx = burstSpeed * std::sin(angle);
        double vy = -burstSpeed * std::cos(angle);

        rocket->Launch(startX, startY, vx, vy);
        mRockets.push_back(rocket);
    }


}


/**
 * Generates a random double number between
 * fmValue and toValue
 * @param fmValue minimum value for generation
 * @param toValue maximum value for generation
 * @return the random number
 */
double RocketLauncher::Random(double fmValue, double toValue)
{
    std::uniform_real_distribution<double> distribution(fmValue, toValue);

    return distribution(mRandom);
}