
#include <iostream>
#include <vector>
#include <algorithm>

#include "Process.h"
#include "FCFS.h"
#include "SJF.h"
#include "RR.h"
#include "Priority.h"
#include "SRTF.h"
#include "PreemptivePriority.h"
#include "MLQ.h"

using namespace std;

// Gantt Chart for non-preemptive algorithms
void displayGanttChart(const vector<Process>& processes) {

    vector<Process> sortedProcesses = processes;

    sort(sortedProcesses.begin(), sortedProcesses.end(),
         [](const Process& a, const Process& b) {
             return a.startTime < b.startTime;
         });

    cout << "\nGantt Chart:\n";

    for (const Process& p : sortedProcesses) {
        cout << "| P" << p.processID << " ";
    }

    cout << "|\n";

    for (const Process& p : sortedProcesses) {
        cout << p.startTime << "\t";
    }

    cout << sortedProcesses.back().completionTime << "\n";
}

// Gantt Chart for preemptive algorithms and Round Robin
void displayTimelineGanttChart(
    const vector<ExecutionSegment>& timeline
) {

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

    if (!timeline.empty()) {

        cout << timeline[0].startTime << "\t";

        for (const ExecutionSegment& segment : timeline) {
            cout << segment.endTime << "\t";
        }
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
    cout << "8. Exit\n";

    cout << "\nEnter your choice: ";
    cin >> choice;

    if (choice == 8) {
        cout << "Exiting simulator...\n";
        return 0;
    }

    if (choice < 1 || choice > 7) {
        cout << "Invalid choice!\n";
        return 0;
    }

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

        if (choice == 4 || choice == 6) {

            cout << "Priority (smaller number = higher priority): ";
            cin >> p.priority;
        }

        if (choice == 7) {

            cout << "Queue Level (1=System, 2=Interactive, 3=Batch): ";
            cin >> p.queueLevel;

            if (p.queueLevel < 1 || p.queueLevel > 3) {
                cout << "Invalid queue level! Choose 1, 2, or 3.\n";
                return 0;
            }
        }

        processes.push_back(p);
    }

    vector<ExecutionSegment> timeline;

    switch (choice) {

        case 1:
            FCFS(processes);
            break;

        case 2:
            SJF(processes);
            break;

        case 3: {

            int timeQuantum;

            cout << "\nEnter Time Quantum: ";
            cin >> timeQuantum;

            if (timeQuantum <= 0) {
                cout << "Time quantum must be positive!\n";
                return 0;
            }

            RoundRobin(processes, timeQuantum, timeline);
            break;
        }

        case 4:
            PriorityScheduling(processes);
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

    // Display appropriate Gantt Chart
    if (choice == 3 || choice == 5 ||
        choice == 6 || choice == 7) {

        displayTimelineGanttChart(timeline);
    }
    else {
        displayGanttChart(processes);
    }

    // Display process details
    cout << "\nProcess Details:\n";

    if (choice == 4 || choice == 6) {
        cout << "PID\tAT\tBT\tPriority\tCT\tTAT\tWT\n";
    }
    else if (choice == 7) {
        cout << "PID\tAT\tBT\tQueue\tCT\tTAT\tWT\n";
    }
    else {
        cout << "PID\tAT\tBT\tCT\tTAT\tWT\n";
    }

    double totalWT = 0;
    double totalTAT = 0;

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
             << p.waitingTime << "\n";

        totalWT += p.waitingTime;
        totalTAT += p.turnaroundTime;
    }

    cout << "\nAverage Waiting Time: "
         << totalWT / n << "\n";

    cout << "Average Turnaround Time: "
         << totalTAT / n << "\n";

    return 0;
}
