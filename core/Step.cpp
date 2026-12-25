#include "Step.hpp"

Step::Step(int idx1, int idx2, bool swap) : index1(idx1), index2(idx2), isSwap(swap) {}
int Step::getIndex1() const {
    return index1;
}

int Step::getIndex2() const {
    return index2;
}

bool Step::getIsSwap() const {
    return isSwap;
}
