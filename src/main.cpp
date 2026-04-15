#include "header.hpp"

#include <iostream>
#include <string>
#include <vector>

int main() {
    std::vector<std::string> files = {
        "data/data1.txt",
        "data/data2.txt",
        "data/data3.txt",
        "data/data4.txt"
    };

    int sum_natural = 0, sum_r = 0, sum_rq = 0;
    int sum_sch = 0, sum_pmtn = 0, sum_carlier = 0;

    for (const auto& path : files) {
        Instance inst = load_instance(path);

        int natural  = calculate_cmax(inst.jobs);
        int by_r     = sort_r(inst.jobs);
        int by_rq    = sort_rq(inst.jobs);
        int sch      = schrage(inst.jobs).cmax;
        int sch_pmtn = schrage_pmtn(inst.jobs);

        int ub = sch;
        carlier(inst.jobs, ub);

        sum_natural += natural;
        sum_r       += by_r;
        sum_rq      += by_rq;
        sum_sch     += sch;
        sum_pmtn    += sch_pmtn;
        sum_carlier += ub;

        std::cout << path << " | size=" << inst.size
                  << " | natural=" << natural
                  << " | sort_r=" << by_r
                  << " | sort_rq=" << by_rq
                  << " | schrage=" << sch
                  << " | schrage_pmtn=" << sch_pmtn
                  << " | carlier=" << ub << std::endl;
    }

    std::cout << "\nSUM"
              << " | natural=" << sum_natural
              << " | sort_r=" << sum_r
              << " | sort_rq=" << sum_rq
              << " | schrage=" << sum_sch
              << " | schrage_pmtn=" << sum_pmtn
              << " | carlier=" << sum_carlier << std::endl;

    return 0;
}