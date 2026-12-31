#pragma once
namespace tests {
using namespace studio;
constexpr float tourEnd = 97.95f;
inline float tourStamp(float elapsed) {
    return 46.10f + elapsed;
}

constexpr int end = 72;
constexpr float begin = 45.5f, duration = 52.5f;
inline void route(Screen &ui, ImGuiIO &io, int n) {
    ImGuiKey k = n < 12   ? ImGuiKey_DownArrow
                 : n < 23 ? ImGuiKey_Enter
                 : n < 34 ? ImGuiKey_RightArrow
                 : n < 45 ? ImGuiKey_E
                 : n < 56 ? ImGuiKey_Backspace
                          : ImGuiKey_UpArrow;
    io.AddKeyEvent(k, n % 11 == 2);
}
inline bool check(Screen &s) {
    return s.moves >= 4;
}
inline bool snapshot(int n) {
    return n == 61 || n == 155 || n == 546 || n == 861 || n == 1110 || n == 1410 || n == 1960 || n == 2560 ||
           n == 2790;
}
inline void match(Screen &s, float t, ImGuiIO &io) {
    s.replay = true;
    s.stage = true;
    if (t >= 134.48f) {
        if (s.page || s.tab)
            s.show(0);
        s.selected = 0;
        s.targetX = 704;
        s.targetY = 190;
        return;
    }
    int page = 0, tab = 0, idx = 0;
    if (t > 47.2 && t < 50.7)
        page = 1;
    else if (t > 51.8 && t < 55.8)
        page = 2;
    else if (t > 57.0 && t < 60.65)
        page = 3;
    else if (t > 61.8 && t < 65.4)
        page = 4;
    else if (t > 66.1 && t < 69.7)
        page = 5;
    else if (t > 70.6 && t < 73.7)
        page = 6;
    else if (t > 74.5 && t < 78.3)
        page = 7;
    else if (t > 80.3 && t < 84.6)
        page = 8;
    else if (t > 96.72) {
        tab = 1;
        idx = 3;
    } else if (t > 87.55) {
        page = 11;
        idx = t < 88.1 ? 0 : t < 95.48 ? 1 : 2;
    } else if (t > 85.3) {
        tab = 1;
        idx = std::min(3, int((t - 85.3f) * 2));
    } else if (t >= 50)
        idx = std::min(7, 1 + int((t - 50) / 4.3f));
    if (page != s.page || tab != s.tab)
        s.show(page, tab, idx);
    s.selected = idx;
    s.targetY = 190;
    if (t > 87.55f && t < 96.72f) {
        s.value[11][0][1] = 25 - 3 * smooth((t - 88.2f) / .5f) + 20 * smooth((t - 90.6f) / 3.2f);
        s.value[11][0][2] = 28;
    }
}
} // namespace tests
