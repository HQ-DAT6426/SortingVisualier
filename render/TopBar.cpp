#include "TopBar.hpp"
#include <raylib.h>

static bool DrawButton(Rectangle rect, const char* label, Color baseColor) {
    Vector2 mouse = GetMousePosition();
    bool hovered = CheckCollisionPointRec(mouse, rect);
    bool clicked = hovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);

    Color fill = hovered ? ColorBrightness(baseColor, 0.2f) : baseColor;
    DrawRectangleRec(rect, fill);
    DrawRectangleLinesEx(rect, 1.5f, BLACK);

    int fontSize = 18;
    int textWidth = MeasureText(label, fontSize);
    int tx = (int)(rect.x + (rect.width - textWidth) / 2);
    int ty = (int)(rect.y + (rect.height - fontSize) / 2);
    DrawText(label, tx, ty, fontSize, RAYWHITE);

    return clicked;
}

const char* GetAlgoName(SortAlgo algo) {
    switch (algo) {
        case SortAlgo::BubbleSort:    return "Bubble Sort";
        case SortAlgo::SelectionSort: return "Selection Sort";
        case SortAlgo::InsertionSort: return "Insertion Sort";
        case SortAlgo::QuickSort:     return "Quick Sort";
        case SortAlgo::MergeSort:     return "Merge Sort";
    }
    return "Bubble Sort";
}

static const char* GetAlgoNameForButton(SortAlgo algo) {
    switch (algo) {
        case SortAlgo::BubbleSort:    return "Bubble";
        case SortAlgo::SelectionSort: return "Selection";
        case SortAlgo::InsertionSort: return "Insertion";
        case SortAlgo::QuickSort:     return "Quick";
        case SortAlgo::MergeSort:     return "Merge";
    }
    return "Bubble";
}

static SortAlgo NextAlgo(SortAlgo algo) {
    return static_cast<SortAlgo>((static_cast<int>(algo) + 1) % 5);
}


TopBarAction DrawTopBar(int screenWidth, TopBarState& state) {
    const int barHeight = 56;
    DrawRectangle(0, 0, screenWidth, barHeight, DARKGRAY);
    DrawLine(0, barHeight, screenWidth, barHeight, BLACK);

    const float btnW = 90.0f;
    const float btnH = 34.0f;
    const float gap = 10.0f;
    const float y = (barHeight - btnH) / 2.0f;
    float x = 16.0f;

    TopBarAction action = TopBarAction::None;

    const char* playLabel = state.isPlaying ? "Pause" : "Play";
    Color playColor = state.isPlaying ? MAROON : DARKGREEN;
    if (DrawButton({x, y, btnW, btnH}, playLabel, playColor)) {
        state.isPlaying = !state.isPlaying;
        action = state.isPlaying ? TopBarAction::Play : TopBarAction::Pause;
    }
    x += btnW + gap;

    if (DrawButton({x, y, btnW, btnH}, "Reset", GOLD)) {
        state.isPlaying = false;
        action = TopBarAction::Reset;
    }
    x += btnW + gap;

    if (DrawButton({x, y, btnW, btnH}, "Step", DARKBLUE)) {
        state.isPlaying = false;
        action = TopBarAction::Step;
    }
    x += btnW + gap;

    const float algoBtnW = 140.0f;
    if (DrawButton({x, y, algoBtnW, btnH}, TextFormat("Algo: %s", GetAlgoNameForButton(state.algo)), PURPLE)) {
        state.isPlaying = false;
        state.algo = NextAlgo(state.algo);
        action = TopBarAction::AlgoChanged;
    }
    x += algoBtnW + gap;
    const float dataBtnW = 116.0f;
    if (DrawButton({x, y, dataBtnW, btnH}, "Choice Data", DARKPURPLE)) {
        state.isPlaying = false;
        state.dataModalOpen = true;
        action = TopBarAction::ChoiceData;
    }

    return action;
}