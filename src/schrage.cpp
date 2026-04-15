#include "header.hpp"

#include <algorithm>

Result schrage(const std::vector<Job>& jobs) {
    std::vector<Job> N = jobs;
    std::vector<Job> G;
    int t = 0;
    int cmax = 0;
    std::vector<Job> order;

    while (!G.empty() || !N.empty()) {
        while (!N.empty()) {
            int min_idx = 0;

            for (int i = 1; i < static_cast<int>(N.size()); ++i) {
                if (N[i].r < N[min_idx].r) {
                    min_idx = i;
                }
            }

            if (N[min_idx].r > t) break;

            G.push_back(N[min_idx]);
            N.erase(N.begin() + min_idx);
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

        Job chosen = G[best_idx];
        G.erase(G.begin() + best_idx);

        order.push_back(chosen);
        t = t + chosen.p;
        cmax = std::max(cmax, t + chosen.q);
    }

    return {cmax, order};
}