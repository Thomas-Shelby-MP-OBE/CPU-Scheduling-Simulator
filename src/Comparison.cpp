
#include <iostream>
#include <vector>
#include <string>
#include <iomanip>

#include "Comparison.h"
#include "FCFS.h"
#include "SJF.h"
#include "RR.h"
#include "Priority.h"
#include "SRTF.h"
#include "PreemptivePriority.h"
#include "MLQ.h"

using namespace std;

// Stores the performance metrics of one algorithm.
struct AlgorithmResult {
    string name;
    double averageWT;
    double averageTAT;
    double averageRT;
    double cpuUtilisation;
};

// Calculates metrics using the completed process list and timeline.
AlgorithmResult calculateMetrics(
    const string& algorithmName,
    const vector<Process>& processes,
    const vector<ExecutionSegment>& timeline
) {
    double totalWT = 0;
    double totalTAT = 0;
    double totalRT = 0;

    int totalBusyTime = 0;
    int totalIdleTime = 0;

    for (const Process& p : processes) {
        totalWT += p.waitingTime;
        totalTAT += p.turnaroundTime;
        totalRT += p.responseTime;
    }

    for (const ExecutionSegment& segment : timeline) {

        int duration = segment.endTime - segment.startTime;

        if (segment.processID == -1) {
            totalIdleTime += duration;
        }
        else {
            totalBusyTime += duration;
        }
    }

    int totalElapsedTime = totalBusyTime + totalIdleTime;

    double cpuUtilisation = 0;

    if (totalElapsedTime > 0) {
        cpuUtilisation =
            (static_cast<double>(totalBusyTime) / totalElapsedTime) * 100;
    }

    int n = static_cast<int>(processes.size());

    return {
        algorithmName,
        totalWT / n,
        totalTAT / n,
        totalRT / n,
        cpuUtilisation
    };
}

// Runs all scheduling algorithms and compares their performance.
void compareAlgorithms(
    const vector<Process>& processes,
    int timeQuantum
) {
    vector<AlgorithmResult> results;

    // 1. FCFS
    vector<Process> fcfsProcesses = processes;
    vector<ExecutionSegment> fcfsTimeline;

    FCFS(fcfsProcesses, fcfsTimeline);

    results.push_back(
        calculateMetrics("FCFS", fcfsProcesses, fcfsTimeline)
    );

    // 2. Non-preemptive SJF
    vector<Process> sjfProcesses = processes;
    vector<ExecutionSegment> sjfTimeline;

    SJF(sjfProcesses, sjfTimeline);

    results.push_back(
        calculateMetrics("SJF", sjfProcesses, sjfTimeline)
    );

    // 3. Round Robin
    vector<Process> rrProcesses = processes;
    vector<ExecutionSegment> rrTimeline;

    RoundRobin(rrProcesses, timeQuantum, rrTimeline);

    results.push_back(
        calculateMetrics("Round Robin", rrProcesses, rrTimeline)
    );

    // 4. Non-preemptive Priority
    vector<Process> priorityProcesses = processes;
    vector<ExecutionSegment> priorityTimeline;

    PriorityScheduling(priorityProcesses, priorityTimeline);

    results.push_back(
        calculateMetrics("Priority", priorityProcesses, priorityTimeline)
    );

    // 5. SRTF
    vector<Process> srtfProcesses = processes;
    vector<ExecutionSegment> srtfTimeline;

    SRTFScheduling(srtfProcesses, srtfTimeline);

    results.push_back(
        calculateMetrics("SRTF", srtfProcesses, srtfTimeline)
    );

    // 6. Preemptive Priority
    vector<Process> preemptivePriorityProcesses = processes;
    vector<ExecutionSegment> preemptivePriorityTimeline;

    PreemptivePriorityScheduling(
        preemptivePriorityProcesses,
        preemptivePriorityTimeline
    );

    results.push_back(
        calculateMetrics(
            "Preemptive Priority",
            preemptivePriorityProcesses,
            preemptivePriorityTimeline
        )
    );

    // 7. Multilevel Queue
    vector<Process> mlqProcesses = processes;
    vector<ExecutionSegment> mlqTimeline;

    MultilevelQueueScheduling(mlqProcesses, mlqTimeline);

    results.push_back(
        calculateMetrics("MLQ", mlqProcesses, mlqTimeline)
    );

    // Display comparison table.
    cout << "\n========== ALGORITHM COMPARISON ==========\n";

    cout << fixed << setprecision(2);

    cout << left
         << setw(23) << "Algorithm"
         << setw(13) << "Avg WT"
         << setw(13) << "Avg TAT"
         << setw(13) << "Avg RT"
         << setw(15) << "CPU Util (%)"
         << "\n";

    cout << string(77, '-') << "\n";

    for (const AlgorithmResult& result : results) {

        cout << left
             << setw(23) << result.name
             << setw(13) << result.averageWT
             << setw(13) << result.averageTAT
             << setw(13) << result.averageRT
             << setw(15) << result.cpuUtilisation
             << "\n";
    }

    cout << string(77, '-') << "\n";
}
