#pragma once

struct Process {
    int processID;
    int arrivalTime;
    int burstTime;

    int startTime;
    int completionTime;
    int turnaroundTime;
    int waitingTime;
};