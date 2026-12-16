// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Tommy McLeroy. Part of neogecomp.
//
// The player's own cheats (port/user_cheats.h): FB Neo's, Nebula's and MAME's files read, what cannot be done left
// out with its reason, and the cheats made on a made-up work RAM, with frames run again as run-ahead does. No game data.
// Built only when asked for (ninja user-cheats-test); CI runs it.
#include "../port/user_cheats.h"

#include <cstdio>
#include <fstream>

using namespace neogecomp::cheats;

namespace {

int failed = 0;

void Expect(bool ok, const char *what) {
    printf("%s: %s\n", ok ? "ok" : "FAIL", what);
    failed += !ok;
}

struct Board {
    std::vector<uint8_t> ram = std::vector<uint8_t>(0x10000);
    InPlay cheats;
    explicit Board(std::vector<Cheat> list) { cheats.Set(std::move(list)); }
    void Frame(uint64_t frame, const std::vector<int> &chosen) { cheats.BeforeFrame(ram.data(), frame, chosen); }
};

// (one MAME cheat with these scripts in it)
File Mame(const std::string &inside) {
    return ReadMame("<mamecheat version=\"1\"><cheat desc=\"C\">" + inside + "</cheat></mamecheat>");
}

// What a MAME action leaves in the byte at 100010, with 100000... as 12 34 56 78
int Made(const std::string &action, const std::string &condition = "") {
    const File f = Mame("<script state=\"run\"><action" + (condition.empty() ? "" : " condition=\"" + condition + "\"") + ">" + action + "</action></script>");
    if (f.cheats.size() != 1) {
        printf("   %s\n", f.skipped.empty() ? "?" : f.skipped[0].c_str());
        return -1;
    }
    Board b(f.cheats);
    b.ram[0] = 0x12, b.ram[1] = 0x34, b.ram[2] = 0x56, b.ram[3] = 0x78;
    b.Frame(120, {1});
    return b.ram[0x10];
}

} // namespace

