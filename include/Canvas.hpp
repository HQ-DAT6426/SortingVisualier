// Canvas.hpp
#pragma once
#include "raylib.h"
#include "TopBar.hpp"
#include "Step.hpp"
#include <vector>


struct CanvasState {
    const char* lastActionLabel = "Chua nhan nut nao";
    int actionCount = 0;
};

void UpdateCanvasFromAction(CanvasState& canvas, TopBarAction action);
void DrawCanvas(int screenWidth, int screenHeight, int topBarHeight,
                const CanvasState& canvas, bool isPlaying,
                SortAlgo algo, const std::vector<int>& data,
                const Step* stepObj, bool finished);