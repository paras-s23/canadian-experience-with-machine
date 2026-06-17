# Canadian Experience with Machine

This repository contains an individual C++/wxWidgets project that extends the `CanadianExperience` animation application with a machine system module, custom mechanical components, timeline integration, and supporting tests.

## Project overview

At a high level, this project combines two major pieces:

- the `CanadianExperience` animation app, which uses actors, drawables, pictures, and a timeline-driven scene system
- a custom `MachineLib`, which introduces animated machine assemblies that can be embedded into the main experience

The result is a desktop application where character animation and machine animation live in the same scene and are synchronized by the same timeline and frame controls.

## What this project does

- builds a wxWidgets desktop application with CMake
- renders animated scenes through the `CanadianExperienceLib`
- adds machine support through a dedicated `MachineLib`
- integrates machine rendering into the main experience using a `MachineAdapter`
- supports multiple machine variants through factory classes
- includes machine-specific demo and test targets
- includes application resources, images, and animation data used by the project

## Individual project note

This repository is presented as an individual project submission.

The codebase includes framework, starter, and support files that are part of the broader course/application structure, but the machine-focused implementation work in this repository centers on the custom machine integration and machine-system behavior. In particular, the machine adapter and multiple machine library source files are authored by Paras Sharma.

## Key implementation areas

### Machine integration

The machine integration layer lives primarily in `CanadianExperienceLib/MachineAdapter.*`.

This adapter:

- wraps an `IMachineSystem`
- syncs machine animation with the application timeline
- positions the machine inside the scene
- opens machine configuration dialogs
- bridges the machine module into the drawable-based animation architecture

### Machine library

The machine functionality is implemented in `MachineLib/` and includes classes such as:

- `MachineSystem`
- `Machine`
- `Component`
- `Motor`
- `Pulley`
- `Rocket`
- `RocketLauncher`
- `Particle`
- `Shape`
- `MachineOneFactory`
- `MachineTwoFactory`

Together, these files define the structure, rendering, selection, and frame-based behavior of the machine systems used by the application.

### Scene and animation framework

The `CanadianExperienceLib/` directory contains the animation-side architecture, including:

- actors and drawables
- animation channels
- picture and timeline management
- timeline and editing views
- character factories such as Harold and Sparty

This makes the project a combination of interactive graphics, animation sequencing, and component-based scene construction.

## Repository structure

- `CanadianExperienceLib/`: scene graph, timeline, editor, and animation framework
- `MachineLib/`: machine implementation, rendering, factories, and support classes
- `MachineDemo/`: a machine-focused demo target
- `MachineTests/`: tests for machine behavior
- `Tests/`: tests for the animation-side application classes
- `resources/`: icons, XRC files, and scene images
- `Project2Movie.anim`: animation data used by the project

## Build notes

This project uses:

- C++17
- CMake
- wxWidgets

The top-level `CMakeLists.txt` builds the main `CanadianExperience` application and adds the machine library, tests, and demo targets.

## Included source set

This repository intentionally focuses on the source project and excludes generated build output directories such as local CMake build artifacts.
