/**
 * @file Shape.cpp
 * @author Paras Sharma
 */

#include "pch.h"
#include "Shape.h"

/**
 *
 * @param imagesDir image directory
 * @param filename filename in the image directory
 * @param width width of the shape
 * @param height hight of the shape
 */
Shape::Shape(std::wstring imagesDir, std::wstring filename, int width, int height)
{
    if (!filename.empty())
    {
        mPolygon.SetImage(imagesDir + filename);
    }
    if (width > 0 && height > 0)
    {
        mPolygon.BottomCenteredRectangle(width, height);
    }
}

/**
 * Draws our shape
 * @param graphics drawing context
 */
void Shape::Draw(std::shared_ptr<wxGraphicsContext> graphics)
{
    int x = GetX();
    int y = GetY();

    mPolygon.DrawPolygon(graphics, x, y, mRotation);

}

