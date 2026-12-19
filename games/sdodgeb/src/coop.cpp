// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Chanh Allaux. Part of neogecomp.
//
// Super Dodge Ball's co-op (the Game page's Two players set to Co-op): players 2 and 3 on player 1's team, the left one,
// against the computer's, through player 1's own game. The cartridge has a person for each side at most; the game is left
// to play player 1's game as it does, and co-op says which of the team's three fighters each player plays:
//
// - How the game has one: the switching at 0x01928C picks each side's controlled fighter, kept in a word for each of the
//   side's fighters (0x1055AC + 2 n: the controlled one's offset, 2 n), and sets bit 10 of that fighter's word (kByPerson);
//   the per-fighter loop at 0x03EAC6 runs the computer's control (0x045330) for every fighter without it, and the others act
//   on their control word (0x1055CC + 2 n: held << 8 | pressed this frame, as the BIOS keeps a player's), into which
//   0x018B84 copies player 1's controls. Code that asks "am I the one controlled" compares the word with its own offset.
// - The marks over the fighters a person plays (0x01CE0A, over every fighter with bit 10 and not bit 9): the game's 1P
//   mark over the left team's, its 2P mark over the right team's, entry 0x23 or 0x24 of the table at 0x2A8000 by the
//   fighter's side (a5 >> 3: 0x01CE78).
// - Co-op, after the switching (0x018F2C): each player's fighter is given bit 10 and its own offset in its word, the
//   computer's fighter neither (the word: the fighter of the player holding the ball, else player 1's); after the copy
//   (0x01824E) each player's controls are put in their fighter's control word: player 2's as the BIOS keeps them
//   (0x10FD9C), player 3's from the switches' high bits (machine/inputs.h's kSysPlayer3), kept the same way. Player 2's
//   fighter has the game's own 2P mark (its entry, 0x01CE82), the one a challenger's has; player 3's, the game having no
//   3P mark, a 3P mark the port draws in the same shape and place (CoopMarks). A join is said over the picture for a
//   few seconds (CoopOverlay), the round it plays from with it.
//
// The rules:
// - Joining: with co-op on and player 1 playing alone, a player's Start (player 2's, or player 3's on a third controller)
//   joins player 1's team, on player 1's credit: from the team select on, or in a round, where they take one of the
//   computer's fighters at once if one is left (otherwise at the next round). Player 2's Start is never the game's then
//   (no challenger). There is no leaving: the players stay till player 1's game is over (a continue keeps them).
// - A round begins: player 1 has the fighter the game gives player 1, the others the next ones standing, in the team's order.
// - The ball to a fighter of the computer's: passed there by a player (the ball's 0x8003), the other player takes it, the
//   passer keeping their own; caught or picked up, the nearest player. Their own goes back to the computer.
// - Start in a round (anyone's, player 1's too, which the game does not get then): to the computer's fighter (the one
//   nearest the ball, should there be two), not while holding the ball.
// - A player's fighter knocked out: they take the computer's if it is still standing, or sit the round out.
//
// Everything is kept in the board's feature words (saved with it: save states, rewind, run-ahead, replays) and worked out
// from the board alone, with integers, so a replay plays it back the same.
#include "coop.h"

#include "../../../runtime/native68k.h"
#include "ram.h"

#include <cstdint>
#include <string>

namespace neogecomp::sdodgeb {

namespace {
    constexpr int kPlayers = 3;
    constexpr uint32_t kNone = 0xFF;
    // (the controlled fighter's word and the control word, for each fighter: 0x018B84, 0x01928C)
    constexpr uint32_t kControlled = 0x1055AC, kControls = 0x1055CC;
    // (the BIOS's controls of players 1 and 2: held, and pressed this frame)
    constexpr uint32_t kBiosP1 = 0x10FD96, kBiosP2 = 0x10FD9C;
    // (the ball's states: thrown, passed; anything else as it leaves a hand is a throw)
    constexpr uint16_t kBallPassed = 0x0003;

