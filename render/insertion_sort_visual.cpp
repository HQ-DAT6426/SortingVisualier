// insertion_sort_visual.cpp
#include "sort_visual.hpp"
#include <cstdio>

static Color GetInsertionCellColor(int index, const Step* stepObj, bool finished) {
    if (finished) return Color{ 198, 239, 206, 255 };
    if (stepObj != nullptr && (index == stepObj->getIndex1() || index == stepObj->getIndex2())) {
        return ORANGE;
    }
    return RAYWHITE;
}

static const char* GetInsertionStepTag(const Step* stepObj, bool finished) {
    if (finished) return "DONE";
    if (stepObj == nullptr) return "READY";
    return stepObj->getIsSwap() ? "SWAP" : "COMPARE";
}

void DrawInsertionSortVisual(int canvasX, int canvasWidth, int topY,
                             const std::vector<int>& data,
                             const Step* stepObj, bool finished) {
    if (data.empty()) return;

    const int n = static_cast<int>(data.size());
    const int gap = 8;
    int cellSize = (canvasWidth - 48 - gap * (n - 1)) / n;
    if (cellSize > 56) cellSize = 56;
    if (cellSize < 24) cellSize = 24;

    const int totalWidth = n * cellSize + (n - 1) * gap;
    int x = canvasX + (canvasWidth - totalWidth) / 2;
    const int fontSize = (cellSize >= 44) ? 20 : 15;

    for (int i = 0; i < n; ++i) {
        Rectangle box = { (float)x, (float)topY, (float)cellSize, (float)cellSize };
        DrawRectangleRec(box, GetInsertionCellColor(i, stepObj, finished));
        DrawRectangleLinesEx(box, 2.0f, DARKBLUE);

        char label[16];
        std::snprintf(label, sizeof(label), "%d", data[i]);
        int tw = MeasureText(label, fontSize);
        DrawText(label, x + (cellSize - tw) / 2, topY + (cellSize - fontSize) / 2, fontSize, BLACK);

        x += cellSize + gap;
    }

    DrawText(GetInsertionStepTag(stepObj, finished), canvasX + 24, topY + cellSize + 18, 20, DARKGRAY);
}