## Overview

MyFitnessApp is a low-fidelity interactive prototype where the application demonstrates the design and evaluation of a unified fitness tracking system that integrates endurance running and structured strength training into a single interface.

The focus of this project is interaction design, usability, and HCI principles, not full production functionality.  
Several features (e.g., GPS, sensor data, charts) are intentionally simulated or stubbed to support demonstration and evaluation.


## Project Scope

The prototype supports the following core user tasks:

- Starting, pausing, resuming, and ending a run
- Viewing a run summary with key metrics and prototype charts
- Logging structured strength workouts with validation
- Viewing recent activity (runs and strength workouts together)

The system is intended for recreational athletes who train across both modalities.


## Technologies Used

- Programming Language: C++
- Framework: Qt 6
- Platform: macOS
- Build System: CMake

Qt was selected for its layout-driven GUI support, event-based programming model (signals and slots), and flexible styling capabilities.


## Project Structure

    MyFitnessApp/
    ├── CMakeLists.txt
    ├── README.md
    ├── src/
    │ ├── main.cpp
    │ ├── MainWindow.h / MainWindow.cpp
    │ ├── AppState.h / AppState.cpp
    │ └── screens/
    │ ├── HomeScreen.*
    │ ├── RunStartScreen.*
    │ ├── RunTrackingScreen.*
    │ ├── RunSummaryScreen.*
    │ └── StrengthLogScreen.*
    ├── build/ (generated)


## Building and Running the Application

### Prerequisites

- macOS
- Qt 6 installed
- CMake (via Homebrew or official installer)

### Build Instructions

From the project root:

```bash
mkdir build
cd build
cmake ..
cmake --build . -j
```

### Run
```bash
./MyFitnessApp
```
