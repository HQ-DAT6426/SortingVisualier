#pragma once

enum class TopBarAction {
    None,
    Play,
    Pause,
    Reset,
    Step,
    AlgoChanged,
    ChoiceData
};

enum class SortAlgo { BubbleSort, SelectionSort, InsertionSort, QuickSort, MergeSort };

struct TopBarState {
    bool isPlaying = false;
    SortAlgo algo = SortAlgo::BubbleSort;
    bool dataModalOpen = false;
};

const char* GetAlgoName(SortAlgo algo);

TopBarAction DrawTopBar(int screenWidth, TopBarState& state);