#include "InsertionSort.hpp"

std::string_view InsertionSort::getName() const {
    return "Insertion Sort";
}

std::vector<Step> InsertionSort::generateSteps(std::vector<int> data) {
    std::vector<Step> steps;
    if (data.size() < 2) {
        return steps;
    }

    for (int i = 1; i < data.size(); ++i) {
        int j = i;
        while (j > 0) {
            if (data[j - 1] > data[j]) {
                std::swap(data[j - 1], data[j]);
                steps.emplace_back(j - 1, j, true);
                --j;
            } else {
                steps.emplace_back(j - 1, j, false);
                break;
            }
        }
    }
    return steps;
}