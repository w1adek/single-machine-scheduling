#include "header.hpp"

#include <algorithm>

bool compare_by_r(const Job& a, const Job& b) {
    return a.r < b.r;
}

int sort_r(std::vector<Job> jobs) {
    std::sort(jobs.begin(), jobs.end(), compare_by_r);
    return calculate_cmax(jobs);
}