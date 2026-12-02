# CPU Scheduling Simulator

A C++17-based CPU Scheduling Simulator that implements and compares
seven CPU scheduling algorithms. The project demonstrates process
scheduling, preemption, ready queue management, Gantt chart generation,
and performance analysis.

## Features

-   Implementation of seven CPU scheduling algorithms.
-   Support for both preemptive and non-preemptive scheduling.
-   Gantt chart generation, including CPU idle periods.
-   Calculation of process scheduling metrics.
-   Comparison mode to evaluate scheduling algorithms.
-   Input validation to handle invalid user inputs.
-   Automated tests using C++.
-   CMake-based build system.

## Scheduling Algorithms

The simulator implements the following algorithms:

  -----------------------------------------------------------------------
  Algorithm               Type                    Description
  ----------------------- ----------------------- -----------------------
  First Come First Serve  Non-preemptive          Executes processes in
  (FCFS)                                          arrival order.

  Shortest Job First      Non-preemptive          Selects the available
  (SJF)                                           process with the
                                                  shortest burst time.

  Round Robin (RR)        Preemptive              Allocates CPU time
                                                  using a configurable
                                                  time quantum.

  Priority Scheduling     Non-preemptive          Selects the available
                                                  process with the
                                                  highest priority.

  Shortest Remaining Time Preemptive              Executes the process
  First (SRTF)                                    with the shortest
                                                  remaining burst time.

  Preemptive Priority     Preemptive              Allows a
                                                  higher-priority process
                                                  to interrupt the
                                                  running process.

  Multilevel Queue (MLQ)  Mixed                   Uses multiple queues
                                                  with different
                                                  scheduling policies and
                                                  fixed queue priorities.
  -----------------------------------------------------------------------

**Priority convention:** A smaller numerical priority value represents a
higher priority.

### Multilevel Queue Configuration

The MLQ implementation uses three queues:

-   Queue 1 -- System: Round Robin, time quantum 2.
-   Queue 2 -- Interactive: Round Robin, time quantum 4.
-   Queue 3 -- Batch: FCFS.

Queue 1 has the highest priority, followed by Queue 2 and Queue 3.

## Performance Metrics

The simulator calculates the following metrics for each process:

  Metric                  Formula
  ----------------------- ----------------------------------------------
  Completion Time (CT)    Time at which the process finishes execution
  Turnaround Time (TAT)   CT − Arrival Time
  Waiting Time (WT)       TAT − Burst Time
  Response Time (RT)      First CPU Start Time − Arrival Time

It also calculates average waiting time, average turnaround time,
average response time, total CPU busy time, idle time, and CPU
utilisation.

**CPU Utilisation:**

CPU Utilisation = (CPU Busy Time / Total Elapsed Time) × 100

## Sample Execution

The following example demonstrates FCFS scheduling with three processes.

### Input

| Process | Arrival Time | Burst Time |
|---|---:|---:|
| P1 | 0 | 5 |
| P2 | 1 | 3 |
| P3 | 2 | 4 |

### Gantt Chart

```text
| P1 | P2 | P3 |
0       5       8       12
```

### Process Scheduling Results

| PID | AT | BT | CT | TAT | WT | RT |
|---|---:|---:|---:|---:|---:|---:|
| P1 | 0 | 5 | 5 | 5 | 0 | 0 |
| P2 | 1 | 3 | 8 | 7 | 4 | 4 |
| P3 | 2 | 4 | 12 | 10 | 6 | 6 |

### Performance Summary

| Metric | Result |
|---|---:|
| Average Waiting Time | 3.33 |
| Average Turnaround Time | 7.33 |
| Average Response Time | 3.33 |
| CPU Busy Time | 12 |
| CPU Idle Time | 0 |
| CPU Utilisation | 100% |

## Technologies Used

-   C++17
-   Standard Template Library (STL)
-   GCC (GNU Compiler Collection)
-   CMake
-   CTest
-   Ubuntu / WSL development environment

## Project Structure

``` text
CPU-Scheduling-Simulator/
│
├── include/                  # Header files
├── src/                      # Scheduling algorithm implementations
├── tests/
│   └── test_scheduler.cpp    # Automated tests
│
├── main.cpp                  # Main application and menu
├── CMakeLists.txt            # Build configuration
├── .gitignore
└── README.md
```

## Build and Run

### Prerequisites

-   C++17-compatible compiler
-   CMake 3.16 or later
-   Git (for cloning the repository)

### 1. Clone the repository

``` bash
git clone <YOUR_GITHUB_REPOSITORY_URL>
cd CPU-Scheduling-Simulator
```

### 2. Configure the project

``` bash
cmake -S . -B build
```

### 3. Build the project

``` bash
cmake --build build
```

### 4. Run the simulator

On Linux / Ubuntu / WSL:

``` bash
./build/simulator
```

## Running Automated Tests

The project uses CTest to execute its automated test suite.

Build the test executable:

``` bash
cmake --build build
```

Run the tests:

``` bash
ctest --test-dir build --output-on-failure
```

## Learning Objectives

This project explores:

-   CPU scheduling concepts in operating systems.
-   Preemptive and non-preemptive scheduling strategies.
-   Process state and execution tracking.
-   Ready queue management using STL containers.
-   Performance evaluation of scheduling algorithms.
-   Modular C++ project organisation.
-   Build automation and automated testing with CMake and CTest.

## Future Improvements

Potential extensions include:

-   Graphical Gantt chart visualisation.
-   Additional scheduling algorithms.
-   More extensive automated test coverage.
-   Performance visualisation and statistical comparisons.

------------------------------------------------------------------------

**Developed as a C++ and Operating Systems learning project.**
