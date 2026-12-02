
#include "Priority.h"

#include <climits>

void PriorityScheduling(
    std::vector<Process>& processes,
    std::vector<ExecutionSegment>& timeline
) {

    int n = processes.size();

    std::vector<bool> completed(n, false);

    int currentTime = 0;
    int completedCount = 0;

    while (completedCount < n) {

        int selectedIndex = -1;
        int highestPriority = INT_MAX;

        // Find the highest-priority available process
        for (int i = 0; i < n; i++) {

            if (!completed[i] &&
                processes[i].arrivalTime <= currentTime) {

                if (processes[i].priority < highestPriority) {

                    highestPriority = processes[i].priority;
                    selectedIndex = i;
                }
                else if (processes[i].priority == highestPriority &&
                         selectedIndex != -1 &&
                         processes[i].arrivalTime <
                         processes[selectedIndex].arrivalTime) {

                    selectedIndex = i;
                }
            }
        }

        // Handle CPU idle time
        if (selectedIndex == -1) {

            int nextArrival = INT_MAX;

            for (int i = 0; i < n; i++) {

                if (!completed[i]) {
                    if (processes[i].arrivalTime < nextArrival) {
                        nextArrival = processes[i].arrivalTime;
                    }
                }
            }

            timeline.push_back({
                -1,
                currentTime,
                nextArrival
            });

            currentTime = nextArrival;
            continue;
        }

        // Execute selected process
        Process& p = processes[selectedIndex];

        p.startTime = currentTime;
        p.responseTime = p.startTime - p.arrivalTime;

        p.completionTime = currentTime + p.burstTime;

        timeline.push_back({
            p.processID,
            p.startTime,
            p.completionTime
        });

        p.turnaroundTime =
            p.completionTime - p.arrivalTime;

        p.waitingTime =
            p.turnaroundTime - p.burstTime;

        // Update scheduler
        currentTime = p.completionTime;

        completed[selectedIndex] = true;
        completedCount++;
    }
}
