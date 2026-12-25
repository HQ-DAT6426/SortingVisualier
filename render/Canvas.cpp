// Canvas.cpp
#include "Canvas.hpp"
#include "sort_visual.hpp"

void UpdateCanvasFromAction(CanvasState& canvas, TopBarAction action) {
    if (action == TopBarAction::Play)        { canvas.lastActionLabel = "PLAY";  canvas.actionCount++; }
    else if (action == TopBarAction::Pause)  { canvas.lastActionLabel = "PAUSE"; canvas.actionCount++; }
    else if (action == TopBarAction::Reset) { canvas.lastActionLabel = "RESET"; canvas.actionCount++; }
    else if (action == TopBarAction::Step)   { canvas.lastActionLabel = "STEP";  canvas.actionCount++; }
}

void DrawCanvas(int screenWidth, int screenHeight, int topBarHeight,
                const CanvasState& canvas, bool isPlaying,
                SortAlgo algo, const std::vector<int>& data,
                const Step* stepObj, bool finished) {
    Rectangle area = { 0.0f, (float)topBarHeight, (float)screenWidth, (float)(screenHeight - topBarHeight) };
    DrawRectangleRec(area, Color{ 245, 247, 250, 255 });
    DrawRectangleLinesEx(area, 1.0f, LIGHTGRAY);

    const int topY = topBarHeight + 120;
    if (algo == SortAlgo::BubbleSort) {
        DrawBubbleSortVisual(0, screenWidth, topY, data, stepObj, finished);
    }else if(algo == SortAlgo::InsertionSort){
        DrawInsertionSortVisual(0, screenWidth, topY, data, stepObj, finished);
    }else if(algo == SortAlgo::SelectionSort){
        DrawSelectionSortVisual(0, screenWidth, topY, data, stepObj, finished);
    }else{
        DrawText("chon thuat toan khac", screenWidth/3,topY,30, RED);
    }
}