#include "DataModal.hpp"

namespace {

bool DrawBtn(Rectangle r, const char* label, Color bg) {
    bool hit = CheckCollisionPointRec(GetMousePosition(), r);
    DrawRectangleRec(r, hit ? ColorBrightness(bg, 0.25f) : bg);
    DrawRectangleLinesEx(r, 1.0f, RAYWHITE);
    int w = MeasureText(label, 20);
    DrawText(label, (int)(r.x + (r.width - w) * 0.5f), (int)(r.y + 8), 20, RAYWHITE);
    return hit && IsMouseButtonPressed(MOUSE_LEFT_BUTTON);
}

void DrawStepperRow(float x, float y, const char* name, int& val, int minAllowed) {
    DrawText(name, (int)x, (int)(y + 9), 20, LIGHTGRAY);
    if (DrawBtn({x + 110, y, 42, 38}, "-", {58, 66, 82, 255})) {
        if (--val < minAllowed) val = minAllowed;
    }

    Rectangle box{x + 158, y, 114, 38};
    DrawRectangleRec(box, {20, 24, 30, 255});
    DrawRectangleLinesEx(box, 1.0f, GRAY);
    const char* txt = TextFormat("%d", val);
    int tw = MeasureText(txt, 20);
    DrawText(txt, (int)(box.x + (box.width - tw) * 0.5f), (int)(box.y + 9), 20, RAYWHITE);

    if (DrawBtn({x + 278, y, 42, 38}, "+", {58, 66, 82, 255})) {
        if (val < 2147483647) ++val;
    }
}

} // namespace

bool DrawDataModal(int sw, int sh, DataConfig& cfg, DataModalState& m) {
    if (!m.isOpen) return false;

    DrawRectangle(0, 0, sw, sh, Fade(BLACK, 0.65f));
    Rectangle p{sw * 0.5f - 190, sh * 0.5f - 145, 380, 290};
    DrawRectangleRec(p, {28, 32, 40, 255});
    DrawRectangleLinesEx(p, 2.0f, SKYBLUE);
    DrawText("Random Array", (int)p.x + 24, (int)p.y + 18, 22, RAYWHITE);

    DrawStepperRow(p.x + 24, p.y + 64,  "Count", cfg.count,  1);
    DrawStepperRow(p.x + 24, p.y + 118, "Min",   cfg.minVal, -2147483647);
    DrawStepperRow(p.x + 24, p.y + 172, "Max",   cfg.maxVal, -2147483647);

    if (m.errorMsg[0]) {
        DrawText(m.errorMsg, (int)p.x + 24, (int)p.y + 216, 16, {255, 110, 110, 255});
    }

    if (DrawBtn({p.x + 150, p.y + 240, 102, 36}, "Cancel", {90, 96, 108, 255}) || IsKeyPressed(KEY_ESCAPE)) {
        m.errorMsg[0] = '\0';
        m.isOpen = false;
        return false;
    }

    if (DrawBtn({p.x + 262, p.y + 240, 94, 36}, "Apply", {38, 130, 82, 255}) || IsKeyPressed(KEY_ENTER)) {
        if (cfg.minVal > cfg.maxVal) {
            TextCopy(m.errorMsg, "Min must be <= Max.");
            return false;
        }
        m.errorMsg[0] = '\0';
        m.isOpen = false;
        return true;
    }

    return false;
}