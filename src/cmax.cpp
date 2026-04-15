#include "header.hpp"

#include <algorithm>

int calculate_cmax(const std::vector<Job>& jobs) {
    int current_time = 0;
    int cmax = 0;

    for (const auto& job : jobs) {
        current_time = std::max(current_time, job.r) + job.p;
        cmax = std::max(cmax, current_time + job.q);
    }

    return cmax;
}