    // Kept in Board::featureWords (beside the sports toolkit's, runtime/sports.cpp, which has the first few)
    enum Kept : size_t {
        kSetting = 40, // the setting, as the frame began (1: co-op)
        kJoined,       // the players on player 1's team besides player 1: bit p (p 1 player 2, 2 player 3)
        kFighters,     // each player's own fighter (0 to 2, or kNone: sitting the round out), a byte each from player 1's up
        kOutfield,     // each player's outfielder, played while it has the ball (kNone: none), the same way
        kAssigned,     // 1 once this round's fighters have been given out (0 between rounds)
        kWaiting,      // players joined in a round with no fighter of the computer's free yet: bit p
        kStartsHeld,   // the players' Start as the frame's controls had them: bit p (for its press)
        kSwitches,     // a Start pressed in a round, for the round's next tick: bit p
        kPrevHolder,   // the ball's holder at the last tick (Holder)
        kPasser,       // the player whose fighter the ball last left (p + 1; 0 the computer's or the other team's)
        kFlight,       // the ball's state as it left that hand (kBallPassed: a pass)
        kPad3,         // player 3's controls, as the BIOS keeps a player's: held << 8 | pressed this frame
        kReadFrame,    // the board's frame (+ 1) at the last read of the controls: the frame's first read has its own
        kAutoJoin,     // Start co-op: player 2 joins as player 1's game begins
        kJoinNote,     // the last join, for the port's note over the picture: the player (p) << 24 | the board's frame's low 24 bits
        kEnd
    };
    static_assert(kEnd <= 64, "Board::featureWords holds 64");

    bool g_commandChosen = false;

    uint32_t &W(Board &b, Kept k) {
        return b.featureWords[k];
    }
    uint32_t W(const Board &b, Kept k) {
        return b.featureWords[k];
    }

    uint32_t PlayerByte(const Board &b, Kept k, int p) {
        return (W(b, k) >> (8 * p)) & 0xFF;
    }
    void SetPlayerByte(Board &b, Kept k, int p, uint32_t n) {
        const uint32_t shift = 8u * static_cast<uint32_t>(p);
        W(b, k) = (W(b, k) & ~(0xFFu << shift)) | ((n & 0xFF) << shift);
    }
    constexpr uint32_t kNoFighters = 0xFFFFFFu;
    uint32_t HomeOf(const Board &b, int p) {
        return PlayerByte(b, kFighters, p);
    }
    void SetHome(Board &b, int p, uint32_t n) {
        SetPlayerByte(b, kFighters, p, n);
    }
    uint32_t OutfieldOf(const Board &b, int p) {
        return PlayerByte(b, kOutfield, p);
    }
    void SetOutfield(Board &b, int p, uint32_t n) {
        SetPlayerByte(b, kOutfield, p, n);
    }
    // The fighter a player plays now: the outfielder with the ball, or their own
    uint32_t Played(const Board &b, int p) {
        const uint32_t out = OutfieldOf(b, p);
        return out != kNone ? out : HomeOf(b, p);
    }
    // The player playing a fighter of the team now, or -1: the computer
    int OwnerOf(const Board &b, uint32_t n) {
        for (int p = 0; p < kPlayers; p++) {
            if (Played(b, p) == n) {
                return p;
            }
        }
        return -1;
    }
    // A fighter some player has, as their own or as an outfielder
    bool Taken(const Board &b, uint32_t n) {
        for (int p = 0; p < kPlayers; p++) {
            if (HomeOf(b, p) == n || OutfieldOf(b, p) == n) {
                return true;
            }
        }
        return false;
    }
    // A player on player 1's team
    bool OnTeam(const Board &b, int p) {
        return p == 0 || (W(b, kJoined) & (1u << p));
    }

    bool Setting(const Board &b) {
        return W(b, kSetting) == 1;
    }
    // Player 1's game, the right side the computer's
    bool PlayingAlone(const Board &b) {
        return InGame(b) && (Byte(b, kSideLeft) & 1) && !(Byte(b, kSideRight) & 1);
    }
    // Co-op is being played: another player has joined player 1's game
    bool Engaged(const Board &b) {
        return Setting(b) && PlayingAlone(b) && W(b, kJoined) != 0;
    }

    void Leave(Board &b) {
        W(b, kJoined) = 0;
        W(b, kFighters) = kNoFighters;
        W(b, kOutfield) = kNoFighters;
        W(b, kAssigned) = 0;
        W(b, kWaiting) = 0;
        W(b, kSwitches) = 0;
        W(b, kJoinNote) = 0;
    }

    // A join, said over the picture for a few seconds (CoopOverlay)
    void NoteJoin(Board &b, int p) {
        W(b, kJoinNote) = static_cast<uint32_t>(p) << 24 | (static_cast<uint32_t>(b.frame) & 0xFFFFFFu);
    }

