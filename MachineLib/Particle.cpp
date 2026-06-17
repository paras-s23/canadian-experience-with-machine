/**
 * @file Particle.cpp
 * @author Paras Sharma
 */

#include "pch.h"
#include "Particle.h"

/// Gravity constant
const double Gravity = 98.0;

/**
 * Constructor
 * @param x x coordinate of the particle
 * @param y y coordinate of the particle
 * @param velocityX velocity in the x direction of the particle
 * @param velocityY velocity in the y direction of the particle
 * @param color color particle should be
 */
Particle::Particle(double x, double y, double velocityX, double velocityY, wxColor color)
    : mX(x), mY(y), mVx(velocityX), mVy(velocityY), mColor(color)
{
}

/**
 * Updates particle velocity and location
 * @param elapsed time since last tick
 */
void Particle::Update(double elapsed)
{
    mVy += Gravity * elapsed;

    mX += mVx * elapsed;
    mY += mVy * elapsed;

    mTimeAlive += elapsed;
}

/**
 * Draws our particle
 * @param graphics drawing context
 */
void Particle::Draw(std::shared_ptr<wxGraphicsContext> graphics)
{
    graphics->SetBrush(wxBrush(mColor));
    graphics->SetPen(*wxTRANSPARENT_PEN);

    graphics->DrawRectangle(mX, mY, 3, 3);
}
