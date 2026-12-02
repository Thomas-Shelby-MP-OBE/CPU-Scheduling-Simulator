
#pragma once

#include <vector>
#include "Process.h"

void MultilevelQueueScheduling(
    std::vector<Process>& processes,
    std::vector<ExecutionSegment>& timeline
);
