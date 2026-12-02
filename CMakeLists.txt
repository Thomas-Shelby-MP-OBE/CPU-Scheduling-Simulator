
cmake_minimum_required(VERSION 3.16)

project(CPU_Scheduling_Simulator
    VERSION 1.0
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Collect all scheduling algorithm source files
set(SCHEDULER_SOURCES
    src/FCFS.cpp
    src/SJF.cpp
    src/RR.cpp
    src/Priority.cpp
    src/SRTF.cpp
    src/PreemptivePriority.cpp
    src/MLQ.cpp
    src/Comparison.cpp
)

# Create the simulator executable
add_executable(simulator
    main.cpp
    ${SCHEDULER_SOURCES}
)

# Make header files accessible
target_include_directories(simulator PRIVATE include)

# Enable automated testing
enable_testing()

# Create the test executable
add_executable(scheduler_tests
    tests/test_scheduler.cpp
    ${SCHEDULER_SOURCES}
)

# Make header files accessible to the test executable
target_include_directories(scheduler_tests PRIVATE include)

# Register the test with CTest
add_test(
    NAME SchedulerTests
    COMMAND scheduler_tests
)
