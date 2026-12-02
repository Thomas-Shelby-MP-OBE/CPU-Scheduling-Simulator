
#include <iostream>
#include <vector>
#include <map>
#include <string>
#include <functional>
#include <stdexcept>

#include "Process.h"
#include "FCFS.h"
#include "SJF.h"
#include "RR.h"
#include "Priority.h"
#include "SRTF.h"
#include "PreemptivePriority.h"
#include "MLQ.h"

using namespace std;

using Scheduler = function<void(
    vector<Process>&,
    vector<ExecutionSegment>&
)>;

// --------------------------------------------------
// Helper: Create a process with clean initial values
// --------------------------------------------------

Process createProcess(
    int id,
    int arrival,
    int burst,
    int priority = 0,
    int queue = 1
) {
    Process p{};

    p.processID = id;
    p.arrivalTime = arrival;
    p.burstTime = burst;
    p.priority = priority;
    p.queueLevel = queue;

    return p;
}

// --------------------------------------------------
// Helper: Compare actual and expected Gantt charts
// --------------------------------------------------

bool compareTimelines(
    const vector<ExecutionSegment>& actual,
    const vector<ExecutionSegment>& expected
) {
    if (actual.size() != expected.size()) {
        return false;
    }

    for (size_t i = 0; i < actual.size(); i++) {

        if (actual[i].processID != expected[i].processID ||
            actual[i].startTime != expected[i].startTime ||
            actual[i].endTime != expected[i].endTime) {

            return false;
        }
    }

    return true;
}

// --------------------------------------------------
// Validate scheduling results mathematically
// --------------------------------------------------

int accumulateExpectedBurst(
    const vector<Process>& processes
);

void validateSchedule(
    const vector<Process>& originalProcesses,
    const vector<Process>& results,
    const vector<ExecutionSegment>& timeline
) {

    if (timeline.empty()) {
        throw runtime_error("Gantt chart is empty.");
    }

    if (timeline.front().startTime != 0) {
        throw runtime_error("Timeline does not begin at time 0.");
    }

    map<int, int> expectedBurst;
    map<int, int> executedTime;
    map<int, int> firstExecution;
    map<int, int> observedCompletion;

    for (const Process& p : originalProcesses) {
        expectedBurst[p.processID] = p.burstTime;
        executedTime[p.processID] = 0;
    }

    int totalBusyTime = 0;
    int totalIdleTime = 0;

    int previousEndTime = 0;

    for (const ExecutionSegment& segment : timeline) {

        if (segment.startTime != previousEndTime) {
            throw runtime_error(
                "Timeline contains a gap or overlapping segments."
            );
        }

        if (segment.endTime <= segment.startTime) {
            throw runtime_error("Invalid execution segment duration.");
        }

        int duration = segment.endTime - segment.startTime;

        if (segment.processID == -1) {

            totalIdleTime += duration;
        }
        else {

            if (expectedBurst.find(segment.processID) ==
                expectedBurst.end()) {

                throw runtime_error(
                    "Unknown process found in Gantt chart."
                );
            }

            auto original = originalProcesses.begin();

            while (original != originalProcesses.end() &&
                   original->processID != segment.processID) {
                ++original;
            }

            if (segment.startTime < original->arrivalTime) {
                throw runtime_error(
                    "Process executed before its arrival."
                );
            }

            if (executedTime[segment.processID] == 0) {
                firstExecution[segment.processID] =
                    segment.startTime;
            }

            executedTime[segment.processID] += duration;

            observedCompletion[segment.processID] =
                segment.endTime;

            totalBusyTime += duration;
        }

        previousEndTime = segment.endTime;
    }

    if (totalBusyTime !=
        accumulateExpectedBurst(originalProcesses)) {

        throw runtime_error(
            "Total CPU execution does not equal total burst time."
        );
    }

    // Verify each process individually.
    for (const Process& p : results) {

        int id = p.processID;

        if (executedTime[id] != p.burstTime) {
            throw runtime_error(
                "Incorrect execution duration for P" + to_string(id)
            );
        }

        if (observedCompletion[id] != p.completionTime) {
            throw runtime_error(
                "Incorrect completion time for P" + to_string(id)
            );
        }

        if (firstExecution[id] != p.startTime) {
            throw runtime_error(
                "Incorrect first execution time for P" + to_string(id)
            );
        }

        if (p.turnaroundTime !=
            p.completionTime - p.arrivalTime) {

            throw runtime_error(
                "Incorrect turnaround time for P" + to_string(id)
            );
        }

        if (p.waitingTime !=
            p.turnaroundTime - p.burstTime) {

            throw runtime_error(
                "Incorrect waiting time for P" + to_string(id)
            );
        }

        if (p.responseTime !=
            p.startTime - p.arrivalTime) {

            throw runtime_error(
                "Incorrect response time for P" + to_string(id)
            );
        }

        if (p.waitingTime < 0 || p.responseTime < 0) {
            throw runtime_error(
                "Negative waiting or response time for P" +
                to_string(id)
            );
        }
    }

    if (totalBusyTime + totalIdleTime != previousEndTime) {
        throw runtime_error("CPU time accounting is incorrect.");
    }
}

