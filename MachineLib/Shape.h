/**
 * @file Shape.h
 * @author Paras Sharma
 *
 *
 */

#ifndef CANADIANEXPERIENCE_SHAPE_H
#define CANADIANEXPERIENCE_SHAPE_H

#include "Component.h"
#include "Polygon.h"
#include "IRotationSink.h"

/**
 * Class that represents shapes
 * that is utilized to create parts
 * of our machine
 */
class Shape : public Component, public IRotationSink
{
private:
    /// The polygon
    cse335::Polygon mPolygon;

    /// The center of the shape
    wxPoint mCenter;

    /// The amount of rotation
    double mRotation = 0;

    /// Starting rotation
    double mRotationOffset = 0;
public:

    /// Disable Default Constructor
    Shape() = delete;

    /// Copy constructor (disabled)
    Shape(const Shape &) = delete;

    /// Assignment operator (disabled)
    void operator=(const Shape &) = delete;

    Shape(std::wstring imagesDir, std::wstring filename, int width = 0, int height = 0);

    void virtual Draw(std::shared_ptr<wxGraphicsContext> graphics) override;

    /**
     * Setter for the shapes rotation
     * @param rotation rotation to set to
     */
    void Rotate(double rotation) override {mRotation=rotation;}

    /**
     * Getter for the shape's rotation
     * @return the rotation
     */
    double GetRotation(){return mRotation;}

    /**
    * Setter for the shapes rotation
    * @param rotation rotation to set to
    */
    void SetRotation(double rotation) { mRotation = rotation; }

    /**
     * Getter for this shape's polygon
     * @return the polygon
     */
    cse335::Polygon* GetPolygon() { return &mPolygon; }

    /**
     * Setter for the rotation offset of this shape
     * @param offset offset to set to
     */
    void SetRotationOffset(double offset) { mRotationOffset = offset; }


};


#endif //CANADIANEXPERIENCE_SHAPE_H