
#include "MLQ.h"

#include <queue>
#include <vector>

void MultilevelQueueScheduling(
    std::vector<Process>& processes,
    std::vector<ExecutionSegment>& timeline
) {

    int n = processes.size();

    std::vector<int> remainingTime(n);

    for (int i = 0; i < n; i++) {
        remainingTime[i] = processes[i].burstTime;
    }

    // Three ready queues
    std::queue<int> readyQueues[3];

    // Currently executing process in each queue
    int activeProcess[3] = {-1, -1, -1};

    // Time quantum for each queue
    int quantum[3] = {2, 4, 0};

    int quantumRemaining[3] = {0, 0, 0};

    int currentTime = 0;
    int completedCount = 0;

    while (completedCount < n) {

        // Add newly arrived processes to their respective queues
        for (int i = 0; i < n; i++) {

            if (processes[i].arrivalTime == currentTime) {

                int queueIndex = processes[i].queueLevel - 1;

                readyQueues[queueIndex].push(i);
            }
        }

        // Select the highest-priority non-empty queue
        int selectedQueue = -1;

        for (int q = 0; q < 3; q++) {

            if (activeProcess[q] != -1 ||
                !readyQueues[q].empty()) {

                selectedQueue = q;
                break;
            }
        }

        // Handle CPU idle time
        if (selectedQueue == -1) {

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

        // Select a process if the queue has no active process
        if (activeProcess[selectedQueue] == -1) {

            activeProcess[selectedQueue] =
                readyQueues[selectedQueue].front();

            readyQueues[selectedQueue].pop();

            if (selectedQueue < 2) {
                quantumRemaining[selectedQueue] =
                    quantum[selectedQueue];
            }
        }

        int index = activeProcess[selectedQueue];

        Process& p = processes[index];

        // Record the first execution time
        if (remainingTime[index] == p.burstTime) {
            p.startTime = currentTime;
            p.responseTime = p.startTime - p.arrivalTime;
        }

        // Update Gantt chart timeline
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
        remainingTime[index]--;
        currentTime++;

        // Handle process completion
        if (remainingTime[index] == 0) {

            p.completionTime = currentTime;

            p.turnaroundTime =
                p.completionTime - p.arrivalTime;

            p.waitingTime =
                p.turnaroundTime - p.burstTime;

            activeProcess[selectedQueue] = -1;

            completedCount++;
        }

        // Handle Round Robin quantum expiration
        else if (selectedQueue < 2) {

            quantumRemaining[selectedQueue]--;

            if (quantumRemaining[selectedQueue] == 0) {

                readyQueues[selectedQueue].push(index);

                activeProcess[selectedQueue] = -1;
            }
        }
    }
}
