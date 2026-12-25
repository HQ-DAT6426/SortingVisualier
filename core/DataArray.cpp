#include "DataArray.hpp"
#include <vector>
#include <cstdlib>

DataArray::DataArray() = default;
void DataArray::generateRandomData(int size, int minValue, int maxValue) {
    data.clear();
    for (int i = 0; i < size; ++i) {
        int randomValue = minValue + rand() % (maxValue - minValue + 1);
        data.push_back(randomValue);
    }
}
std::vector<int>& DataArray::getData() {
    return data;
}
int DataArray::getSize() const {
    return data.size();
}