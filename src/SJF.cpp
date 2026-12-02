
#include "SJF.h"
#include <algorithm>
#include <climits>
#include <vector>

void SJF(
    std::vector<Process>& processes,
    std::vector<ExecutionSegment>& timeline
) {

    int n = processes.size();

    std::vector<bool> completed(n, false);

    int currentTime = 0;
    int completedCount = 0;

    while (completedCount < n) {

        int selectedIndex = -1;
        int shortestBurst = INT_MAX;

        // Find the shortest available process
        for (int i = 0; i < n; i++) {

            if (!completed[i] &&
                processes[i].arrivalTime <= currentTime) {

                if (processes[i].burstTime < shortestBurst) {

                    shortestBurst = processes[i].burstTime;
                    selectedIndex = i;
                }
                else if (processes[i].burstTime == shortestBurst &&
                         selectedIndex != -1 &&
                         processes[i].arrivalTime <
                         processes[selectedIndex].arrivalTime) {

                    selectedIndex = i;
                }
            }
        }

        // No process is available: CPU remains idle
        if (selectedIndex == -1) {

            int nextArrival = INT_MAX;

            for (int i = 0; i < n; i++) {

                if (!completed[i]) {
                    nextArrival = std::min(
                        nextArrival,
                        processes[i].arrivalTime
                    );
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

        // Execute the selected process
        Process& p = processes[selectedIndex];

        p.startTime = currentTime;
        p.responseTime = p.startTime - p.arrivalTime;

        p.completionTime = p.startTime + p.burstTime;

        timeline.push_back({
            p.processID,
            p.startTime,
            p.completionTime
        });

        p.turnaroundTime = p.completionTime - p.arrivalTime;

        p.waitingTime = p.turnaroundTime - p.burstTime;

        // Update scheduling information
        currentTime = p.completionTime;

        completed[selectedIndex] = true;
        completedCount++;
    }
}