int main() {
    {
        const File f = ReadFbneo("// comment\r\ncheat \"Infinite Time\"\r\ntype 0\r\ndefault 1\r\n0 \"Disabled\"\r\n1 \"Enabled\", 0, 0x10A83A, 0x60\r\n"
                                 "cheat \"Two\" {\n0,\"Off\"\n1,\"A\",0,0x100000,0x01,0,0x100001,2\n2,\"B\",0,0x100000,0x03,\n}\n"
                                 "cheat \"Program\"\n0 \"Off\"\n1 \"On\", 0, 0x0287B4, 0x65\n"
                                 "cheat \"Sound\"\n0 \"Off\"\n1 \"On\", 1, 0xF800, 0x01\n"
                                 "cheat \"[ Heading ]\"\n0 \"\"\n");
        Expect(f.cheats.size() == 2 && f.skipped.size() == 2, "FinalBurn Neo: two read, the program's and the sound processor's left out");
        Board b(f.cheats);
        b.Frame(0, {0, 0});
        Expect(b.ram[0xA83A] == 0, "FinalBurn Neo: off until chosen, whatever its default");
        b.Frame(1, {1, 1});
        Expect(b.ram[0xA83A] == 0x60 && b.ram[0] == 1 && b.ram[1] == 2, "FinalBurn Neo: each write of the choice made");
        b.Frame(2, {1, 2});
        Expect(b.ram[0] == 3, "FinalBurn Neo: another choice");
        b.ram[0] = 9;
        b.Frame(3, {1, 0});
        Expect(b.ram[0] == 9, "FinalBurn Neo: switched off, nothing more written");
        b.Frame(4, {1, 7});
        Expect(b.ram[0] == 9, "a choice there is not: off");
    }
    {
        const File f = ReadNebula("[Data]\nName=Infinite Time\nDefault=0\n0=Disabled\n1=Enabled,10A83B,60,100000,1,\nName=Bad\n0=Off\n1=On,zz,1\n");
        Expect(f.cheats.size() == 1 && f.skipped.size() == 1, "Nebula: read, and one left out");
        Board b(f.cheats);
        b.Frame(0, {1});
        Expect(b.ram[0xA83A] == 0x60 && b.ram[1] == 1, "Nebula: hex, the two bytes of a word changed over");
    }
    Expect(Made("maincpu.pb@100010=60") == 0x60, "MAME: a byte");
    Expect(Made("maincpu.pw@10000F=1234") == 0x34 && Made("maincpu.pd@10000D=12345678") == 0x78, "MAME: a word and a long, high byte first");
    Expect(Made("maincpu.rb@100010=maincpu.pb@100001") == 0x34, "MAME: a value copied");
    Expect(Made("maincpu.pb@100010=04|(maincpu.pb@100000 BAND ~02)") == 0x14, "MAME: BAND, | and ~");
    Expect(Made("maincpu.pb@100010=#10+2*3") == 0x10, "MAME: decimal, and * before +");
    Expect(Made("maincpu.pb@100010=tobcd(#42)") == 0x42 && Made("maincpu.pb@100010=frombcd(42)") == 42, "MAME: tobcd and frombcd");
    Expect(Made("maincpu.pb@((maincpu.pb@100000)+FFFFE)=5") == 5, "MAME: an address worked out");
    Expect(Made("maincpu.pb@(0-(1-1))=5, maincpu.pb@100010=7") == 7, "MAME: several, and one worked out to be outside the work RAM not written");
    Expect(Made("maincpu.pb@100010=9-3-2") == 4, "MAME: from the left");
    Expect(Made("maincpu.pb@100010=1", "(frame % 78 == 0) AND (maincpu.pb@100000!=temp0 )") == 1, "MAME: a condition that holds");
    Expect(Made("maincpu.pb@100010=1", "maincpu.pw@100000 LT 1234 or 0") == 0, "MAME: one that does not");
    Expect(Made("maincpu.pb@100010=1 2") == -1 && Made("maincpu.pb@100010=(1") == -1 && Made("5=6") == -1 && Made("maincpu.pb@100010=wat") == -1,
           "MAME: what is not an expression left out");
    Expect(Made("maincpu.rd@028794=67086706") == -1 && Made("maincpu.ow@100010=1") == -1 && Made("audiocpu.pb@F800=1") == -1 &&
               Made("maincpu.pb@100010=" + std::string(500, '(')) == -1,
           "MAME: the program, the sound processor and endless brackets left out");
    {
        const File f = Mame("<comment>Words &amp; more</comment><parameter><item value=\"0x00\">Ryo</item><item value=\"0x0A\">Iori</item></parameter>"
                            "<script state=\"run\"><action condition=\"(param==0A)\">maincpu.pb@100001=1</action><action>maincpu.pb@100000=param</action></script>");
        Expect(f.cheats.size() == 1 && f.cheats[0].choices.size() == 2 && f.cheats[0].choices[1].label == "Iori" && f.cheats[0].description == "Words & more",
               "MAME: items and a comment");
        Board b(f.cheats);
        b.ram[0] = 5;
        b.Frame(0, {1});
        Expect(b.ram[0] == 0 && b.ram[1] == 0, "MAME: the first item");
        b.Frame(1, {2});
        Expect(b.ram[0] == 10 && b.ram[1] == 1, "MAME: the second, and its condition");
        const File range = Mame("<parameter min=\"1\" max=\"0x10\" step=\"5\"/><script state=\"run\"><action>maincpu.pb@100000=(param-1)</action></script>");
        Expect(range.cheats.size() == 1 && range.cheats[0].choices.size() == 4 && range.cheats[0].choices[3].param == 16, "MAME: a range");
        Expect(Mame("<parameter min=\"0\" max=\"9999\"/><script state=\"run\"><action>maincpu.pb@100000=param</action></script>").skipped.size() == 1,
               "MAME: a range too long left out");
    }
    {
        // (what is there kept as it is switched on, and put back as it is switched off)
        const File f = Mame("<script state=\"on\"><action>temp0 =maincpu.pb@100000</action></script><script state=\"run\"><action>maincpu.pb@100000=63</action>"
                            "</script><script state=\"off\"><action>maincpu.pb@100000=temp0 </action></script>");
        Board b(f.cheats);
        b.ram[0] = 7;
        b.Frame(0, {0});
        b.Frame(1, {1});
        b.Frame(2, {1});
        Expect(b.ram[0] == 0x63, "MAME: held while on");
        b.Frame(3, {0});
        Expect(b.ram[0] == 7, "MAME: put back by its off script");
    }
    {
        // (frames run ahead and taken back, the board with them: the cheat's one write made again in the frame that stays,
        // and what it counts counted once a frame)
        const File f = Mame("<script state=\"on\"><action>maincpu.pb@100000=7</action></script>");
        const File count = Mame("<script state=\"run\"><action>temp0=temp0+1</action><action>maincpu.pb@100001=temp0</action></script>");
        Expect(f.cheats[0].Once() && !count.cheats[0].Once(), "a cheat made once is known");
        Board b({f.cheats[0], count.cheats[0]});
        b.Frame(10, {0, 1});
        const std::vector<uint8_t> kept = b.ram;
        b.Frame(11, {1, 1});
        b.Frame(12, {1, 1});
        b.ram = kept;
        b.Frame(11, {1, 1});
        Expect(b.ram[0] == 7 && b.ram[1] == 2, "run-ahead: the one write in the frame that stays, the count right");
        b.ram[0] = 0;
        b.Frame(12, {1, 1});
        Expect(b.ram[0] == 0 && b.ram[1] == 3, "made once, not before every frame");
        b.Frame(2, {1, 1});
        Expect(b.ram[0] == 0, "a state from long ago loaded: not made again");
    }
    Expect(ReadMame("<mamecheat><cheat desc=\"x\">").skipped.size() == 1 && ReadMame("").cheats.empty() && ReadFbneo("1 \"x\", 0").cheats.empty(),
           "broken files: nothing read, and said");
    {
        namespace fs = std::filesystem;
        const fs::path folder = fs::temp_directory_path() / "neogecomp-user-cheats-test";
        fs::remove_all(folder);
        fs::create_directories(folder / "own");
        fs::create_directories(folder / "shared");
        std::ofstream(folder / "shared" / "kof98.ini") << "cheat \"Time\"\n1 \"On\", 0, 0x100000, 1\n";
        std::ofstream(folder / "shared" / "kof98.xml") << "\xEF\xBB\xBF<mamecheat><cheat desc=\"Time\"><script state=\"run\"><action>maincpu.pb@100000=1</action></script></cheat></mamecheat>";
        std::ofstream(folder / "shared" / "kof97.ini") << "cheat \"Other\"\n1 \"On\", 0, 0x100000, 1\n";
        std::vector<std::string> log;
        std::vector<Cheat> all = ReadFolders({folder / "own", folder / "shared"}, "kof98", log);
        Expect(all.size() == 2 && all[0].title == "Time" && all[1].title == "Time (MAME)" && log.size() == 2, "the set's files only, a title both have told apart");
        std::ofstream(folder / "own" / "kof98.ini") << "cheat \"Mine\"\n1 \"On\", 0, 0x100000, 1\n";
        all = ReadFolders({folder / "own", folder / "shared"}, "kof98", log);
        Expect(all.size() == 2 && all[0].title == "Mine", "the game's own folder before the shared one");
        fs::remove_all(folder);
    }
    printf(failed ? "%d FAILED\n" : "PASS\n", failed);
    return failed ? 1 : 0;
}