// --------------------------------------------------
// Calculate total expected burst time
// --------------------------------------------------

int accumulateExpectedBurst(
    const vector<Process>& processes
) {
    int total = 0;

    for (const Process& p : processes) {
        total += p.burstTime;
    }

    return total;
}

// --------------------------------------------------
// Run one automated test
// --------------------------------------------------

bool runTest(
    const string& testName,
    const vector<Process>& originalProcesses,
    const Scheduler& scheduler,
    const vector<ExecutionSegment>& expectedTimeline
) {

    cout << "\nRunning: " << testName << "\n";

    vector<Process> processes = originalProcesses;
    vector<ExecutionSegment> timeline;

    try {

        scheduler(processes, timeline);

        if (!compareTimelines(timeline, expectedTimeline)) {
            throw runtime_error("Gantt chart does not match expected output.");
        }

        validateSchedule(
            originalProcesses,
            processes,
            timeline
        );

        cout << "[PASS] " << testName << "\n";

        return true;
    }
    catch (const exception& e) {

        cout << "[FAIL] " << testName << "\n";
        cout << "Reason: " << e.what() << "\n";

        return false;
    }
}

// --------------------------------------------------
// Main test runner
// --------------------------------------------------

int main() {

    int passed = 0;
    int failed = 0;

    cout << "========================================\n";
    cout << " CPU SCHEDULING AUTOMATED TEST SUITE\n";
    cout << "========================================\n";

    // ----------------------------------------------
    // TEST 1: FCFS
    // ----------------------------------------------

    vector<Process> fcfsInput = {
        createProcess(1, 0, 4),
        createProcess(2, 1, 3),
        createProcess(3, 2, 2)
    };

    vector<ExecutionSegment> fcfsExpected = {
        {1, 0, 4},
        {2, 4, 7},
        {3, 7, 9}
    };

    if (runTest(
        "FCFS scheduling",
        fcfsInput,
        FCFS,
        fcfsExpected
    )) passed++;
    else failed++;

    // ----------------------------------------------
    // TEST 2: SJF
    // ----------------------------------------------

    vector<Process> sjfInput = {
        createProcess(1, 0, 7),
        createProcess(2, 2, 4),
        createProcess(3, 4, 1)
    };

    vector<ExecutionSegment> sjfExpected = {
        {1, 0, 7},
        {3, 7, 8},
        {2, 8, 12}
    };

    if (runTest(
        "SJF scheduling",
        sjfInput,
        SJF,
        sjfExpected
    )) passed++;
    else failed++;

    // ----------------------------------------------
    // TEST 3: ROUND ROBIN
    // ----------------------------------------------

    vector<Process> rrInput = {
        createProcess(1, 0, 5),
        createProcess(2, 1, 3),
        createProcess(3, 2, 4)
    };

    vector<ExecutionSegment> rrExpected = {
        {1, 0, 2},
        {2, 2, 4},
        {3, 4, 6},
        {1, 6, 8},
        {2, 8, 9},
        {3, 9, 11},
        {1, 11, 12}
    };

    Scheduler rrScheduler = [](auto& p, auto& t) {
        RoundRobin(p, 2, t);
    };

    if (runTest(
        "Round Robin scheduling",
        rrInput,
        rrScheduler,
        rrExpected
    )) passed++;
    else failed++;

    // ----------------------------------------------
    // TEST 4: NON-PREEMPTIVE PRIORITY
    // ----------------------------------------------

    vector<Process> priorityInput = {
        createProcess(1, 0, 5, 3),
        createProcess(2, 1, 2, 1),
        createProcess(3, 2, 1, 2)
    };

    vector<ExecutionSegment> priorityExpected = {
        {1, 0, 5},
        {2, 5, 7},
        {3, 7, 8}
    };

    if (runTest(
        "Non-preemptive Priority scheduling",
        priorityInput,
        PriorityScheduling,
        priorityExpected
    )) passed++;
    else failed++;

    // ----------------------------------------------
    // TEST 5: SRTF
    // ----------------------------------------------

    vector<Process> srtfInput = {
        createProcess(1, 0, 8),
        createProcess(2, 1, 4),
        createProcess(3, 2, 2)
    };

    vector<ExecutionSegment> srtfExpected = {
        {1, 0, 1},
        {2, 1, 2},
        {3, 2, 4},
        {2, 4, 7},
        {1, 7, 14}
    };

    if (runTest(
        "SRTF scheduling",
        srtfInput,
        SRTFScheduling,
        srtfExpected
    )) passed++;
    else failed++;

    // ----------------------------------------------
    // TEST 6: PREEMPTIVE PRIORITY
    // ----------------------------------------------

    vector<Process> ppInput = {
        createProcess(1, 0, 5, 3),
        createProcess(2, 1, 2, 1),
        createProcess(3, 2, 1, 2)
    };

    vector<ExecutionSegment> ppExpected = {
        {1, 0, 1},
        {2, 1, 3},
        {3, 3, 4},
        {1, 4, 8}
    };

    if (runTest(
        "Preemptive Priority scheduling",
        ppInput,
        PreemptivePriorityScheduling,
        ppExpected
    )) passed++;
    else failed++;

    // ----------------------------------------------
    // TEST 7: MULTILEVEL QUEUE
    // ----------------------------------------------

    vector<Process> mlqInput = {
        createProcess(1, 0, 5, 0, 1),
        createProcess(2, 1, 4, 0, 2),
        createProcess(3, 2, 3, 0, 3),
        createProcess(4, 3, 2, 0, 1)
    };

    vector<ExecutionSegment> mlqExpected = {
        {1, 0, 4},
        {4, 4, 6},
        {1, 6, 7},
        {2, 7, 11},
        {3, 11, 14}
    };

    if (runTest(
        "Multilevel Queue scheduling",
        mlqInput,
        MultilevelQueueScheduling,
        mlqExpected
    )) passed++;
    else failed++;

    // ----------------------------------------------
    // TEST 8: IDLE TIME - ALL SEVEN ALGORITHMS
    // ----------------------------------------------

    vector<Process> idleInput = {
        createProcess(1, 2, 2, 2, 3),
        createProcess(2, 6, 1, 1, 1)
    };

    vector<ExecutionSegment> idleExpected = {
        {-1, 0, 2},
        {1, 2, 4},
        {-1, 4, 6},
        {2, 6, 7}
    };

    Scheduler algorithms[] = {
        FCFS,
        SJF,
        [](auto& p, auto& t) {
            RoundRobin(p, 2, t);
        },
        PriorityScheduling,
        SRTFScheduling,
        PreemptivePriorityScheduling,
        MultilevelQueueScheduling
    };

    string algorithmNames[] = {
        "FCFS",
        "SJF",
        "Round Robin",
        "Non-preemptive Priority",
        "SRTF",
        "Preemptive Priority",
        "MLQ"
    };

    for (int i = 0; i < 7; i++) {

        if (runTest(
            algorithmNames[i] + " - Idle time handling",
            idleInput,
            algorithms[i],
            idleExpected
        )) passed++;
        else failed++;
    }

    // ----------------------------------------------
    // FINAL REPORT
    // ----------------------------------------------

    cout << "\n========================================\n";
    cout << "           TEST SUMMARY\n";
    cout << "========================================\n";

    cout << "Total Tests: " << passed + failed << "\n";
    cout << "Passed:      " << passed << "\n";
    cout << "Failed:      " << failed << "\n";

    if (failed == 0) {
        cout << "\nALL TESTS PASSED!\n";
    }
    else {
        cout << "\nSOME TESTS FAILED. Review the errors above.\n";
    }

    cout << "========================================\n";

    return failed == 0 ? 0 : 1;
}
