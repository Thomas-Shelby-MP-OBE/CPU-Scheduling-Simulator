
#include <iostream>
#include <vector>
#include <algorithm>

struct Process {
    int processID;
    int arrivalTime;
    int burstTime;

    int startTime;
    int completionTime;
    int turnaroundTime;
    int waitingTime;
};

// FCFS Scheduling Function
void FCFS(std::vector<Process>& processes) {

    // Sort processes according to arrival time
    std::stable_sort(
        processes.begin(),
        processes.end(),
        [](const Process& a, const Process& b) {
            return a.arrivalTime < b.arrivalTime;
        }
    );

    int currentTime = 0;

    for (Process& p : processes) {

        // Determine when the process starts
        p.startTime = std::max(currentTime, p.arrivalTime);

        // Calculate completion time
        p.completionTime = p.startTime + p.burstTime;

        // Calculate turnaround time
        p.turnaroundTime = p.completionTime - p.arrivalTime;

        // Calculate waiting time
        p.waitingTime = p.turnaroundTime - p.burstTime;

        // Update CPU time
        currentTime = p.completionTime;
    }
}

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

    // Execute FCFS
    FCFS(processes);

    // Display Gantt chart
    displayGanttChart(processes);
    // Display results
    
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
