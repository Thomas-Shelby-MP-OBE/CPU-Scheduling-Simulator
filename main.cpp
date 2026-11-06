#include <iostream>
#include <vector>

#include "Process.h"
#include "FCFS.h"

void displayGanttChart(const std::vector<Process>& processes) {

    std::cout << "\n========== GANTT CHART ==========\n";

    for (const Process& p : processes) {
        std::cout << "|  P" << p.processID << "  ";
    }

    std::cout << "|\n";

    for (const Process& p : processes) {
        std::cout << p.startTime << "\t";
    }

    std::cout << processes.back().completionTime << "\n";
}

int main() {

    int n;

    std::cout << "CPU Scheduling Simulator\n";
    std::cout << "Enter number of processes: ";
    std::cin >> n;

    if (n <= 0) {
        std::cout << "Invalid number of processes.\n";
        return 1;
    }

    std::vector<Process> processes;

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

    FCFS(processes);

    displayGanttChart(processes);

    std::cout << "\n========== FCFS RESULTS ==========\n";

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