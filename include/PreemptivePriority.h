#pragma once

#include <vector>
#include "Process.h"

void PreemptivePriorityScheduling(
    std::vector<Process>& processes,
    std::vector<ExecutionSegment>& timeline
);