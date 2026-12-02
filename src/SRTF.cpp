
#include "SRTF.h"

#include <climits>

void SRTFScheduling(
    std::vector<Process>& processes,
    std::vector<ExecutionSegment>& timeline
) {

    int n = processes.size();

    std::vector<int> remainingTime(n);

    for (int i = 0; i < n; i++) {
        remainingTime[i] = processes[i].burstTime;
    }

    int currentTime = 0;
    int completedCount = 0;

    while (completedCount < n) {

        int selectedIndex = -1;
        int shortestRemainingTime = INT_MAX;

        // Find the available process with the shortest remaining time
        for (int i = 0; i < n; i++) {

            if (processes[i].arrivalTime <= currentTime &&
                remainingTime[i] > 0) {

                if (remainingTime[i] < shortestRemainingTime) {

                    shortestRemainingTime = remainingTime[i];
                    selectedIndex = i;
                }
            }
        }

        // Handle CPU idle time
        if (selectedIndex == -1) {

            if (!timeline.empty() &&
                timeline.back().processID == -1) {

                timeline.back().endTime++;
            }
            else {
                timeline.push_back({-1, currentTime, currentTime + 1});
            }

            currentTime++;
            continue;
        }

        Process& p = processes[selectedIndex];

        // Record the first time this process gets the CPU
        if (remainingTime[selectedIndex] == p.burstTime) {
            p.startTime = currentTime;
            p.responseTime = p.startTime - p.arrivalTime;
        }

        // Execute for one time unit
        if (!timeline.empty() &&
            timeline.back().processID == p.processID) {

            timeline.back().endTime++;
        }
        else {
            timeline.push_back({
                p.processID,
                currentTime,
                currentTime + 1
            });
        }

        remainingTime[selectedIndex]--;
        currentTime++;

        // Check whether the process has completed
        if (remainingTime[selectedIndex] == 0) {

            p.completionTime = currentTime;

            p.turnaroundTime =
                p.completionTime - p.arrivalTime;

            p.waitingTime =
                p.turnaroundTime - p.burstTime;

            completedCount++;
        }
    }
}
