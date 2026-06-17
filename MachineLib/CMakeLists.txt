project(MachineLib)

set(SOURCE_FILES
        pch.h
        IMachineSystem.h
        MachineStandin.cpp MachineStandin.h
        Polygon.cpp Polygon.h
        Consts.h
        MachineDialog.cpp MachineDialog.h include/machine-api.h
        MachineSystemStandin.cpp
        MachineSystemStandin.h
        MachineSystem.cpp
        MachineSystem.h
        Machine.cpp
        Machine.h
        Component.cpp
        Component.h
        IRotationSink.cpp
        IRotationSink.h
        Motor.cpp
        Motor.h
        MachineSystemFactory.cpp
        MachineSystemFactory.h
        Shape.cpp
        Shape.h
        Pulley.cpp
        Pulley.h
        RocketLauncher.cpp
        RocketLauncher.h
        Rocket.cpp
        Rocket.h
        Particle.cpp
        Particle.h
        Factories/MachineOneFactory.cpp
        Factories/MachineOneFactory.h
        Factories/MachineTwoFactory.cpp
        Factories/MachineTwoFactory.h
)

# Removed:
# Motor.cpp Motor.h Pulley.cpp Pulley.h

find_package(wxWidgets COMPONENTS core base xrc html xml REQUIRED)
include(${wxWidgets_USE_FILE})

add_library(${PROJECT_NAME} STATIC ${SOURCE_FILES})
