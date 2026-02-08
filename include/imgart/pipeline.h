#pragma once

#include "imgart/image.h"
#include "imgart/filters.h"
#include <vector>
#include <string>
#include <chrono>
#include <iostream>

namespace imgart {

struct StageResult {
    std::string name;
    double elapsed_ms;
};

class Pipeline {
public:
    // Add a named stage
    Pipeline& add(const std::string& name, Filter filter) {
        stages_.push_back({name, std::move(filter)});
        return *this; // allows chaining: pipeline.add(...).add(...)
    }

    // Execute all stages, returns final image
    // Optionally prints timing info
    Image execute(const Image& input, bool verbose = false) const {
        Image current = input; // deep copy — input is unchanged

        for (const auto& stage : stages_) {
            auto start = std::chrono::high_resolution_clock::now();
            current = stage.filter(current);
            auto end = std::chrono::high_resolution_clock::now();

            double ms = std::chrono::duration<double, std::milli>(end - start).count();

            if (verbose) {
                std::cout << "  [" << stage.name << "] "
                          << ms << " ms" << std::endl;
            }
        }

        return current;
    }

    size_t size() const { return stages_.size(); }

private:
    struct Stage {
        std::string name;
        Filter filter;
    };

    std::vector<Stage> stages_;
};

} // namespace imgart