/**
 * @file MachineOneFactory.h
 * @author Paras Sharma
 *
 * Class declaration of Machine One Factory
 */

#ifndef CANADIANEXPERIENCE_MACHINEONEFACTORY_H
#define CANADIANEXPERIENCE_MACHINEONEFACTORY_H

#include "../Machine.h"

/**
 * Factory that creates machine one
 */
class MachineOneFactory
{
private:
    /// Path to the resources directory
    std::wstring mImagesDir;

public:
    /// Copy constructor (disabled)
    MachineOneFactory(const MachineOneFactory &) = delete;

    /// Assignment operator (disabled)
    void operator=(const MachineOneFactory &) = delete;

    /// Default constructor (disabled)
    MachineOneFactory() = delete;

    /**
     * Constructor
     * @param imagesDir image directory
     */
    MachineOneFactory(std::wstring imagesDir) : mImagesDir(imagesDir) {}

    std::shared_ptr<Machine> Create();
};


#endif //CANADIANEXPERIENCE_MACHINEONEFACTORY_H