    // The first of the team's fighters standing that is no player's (in the team's order), or the one of them nearest the
    // ball (`nearBall`), or kNone
    uint32_t FreeFighter(const Board &b, bool nearBall) {
        uint32_t best = kNone;
        for (uint32_t n = 0; n < 3; n++) {
            if (Alive(b, n) && !Taken(b, n) &&
                (best == kNone || (nearBall && Word(b, kToBall + 2 * n) < Word(b, kToBall + 2 * best)))) {
                best = n;
            }
        }
        return best;
    }

    int64_t Distance2(const Board &b, uint32_t m, uint32_t n) {
        const int64_t dx = static_cast<int64_t>(Word(b, kAcross + 2 * m)) - Word(b, kAcross + 2 * n);
        const int64_t dy = static_cast<int64_t>(Word(b, kDown + 2 * m)) - Word(b, kDown + 2 * n);
        return dx * dx + dy * dy;
    }
    // The player playing a fighter nearest fighter n (but `not`), or -1
    int NearestPlayer(const Board &b, uint32_t n, int not_ = -1) {
        int best = -1;
        int64_t bestDistance = 0;
        for (int p = 0; p < kPlayers; p++) {
            const uint32_t f = Played(b, p);
            if (p == not_ || f == kNone) {
                continue;
            }
            const int64_t d = Distance2(b, f, n);
            if (best < 0 || d < bestDistance) {
                best = p;
                bestDistance = d;
            }
        }
        return best;
    }

    // ---- The frame's controls, as the game reads them (Board::afterInputRead) ----

    // The frame's first read: the players' Starts (joining, switching) and player 3's controls
    void FrameRead(Board &b) {
        uint32_t held = 0;
        held |= (b.system & NeoGeo::kStart1) ? 1u : 0u;
        held |= (b.system & NeoGeo::kStart2) ? 2u : 0u;
        held |= (b.system & kSysStart3) ? 4u : 0u;
        const uint32_t pressed = held & ~W(b, kStartsHeld);
        W(b, kStartsHeld) = held;
        const uint32_t now3 = Player3(b.system), before3 = W(b, kPad3) >> 8;
        W(b, kPad3) = now3 << 8 | (now3 & ~before3);

        if (!Setting(b) || !PlayingAlone(b)) {
            // (player 1's game over, or not begun; versus; co-op switched off: the players leave with it)
            if (!InGame(b) || !Setting(b) || (Byte(b, kSideRight) & 1)) {
                Leave(b);
            }
            return;
        }
        if (W(b, kAutoJoin)) {
            W(b, kAutoJoin) = 0;
            W(b, kJoined) |= 2;
            W(b, kWaiting) |= 2;
            NoteJoin(b, 1);
        }
        const bool round = InRound(b);
        for (int p = 1; p < kPlayers; p++) {
            const uint32_t bit = 1u << p;
            if (!(pressed & bit)) {
                continue;
            }
            if (!(W(b, kJoined) & bit)) {
                W(b, kJoined) |= bit;
                W(b, kWaiting) |= bit;
                NoteJoin(b, p);
            } else if (round) {
                W(b, kSwitches) |= bit;
            }
        }
        if ((pressed & 1) && round && W(b, kJoined) != 0) {
            W(b, kSwitches) |= 1;
        }
        if (!round) {
            W(b, kAssigned) = 0;
            W(b, kSwitches) = 0;
        }
    }

    void AfterInputRead(NeoGeo &b) {
        const uint32_t frame = static_cast<uint32_t>(b.frame) + 1;
        if (W(b, kReadFrame) != frame) {
            W(b, kReadFrame) = frame;
            FrameRead(b);
        }
        // (every read: the Starts co-op has are kept from the game, not from what records the controls; player 2's, while
        // player 1 plays alone, is never a challenger's)
        uint32_t hidden = 0;
        if (Setting(b) && PlayingAlone(b)) {
            hidden |= NeoGeo::kStart2;
            if (W(b, kJoined) != 0 && InRound(b)) {
                hidden |= NeoGeo::kStart1;
            }
        }
        b.systemHidden = hidden;
    }

    // ---- The round's tick (0x018F2C: after the switching, before anything else reads it) ----

    void Assign(Board &b) {
        W(b, kFighters) = kNoFighters;
        W(b, kOutfield) = kNoFighters;
        uint32_t first = Word(b, kControlled) / 2;
        if (first > 2 || !Alive(b, first)) {
            first = FreeFighter(b, false);
        }
        SetHome(b, 0, first);
        for (int p = 1; p < kPlayers; p++) {
            if (OnTeam(b, p)) {
                SetHome(b, p, FreeFighter(b, false));
            }
        }
        W(b, kWaiting) = 0;
        W(b, kSwitches) = 0;
        W(b, kPrevHolder) = Holder(b);
        W(b, kPasser) = 0;
        W(b, kFlight) = 0;
    }

