
#include "PreemptivePriority.h"

#include <climits>

void PreemptivePriorityScheduling(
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
        int highestPriority = INT_MAX;

        // Find the highest-priority available process
        for (int i = 0; i < n; i++) {

            if (processes[i].arrivalTime <= currentTime &&
                remainingTime[i] > 0) {

                if (processes[i].priority < highestPriority) {

                    highestPriority = processes[i].priority;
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
                timeline.push_back({
                    -1,
                    currentTime,
                    currentTime + 1
                });
            }

            currentTime++;
            continue;
        }

        Process& p = processes[selectedIndex];

        // Record the first execution time
        if (remainingTime[selectedIndex] == p.burstTime) {
            p.startTime = currentTime;
            p.responseTime = p.startTime - p.arrivalTime;
        }

        // Add or extend the execution segment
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

        // Execute for one time unit
        remainingTime[selectedIndex]--;
        currentTime++;

        // Check process completion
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
