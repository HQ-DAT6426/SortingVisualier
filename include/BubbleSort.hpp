#pragma once

#include "SortingAlgorithm.hpp"

class BubbleSort : public SortingAlgorithm {
    public:
        std::string_view getName() const override;
        std::vector<Step> generateSteps(std::vector<int> data) override;
};
