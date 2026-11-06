
#include <iostream>
#include <vector>
#include <algorithm>

#include "Process.h"
#include "FCFS.h"
#include "SJF.h"

void displayGanttChart(const std::vector<Process>& processes) {

    std::vector<Process> executionOrder = processes;

    // Sort according to execution start time
    std::sort(
        executionOrder.begin(),
        executionOrder.end(),
        [](const Process& a, const Process& b) {
            return a.startTime < b.startTime;
        }
    );

    std::cout << "\n========== GANTT CHART ==========\n";

    for (const Process& p : executionOrder) {
        std::cout << "|  P" << p.processID << "  ";
    }

    std::cout << "|\n";

    for (const Process& p : executionOrder) {
        std::cout << p.startTime << "\t";
    }

    std::cout << executionOrder.back().completionTime << "\n";
}

int main() {

    int choice;
    int n;

    // Algorithm selection menu
    std::cout << "\n====================================\n";
    std::cout << "       CPU SCHEDULING SIMULATOR\n";
    std::cout << "====================================\n";

    std::cout << "\nSelect a Scheduling Algorithm:\n";
    std::cout << "1. First Come First Served (FCFS)\n";
    std::cout << "2. Shortest Job First (SJF)\n";
    std::cout << "3. Exit\n";

    std::cout << "\nEnter your choice: ";
    std::cin >> choice;

    if (choice == 3) {
        std::cout << "Exiting simulator...\n";
        return 0;
    }

    if (choice != 1 && choice != 2) {
        std::cout << "Invalid choice!\n";
        return 1;
    }

    // Get number of processes
    std::cout << "\nEnter number of processes: ";
    std::cin >> n;

    if (n <= 0) {
        std::cout << "Invalid number of processes.\n";
        return 1;
    }

    std::vector<Process> processes;

    // Collect process information
    for (int i = 0; i < n; i++) {

        Process p{};

        p.processID = i + 1;

        std::cout << "\nEnter arrival time for P"
                  << p.processID << ": ";
        std::cin >> p.arrivalTime;

        std::cout << "Enter burst time for P"
                  << p.processID << ": ";
        std::cin >> p.burstTime;

        if (p.arrivalTime < 0 || p.burstTime <= 0) {
            std::cout << "Invalid process information.\n";
            return 1;
        }

        processes.push_back(p);
    }

    // Execute selected algorithm
    if (choice == 1) {

        FCFS(processes);

        std::cout << "\nSelected Algorithm: FCFS\n";
    }
    else if (choice == 2) {

        SJF(processes);

        std::cout << "\nSelected Algorithm: SJF\n";
    }

    // Display Gantt chart
    displayGanttChart(processes);

    // Display scheduling results
    std::cout << "\n========== SCHEDULING RESULTS ==========\n";

    std::cout << "PID\tAT\tBT\tCT\tTAT\tWT\n";

    double totalWT = 0;
    double totalTAT = 0;

    for (const Process& p : processes) {

        std::cout << "P" << p.processID << "\t"
                  << p.arrivalTime << "\t"
                  << p.burstTime << "\t"
                  << p.completionTime << "\t"
                  << p.turnaroundTime << "\t"
                  << p.waitingTime << "\n";

        totalWT += p.waitingTime;
        totalTAT += p.turnaroundTime;
    }

    std::cout << "\nAverage Waiting Time: "
              << totalWT / n << "\n";

    std::cout << "Average Turnaround Time: "
              << totalTAT / n << "\n";

    return 0;
}
