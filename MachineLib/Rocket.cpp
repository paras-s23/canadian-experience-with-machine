/**
 * @file Rocket.cpp
 * @author Paras Sharma
 */

#include "pch.h"
#include "Rocket.h"
#include "Particle.h"

/// Gravity constant
const double Gravity = 98.0;

/**
 * Constructor
 * @param imagesDir image directory
 * @param filename filename in the directory
 */
Rocket::Rocket(std::wstring imagesDir, std::wstring filename)
{
    mPolygon.SetImage(imagesDir + filename);
    mPolygon.Rectangle(-10, 0, 10, -50);
    mState = State::Idle;
    std::random_device rd;
    mRandom.seed(rd());
}

/**
 * Function that launches our rocket into the air
 * and sets its state
 * @param startX starting x coordinate
 * @param startY starting y coordinate
 * @param velocityX velocity in the x direction
 * @param velocityY velocity in the y direction
 */
void Rocket::Launch(double startX, double startY, double velocityX, double velocityY)
{
    mX = startX;
    mY = startY;
    mVx = velocityX;
    mVy = velocityY;

    mState = State::Fly;
}

/**
 * Updates our rocket based on its state
 * @param elapsed time since last tick
 */
void Rocket::Update(double elapsed)
{
    if (mState == State::Fly)
    {
        mVy += Gravity * elapsed;

        mX += mVx * elapsed;
        mY += mVy * elapsed;

        mRotation = (std::atan2(mVy, mVx) + (M_PI / 2.0)) / (2 * M_PI);

        if (mVy >= 0.0)
        {
            mState = State::Explode;

            std::vector<wxColour> colors;
            if (mIsMsu)
            {
                colors = {wxColour(24, 69, 59), *wxWHITE};
            }
            else
            {
                colors = {*wxRED, *wxWHITE, wxColour(0, 0, 255)};
            }

            for ( int i = 0; i < 50; i++)
            {
                double burstVx = Random(-100.0, 100.0);
                double burstVy = Random(-100.0, 100.0);
                std::uniform_int_distribution<int> colorDist(0, (int)colors.size() - 1);
                wxColour color = colors[colorDist(mRandom)];
                auto particle = std::make_shared<Particle>(mX, mY, burstVx, burstVy, color);
                mParticles.push_back(particle);
            }

        }
    }
    else if (mState == State::Explode)
    {
        for (auto particle : mParticles)
        {
            particle->Update(elapsed);
        }
    }
}

/**
 * Function that draws our rocket
 * @param graphics drawing context
 */
void Rocket::Draw(std::shared_ptr<wxGraphicsContext> graphics)
{
    if (mState == State::Idle || mState == State::Fly)
    {
        mPolygon.DrawPolygon(graphics, mX, mY, mRotation + mRotationOffset);
    }
    else if (mState == State::Explode)
    {
        for (auto particle : mParticles)
        {
            particle->Draw(graphics);
        }
    }
}

/**
 * Function that checks if our rocket needs to be deleted
 * @return true if rocket is finished and needs to be deleted, false
 * otherwise
 */
bool Rocket::Delete()
{
    if (mState == State::Explode && mParticles.empty())
        return true;

    mParticles.erase(
        std::remove_if(mParticles.begin(), mParticles.end(),
            [](auto& p) { return p->GetTimeAlive() > 2.0; }),
        mParticles.end());

    return false;
}

/**
 * Random number generator between 2 values
 * @param fmValue minimum number
 * @param toValue maximum number
 * @return random number
 */
double Rocket::Random(double fmValue, double toValue)
{
    std::uniform_real_distribution<double> distribution(fmValue, toValue);

    return distribution(mRandom);
}