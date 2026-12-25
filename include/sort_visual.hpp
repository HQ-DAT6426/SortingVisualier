// bubble_sort_visual.hpp
#pragma once
#include "raylib.h"
#include "Step.hpp"
#include <vector>

void DrawBubbleSortVisual(int canvasX, int canvasWidth, int topY,
                          const std::vector<int>& data,
                          const Step* stepObj, bool finished);
void DrawInsertionSortVisual(int canvasX, int canvasWidth, int topY,
                             const std::vector<int>& data,
                             const Step* stepObj, bool finished);

void DrawSelectionSortVisual(int canvasX, int canvasWidth, int topY,
                             const std::vector<int>& data,
                             const Step* stepObj, bool finished);