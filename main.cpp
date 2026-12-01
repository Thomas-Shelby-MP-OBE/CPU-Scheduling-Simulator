
#include <iostream>
#include <vector>
#include <algorithm>

#include "Process.h"
#include "FCFS.h"
#include "SJF.h"
#include "RR.h"

using namespace std;


// Display Gantt Chart for FCFS and SJF
void displayGanttChart(const vector<Process>& processes) {

    vector<Process> executionOrder = processes;

    // Sort processes by execution start time
    sort(
        executionOrder.begin(),
        executionOrder.end(),
        [](const Process& a, const Process& b) {
            return a.startTime < b.startTime;
        }
    );

    cout << "\n========== GANTT CHART ==========\n";

    for (const Process& p : executionOrder) {
        cout << "|  P" << p.processID << "  ";
    }

    cout << "|\n";

    for (const Process& p : executionOrder) {
        cout << p.startTime << "\t";
    }

    cout << executionOrder.back().completionTime << "\n";
}


// Display Gantt Chart for Round Robin
void displayRRGanttChart(const vector<ExecutionSegment>& timeline) {

    cout << "\n========== ROUND ROBIN GANTT CHART ==========\n";

    for (const ExecutionSegment& segment : timeline) {

        if (segment.processID == 0) {
            cout << "| IDLE ";
        }
        else {
            cout << "| P" << segment.processID << " ";
        }
    }

    cout << "|\n";

    if (!timeline.empty()) {

        cout << timeline.front().startTime;

        for (const ExecutionSegment& segment : timeline) {
            cout << "\t" << segment.endTime;
        }

        cout << "\n";
    }
}


int main() {

    int choice;
    int n;

    // Main menu
    cout << "\n====================================\n";
    cout << "       CPU SCHEDULING SIMULATOR\n";
    cout << "====================================\n";

    cout << "\nSelect a Scheduling Algorithm:\n";
    cout << "1. First Come First Served (FCFS)\n";
    cout << "2. Shortest Job First (SJF)\n";
    cout << "3. Round Robin (RR)\n";
    cout << "4. Exit\n";

    cout << "\nEnter your choice: ";
    cin >> choice;

    // Exit option
    if (choice == 4) {
        cout << "Exiting simulator...\n";
        return 0;
    }

    // Validate algorithm selection
    if (choice < 1 || choice > 3) {
        cout << "Invalid choice!\n";
        return 1;
    }


    // Get number of processes
    cout << "\nEnter number of processes: ";
    cin >> n;

    if (n <= 0) {
        cout << "Invalid number of processes.\n";
        return 1;
    }


    vector<Process> processes;

    // Collect process information
    for (int i = 0; i < n; i++) {

        Process p{};

        p.processID = i + 1;

        cout << "\nEnter arrival time for P"
             << p.processID << ": ";
        cin >> p.arrivalTime;

        cout << "Enter burst time for P"
             << p.processID << ": ";
        cin >> p.burstTime;

        if (p.arrivalTime < 0 || p.burstTime <= 0) {
            cout << "Invalid process information.\n";
            return 1;
        }

        processes.push_back(p);
    }


    // Store Round Robin execution timeline
    vector<ExecutionSegment> timeline;


    // Execute selected scheduling algorithm

    if (choice == 1) {

        FCFS(processes);

        cout << "\nSelected Algorithm: FCFS\n";
    }

    else if (choice == 2) {

        SJF(processes);

        cout << "\nSelected Algorithm: SJF\n";
    }

    else if (choice == 3) {

        int timeQuantum;

        cout << "\nEnter Time Quantum: ";
        cin >> timeQuantum;

        if (timeQuantum <= 0) {
            cout << "Invalid time quantum.\n";
            return 1;
        }

        RoundRobin(processes, timeQuantum, timeline);

        cout << "\nSelected Algorithm: Round Robin\n";
    }


    // Display appropriate Gantt Chart

    if (choice == 3) {
        displayRRGanttChart(timeline);
    }
    else {
        displayGanttChart(processes);
    }


    // Display scheduling results

    cout << "\n========== SCHEDULING RESULTS ==========\n";

    cout << "PID\tAT\tBT\tCT\tTAT\tWT\n";

    double totalWT = 0;
    double totalTAT = 0;

    for (const Process& p : processes) {

        cout << "P" << p.processID << "\t"
             << p.arrivalTime << "\t"
             << p.burstTime << "\t"
             << p.completionTime << "\t"
             << p.turnaroundTime << "\t"
             << p.waitingTime << "\n";

        totalWT += p.waitingTime;
        totalTAT += p.turnaroundTime;
    }


    // Calculate average waiting and turnaround times

    cout << "\nAverage Waiting Time: "
         << totalWT / n << "\n";

    cout << "Average Turnaround Time: "
         << totalTAT / n << "\n";


    return 0;
}
