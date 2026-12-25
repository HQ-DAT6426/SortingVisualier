#include <algorithm>
#include <vector>
#include <raylib.h>
#include "Step.hpp"
#include "SimulationSession.hpp"
#include "TopBar.hpp"
#include "Canvas.hpp"
#include "sort_visual.hpp"
#include "DataModal.hpp"

int main() {
    const int screenWidth = 800;
    const int screenHeight = 450;
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(screenWidth, screenHeight, "Mô phỏng thuật toán sắp xếp");

    SimulationSession session;
    std::vector<int> initialData, data;
    std::vector<Step> steps;

    TopBarState topBarState;
    CanvasState canvasState;
    DataConfig dataCfg;
    DataModalState dataModal;

    int currentStep = -1;
    float timer = 0.0f;
    int lastFps = -1;

    auto advanceStep = [&]() {
        if (currentStep + 1 < (int)steps.size()) {
            ++currentStep;
            const Step& s = steps[currentStep];
            if (s.getIsSwap()) std::swap(data[s.getIndex1()], data[s.getIndex2()]);
            return true;
        }
        return false;
    };

    while (!WindowShouldClose()) {
        // Đang chạy hoặc mở modal -> bung FPS; đang pause -> hạ xuống mức thấp để giảm CPU
        int targetFps = (topBarState.isPlaying || dataModal.isOpen) ? 30 : 10;
        if (targetFps != lastFps) {
            SetTargetFPS(targetFps);
            lastFps = targetFps;
        }

        int curW = GetScreenWidth();
        int curH = GetScreenHeight();

        BeginDrawing();
        ClearBackground(RAYWHITE);

        TopBarAction action = TopBarAction::None;
        if (!dataModal.isOpen) {
            action = DrawTopBar(curW, topBarState);
            UpdateCanvasFromAction(canvasState, action);
        } else {
            DrawTopBar(curW, topBarState);
        }

        if (action == TopBarAction::ChoiceData) {
            dataModal.isOpen = true;
            topBarState.isPlaying = false;
        } else if (action == TopBarAction::AlgoChanged) {
            currentStep = -1;
            timer = 0.0f;
            data = initialData;
            session.generateSteps(GetAlgoName(topBarState.algo));
            steps = session.getSteps();
        } else if (action == TopBarAction::Reset) {
            currentStep = -1;
            timer = 0.0f;
            data = initialData;
        } else if (action == TopBarAction::Step) {
            advanceStep();
        }

        if (topBarState.isPlaying && !dataModal.isOpen) {
            timer += GetFrameTime();
            if (timer >= 0.4f) {
                timer = 0.0f;
                if (!advanceStep()) topBarState.isPlaying = false;
            }
        }

        const Step* stepPtr = (currentStep >= 0 && currentStep < (int)steps.size()) ? &steps[currentStep] : nullptr;
        bool finished = !steps.empty() && currentStep == (int)steps.size() - 1;

        DrawCanvas(curW, curH, 56,
                   canvasState, topBarState.isPlaying,
                   topBarState.algo, data, stepPtr, finished);

        if (DrawDataModal(curW, curH, dataCfg, dataModal)) {
            session.generateDataArray(dataCfg.count, dataCfg.minVal, dataCfg.maxVal);
            data = session.getDataArray();
            initialData = data;
            session.generateSteps(GetAlgoName(topBarState.algo));
            steps = session.getSteps();
            currentStep = -1;
            timer = 0.0f;
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}