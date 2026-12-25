#pragma once

class Step {
    private:
        int index1;
        int index2;
        bool isSwap;
    public:
        Step(int idx1, int idx2, bool swap);
        int getIndex1() const;
        int getIndex2() const;
        bool getIsSwap() const;
};