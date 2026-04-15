#include "header.hpp"

#include <fstream>
#include <stdexcept>

Instance load_instance(const std::string& filepath) {
    std::ifstream file(filepath);

    if (!file.is_open()) {
        throw std::runtime_error("Cannot open file: " + filepath);
    }

    Instance inst;
    file >> inst.size;
    inst.jobs.reserve(inst.size);

    for (int i = 0; i < inst.size; ++i) {
        Job job;
        job.id = i + 1;
        file >> job.r >> job.p >> job.q;

        if (file.fail()) {
            throw std::runtime_error(
                "Failed to read job " + std::to_string(i + 1) + " from " + filepath
            );
        }

        inst.jobs.push_back(job);
    }

    return inst;
}