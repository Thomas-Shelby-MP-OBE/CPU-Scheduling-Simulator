
#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <limits>
#include <cstdlib>

#include "Process.h"
#include "FCFS.h"
#include "SJF.h"
#include "RR.h"
#include "Priority.h"
#include "SRTF.h"
#include "PreemptivePriority.h"
#include "MLQ.h"
#include "Comparison.h"

using namespace std;

// Practical input limits for this simulator.
const int MAX_PROCESSES = 1000;
const int MAX_TIME_VALUE = 1000000;

// Reads and validates an integer.
int readInt(const string& prompt, int minValue, int maxValue) {

    string input;
    long long value;
    string extra;

    while (true) {

        cout << prompt;

        if (!getline(cin, input)) {
            cout << "\nInput ended. Exiting simulator.\n";
            exit(0);
        }

        stringstream ss(input);

        // Reject non-integer input and additional characters.
        if (!(ss >> value) || (ss >> extra)) {
            cout << "Invalid input! Please enter a valid integer.\n";
            continue;
        }

        // Check the permitted range.
        if (value < minValue || value > maxValue) {
            cout << "Input must be between "
                 << minValue << " and " << maxValue << ".\n";
            continue;
        }

        return static_cast<int>(value);
    }
}

void displayGanttChart(const vector<ExecutionSegment>& timeline) {

    cout << "\nGantt Chart:\n";

    for (const ExecutionSegment& segment : timeline) {

        if (segment.processID == -1) {
            cout << "| IDLE ";
        }
        else {
            cout << "| P" << segment.processID << " ";
        }
    }

    cout << "|\n";

    if (timeline.empty()) {
        return;
    }

    cout << timeline.front().startTime;

    for (const ExecutionSegment& segment : timeline) {
        cout << "\t" << segment.endTime;
    }

    cout << "\n";
}

int main() {

    cout << "===== CPU Scheduling Simulator =====\n";
    cout << "1. First Come First Serve (FCFS)\n";
    cout << "2. Shortest Job First (SJF)\n";
    cout << "3. Round Robin (RR)\n";
    cout << "4. Non-preemptive Priority Scheduling\n";
    cout << "5. Shortest Remaining Time First (SRTF)\n";
    cout << "6. Preemptive Priority Scheduling\n";
    cout << "7. Multilevel Queue Scheduling (MLQ)\n";
    cout << "8. Compare All Scheduling Algorithms\n";
    cout << "9. Exit\n";

    int choice = readInt("\nEnter your choice: ", 1, 9);

    if (choice == 9) {
        cout << "Exiting simulator...\n";
        return 0;
    }

    bool comparisonMode = (choice == 8);

    int n = readInt(
        "\nEnter number of processes: ",
        1,
        MAX_PROCESSES
    );

    vector<Process> processes;

    for (int i = 0; i < n; i++) {

        Process p{};

        p.processID = i + 1;

        cout << "\nProcess P" << p.processID << "\n";

        p.arrivalTime = readInt(
            "Arrival Time: ",
            0,
            MAX_TIME_VALUE
        );

        p.burstTime = readInt(
            "Burst Time: ",
            1,
            MAX_TIME_VALUE
        );

        // Priority is required for Priority algorithms and comparison mode.
        if (choice == 4 || choice == 6 || comparisonMode) {

            p.priority = readInt(
                "Priority (smaller number = higher priority): ",
                numeric_limits<int>::min(),
                numeric_limits<int>::max()
            );
        }

        // Queue level is required for MLQ and comparison mode.
        if (choice == 7 || comparisonMode) {

            p.queueLevel = readInt(
                "Queue Level (1=System, 2=Interactive, 3=Batch): ",
                1,
                3
            );
        }

        processes.push_back(p);
    }

    int timeQuantum = 0;

    // Round Robin quantum is required in individual and comparison modes.
    if (choice == 3 || comparisonMode) {

        timeQuantum = readInt(
            "\nEnter Time Quantum: ",
            1,
            MAX_TIME_VALUE
        );
    }

    // Comparison mode.
    if (comparisonMode) {

        compareAlgorithms(processes, timeQuantum);

        return 0;
    }

    // Individual algorithm execution.
    vector<ExecutionSegment> timeline;

    switch (choice) {

        case 1:
            FCFS(processes, timeline);
            break;

        case 2:
            SJF(processes, timeline);
            break;

        case 3:
            RoundRobin(processes, timeQuantum, timeline);
            break;

        case 4:
            PriorityScheduling(processes, timeline);
            break;

        case 5:
            SRTFScheduling(processes, timeline);
            break;

        case 6:
            PreemptivePriorityScheduling(processes, timeline);
            break;

        case 7:
            MultilevelQueueScheduling(processes, timeline);
            break;
    }

    displayGanttChart(timeline);

    int totalBusyTime = 0;
    int totalIdleTime = 0;

    for (const ExecutionSegment& segment : timeline) {

        int duration = segment.endTime - segment.startTime;

        if (segment.processID == -1) {
            totalIdleTime += duration;
        }
        else {
            totalBusyTime += duration;
        }
    }

    int totalElapsedTime = totalBusyTime + totalIdleTime;

    double cpuUtilisation = 0;

    if (totalElapsedTime > 0) {
        cpuUtilisation =
            (static_cast<double>(totalBusyTime) / totalElapsedTime) * 100;
    }

    // Display process details.
    cout << "\nProcess Details:\n";

    if (choice == 4 || choice == 6) {
        cout << "PID\tAT\tBT\tPriority\tCT\tTAT\tWT\tRT\n";
    }
    else if (choice == 7) {
        cout << "PID\tAT\tBT\tQueue\tCT\tTAT\tWT\tRT\n";
    }
    else {
        cout << "PID\tAT\tBT\tCT\tTAT\tWT\tRT\n";
    }

    double totalWT = 0;
    double totalTAT = 0;
    double totalRT = 0;

    for (const Process& p : processes) {

        cout << "P" << p.processID << "\t"
             << p.arrivalTime << "\t"
             << p.burstTime << "\t";

        if (choice == 4 || choice == 6) {
            cout << p.priority << "\t\t";
        }
        else if (choice == 7) {
            cout << p.queueLevel << "\t";
        }

        cout << p.completionTime << "\t"
             << p.turnaroundTime << "\t"
             << p.waitingTime << "\t"
             << p.responseTime << "\n";

        totalWT += p.waitingTime;
        totalTAT += p.turnaroundTime;
        totalRT += p.responseTime;
    }

    cout << "\nAverage Waiting Time: "
         << totalWT / n << "\n";

    cout << "Average Turnaround Time: "
         << totalTAT / n << "\n";

    cout << "Average Response Time: "
         << totalRT / n << "\n";

    cout << "\nCPU Busy Time: " << totalBusyTime << "\n";
    cout << "CPU Idle Time: " << totalIdleTime << "\n";
    cout << "CPU Utilisation: " << cpuUtilisation << "%\n";

    return 0;
}
