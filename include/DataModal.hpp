#pragma once
#include "raylib.h"

struct DataConfig {
    int count = 12;
    int minVal = 1;
    int maxVal = 50;
};

struct DataModalState {
    bool isOpen = false;
    int activeField = 0;
    char errorMsg[128] = "";
};

bool DrawDataModal(int screenWidth, int screenHeight,
                   DataConfig& cfg, DataModalState& modal);