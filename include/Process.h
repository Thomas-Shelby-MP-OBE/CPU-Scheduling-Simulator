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
    int responseTime;
 
};

struct ExecutionSegment {
    int processID;  // -1 represents CPU idle
    int startTime;
    int endTime;
};