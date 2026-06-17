/**
 * @file Motor.cpp
 * @author Paras Sharma
 */

#include "pch.h"
#include "Motor.h"

/**
 * Constructor
 * @param imagesDir image directory
 * @param shaftSize size of shaft
 * @param bodySize size of body
 */
Motor::Motor(std::wstring imagesDir, int shaftSize, int bodySize)
{
    mShaft.SetImage(imagesDir + L"/images/shaft.png");
    mShaft.CenteredSquare(shaftSize);

    mBody.SetImage(imagesDir +L"/images/motor3.png");
    mBody.CenteredSquare(bodySize);

}

/**
 * Draws our motor
 * @param graphics drawing context
 */
void Motor::Draw(std::shared_ptr<wxGraphicsContext> graphics)
{
    int x = GetX();
    int y = GetY();

    mBody.DrawPolygon(graphics, x, y, 0);
    mShaft.DrawPolygon(graphics, x, y, mRotation);

}

/**
 * Setter for the current time of the motor
 * @param time time to set to
 */
void Motor::SetTime(double time)
{
    mRotation = time;
    if (mSink != nullptr)
    {
        mSink->Rotate(mRotation);
    }
}

