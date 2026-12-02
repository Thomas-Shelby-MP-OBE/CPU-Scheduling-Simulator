
#include "RR.h"

#include <queue>
#include <vector>
#include <algorithm>

void RoundRobin(
    std::vector<Process>& processes,
    int timeQuantum,
    std::vector<ExecutionSegment>& timeline
) {

    int n = processes.size();

    // Sort processes according to arrival time
    std::stable_sort(
        processes.begin(),
        processes.end(),
        [](const Process& a, const Process& b) {
            return a.arrivalTime < b.arrivalTime;
        }
    );

    // Store remaining burst time
    std::vector<int> remainingTime(n);

    std::vector<bool> started(n, false);

    for (int i = 0; i < n; i++) {
        remainingTime[i] = processes[i].burstTime;
    }

    // Ready queue
    std::queue<int> readyQueue;

    int currentTime = 0;
    int completedCount = 0;
    int nextProcess = 0;

    while (completedCount < n) {

        // Add all processes that have arrived
        while (nextProcess < n &&
               processes[nextProcess].arrivalTime <= currentTime) {

            readyQueue.push(nextProcess);
            nextProcess++;
        }

        // If ready queue is empty, CPU is idle
        if (readyQueue.empty()) {

            int nextArrival = processes[nextProcess].arrivalTime;

            timeline.push_back({
                -1,
                currentTime,
                nextArrival
            });

            currentTime = nextArrival;
            continue;
        }

        // Select the first process in the queue
        int index = readyQueue.front();
        readyQueue.pop();

        Process& p = processes[index];

        // Record the first execution time
        if (!started[index]) {
            p.startTime = currentTime;
            p.responseTime = p.startTime - p.arrivalTime;
            started[index] = true;
        }

        // Determine execution duration
        int executionTime = std::min(
            timeQuantum,
            remainingTime[index]
        );

        int start = currentTime;

        currentTime += executionTime;

        remainingTime[index] -= executionTime;

        // Record this execution segment
        timeline.push_back({
            p.processID,
            start,
            currentTime
        });

        // Add newly arrived processes to ready queue
        while (nextProcess < n &&
               processes[nextProcess].arrivalTime <= currentTime) {

            readyQueue.push(nextProcess);
            nextProcess++;
        }

        // Check whether process has finished
        if (remainingTime[index] == 0) {

            p.completionTime = currentTime;

            p.turnaroundTime =
                p.completionTime - p.arrivalTime;

            p.waitingTime =
                p.turnaroundTime - p.burstTime;

            completedCount++;
        }
        else {

            // Process still needs CPU time.
            // Put it at the back of the queue.
            readyQueue.push(index);
        }
    }
}
