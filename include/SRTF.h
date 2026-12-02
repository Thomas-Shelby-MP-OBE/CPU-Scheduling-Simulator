
#pragma once

#include <vector>
#include "Process.h"

void SRTFScheduling(
    std::vector<Process>& processes,
    std::vector<ExecutionSegment>& timeline
);
