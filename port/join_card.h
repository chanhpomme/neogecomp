// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Chanh Allaux. Part of neogecomp.
//
// The in-game menu's Join a match (the Online page): a card over the menu for the code a host gave, as the launcher's
// Join with a code. Six letters and digits (online/src/index.js's alphabet: no 0, 1, I, L or O), typed, pasted (Ctrl or
// Cmd and V, a message with the code in it too), or set with a gamepad or the arrows as a name is on an arcade's score
// table: Up and Down go through the letters, Left and Right from one to the next. Enter, Start or Confirm joins once
// all six are there. While the host is looked for the card says so and Esc or Back stops it; when that doesn't go, it
// says why and the code is there to put right. The port asks (Result) and does the joining; nothing here is online.
#pragma once

#include <SDL3/SDL.h>

#include "../recomp-common/i18n.h"
#include "../recomp-common/menu.h"
#include "../recomp-common/menu_look.h"
#include "../recomp-common/menu_sdl.h"
#include "../recomp-common/text.h"

#include <algorithm>
#include <array>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <string>
#include <vector>

namespace port {

class JoinCard {
public:
    // What the port is to do: nothing, look for the match with Code(), stop looking, or nothing more (the card closed)
    enum class Result { None, Join, Stop, Closed };
    static constexpr int kLetters = 6;

    // Opened with the code it last had; `why`: what went wrong with it ("": nothing)
    void Open(const std::string &why = "") {
        m_open = true;
        m_busy = false;
        m_why = why;
        m_at = std::min(Missing(), kLetters - 1);
    }
    void Close() {
        m_open = m_busy = false;
        m_why.clear();
    }
    bool IsOpen() const {
        return m_open;
    }
    bool Busy() const {
        return m_busy;
    }
    // The code as it is ("K7QM2X"; fewer until all six are there)
    std::string Code() const {
        std::string code;
        for (const char c : m_code) {
            if (c) {
                code += c;
            }
        }
        return code;
    }
    // ... and set to one (letters that are no code's left out)
    void SetCode(const std::string &text) {
        m_code.fill(0);
        int at = 0;
        for (const char c : text) {
            if (const char letter = Letter(c); letter && at < kLetters) {
                m_code[static_cast<size_t>(at++)] = letter;
            }
        }
        m_at = std::min(at, kLetters - 1);
    }
    // The match is being looked for; or it was not joined, for this reason
    void Joining() {
        m_busy = true;
        m_why.clear();
    }
    void Failed(const std::string &why) {
        m_busy = false;
        m_why = why;
    }

    // An event while the card is open, all of the keyboard's and the mouse's being its own. The letters come as text (so
    // a keyboard of any layout types them), but for a digit on a layout whose number row wants Shift for it (AZERTY)
    Result Event(const SDL_Event &ev, SDL_Window *window, const recomp::sdl::MenuPlace &place) {
        switch (ev.type) {
        case SDL_EVENT_TEXT_INPUT:
            for (const char *c = ev.text.text; !m_busy && c && *c; c++) {
                Type(*c);
            }
            return Result::None;
        case SDL_EVENT_KEY_DOWN: return Key(ev.key);
        case SDL_EVENT_MOUSE_MOTION:
        case SDL_EVENT_MOUSE_BUTTON_DOWN: {
            const bool motion = ev.type == SDL_EVENT_MOUSE_MOTION;
            const float density = window ? SDL_GetWindowPixelDensity(window) : 1.0f, d = density > 0 ? density : 1.0f;
            place.ToMenu((motion ? ev.motion.x : ev.button.x) * d, (motion ? ev.motion.y : ev.button.y) * d, m_mouseX, m_mouseY);
            if (motion) {
                return Result::None;
            }
            return ev.button.button == SDL_BUTTON_RIGHT ? Back() : ev.button.button == SDL_BUTTON_LEFT ? Click() : Result::None;
        }
        case SDL_EVENT_MOUSE_WHEEL:
            if (!m_busy && ev.wheel.y != 0) {
                Turn((ev.wheel.direction == SDL_MOUSEWHEEL_FLIPPED ? -1 : 1) * (ev.wheel.y > 0 ? 1 : -1));
            }
            return Result::None;
        default: return Result::None;
        }
    }
    // The gamepads' presses, as the menu has them (recomp::kMenu... bits: MenuRepeat's); `start`: Start just pressed
    Result Buttons(unsigned pressed, bool start = false) {
        if (pressed & recomp::kMenuBack) {
            return Back();
        }
        if (m_busy) {
            return Result::None;
        }
        if (pressed & (recomp::kMenuUp | recomp::kMenuDown)) {
            Turn(pressed & recomp::kMenuUp ? 1 : -1);
        }
        if (pressed & (recomp::kMenuLeft | recomp::kMenuRight)) {
            m_at = std::clamp(m_at + (pressed & recomp::kMenuRight ? 1 : -1), 0, kLetters - 1);
        }
        if (start) {
            return Join();
        }
        if (pressed & recomp::kMenuConfirm) {
            if (Missing() == kLetters) {
                return Join();
            }
            m_at = m_code[static_cast<size_t>(m_at)] ? Missing() : m_at; // (on to the next one still to set)
        }
        return Result::None;
    }