    // The ball gone to another hand. (A fighter knocked out plays on from the outfield, behind the other team: it can catch
    // and throw there, off the court, and the game gives it player 1 while it has the ball, 0x019312)
    void Ball(Board &b) {
        const uint32_t h = Holder(b), prev = W(b, kPrevHolder);
        if (h == prev) {
            return;
        }
        W(b, kPrevHolder) = h;
        const int from = prev <= 2 ? OwnerOf(b, prev) : -1;
        // (an outfielder the ball has left: its player back to their own)
        for (int p = 0; p < kPlayers; p++) {
            if (OutfieldOf(b, p) != kNone && OutfieldOf(b, p) != h) {
                SetOutfield(b, p, kNone);
            }
        }
        if (h == 8) {
            // (it has left a hand: how, and whose)
            W(b, kFlight) = Word(b, kAnimations + 2 * kBall) & 0x7FFF;
            W(b, kPasser) = static_cast<uint32_t>(from + 1);
            return;
        }
        if (h > 2 || OwnerOf(b, h) >= 0) {
            return;
        }
        const int passer = prev == 8 && W(b, kFlight) == kBallPassed ? static_cast<int>(W(b, kPasser)) - 1 : -1;
        int taker = -1;
        if (!Alive(b, h)) {
            // (to an outfielder: a player with no fighter of their own first)
            for (int p = 0; p < kPlayers && taker < 0; p++) {
                if (OnTeam(b, p) && Played(b, p) == kNone) {
                    taker = p;
                }
            }
        }
        if (taker < 0 && passer >= 0) {
            taker = NearestPlayer(b, h, passer);
        }
        if (taker < 0) {
            taker = NearestPlayer(b, h);
        }
        if (taker < 0) {
            return;
        }
        if (Alive(b, h)) {
            SetHome(b, taker, h);
            SetOutfield(b, taker, kNone);
        } else {
            SetOutfield(b, taker, h);
        }
    }

    void Tick(Board &b) {
        if (!W(b, kAssigned)) {
            W(b, kAssigned) = 1;
            Assign(b);
        }
        // (joined in the round: a fighter of the computer's, if one is free)
        for (int p = 1; p < kPlayers; p++) {
            if (W(b, kWaiting) & (1u << p)) {
                if (const uint32_t n = FreeFighter(b, false); n != kNone) {
                    SetHome(b, p, n);
                    W(b, kWaiting) &= ~(1u << p);
                }
            }
        }
        // (knocked out: the computer's fighter, if one is standing; its outfielder is played as the ball comes to it)
        for (int p = 0; p < kPlayers; p++) {
            const uint32_t f = HomeOf(b, p);
            if (f != kNone && !Alive(b, f)) {
                SetHome(b, p, kNone);
                SetHome(b, p, FreeFighter(b, false));
            }
        }
        Ball(b);
        // (Start: to the computer's fighter, not while holding the ball)
        for (int p = 0; p < kPlayers; p++) {
            const uint32_t f = Played(b, p);
            if ((W(b, kSwitches) & (1u << p)) && Holder(b) != f) {
                if (const uint32_t n = FreeFighter(b, true); n != kNone) {
                    SetHome(b, p, n);
                    SetOutfield(b, p, kNone);
                }
            }
        }
        W(b, kSwitches) = 0;
    }

    // The players' fighters controlled by a person, each its own; the computer's not (its word: the fighter of the player
    // holding the ball, or player 1's, or another player's)
    void Apply(Board &b) {
        const uint32_t h = Holder(b);
        uint32_t lead = h <= 2 && OwnerOf(b, h) >= 0 ? h : kNone;
        for (int p = 0; p < kPlayers && lead == kNone; p++) {
            lead = Played(b, p);
        }
        if (lead == kNone) {
            return; // (no player has a fighter: the game's own)
        }
        for (uint32_t n = 0; n < 3; n++) {
            const uint16_t was = Word(b, kCharacters + 2 * n);
            if (OwnerOf(b, n) >= 0) {
                SetWord(b, kControlled + 2 * n, static_cast<uint16_t>(2 * n));
                SetWord(b, kCharacters + 2 * n, was | kByPerson);
            } else {
                SetWord(b, kControlled + 2 * n, static_cast<uint16_t>(2 * lead));
                SetWord(b, kCharacters + 2 * n, was & ~kByPerson);
            }
        }
    }

