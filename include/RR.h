#pragma once

#include <vector>
#include "Process.h"

void RoundRobin(
    std::vector<Process>& processes,
    int timeQuantum,
    std::vector<ExecutionSegment>& timeline
);