    // Over a picture of 32-bit pixels (red in the low byte), in the menu's look (`crt`: its CRT look)
    void Draw(uint32_t *pixels, int width, int height, uint64_t ticks, bool crt) const;

private:
    // (the letters in the order Up goes through them, then the digits)
    static constexpr const char *kAlphabet = "ABCDEFGHJKMNPQRSTUVWXYZ23456789";
    enum class Hit { Back, Join, Letter, Up, Down };
    struct Place {
        float x, y, w, h;
        Hit what;
        int letter;
    };

    static char Letter(char c) {
        const char upper = static_cast<char>(toupper(static_cast<unsigned char>(c)));
        return upper && std::string(kAlphabet).find(upper) != std::string::npos ? upper : 0;
    }
    int Missing() const { // (the first letter not there yet; kLetters: none)
        return static_cast<int>(std::find(m_code.begin(), m_code.end(), 0) - m_code.begin());
    }
    void Type(char c) {
        const char letter = Letter(c);
        if (!letter) {
            return;
        }
        m_why.clear();
        m_code[static_cast<size_t>(m_at)] = letter;
        m_at = std::min(m_at + 1, kLetters - 1);
    }
    void Turn(int by) {
        const std::string alphabet = kAlphabet;
        const int count = static_cast<int>(alphabet.size());
        char &letter = m_code[static_cast<size_t>(m_at)];
        const size_t now = letter ? alphabet.find(letter) : std::string::npos;
        // (from nothing: Up the first, A, and Down the last)
        const int to = now == std::string::npos ? (by > 0 ? 0 : count - 1) : (static_cast<int>(now) + by + count) % count;
        letter = alphabet[static_cast<size_t>(to)];
        m_why.clear();
    }
    Result Join() {
        if (m_busy) {
            return Result::None;
        }
        if (Missing() < kLetters) {
            m_at = Missing();
            m_why = recomp::i18n::Tr("A code has six letters and digits.");
            return Result::None;
        }
        return Result::Join;
    }
    Result Back() {
        if (m_busy) {
            m_busy = false; // (the code there to put right: Back again leaves)
            return Result::Stop;
        }
        Close();
        return Result::Closed;
    }
    // A code in a text pasted: six of a code's letters, with a dash in the middle ("K7Q-M2X") or without, that are a word
    // of their own; the one with the dash first
    static std::string Find(const std::string &text) {
        std::string plain;
        for (size_t at = 0; at < text.size();) {
            const auto part = [](char c) { return isalnum(static_cast<unsigned char>(c)) || c == '-'; };
            if (!part(text[at])) {
                at++;
                continue;
            }
            size_t end = at;
            while (end < text.size() && part(text[end])) {
                end++;
            }
            const std::string word = text.substr(at, end - at);
            at = end;
            const bool dash = word.size() == kLetters + 1 && word[3] == '-';
            std::string code;
            for (size_t i = 0; i < word.size(); i++) {
                if (!(dash && i == 3)) {
                    code += Letter(word[i]) ? Letter(word[i]) : '?';
                }
            }
            if (code.size() == kLetters && code.find('?') == std::string::npos) {
                if (dash) {
                    return code;
                }
                plain = plain.empty() ? code : plain;
            }
        }
        return plain;
    }
    Result Key(const SDL_KeyboardEvent &key) {
        if (key.scancode == SDL_SCANCODE_ESCAPE || key.scancode == SDL_SCANCODE_AC_BACK) {
            return key.repeat ? Result::None : Back();
        }
        if (m_busy) {
            return Result::None;
        }
        if (key.key == SDLK_V && (key.mod & (SDL_KMOD_CTRL | SDL_KMOD_GUI))) {
            char *clip = SDL_GetClipboardText();
            const std::string code = Find(clip ? clip : "");
            SDL_free(clip);
            if (code.empty()) {
                m_why = recomp::i18n::Tr("There's no match code in what you copied.");
            } else {
                SetCode(code);
                m_why.clear();
            }
            return Result::None;
        }
        switch (key.scancode) {
        case SDL_SCANCODE_RETURN:
        case SDL_SCANCODE_KP_ENTER: return key.repeat || (key.mod & SDL_KMOD_ALT) ? Result::None : Join();
        case SDL_SCANCODE_LEFT: return Buttons(recomp::kMenuLeft);
        case SDL_SCANCODE_RIGHT: return Buttons(recomp::kMenuRight);
        case SDL_SCANCODE_UP: return Buttons(recomp::kMenuUp);
        case SDL_SCANCODE_DOWN: return Buttons(recomp::kMenuDown);
        case SDL_SCANCODE_BACKSPACE:
            // (the letter here, or, none, the one before)
            if (!m_code[static_cast<size_t>(m_at)] && m_at > 0) {
                m_at--;
            }
            m_code[static_cast<size_t>(m_at)] = 0;
            m_why.clear();
            return Result::None;
        case SDL_SCANCODE_DELETE:
            m_code[static_cast<size_t>(m_at)] = 0;
            m_why.clear();
            return Result::None;
        default: break;
        }
        // (a number row whose digits want Shift gives another character as text, no code's letter: its digit all the same)
        if (key.scancode >= SDL_SCANCODE_2 && key.scancode <= SDL_SCANCODE_9 && !(key.key >= SDLK_0 && key.key <= SDLK_9) &&
            !(key.mod & (SDL_KMOD_SHIFT | SDL_KMOD_CTRL | SDL_KMOD_GUI | SDL_KMOD_ALT))) {
            Type(static_cast<char>('2' + (key.scancode - SDL_SCANCODE_2)));
        }
        return Result::None;
    }
    Result Click() {
        for (auto place = m_places.rbegin(); place != m_places.rend(); ++place) {
            if (!Over(*place)) {
                continue;
            }
            if (place->what == Hit::Back) {
                return Back();
            }
            if (m_busy) {
                return Result::None;
            }
            if (place->what == Hit::Join) {
                return Join();
            }
            m_at = place->letter;
            if (place->what != Hit::Letter) {
                Turn(place->what == Hit::Up ? 1 : -1);
            }
            return Result::None;
        }
        return Result::None;
    }
    bool Over(const Place &p) const {
        return m_mouseX >= p.x && m_mouseY >= p.y && m_mouseX < p.x + p.w && m_mouseY < p.y + p.h;
    }

