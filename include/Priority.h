#pragma once

#include <vector>
#include "Process.h"

void PriorityScheduling(
    std::vector<Process>& processes,
    std::vector<ExecutionSegment>& timeline
);