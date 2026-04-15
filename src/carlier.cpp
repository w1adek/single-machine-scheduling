#include "header.hpp"

#include <algorithm>
#include <limits>

void carlier(std::vector<Job>& jobs, int& ub) {
    Result res = schrage(jobs);
    int u = res.cmax;
    std::vector<Job>& pi = res.order;
    int n = static_cast<int>(pi.size());

    if (u < ub) {
        ub = u;
    }

    std::vector<int> C(n);
    int t = 0;
    
    for (int j = 0; j < n; ++j) {
        t = std::max(t, pi[j].r) + pi[j].p;
        C[j] = t;
    }

    int b = -1;

    for (int j = n - 1; j >= 0; --j) {
        if (C[j] + pi[j].q == u) {
            b = j;
            break;
        }
    }

    int a = -1;

    for (int j = 0; j <= b; ++j) {
        int sum_p = 0;

        for (int k = j; k <= b; ++k) {
            sum_p += pi[k].p;
        }

        if (pi[j].r + sum_p + pi[b].q == u) {
            a = j;
            break;
        }
    }

    int c = -1;
    
    for (int j = b - 1; j >= a; --j) {
        if (pi[j].q < pi[b].q) {
            c = j;
            break;
        }
    }

    if (c == -1) {
        return;
    }

    int r_hat = std::numeric_limits<int>::max();
    int q_hat = std::numeric_limits<int>::max();
    int p_hat = 0;

    for (int j = c + 1; j <= b; ++j) {
        r_hat = std::min(r_hat, pi[j].r);
        q_hat = std::min(q_hat, pi[j].q);
        p_hat += pi[j].p;
    }

    int job_idx = -1;

    for (int i = 0; i < static_cast<int>(jobs.size()); ++i) {
        if (jobs[i].id == pi[c].id) {
            job_idx = i;
            break;
        }
    }

    int saved_r = jobs[job_idx].r;
    jobs[job_idx].r = std::max(jobs[job_idx].r, r_hat + p_hat);
    int lb = schrage_pmtn(jobs);

    if (lb < ub) {
        carlier(jobs, ub);
    }

    jobs[job_idx].r = saved_r;

    int saved_q = jobs[job_idx].q;
    jobs[job_idx].q = std::max(jobs[job_idx].q, q_hat + p_hat);
    lb = schrage_pmtn(jobs);

    if (lb < ub) {
        carlier(jobs, ub);
    }

    jobs[job_idx].q = saved_q;
}