    bool ControlHook(M68K &c) {
        Board &b = static_cast<Board &>(c.bus);
        if (Engaged(b) && InRound(b)) {
            Tick(b);
            Apply(b);
        }
        return false;
    }

    // (0x01824E, after 0x018B84 has copied player 1's controls: each player's into their fighter's)
    bool ControlsHook(M68K &c) {
        Board &b = static_cast<Board &>(c.bus);
        if (!Engaged(b) || !InRound(b)) {
            return false;
        }
        for (int p = 0; p < kPlayers; p++) {
            if (const uint32_t f = Played(b, p); f != kNone) {
                const uint16_t controls = p == 0 ? Word(b, kBiosP1) : p == 1 ? Word(b, kBiosP2) : static_cast<uint16_t>(W(b, kPad3));
                SetWord(b, kControls + 2 * f, controls);
            }
        }
        return false;
    }

    // (0x01CE0A, the mark over a fighter with bit 10, a5 the fighter: none of the game's over player 3's)
    bool MarkHook(M68K &c) {
        Board &b = static_cast<Board &>(c.bus);
        const uint32_t n = (c.a[5] & 0xFFFF) / 2;
        if (n <= 2 && Engaged(b) && OwnerOf(b, n) == 2) {
            Return(c);
            return true;
        }
        return false;
    }
    // (0x01CE82, the mark's entry in the table at 0x2A8000 chosen, twice over in d0: 0x23 the 1P mark, 0x24 the 2P mark;
    // player 2's fighter on the left team has the 2P mark)
    bool MarkEntryHook(M68K &c) {
        Board &b = static_cast<Board &>(c.bus);
        const uint32_t n = (c.a[5] & 0xFFFF) / 2;
        if (n <= 2 && Engaged(b) && OwnerOf(b, n) == 1) {
            c.d[0] = (c.d[0] & 0xFFFF0000u) | (2u * 0x24u);
        }
        return false;
    }
} // namespace

recomp::FeatureInfo CoopFeature() {
    return {"coop", "Game", "Two players",
            "Versus (as the cartridge): a second player's Start challenges player 1. Co-op: player 2's Start (and player 3's, "
            "on a third controller) joins player 1's team instead, on player 1's credit, at the team select or during a "
            "match, till the team's game is over. Each player plays a fighter of their own, the computer the team's other. "
            "The ball passed to the computer's fighter goes to the other player; caught or picked up by it, to the nearest. "
            "Start switches to the computer's fighter (not while holding the ball); a player knocked out takes it if it is "
            "still standing. Player 1 has the game's 1P mark, player 2 its 2P mark, player 3 a 3P mark like them. Off in every preset: the "
            "cartridge as it is.",
            0, {"Versus (as the cartridge)", "Co-op"}};
}

void CoopStart(Board &b) {
    static bool hooked = false;
    if (!hooked) {
        hooked = true;
        AddHook(0x018F2C, "co-op: each player's fighter", ControlHook);
        AddHook(0x01824E, "co-op: each player's controls", ControlsHook);
        AddHook(0x01CE0A, "co-op: the marks", MarkHook);
        AddHook(0x01CE82, "co-op: player 2's 2P mark", MarkEntryHook);
    }
    b.afterInputRead = AfterInputRead;
    W(b, kFighters) = kNoFighters;
    W(b, kOutfield) = kNoFighters;
    W(b, kAutoJoin) = g_commandChosen ? 1u : 0u;
    g_commandChosen = false;
}

void CoopBeforeFrame(Board &b, int setting) {
    W(b, kSetting) = setting == 1 ? 1u : 0u;
}

void CoopCommand(bool chosen) {
    g_commandChosen = chosen;
}

namespace {
    // (the players' colours, as an arcade's panel has them: 1P red, 2P blue, 3P green; red in the low byte)
    constexpr uint32_t kColours[kPlayers] = {0xFF4040FFu, 0xFFFF9C30u, 0xFF50E060u};
    constexpr const char *kTags[kPlayers] = {"1P", "2P", "3P"};
    constexpr uint32_t kJoinNoteFrames = 300; // (5 seconds)

