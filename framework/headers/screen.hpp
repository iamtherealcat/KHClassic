#pragma once
#include "../widgets/draw.hpp"
namespace studio {
struct Screen : Surface {
    int page = 0, tab = 0, selected = 0, offset = 0, prev = -1, previousTab = 0;
    int parent = 0, returnRow = 0;
    float targetX = 704, targetY = 190, highlight = 0, lineAt = 0, layoutH = 0, slide = 1, opacity = 1,
          pressed = 0, scroll = 0;
    bool replay = false;
    int moves = 0;
    std::string note;
    float noteTime = 0;
    float value[32][4][32]{}, toggle[32][4][32]{};
    explicit Screen(Fonts f);
    void show(int p, int t = 0, int index = 0);
    void escape();
    void draw();
    void logo(float, float);
};
} // namespace studio
