#pragma once

struct Process {
    int processID;
    int arrivalTime;
    int burstTime;
    int priority;
    int queueLevel;

    int startTime;
    int completionTime;
    int turnaroundTime;
    int waitingTime;
 
};

struct ExecutionSegment {
    int processID;  // 0 represents CPU idle
    int startTime;
    int endTime;
};