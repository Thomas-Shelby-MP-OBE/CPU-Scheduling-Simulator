#include "FCFS.h"
#include <algorithm>

void FCFS(
    std::vector<Process>& processes,
    std::vector<ExecutionSegment>& timeline
) {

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
        p.responseTime = p.startTime - p.arrivalTime;

        if (p.startTime > currentTime) {
            timeline.push_back({
                -1,
                currentTime,
                p.startTime
            });
        }

        p.completionTime = p.startTime + p.burstTime;

        timeline.push_back({
            p.processID,
            p.startTime,
            p.completionTime
        });

        p.turnaroundTime = p.completionTime - p.arrivalTime;

        p.waitingTime = p.turnaroundTime - p.burstTime;

        currentTime = p.completionTime;
    }
}