    // The 3P mark, drawn as the game draws its 1P and 2P marks (0x01CE0A; it has no 3P one, and this is none of its own):
    // a shield 24 of the picture's pixels wide with the tag in it, its letters outlined and light at the top left, and a
    // white point under it. S the shield, O the letters' outline, W L M their tones from light to deep, p the point
    constexpr int kMarkWidth = 24, kMarkHeight = 25;
    constexpr const char *k3PMark[kMarkHeight] = {
        "SSSSSSSSSSSSSSSSSSSSSSSS",
        "SSSSSSSSSSSSSSSSSSSSSSSS",
        "SSSOOOOOOOOSOOOOOOOOOSSS",
        "SSOOWWWLLLOOOWWWWLLLOOSS",
        "SSOWWWWLLLLOOWWWWLLLLOSS",
        "SSOOOOOOOLLOOWWWOOOLLOSS",
        "SSSSSSSSOLMOOWWLOSOLMOSS",
        "SSSSOOOOOMMOOWWLOOOMMOSS",
        "SSSSOLLLLMMOOWLLLLLMMOSS",
        "SSSSOLLLMMMOOWLLLLMMOOSS",
        "SSSSOOOOOMMOOLLLOOOOOSSS",
        "SSSSSSSSOMMOOLLLOSSSSSSS",
        "SSOOOOOOOMMOOLLLOSSSSSSS",
        "SSOLLLMMMMMOOLLLOSSSSSSS",
        ".SOOLMMMMMOOOLLMOSSSSSS.",
        "..SOOOOOOOOSOOOOOSSSSS..",
        "...SSSSSSSSSSSSSSSSSS...",
        "....SSSSSSSSSSSSSSSS....",
        ".....SSSSSSSSSSSSSS.....",
        "......pppppppppppp......",
        ".......pppppppppp.......",
        "........pppppppp........",
        ".........pppppp.........",
        "..........pppp..........",
        "...........pp...........",
    };
    struct Tone {
        char c;
        uint32_t colour; // (red in the low byte)
    };
    constexpr Tone kTones[] = {{'S', 0xFF30C020u}, {'O', 0xFF187800u}, {'W', 0xFFFFFFFFu},
                               {'L', 0xFFC0FFD0u}, {'M', 0xFF58E870u}, {'p', 0xFFFFFFFFu}};
} // namespace

void CoopOverlay(const Board &b, std::vector<OverlayText> &out) {
    if (!Engaged(b)) {
        return;
    }
    // (a join said at the top for a few seconds: who, and when they play, so a Start at the team select shows at once)
    const uint32_t note = W(b, kJoinNote), who = note >> 24;
    if (who >= 1 && who < kPlayers && ((static_cast<uint32_t>(b.frame) - note) & 0xFFFFFFu) < kJoinNoteFrames) {
        const bool playing = InRound(b) && Played(b, static_cast<int>(who)) != kNone;
        out.push_back({0.5f, 0.30f, 0,
                       std::string(kTags[who]) + " JOINS THE TEAM" + (playing ? "" : InRound(b) ? "  -  FROM THE NEXT ROUND" : "  -  FROM THE ROUND'S START"),
                       kColours[who]});
    }
}

void CoopMarks(const Board &b, std::vector<OverlayMark> &out) {
    if (!Engaged(b) || !InRound(b)) {
        return;
    }
    // Player 3's mark over their fighter (players 1 and 2 have the game's own), placed as the game places its marks: its
    // left 14 pixels left of the fighter, its top 105 above the feet (with the jump), at the court's scale as they are
    const uint32_t f = Played(b, 2);
    if (f == kNone) {
        return;
    }
    const float zoom = static_cast<float>(Word(b, 0x1062F4)) / 256.0f;
    const Spot at = Place(b, f);
    const float left = at.x - 14.0f * zoom, top = at.y - (static_cast<float>(SWord(b, kHeight + 2 * f)) + 105.0f) * zoom;
    for (int v = 0; v < kMarkHeight; v++) {
        const char *row = k3PMark[v];
        for (int u = 0; u < kMarkWidth;) {
            int end = u;
            while (end < kMarkWidth && row[end] == row[u]) {
                end++;
            }
            for (const Tone &t : kTones) {
                if (t.c == row[u]) {
                    // (a run of one tone a box, so that a row is a few)
                    out.push_back({(left + static_cast<float>(u) * zoom) / 320.0f, (top + static_cast<float>(v) * zoom) / 224.0f,
                                   (left + static_cast<float>(end) * zoom) / 320.0f, (top + static_cast<float>(v + 1) * zoom) / 224.0f, t.colour, 0});
                }
            }
            u = end;
        }
    }
}

} // namespace neogecomp::sdodgeb
