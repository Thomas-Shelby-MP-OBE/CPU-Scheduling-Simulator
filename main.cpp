
#include <iostream>
#include <vector>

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

    int choice;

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

    cout << "\nEnter your choice: ";
    cin >> choice;

    if (choice == 9) {
        cout << "Exiting simulator...\n";
        return 0;
    }

    if (choice < 1 || choice > 8) {
        cout << "Invalid choice!\n";
        return 0;
    }

    bool comparisonMode = (choice == 8);

    int n;

    cout << "\nEnter number of processes: ";
    cin >> n;

    if (n <= 0) {
        cout << "Number of processes must be positive!\n";
        return 0;
    }

    vector<Process> processes;

    for (int i = 0; i < n; i++) {

        Process p{};

        p.processID = i + 1;

        cout << "\nProcess P" << p.processID << "\n";

        cout << "Arrival Time: ";
        cin >> p.arrivalTime;

        cout << "Burst Time: ";
        cin >> p.burstTime;

        if (p.arrivalTime < 0 || p.burstTime <= 0) {
            cout << "Invalid arrival or burst time!\n";
            return 0;
        }

        // Priority is required for Priority algorithms and comparison mode.
        if (choice == 4 || choice == 6 || comparisonMode) {

            cout << "Priority (smaller number = higher priority): ";
            cin >> p.priority;
        }

        // Queue level is required for MLQ and comparison mode.
        if (choice == 7 || comparisonMode) {

            cout << "Queue Level (1=System, 2=Interactive, 3=Batch): ";
            cin >> p.queueLevel;

            if (p.queueLevel < 1 || p.queueLevel > 3) {
                cout << "Invalid queue level! Choose 1, 2, or 3.\n";
                return 0;
            }
        }

        processes.push_back(p);
    }

    int timeQuantum = 0;

    // Round Robin quantum is required in both individual and comparison modes.
    if (choice == 3 || comparisonMode) {

        cout << "\nEnter Time Quantum: ";
        cin >> timeQuantum;

        if (timeQuantum <= 0) {
            cout << "Time quantum must be positive!\n";
            return 0;
        }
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
