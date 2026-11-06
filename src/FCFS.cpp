#include "FCFS.h"
#include <algorithm>

void FCFS(std::vector<Process>& processes) {

    std::stable_sort(
        processes.begin(),
        processes.end(),
        [](const Process& a, const Process& b) {
            return a.arrivalTime < b.arrivalTime;
        }
    );

    int currentTime = 0;

    for (Process& p : processes) {

        p.startTime = std::max(currentTime, p.arrivalTime);

        p.completionTime = p.startTime + p.burstTime;

        p.turnaroundTime = p.completionTime - p.arrivalTime;

        p.waitingTime = p.turnaroundTime - p.burstTime;

        currentTime = p.completionTime;
    }
}