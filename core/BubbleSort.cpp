#include "BubbleSort.hpp"


std::string_view BubbleSort::getName() const {
    return "Bubble Sort";
}
std::vector<Step> BubbleSort::generateSteps(std::vector<int> data) {
    std::vector<Step> steps;
    if (data.size() < 2) {
        return steps;
    }
    for (int i = 0; i < data.size() - 1; ++i) {
        for (int j = 0; j < data.size() - i - 1; ++j) {
            if (data[j] > data[j + 1]) {
                std::swap(data[j], data[j + 1]);
                steps.emplace_back(j, j + 1, true);
            } else {
                steps.emplace_back(j, j + 1, false);
            }
        }
    }
    return steps;
}
