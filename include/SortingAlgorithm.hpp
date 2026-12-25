#pragma once

#include <vector>
#include <string>
#include "Step.hpp"

class SortingAlgorithm {
    public:
        virtual ~SortingAlgorithm() = default;
        virtual std::string_view getName() const = 0;
        virtual std::vector<Step> generateSteps(std::vector<int> data) = 0;
};
