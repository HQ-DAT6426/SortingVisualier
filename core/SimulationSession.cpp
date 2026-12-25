#include <vector>
#include "SimulationSession.hpp"
#include "DataArray.hpp"
#include "Step.hpp"
#include "BubbleSort.hpp"
#include "SelectionSort.hpp"
#include "InsertionSort.hpp"

SimulationSession::SimulationSession(){}

void SimulationSession::generateDataArray(int size, int minValue, int maxValue) {
    dataArray.generateRandomData(size, minValue, maxValue);
}

std::vector<int> SimulationSession::getDataArray() {
    return dataArray.getData();
}

void SimulationSession::generateSteps(std::string algorithmName) {
    if(algorithmName == "Bubble Sort") {
        // Implement Bubble Sort steps generation
        BubbleSort bubbleSort;
        steps = bubbleSort.generateSteps(dataArray.getData());
    } else if(algorithmName == "Selection Sort") {
        // Implement Selection Sort steps generation
        SelectionSort selectionSort;
        steps = selectionSort.generateSteps(dataArray.getData());
    } else if(algorithmName == "Insertion Sort") {
        // Implement Insertion Sort steps generation
        InsertionSort insertionSort;
        steps = insertionSort.generateSteps(dataArray.getData()); 
    } else if(algorithmName == "Merge Sort") {
        // Implement Merge Sort steps generation
    } else if(algorithmName == "Quick Sort") {
        // Implement Quick Sort steps generation
    }
    
}

std::vector<Step>& SimulationSession::getSteps() {
    return steps;
}
