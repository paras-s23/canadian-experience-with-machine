/**
 * @file MachineTwoFactory.h
 * @author Paras Sharma
 *
 * Class declaration of Machine Two Factory
 */

#ifndef CANADIANEXPERIENCE_MACHINETWOFACTORY_H
#define CANADIANEXPERIENCE_MACHINETWOFACTORY_H


#include "../Machine.h"

/**
 * Factory that creates machine two
 */
class MachineTwoFactory
{
private:
    /// Path to the resources directory
    std::wstring mImagesDir;
public:

    /// Copy constructor (disabled)
    MachineTwoFactory(const MachineTwoFactory &) = delete;

    /// Assignment operator (disabled)
    void operator=(const MachineTwoFactory &) = delete;

    /// Default constructor (disabled)
    MachineTwoFactory() = delete;

    /**
     * Constructor
     * @param imagesDir image directory
     */
    MachineTwoFactory(std::wstring imagesDir) : mImagesDir(imagesDir) {}


    std::shared_ptr<Machine> Create();
};


#endif //CANADIANEXPERIENCE_MACHINETWOFACTORY_H