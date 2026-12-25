#pragma once
#include <vector>
#include <string>
#include "DataArray.hpp"
#include "Step.hpp"

class SimulationSession {
    private:
        DataArray dataArray;
        std::vector<Step> steps;
    public:
        SimulationSession();
        void generateDataArray(int size, int minValue, int maxValue);
        std::vector<int> getDataArray();
        void generateSteps(std::string algorithmName);
        std::vector<Step>& getSteps();
};