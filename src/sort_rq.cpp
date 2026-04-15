#include "header.hpp"

#include <algorithm>

bool compare_by_rq(const Job& a, const Job& b) {
    if (a.r == b.r) {
        return a.q > b.q;
    }

    return a.r < b.r;
}

int sort_rq(std::vector<Job> jobs) {
    std::sort(jobs.begin(), jobs.end(), compare_by_rq);
    return calculate_cmax(jobs);
}