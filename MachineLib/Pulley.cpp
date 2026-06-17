/**
 * @file Pulley.cpp
 * @author Paras Sharma
 */

#include "pch.h"
#include "Pulley.h"

/**
 * Constructor
 * @param imagesDir image directory
 * @param filename name of the file in the directory
 * @param radius the radius of the pulley
 */
Pulley::Pulley(std::wstring imagesDir, std::wstring filename, double radius)
    : Shape(imagesDir, filename), mRadius(radius)
{
    GetPolygon()->Circle(radius);
}

/**
 * Draws our pulley
 * @param graphics drawing context
 */
void Pulley::Draw(std::shared_ptr<wxGraphicsContext> graphics)
{
    if (mBeltSink != nullptr)
    {
        wxPen pen(*wxBLACK, 2);
        graphics->SetPen(pen);

        double x1 = GetX();
        double y1 = GetY();
        double x2 = mBeltSink->GetX();
        double y2 = mBeltSink->GetY();
        double r1 = mRadius - 3;
        double r2 = mBeltSink->GetRadius() - 3;

        double dx = x2 - x1;
        double dy = y2 - y1;
        double dist = std::sqrt(dx * dx + dy * dy);

        if (dist > 0)
        {
            double cAngle = std::atan2(dy,dx);
            double beta = std::asin((r1 - r2) / dist);

            double topAngle = cAngle + (M_PI / 2.0) + beta;
            double bottomAngle = cAngle - (M_PI / 2.0) - beta;

            wxPoint2DDouble p1Top(x1 + r1 * std::cos(topAngle), y1 + r1 * std::sin(topAngle));
            wxPoint2DDouble p2Top(x2 + r2 * std::cos(topAngle), y2 + r2 * std::sin(topAngle));

            wxPoint2DDouble p1Bottom(x1 + r1 * std::cos(bottomAngle), y1 + r1 * std::sin(bottomAngle));
            wxPoint2DDouble p2Bottom(x2 + r2 * std::cos(bottomAngle), y2 + r2 * std::sin(bottomAngle));

            graphics->StrokeLine(p1Top.m_x, p1Top.m_y, p2Top.m_x, p2Top.m_y);
            graphics->StrokeLine(p1Bottom.m_x, p1Bottom.m_y, p2Bottom.m_x, p2Bottom.m_y);
        }

    }
    int x = GetX();
    int y = GetY();

    GetPolygon()->DrawPolygon(graphics, x, y, GetRotation());
}

/**
 * Function taht roates our pulley
 * @param rotation value used for rotating the pulley
 */
void Pulley::Rotate(double rotation)
{
    SetRotation(rotation*mSpeed);

    for (auto sink : mSinks)
    {
        sink->Rotate(GetRotation());
    }

    if (mBeltSink != nullptr)
    {
        mBeltSink->Rotate(GetRotation() * mRadius / mBeltSink->GetRadius());
    }
}