    bool m_open = false, m_busy = false;
    std::array<char, kLetters> m_code{};
    int m_at = 0;
    std::string m_why;
    float m_mouseX = -1, m_mouseY = -1;
    mutable std::vector<Place> m_places; // (what the mouse can press, where it was last drawn)
};

inline void JoinCard::Draw(uint32_t *pixels, int width, int height, uint64_t ticks, bool crt) const {
    using namespace recomp::menu_look;
    using recomp::i18n::Tr;
    namespace text = recomp::text;
    const text::Canvas canvas{pixels, width, height};
    const Look look = crt ? CrtLook(width, height) : WindowLook(width, height);
    const recomp::menu_look::Type type{canvas, nullptr};
    const float u = look.u, dot = look.dot, small = look.small, line = text::kLineHeight;
    const auto words = [crt](std::string s) { return crt ? Capitals(std::move(s)) : s; };
    const auto centred = [&](float x, float y, float d, text::Color c, const std::string &s) {
        type.Draw(std::round(x - type.Width(s, d) / 2), std::round(y), d, c, s);
    };
    m_places.clear();

    // The card, as Set up buttons': rounded over the darkened game, or the CRT look's whole screen
    float px, py, pw, ph;
    if (crt) {
        px = std::round(width * 0.03f), py = std::round(height * 0.035f);
        pw = width - 2 * px, ph = height - 2 * py;
    } else {
        pw = std::min(width - 32 * u, 640 * u), ph = std::min(height - 48 * u, 420 * u);
        px = std::round((width - pw) / 2), py = std::round((height - ph) / 2);
    }
    canvas.Fill(0, 0, static_cast<float>(width), static_cast<float>(height), look.shade);
    if (crt) {
        canvas.Fill(px, py, pw, ph, look.panel);
    } else {
        FillRound(canvas, px, py, pw, ph, 14 * u, look.panel);
    }
    const float edge = crt ? 6 * u : 28 * u, middle = px + pw / 2;

    // The heading row: Back at the left (Stop while the match is looked for), Join at the right, filled once it can be pressed
    const float barH = look.barHeight, itemH = crt ? barH - 2 * u : 42 * u, itemPad = crt ? 3 * u : 14 * u;
    const float itemY = std::round(py + (barH - itemH) / 2), inset = crt ? 2 * u : 10 * u;
    if (crt) {
        canvas.Fill(px, py, pw, barH, look.strip);
    }
    const auto item = [&](float x, const std::string &label, bool filled, bool dim, Hit what) {
        const Place place{x, itemY, std::round(type.Width(label, dot) + 2 * itemPad), itemH, what, 0};
        const bool over = Over(place);
        const text::Color fill = filled ? look.accent : over && !dim ? look.focusFill : text::Color{0, 0, 0, 0};
        if (fill.a) {
            if (crt) {
                canvas.Fill(place.x, place.y, place.w, place.h, fill);
            } else {
                FillRound(canvas, place.x, place.y, place.w, place.h, 8 * u, fill);
            }
        }
        const text::Color ink = filled || (crt && over && !dim) ? look.onAccent : dim ? look.dim : look.textColor;
        type.Draw(std::round(x + itemPad), std::round(itemY + (itemH - 7 * dot) / 2), dot, ink, label);
        m_places.push_back(place);
    };
    item(px + inset, words("< " + std::string(Tr(m_busy ? "Stop" : "Back"))), false, false, Hit::Back);
    const std::string join = words(Tr("Join"));
    const bool ready = Missing() == kLetters && !m_busy;
    item(px + pw - inset - std::round(type.Width(join, dot) + 2 * itemPad), join, ready, !ready, Hit::Join);
    centred(middle, std::round(py + (barH - 7 * dot) / 2), dot, look.textColor, words(Tr("Join a match")));
    canvas.Fill(px + (crt ? 0 : edge), py + barH, pw - (crt ? 0 : 2 * edge), std::max(1.0f, std::round(u)), look.line);

    float y = py + barH + (crt ? 8 * u : 26 * u);
    centred(middle, y, small, look.dim, words(Tr("The code the host gave you")));
    y += line * small + (crt ? 10 * u : 34 * u);

    // The six letters in two threes with a dash between, an arrow over and under the one being set
    const float boxW = crt ? 24 * u : 66 * u, boxH = crt ? 28 * u : 78 * u, gap = crt ? 4 * u : 12 * u, dash = crt ? 12 * u : 34 * u;
    const float all = kLetters * boxW + 4 * gap + dash, big = crt ? 3 * u : std::max(3.0f, std::round(6 * u));
    const float left = std::round(middle - all / 2);
    const bool blink = ticks / 450 % 2 == 0;
    const auto arrow = [&](float x, float top, bool up, text::Color c) {
        const int rows = std::max(3, static_cast<int>(std::round(crt ? 4 * u : 9 * u)));
        for (int row = 0; row < rows; row++) {
            const float half = static_cast<float>(up ? row + 1 : rows - row);
            canvas.Fill(std::round(x - half), top + static_cast<float>(row), 2 * half, 1, c);
        }
        return static_cast<float>(rows);
    };
    const float reach = crt ? 9 * u : 24 * u; // (an arrow's room over and under a letter, all of it pressed)
    for (int i = 0; i < kLetters; i++) {
        const float x = left + static_cast<float>(i) * (boxW + gap) + (i >= 3 ? dash - gap : 0);
        const char letter = m_code[static_cast<size_t>(i)];
        const bool here = i == m_at && !m_busy;
        const text::Color fill = here ? look.focusFill : look.strip;
        const text::Color ink = m_busy ? look.dim : crt && here ? look.onAccent : look.textColor;
        if (crt) {
            canvas.Fill(x, y, boxW, boxH, fill);
        } else {
            FillRound(canvas, x, y, boxW, boxH, 8 * u, fill);
            Ring(canvas, x, y, boxW, boxH, std::max(1.0f, std::round(here ? 2 * u : u)), here ? look.accent : look.line);
        }
        if (letter) {
            centred(x + boxW / 2, y + (boxH - 7 * big) / 2, big, ink, std::string(1, letter));
        } else if (here && blink) {
            canvas.Fill(std::round(x + boxW * 0.28f), std::round(y + boxH * 0.76f), std::round(boxW * 0.44f), std::max(1.0f, std::round(3 * u)),
                        crt ? look.onAccent : look.accent);
        }
        m_places.push_back({x, y, boxW, boxH, Hit::Letter, i});
        if (here) {
            const text::Color c = crt ? look.textColor : look.accent;
            const float tall = arrow(x + boxW / 2, std::round(y - reach * 0.7f), true, c);
            arrow(x + boxW / 2, std::round(y + boxH + reach * 0.7f - tall), false, c);
            m_places.push_back({x, y - reach, boxW, reach, Hit::Up, i});
            m_places.push_back({x, y + boxH, boxW, reach, Hit::Down, i});
        }
    }
    const float dashX = left + 3 * boxW + 2 * gap + dash / 2, dashW = std::round(dash * 0.4f);
    canvas.Fill(std::round(dashX - dashW / 2), std::round(y + boxH / 2 - u), dashW, std::max(2.0f, std::round(3 * u)), look.dim);
    y += boxH + reach + (crt ? 4 * u : 16 * u);

    // Under them: what is going on, or why it didn't go (its first paragraph), or how it is done
    const float room = pw - 2 * edge, step = line * small + (crt ? 1 * u : 5 * u), bottom = py + ph - (crt ? 4 * u : 16 * u);
    const auto say = [&](const std::string &s, text::Color c) {
        for (const std::string &l : type.Wrap(words(s), small, room)) {
            if (y + line * small > bottom) {
                return;
            }
            centred(middle, y, small, c, l);
            y += step;
        }
    };
    if (m_busy) {
        say(std::string(Tr("Looking for the match")) + std::string(1 + ticks / 400 % 3, '.'), look.value);
    } else if (!m_why.empty()) {
        say(m_why.substr(0, m_why.find('\n')), look.danger);
    } else {
        say(Tr("Type or paste it, then Enter."), look.dim);
        say(Tr("Gamepad: Up and Down for the letter, Left and Right to move, Start to join."), look.dim);
    }
}

} // namespace port
