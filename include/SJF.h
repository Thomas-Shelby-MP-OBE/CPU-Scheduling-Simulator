#pragma once

#include <vector>
#include "Process.h"

void SJF(
    std::vector<Process>& processes,
    std::vector<ExecutionSegment>& timeline
);