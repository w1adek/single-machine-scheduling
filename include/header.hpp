#pragma once

#include <string>
#include <vector>

struct Job {
    int id;
    int r;  // release time
    int p;  // processing time
    int q;  // cooling time
};

struct Instance {
    int size;
    std::vector<Job> jobs;
};

struct Result {
    int cmax;
    std::vector<Job> order;
};

Instance load_instance(const std::string& filepath);

int calculate_cmax(const std::vector<Job>& jobs);
int sort_r(std::vector<Job> jobs);
int sort_rq(std::vector<Job> jobs);

Result schrage(const std::vector<Job>& jobs);
int schrage_pmtn(const std::vector<Job>& jobs);
void carlier(std::vector<Job>& jobs, int& ub);