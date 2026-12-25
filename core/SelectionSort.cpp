#include "SelectionSort.hpp"

#include <utility>

std::string_view SelectionSort::getName() const {
    return "Selection Sort";
}

std::vector<Step> SelectionSort::generateSteps(std::vector<int> data) {
    std::vector<Step> steps;
    if (data.size() < 2) {
        return steps;
    }

    for (int i = 0; i < data.size() - 1; ++i) {
        int minIdx = i;
        for (int j = i + 1; j < data.size(); ++j) {
            steps.emplace_back(minIdx, j, false);
            if (data[j] < data[minIdx]) {
                minIdx = j;
            }
        }
        if (minIdx != i) {
            std::swap(data[i], data[minIdx]);
            steps.emplace_back(i, minIdx, true);
        }
    }
    return steps;
}