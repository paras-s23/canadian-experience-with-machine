/**
* @file MachineSystemFactory.cpp
 * @author Paras Sharma
 */

#include "pch.h"
#include "MachineSystemFactory.h"
#include "MachineSystem.h"

/**
 *
 * @param imagesDir
 */
MachineSystemFactory::MachineSystemFactory(std::wstring imagesDir)
: mImagesDir(imagesDir)
{

}

std::shared_ptr<IMachineSystem> MachineSystemFactory::CreateMachineSystem()
{
    return std::make_shared<MachineSystem>(mImagesDir);
}
