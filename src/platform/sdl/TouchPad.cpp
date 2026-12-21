// On-screen controller for touchscreens: a pixel d-pad bottom left (a white-outlined cross that
// lights red under the thumb) and the game's three thumb keys bottom right as white-outlined
// squares labelled with the key they press — the classic three-button layout, drawn as the game
// draws its own boxes. Fingers can slide between buttons.
#include <algorithm>
#include <cctype>
#include <cmath>

#include "platform/sdl/Host.h"
#include "platform/sdl/Ui.h"
#include "runtime/Runner.h"

namespace gm::host {

namespace {

struct Control {
    int button;  // GP_*, or -1 for the d-pad
    double x, y, r;
    std::string label;
};

// inset: left, top, right, bottom edges the controls stay clear of (notch, camera, home indicator).
// What a phone needs and nothing else: the d-pad bottom left, and the game's three thumb keys
// bottom right (confirm under, cancel and the extra key above), each labelled with the key it
// presses — the classic three-button layout, as in the Winlator Undertale profile.
std::vector<Control> layout(int w, int h, const double inset[4], const ButtonMap* map) {
    double s = std::min(w, h), m = 0.05 * s;
    double R = 0.15 * s, rb = 0.058 * s;
    double x0 = inset[0], x1 = w - inset[2], y1 = h - inset[3];
    auto onScreen = [&](int b) { return !map || map->onScreen[b]; };
    auto label = [&](int b) -> std::string {
        if (map && !map->keys[b].empty()) return keyName(map->keys[b][0]);
        return buttonName(b);
    };
    std::vector<Control> all;
    if (onScreen(GP_PADU) || onScreen(GP_PADD) || onScreen(GP_PADL) || onScreen(GP_PADR))
        all.push_back({-1, x0 + m + R, y1 - m - R, R, ""});
    double right = x1 - m - rb, left = right - 0.22 * s;
    double top = y1 - m - rb - 0.15 * s, bottom = y1 - m - rb;
    if (onScreen(GP_FACE4)) all.push_back({GP_FACE4, left, top, rb, label(GP_FACE4)});
    if (onScreen(GP_FACE2)) all.push_back({GP_FACE2, right, top, rb, label(GP_FACE2)});
    if (onScreen(GP_FACE1)) all.push_back({GP_FACE1, (left + right) / 2, bottom, rb, label(GP_FACE1)});
    return all;
}

// Which control a point is on (generous margins: thumbs are imprecise), or -1.
int hit(const std::vector<Control>& cs, double x, double y) {
    int best = -1;
    double bestD = 1e9;
    for (size_t i = 0; i < cs.size(); i++) {
        double dist = std::hypot(x - cs[i].x, y - cs[i].y);
        double reach = cs[i].r * (cs[i].button < 0 ? 1.3 : 1.35);
        if (dist < reach && dist / cs[i].r < bestD) best = static_cast<int>(i), bestD = dist / cs[i].r;
    }
    return best;
}

// The d-pad directions a point presses: 8 sectors of 45 degrees, nothing in the middle.
void dpadDirs(const Control& c, double x, double y, bool out[4]) {
    double dx = x - c.x, dy = y - c.y, dist = std::hypot(dx, dy);
    out[0] = out[1] = out[2] = out[3] = false;
    if (dist < 0.2 * c.r) return;
    out[0] = dx < -0.38 * dist;  // left
    out[1] = dx > 0.38 * dist;   // right
    out[2] = dy < -0.38 * dist;  // up
    out[3] = dy > 0.38 * dist;   // down
}

const int kDpadButtons[4] = {GP_PADL, GP_PADR, GP_PADU, GP_PADD};

}  // namespace

TouchPad::~TouchPad() = default;

bool TouchPad::handleFinger(const SDL_TouchFingerEvent& e, Runner& rt, int w, int h) {
    if (!visible) return false;
    auto cs = layout(w, h, inset, buttons ? &buttons->maps[0] : nullptr);
    double x = e.x * w, y = e.y * h;
    Finger* f = nullptr;
    for (auto& fi : fingers)
        if (fi.used && fi.id == e.fingerId) f = &fi;
    if (e.type == SDL_FINGERDOWN) {
        int c = hit(cs, x, y);
        if (c < 0) return false;
        for (auto& fi : fingers)
            if (!fi.used) {
                f = &fi;
                break;
            }
        if (!f) return true;
        *f = {e.fingerId, c, true, x, y};
    }
    if (!f) return false;  // a touch that started outside the pad stays the game's
    f->x = x, f->y = y;
    if (e.type == SDL_FINGERUP) f->used = false;
    else if (e.type == SDL_FINGERMOTION && cs[static_cast<size_t>(f->control)].button >= 0) {
        int c = hit(cs, x, y);  // slide from one button onto another
        if (c >= 0 && cs[static_cast<size_t>(c)].button >= 0) f->control = c;
    }
    bool want[GP_BUTTON_COUNT] = {};
    for (size_t i = 0; i < 10; i++) {
        if (!fingers[i].used) continue;
        const Control& c = cs[static_cast<size_t>(fingers[i].control)];
        if (c.button >= 0) {
            want[c.button] = true;
        } else {
            bool dirs[4];
            dpadDirs(c, fingers[i].x, fingers[i].y, dirs);
            for (int k = 0; k < 4; k++)
                if (dirs[k]) want[kDpadButtons[k]] = true;
        }
    }
    for (int b = 0; b < GP_BUTTON_COUNT; b++)
        if (want[b] != down[b]) {
            down[b] = want[b];
            if (buttons) buttons->press(rt, Buttons::kOnScreen, b, want[b]);
        }
    return true;
}

void TouchPad::releaseAll(Runner& rt) {
    for (auto& f : fingers) f.used = false;
    for (int b = 0; b < GP_BUTTON_COUNT; b++)
        if (down[b]) {
            down[b] = false;
            if (buttons) buttons->press(rt, Buttons::kOnScreen, b, false);
        }
}

void TouchPad::draw(Renderer& r, int w, int h) {
    if (!visible) return;
    if (!painter || painterOwner != &r) painter = std::make_unique<Painter>(r), painterOwner = &r;
    Painter& p = *painter;
    // Pixel look, as the game draws its own boxes: white outline, solid black inside, the pressed
    // part in red — no round shapes anywhere, and no transparency (it would grey the black out).
    const uint32_t white = rgb(255, 255, 255), black = rgb(0, 0, 0), red = rgb(255, 40, 40);
    for (auto& c : layout(w, h, inset, buttons ? &buttons->maps[0] : nullptr)) {
        const double t = std::max(2.0, c.r * 0.09);  // outline thickness, in pixels
        if (c.button < 0) {  // d-pad: a pixel cross, the arm under the thumb lighting up red
            double a = c.r * 0.62, l = c.r * 0.92;
            p.rect(c.x - l - t, c.y - a / 2 - t, 2 * l + 2 * t, a + 2 * t, white, 1.0);
            p.rect(c.x - a / 2 - t, c.y - l - t, a + 2 * t, 2 * l + 2 * t, white, 1.0);
            p.rect(c.x - l, c.y - a / 2, 2 * l, a, black, 1.0);
            p.rect(c.x - a / 2, c.y - l, a, 2 * l, black, 1.0);
            const double ax[4] = {-1, 1, 0, 0}, ay[4] = {0, 0, -1, 1};
            for (int k = 0; k < 4; k++) {
                if (!down[kDpadButtons[k]]) continue;
                double hw = ax[k] ? l - t : a - 2 * t, hh = ay[k] ? l - t : a - 2 * t;
                double hx = ax[k] > 0 ? c.x : (ax[k] < 0 ? c.x - l + t : c.x - a / 2 + t);
                double hy = ay[k] > 0 ? c.y : (ay[k] < 0 ? c.y - l + t : c.y - a / 2 + t);
                p.rect(hx, hy, hw, hh, red, 1.0);
            }
            continue;
        }
        bool on = down[c.button];
        double side = 1.7 * c.r, x = c.x - side / 2, y = c.y - side / 2;
        p.rect(x, y, side, side, on ? red : black, 1.0);
        p.frame(x, y, side, side, t, white, 1.0);
        std::string label = c.label;
        for (char& ch : label) ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
        size_t n = label.size();
        // The label is the 5x7 pixel font — seven pixel rows tall — so one of its pixels is at
        // most a seventh of the button; a sixth of that keeps it comfortably inside the border.
        double px = std::max(1.0, std::floor(std::min(side * 0.06, 1.1 * side / (6.0 * n))));
        p.textCentered(c.x, c.y, px, label, white, 1.0);
    }
}

}  // namespace gm::host
