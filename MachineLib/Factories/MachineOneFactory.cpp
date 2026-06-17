/**
* @file MachineOneFactory.cpp
 * @author Paras Sharma
 *
 *
 */

#include "../pch.h"
#include "MachineOneFactory.h"
#include "../Shape.h"
#include "../Motor.h"
#include "../Pulley.h"
#include "../RocketLauncher.h"

using namespace std;

/**
 * Creates machine one
 * @return machine we created
 */
std::shared_ptr<Machine> MachineOneFactory::Create()
{
    std::shared_ptr<Machine> machine = std::make_shared<Machine>();
    machine->SetNumber(1);
    machine->SetFrameRate(30.0);

    auto launcherBase = std::make_shared<Shape>(mImagesDir, L"/images/launcherBase.png", 78, 60);
    launcherBase->SetPosition(wxPoint(-66, -45));
    machine->AddComponent(launcherBase);

    auto base = std::make_shared<Shape>(mImagesDir, L"/images/base.png", 300, 60);
    base->SetPosition(wxPoint(0, 0));
    machine->AddComponent(base);

    auto post = std::make_shared<Shape>(mImagesDir, L"");
    post->GetPolygon()->Rectangle(-6, -120, 12, 120);
    post->GetPolygon()->SetColor(wxColor(0, 0, 0));
    post->SetPosition(wxPoint(116, 60));
    machine->AddComponent(post);

    auto motor = std::make_shared<Motor>(mImagesDir, 29, 59);
    motor->SetPosition(wxPoint(42, -86));
    motor->SetSpeed(1.0);
    machine->AddComponent(motor);

    auto pulley3 = std::make_shared<Pulley>(mImagesDir, L"/images/pulley2.png", 15);
    pulley3->SetPosition(wxPoint(42, -86));
    machine->AddComponent(pulley3);
    motor->AddSink(pulley3.get());

    auto flag = std::make_shared<Shape>(mImagesDir, L"/images/flag.png", 0, 0);
    flag->GetPolygon()->Rectangle(-30, 0, 30, -60);
    flag->SetPosition(wxPoint(116, -177));
    machine->AddComponent(flag);

    auto pulley2 = std::make_shared<Pulley>(mImagesDir, L"/images/pulley2.png", 24);
    pulley2->SetPosition(wxPoint(116, -177));
    machine->AddComponent(pulley2);

    auto rocketLauncher = std::make_shared<RocketLauncher>(mImagesDir, L"/images/launcher.png", 120, 36);
    rocketLauncher->SetPosition(wxPoint(-69, -96));
    machine->AddComponent(rocketLauncher);

    auto pulley1 = std::make_shared<Pulley>(mImagesDir, L"/images/pulley2.png", 27);
    pulley1->SetPosition(wxPoint(-69, -110));
    machine->AddComponent(pulley1);

    pulley1->SetBeltSink(pulley2.get());
    pulley3->SetBeltSink(pulley1.get());
    pulley1->AddSink(rocketLauncher.get());
    pulley2->AddSink(flag.get());

    return machine;
}