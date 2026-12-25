#pragma once
#include <vector>
class DataArray {
    private:
        std::vector<int> data;
    public:
        DataArray();
        void generateRandomData(int size, int minValue, int maxValue);
        std::vector<int>& getData();
        int getSize() const;
};
