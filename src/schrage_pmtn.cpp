#include "header.hpp"

#include <algorithm>
#include <limits>

int schrage_pmtn(const std::vector<Job>& jobs) {
    std::vector<Job> N = jobs;
    std::vector<Job> G;
    int t = 0;
    int cmax = 0;

    Job l = {0, 0, 0, std::numeric_limits<int>::max()};

    while (!G.empty() || !N.empty()) {
        while (!N.empty()) {
            int min_idx = 0;

            for (int i = 1; i < static_cast<int>(N.size()); ++i) {
                if (N[i].r < N[min_idx].r) {
                    min_idx = i;
                }
            }

            if (N[min_idx].r > t) break;

            Job j = N[min_idx];
            G.push_back(N[min_idx]);
            N.erase(N.begin() + min_idx);

            if (j.q > l.q) {
                l.p = t - j.r;
                t = j.r;

                if (l.p > 0) {
                    G.push_back(l);
                }
            }
        }

        if (G.empty()) {
            int min_idx = 0;

            for (int i = 1; i < static_cast<int>(N.size()); ++i) {
                if (N[i].r < N[min_idx].r) {
                    min_idx = i;
                }
            }

            t = N[min_idx].r;
            continue;
        }

        int best_idx = 0;

        for (int i = 1; i < static_cast<int>(G.size()); ++i) {
            if (G[i].q > G[best_idx].q) {
                best_idx = i;
            }
        }

        l = G[best_idx];
        G.erase(G.begin() + best_idx);

        t = t + l.p;
        cmax = std::max(cmax, t + l.q);
    }

    return cmax;
}