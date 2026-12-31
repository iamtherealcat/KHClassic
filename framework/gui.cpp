#include "headers/screen.hpp"
#include <sstream>
namespace studio {
namespace {
using Str = std::string;
std::vector<Str> parts(const Str &s, char sep = '|') {
    std::vector<Str> out;
    std::istringstream input(s);
    Str a;
    while (std::getline(input, a, sep))
        out.push_back(a);
    return out;
}
struct Page {
    Str titles;
    std::vector<Str> rows;
};
// Row type is purely presentational. No process access or external actions.
const Page pages[] = {
    {"MAIN|OPTIONS",
     {">Self Options|>Combat & Aimbot|>Weapon Options|>Vehicle Options|>Online|>Physgun|>Misc|>Anti-Cheat "
      "Bypasses",
      ":Language,English,Deutsch|>Crosshair|>Appearance & Themes|>Menu Position|>Keybinds|>Config|!Stop All "
      "Features (Panic-Light)"}},
    {"SELF OPTIONS",
     {"*Noclip|*Godmode|:Godmode,Safe,Normal|*Freecam|*Enter Car Before Shoot|!Teleport to Camera|*Click "
      "TP|:Waypoint,Safe,Direct|:Waypoint Refill,None,Health,Armor|*Infinite Stamina|*Invisible|*No "
      "Ragdoll|*Super Jump|*Seatbelt|*No Fall Damage|!Heal|!Armor|!Clean Player|!Clear Tasks|!Reset"}},
    {"VECTOR|TRIGGERBOT",
     {"#Vector Aimbot|*Enable Vector Aimbot|%Aimbot FOV,120|%Smoothness,20|:Target "
      "Bone,Nearest,Head,Chest|*Visible Check|*Humanizer|*Target NPCs|:Activation Key,Right Mouse "
      "(ADS),None,Left Mouse|*Draw FOV|*Ignore Friends|%Distance,500|!Reset",
      "*Enabled|%FOV,90|:Activation Key,None,Right Mouse (ADS)|*Visible Check|%Delay,100"}},
    {"ARSENAL|HOTKEYS|MODIFIERS",
     {"%Ammo Amount,250|:Give Method,Recommended,Default|!Reset Weapon State|!Heavy Revolver|!Standard "
      "Arsenal|!Upgrade Equipped Weapon|#Weapons by Category|:Melee,Unarmed,Knife|:Handguns,Vintage "
      "Pistol,Pistol|:SMGs,Micro SMG,SMG|:Rifles,Assault "
      "Rifle,Carbine|:Shotguns,Pump,Auto|:Snipers,Standard,Heavy|:Heavy,Standard,Compact|!Clear "
      "Selection|!Default Loadout",
      ":First Slot,None,1,2|:Second Slot,None,2,3|:Third Slot,None,3,4",
      "*Enabled|%Range,100|*Auto Reload|*No Spread|*No Recoil"}},
    {"DRIVING|TUNING|SPAWNER",
     {"*Car Fly|*CarFly V2|!Jump Vehicle|!Flip Vehicle Upright|%Speed Multiplier,10|*Grip|*Wall Drive|*Drive "
      "on Water|*Horn Boost [Risky]|*Seatbelt|*Cruise Control|%Cruise Speed,180|*Auto "
      "Drive|*Headlights|*Engine|*Doors|*Suspension|*Vehicle Trails|!Repair Vehicle|!Clean Vehicle|!Change "
      "Seat|!Lock Doors|!Reset Vehicle",
      ":Primary Color,Black,Silver,Blue|:Secondary "
      "Color,Silver,White,Black|%Suspension,100|:Wheels,Sport,Classic|*Neon|!Reset",
      ":Category,Sports,Sedans,Bikes|:Model,Default,Classic|*Inside Vehicle|!Spawn Vehicle"}},
    {"PLAYER|VEHICLES|TOOLS",
     {"!Refresh List|!Reverse Ped|:Sort,Distance,Name|:Filter,All,Friends|*Multi Select|!Clear "
      "Selection (0 selected)|>Attachments|#Players (0 of 0 - Page 1/1)|~No Other Players",
      "!Refresh List|:Sort,Distance,Name|*Multi Select|~No Vehicles",
      "*Show Names|*Show Distance|!Refresh List"}},
    {"PHYSGUN",
     {"*Physgun|>Physgun Advanced|#Vehicle Shot|*Vehicle Launcher|:Vehicle Launch Method,Use cars in "
      "area,Selected|*Select Vehicles (Freecam)|#Vehicle Trolls|!Restore Collision (All)|!Stop Vehicle "
      "Trolls"}},
    {"MISC", {">Vehicles & World|>Player Actions|>Time|>Emotes|*Vehicle Roof Grip|*Wall Climb"}},
    {"ANTI-CHEAT BYPASSES",
     {"#Protections|*Anti Block Control|*Anti Grief|*Anti Ragdoll|*Disable All Protections|*Anti-AFK "
      "Bypass|#Self Defense|*Self Defense (All)|#Weapon Bypasses|*Weapon State|*Vehicle "
      "State|*Movement|!Reset"}},
    {"CROSSHAIR", {"*Enabled|%Size,20|%Gap,20|%Thickness,8|:Color,White,Blue,Red"}},
    {"APPEARANCE & THEMES", {":Theme,Monochrome,Azure,Lilac,Ember|*Snow|*Show Footer|%Opacity,100"}},
    {"MENU POSITION",
     {":Position Preset,Top-Left (Default),Center,Top-Right|%Position Horizontal (X),100|%Position Vertical "
      "(Y),100|!Reset Menu Position"}},
    {"KEYBINDS", {":Menu Key,Insert,F4,Home|:Accept,Enter,Space|:Back,Backspace,Escape|!Restore Defaults"}},
    {"CONFIG", {"!Save Config|!Load Config|!Restore Defaults"}},
    {"ATTACHMENTS", {"*Preview|:Style,Default,Compact|!Reset"}},
    {"PHYSGUN ADVANCED", {"%Distance,100|%Power,100|*Draw Line"}},
    {"VEHICLES & WORLD", {"*Vehicle Labels|*Show Time|:Weather,Clear,Cloudy,Rain"}},
    {"PLAYER ACTIONS", {"!Wave|!Dance|!Reset"}},
    {"TIME", {"%Hour,24|%Minute,60|*Freeze Time"}},
    {"EMOTES", {":Type,Wave,Dance,Cheer|!Preview|!Reset"}}};
} // namespace
Screen::Screen(Fonts f) : Surface(f) {
    x = targetX;
    y = targetY;
    value[2][0][2] = 60;
    value[2][0][3] = 4;
    value[3][0][0] = 200;
    value[4][0][4] = 1;
    value[11][0][1] = 25;
    value[11][0][2] = 28;
    value[10][0][2] = 1;
    value[10][0][3] = 100;
}
void Screen::show(int p, int t, int index) {
    if (p != page || t != tab) {
        prev = page;
        previousTab = tab;
        slide = 0;
        scroll = 0;
        offset = 0;
        highlight = 0;
    }
    page = p;
    tab = t;
    selected = index;
    moves++;
}
void Screen::escape() {
    if (page == 0) {
        if (tab)
            show(0);
        else
            close = true;
        return;
    }
    if (page >= 14)
        show(parent, 0, returnRow);
    else if (page > 8)
        show(0, 1, page - 8);
    else
        show(0, 0, page - 1);
}
void Screen::logo(float X, float Y) {
    // Sharp-edged lettering. Short dry brush strands follow the direction of each stroke.
    unsigned seed = 317;
    auto ran = [&]() {
        seed = seed * 1664525u + 1013904223;
        return float(seed >> 8) / 16777216;
    };
    auto stroke = [&](float x1, float y1, float x2, float y2, float radius) {
        float dx = x2 - x1, dy = y2 - y1, n = sqrtf(dx * dx + dy * dy);
        auto v = [&](float t, float h) {
            return V(X + (x1 + t * dx - h * dy / n) * .956f, Y + (y1 + t * dy + h * dx / n) * .79f);
        };
        for (int j = 0; j < 49; j++) {
            float h = (ran() * 2 - 1) * radius;
            float t = .05f + ran() * .19f, f = .77f + ran() * .16f;
            float u = ran() * .27f - .21f, z = 1.19f - ran() * .23f;
            if (j < 26) {
                h *= .6f;
                t = .01f;
                f = .98f;
            }
            dl->AddTriangleFilled(v(u, h * .29f), v(t, h - 1.6f), v(f, h + .6f),
                                  al(fade(white, .13f + .61f * ran())));
            dl->AddTriangleFilled(v(t, h - .9f), v(f, h + 1.23f), v(z, h * .3f),
                                  al(fade(white, .34f + .52f * ran())));
        }
    };
    stroke(28, 7, 0, 70, 7);
    stroke(4, 40, 59, 1, 6);
    stroke(6, 38, 53, 81, 6);
    stroke(85, 7, 55, 70, 6);
    stroke(126, 1, 90, 68, 6);
    stroke(58, 38, 116, 29, 5);
    stroke(104, 72, 148, 5, 6);
    stroke(146, 3, 139, 49, 6);
    stroke(137, 48, 184, 6, 6);
    stroke(184, 7, 158, 70, 6);
    stroke(185, 60, 209, 9, 7);
    stroke(202, 11, 245, 8, 5);
    stroke(191, 35, 230, 31, 5);
    stroke(177, 64, 222, 56, 6);
    stroke(223, 67, 258, 8, 6);
    stroke(259, 7, 254, 60, 5);
    stroke(256, 59, 296, 0, 6);
    stroke(311, 6, 284, 53, 7);
    stroke(285, 51, 292, 62, 7);
    stroke(292, 62, 312, 51, 6);
    stroke(311, 54, 348, 1, 7);
}
void Screen::draw() {
    auto &io = ImGui::GetIO();
    auto key = [](ImGuiKey k) { return ImGui::IsKeyPressed(k, true); };
    slide = std::min(1.f, slide + dt * 6.7f);
    particles(false);
    if (key(ImGuiKey_Backspace) || right)
        escape();
    if (key(ImGuiKey_Q) || key(ImGuiKey_E)) {
        int n = (int)pages[page].rows.size();
        show(page, (tab + n + (key(ImGuiKey_Q) ? -1 : 1)) % n);
    }
    auto choices = parts(pages[page].titles);
    auto rows = parts(pages[page].rows.at(tab));
    auto enabled = [&](int j) { return rows[j][0] != '#' && rows[j][0] != '~'; };
    int len = int(rows.size()), count = 0;
    for (int j = 0; j < len; j++)
        if (enabled(j))
            count++;
    selected = std::clamp(selected, 0, len - 1);
    int direction = key(ImGuiKey_DownArrow) || io.MouseWheel < 0 ? 1
                    : key(ImGuiKey_UpArrow) || io.MouseWheel > 0 ? -1
                                                                 : 0;
    if (direction || !enabled(selected)) {
        do {
            selected = (selected + len + (direction ? direction : 1)) % len;
        } while (!enabled(selected));
        moves++;
    }
    bool footer = value[10][0][2] > .5f;
    int lines = std::min(9, len);
    float w = 512, rh = 44, header = 168 + 49, hh = header + rh * (lines + int(footer));
    if (!layoutH)
        layoutH = hh;
    chase(layoutH, hh, 21);
    if (held == 1) {
        targetX = x + delta.x;
        targetY = y + delta.y;
    }
    x = std::clamp(chase(x, targetX, held == 1 ? 130.f : 19.f), insetX() + 3, W - w - insetX() - 3);
    y = std::clamp(chase(y, targetY, held == 1 ? 130.f : 19.f), insetY() + 3, H - layoutH - insetY() - 3);
    float a = roundf(x), b = roundf(y);
    region(a, b, w, layoutH);
    bool mouseMoved = delta.x * delta.x + delta.y * delta.y > .5f;
    if (!replay && mouseMoved && hot(a, b + header, w, lines * rh)) {
        int j = int((mouse.y - b - header + scroll) / rh);
        if (j >= 0 && j < len && enabled(j))
            selected = j;
    }
    offset = std::clamp(offset, selected - lines + 1, selected);
    offset = std::max(offset, 0);
    chase(scroll, offset * rh, 21);
    chase(highlight, (selected - offset) * rh, 23);
    accent = std::array<C, 4>{white, rgb(0x71aeff), rgb(0xd0a6ff), rgb(0xff844b)}[int(value[10][0][0]) % 4];
    shade(a, b, w, layoutH, 6);
    rect(a, b, w, layoutH, fade(rgb(0x0d0d10), .35f + .00645f * value[10][0][3]), 5);
    materialVisible = true;
    image(effect.material, a, b, w, 168, 1, 5, ImDrawFlags_RoundCornersTop);
    clip(a, b, w, 168);
    logo(a + 85, b + 54);
    pop();
    topControls(a + w - 46, b + 9);
    dragBar(a, b, w, 168);
    float tw = w / choices.size();
    rect(a, b + 168, w, 49, rgb(0x0c0c0f));
    chase(lineAt, tw * (tab + .5f), 24);
    for (int j = 0; j < int(choices.size()); j++) {
        float m = a + tw * (j + .5f);
        text(m, b + 193, choices[j], 16.2f,
             mix(rgb(0xbcc4cd), accent, hover(60 + j, j == tab || hot(m - tw / 2, b + 168, tw, 49))), .5f, 2);
        if (tap(m - tw / 2, b + 168, tw, 49) && j != tab) {
            show(page, j);
            return;
        }
    }
    float ul = width(choices[tab], 16.2f, 2) * .92f;
    line(a + lineAt - ul / 2, b + 216, a + lineAt + ul / 2, b + 216, accent, 1.3f);
    float start = b + header;
    clip(a, start, w, std::max(1.f, layoutH - header - (footer ? rh : 0)));
    float s = start + highlight;
    gradient(a, s, w, rh, fade(white, .158f), fade(white, .07f));
    rect(a, s, 3, rh, accent);
    int ordinal = 0;
    for (int j = 0; j < len; j++) {
        if (enabled(j) && j <= selected)
            ordinal++;
        float py = start + rh * j - scroll;
        if (py + rh < start - 1 || py > start + lines * rh + 2)
            continue;
        auto cells = parts(rows[j].substr(1), ',');
        const auto &label = cells[0];
        char type = rows[j][0];
        float &v = value[page][tab][j], &animV = toggle[page][tab][j];
        float f = 1 - smooth(slide), left = a + 12 + 18 * f, cy = py + rh * .5f;
        bool sel = j == selected, clicked = hot(a, py, w, rh) && enabled(j) && press;
        bool go = clicked || (sel && (key(ImGuiKey_Enter) || key(ImGuiKey_Space)));
        int step = sel ? (key(ImGuiKey_LeftArrow) ? -1 : key(ImGuiKey_RightArrow) ? 1 : 0) : 0;
        if (clicked) {
            press = false;
            selected = j;
            actions++;
        }
        if (go || step) {
            moves++;
            pressed = 1;
        }
        if (go && type == '>') {
            int next = page == 0 ? (tab ? 8 + j : j + 1) : page == 5 ? 14 : page == 6 ? 15 : 16 + j;
            parent = page;
            returnRow = j;
            show(next);
            pop();
            return;
        }
        alpha = .42f + .58f * (1 - f);
        if (type == '#') {
            text(left, cy, label, 16, rgb(0xd5d9de), 0, 1);
            line(left + width(label, 16) + 12, cy, a + w - 8, cy, fade(white, .09f));
        } else
            text(left, cy, label, 18.3f,
                 sel           ? white
                 : type == '~' ? rgb(0x707278)
                               : rgb(0xe4e5e8),
                 0, sel ? 1 : 0);
        float rightEdge = a + w - 18;
        auto chevron = [&](float px, float sign) {
            line(px - 2 * sign, cy - 3, px + sign, cy, fade(white, .72f), 1.25f);
            line(px - 2 * sign, cy + 3, px + sign, cy, fade(white, .72f), 1.25f);
        };
        if (type == '>')
            chevron(rightEdge - 6, 1);
        if (type == '*') {
            if (go || step)
                v = 1 - v;
            float z = chase(animV, v, 21);
            rect(rightEdge - 42, cy - 11, 42, 22, mix(rgb(0x19191a), accent, z), 11);
            edge(rightEdge - 42, cy - 11, 42, 22, fade(white, .07f), 11);
            dot(rightEdge - 31 + 20 * z, cy, 8, mix(rgb(0xc9d1da), black, z));
            if (page == 10 && j == 1 && (go || step))
                stage = v > 0;
        }
        if (type == ':') {
            int total = (int)cells.size() - 1;
            if (step || go)
                v = float((int(v) + total + (step ? step : 1)) % total);
            Str val = cells[1 + int(v) % total];
            text(rightEdge - 18, cy, val, 17.4f, white, 1);
            chevron(rightEdge - 6, 1);
            chevron(rightEdge - 30 - width(val, 17.4f), -1);
            if (page == 11 && (step || go)) {
                targetX = v == 0 ? 40.f : v == 1 ? 704.f : 1360.f;
                targetY = v == 1 ? 340.f : 42.f;
            }
        }
        if (type == '%') {
            float mx = std::stof(cells[1]);
            if (clicked)
                held = 20 + j;
            bool adjusting = step || held == 20 + j;
            if (held == 20 + j)
                v = mx * sat((mouse.x - rightEdge + 62) / 62);
            else if (step)
                v = std::clamp(v + step * (page == 11 ? .5f : 1.f), 0.f, mx);
            float z = chase(animV, v / mx, 21);
            char buf[40];
            snprintf(buf, sizeof buf, page == 11 ? "%.2f" : "%.0f", v);
            text(rightEdge - 71, cy, buf, 16.3f, rgb(0xe3e6ee), 1);
            rect(rightEdge - 62, cy - 2, 62, 5, rgb(0x26262a), 3);
            rect(rightEdge - 62, cy - 2, z * 62, 5, accent, 3);
            dot(rightEdge - 62 + z * 62, cy, 5, accent);
            if (adjusting && page == 11) {
                if (j == 1)
                    targetX = (W - w) * v * .01f;
                else
                    targetY = (H - hh) * v * .01f;
            }
        }
        if (go && type == '!') {
            if (page == 11) {
                targetX = 704;
                targetY = 190;
                value[page][tab][1] = 25;
                value[page][tab][2] = 28;
            }
            if (page == 0)
                std::memset(value, 0, sizeof(value)), value[10][0][3] = 100, value[10][0][2] = 1;
            note = label;
            noteTime = time;
        }
        alpha = 1;
    }
    pop();
    if (len > lines)
        rect(a + w - 2, start + scroll * lines / len, 2, rh * lines * lines / len, fade(white, .18f));
    if (footer) {
        float bottom = b + layoutH - rh;
        rect(a, bottom, w, rh, rgb(0x0e0e10));
        rect(a, bottom, 3, rh, accent);
        text(a + 13, bottom + rh * .5f, time - noteTime < 1.1f && !note.empty() ? note : "KH Menu", 17.6f,
             rgb(0xcbd1da), 0, 0);
        text(a + w - 14, bottom + rh * .5f, "(" + num(ordinal) + "/" + num(count) + ")", 17, white, 1);
    }
    particles(true);
}
} // namespace studio
