// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Tommy McLeroy. Part of neogecomp.
//
// The player's own cheats, from FB Neo's, Nebula's and MAME's files (user_cheats.h)
#include "user_cheats.h"

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iterator>
#include <map>
#include <set>

namespace neogecomp::cheats {

namespace {
    constexpr size_t kMostTemps = 64, kMostChoices = 256, kFramesKept = 32;

    std::string Trimmed(const std::string &text) {
        const size_t from = text.find_first_not_of(" \t\r\n");
        if (from == std::string::npos) {
            return "";
        }
        return text.substr(from, text.find_last_not_of(" \t\r\n") - from + 1);
    }

    std::string Lower(std::string text) {
        for (char &c : text) {
            c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
        }
        return text;
    }

    // Why a write or a read of `address` cannot be done; "" where it is the work RAM (64 KB, seen again up to 1FFFFF)
    std::string NotWorkRam(uint64_t address) {
        address &= 0xFFFFFF;
        if (address >= 0x100000 && address < 0x200000) {
            return "";
        }
        char at[16];
        snprintf(at, sizeof at, "%06X", static_cast<unsigned>(address));
        if (address < 0x300000 || (address >= 0xC00000 && address < 0xD00000)) {
            return std::string("it changes the program (") + at + "), which is translated here and not read from the ROM";
        }
        return std::string("it changes a part of the board that is not the work RAM (") + at + ")";
    }

    // The lines of a text, without the spaces around them
    std::vector<std::string> Lines(const std::string &text) {
        std::vector<std::string> lines;
        for (size_t at = 0; at < text.size();) {
            const size_t end = std::min(text.find('\n', at), text.size());
            lines.push_back(Trimmed(text.substr(at, end - at)));
            at = end + 1;
        }
        return lines;
    }

    std::vector<std::string> Fields(const std::string &text) {
        std::vector<std::string> fields;
        for (size_t from = 0; from <= text.size();) {
            const size_t comma = std::min(text.find(',', from), text.size());
            fields.push_back(Trimmed(text.substr(from, comma - from)));
            from = comma + 1;
        }
        return fields;
    }

    // A whole number; hex where `base` is 16, as C has them (0x: hex) where it is 0
    bool WholeNumber(const std::string &text, int base, uint64_t &value) {
        char *end;
        value = strtoull(text.c_str(), &end, base);
        return !text.empty() && isxdigit(static_cast<unsigned char>(text[0])) && !*end;
    }

    // (a byte written: what FinalBurn Neo's and Nebula's cheats are made of)
    Expression ByteWrite(uint32_t address, uint32_t value) {
        Expression e(4);
        e[0].number = address;
        e[1].op = Node::Memory;
        e[1].a = 0;
        e[2].number = value;
        e[3].op = Node::Assign;
        e[3].a = 1;
        e[3].b = 2;
        return e;
    }

    // The cheat being read of a file that has them one after another: kept or left out as the next begins
    struct Reading {
        File &file;
        Cheat cheat;
        std::string why; // (what leaves it out)
        bool open = false;

        void Finish() {
            if (open && !why.empty()) {
                file.skipped.push_back(cheat.title + ": " + why);
            } else if (open && !cheat.choices.empty()) {
                file.cheats.push_back(cheat);
            }
            open = false;
        }
        void Begin(const std::string &title) {
            Finish();
            cheat = {};
            cheat.title = title;
            why.clear();
            open = true;
        }
        void AddChoice(const std::string &label, const std::vector<std::pair<uint64_t, uint64_t>> &writes) {
            Step step;
            for (const auto &[address, value] : writes) {
                if (value > 0xFF) {
                    why = "a value larger than a byte";
                } else if (const std::string not_ram = NotWorkRam(address); !not_ram.empty()) {
                    why = not_ram;
                }
                step.what.push_back(ByteWrite(static_cast<uint32_t>(address & 0xFFFFFF), static_cast<uint32_t>(value)));
            }
            cheat.choices.push_back({label, 0});
            step.choice = static_cast<int>(cheat.choices.size());
            cheat.run.push_back(std::move(step));
        }
    };
} // namespace

// FinalBurn Neo's .ini, blocks of
//   cheat "Title" [{]
//   type 0
//   default 0
//   0 "Off"
//   1 "Label", CPU, ADDRESS, VALUE[, CPU, ADDRESS, VALUE ...]
//   [}]
// numbers as C has them (0x: hex), a byte a write, "//" comments. The default choice is not taken: every cheat here
// starts off.
File ReadFbneo(const std::string &text) {
    File file;
    Reading reading{file, {}, "", false};
    for (const std::string &line : Lines(text)) {
        if (line.empty() || line.rfind("//", 0) == 0 || line[0] == ';') {
            continue;
        }
        const size_t open = line.find('"');
        const size_t close = open == std::string::npos ? open : line.find('"', open + 1);
        const std::string quoted = close == std::string::npos ? "" : Trimmed(line.substr(open + 1, close - open - 1));
        if (line.rfind("cheat", 0) == 0) {
            reading.Begin(close == std::string::npos ? Trimmed(line.substr(5)) : quoted);
        } else if (line.rfind("include", 0) == 0) {
            file.skipped.push_back(line + ": another file's cheats are not read; copy them into this one");
        } else if (reading.open && reading.why.empty() && isdigit(static_cast<unsigned char>(line[0]))) {
            if (close == std::string::npos) {
                reading.why = "a choice without its name in quotes: " + line;
                continue;
            }
            std::vector<uint64_t> numbers;
            for (const std::string &field : Fields(line.substr(close + 1))) {
                uint64_t value;
                if (field.empty()) {
                    continue;
                }
                if (!WholeNumber(field, 0, value)) {
                    reading.why = "\"" + field + "\" is not a number";
                    break;
                }
                numbers.push_back(value);
            }
            if (!reading.why.empty()) {
                continue;
            }
            if (numbers.empty()) {
                if (strtol(line.c_str(), nullptr, 0) != 0) {
                    reading.why = "the choice " + quoted + " writes nothing";
                }
                continue; // (0: the Off every cheat has)
            }
            if (numbers.size() % 3) {
                reading.why = "a choice's writes are not CPU, address, value: " + line;
                continue;
            }
            std::vector<std::pair<uint64_t, uint64_t>> writes;
            for (size_t n = 0; n < numbers.size(); n += 3) {
                if (numbers[n] != 0) {
                    reading.why = "it changes the sound processor's memory";
                }
                writes.emplace_back(numbers[n + 1], numbers[n + 2]);
            }
            if (reading.why.empty()) {
                reading.AddChoice(quoted, writes);
            }
        }
    }
    reading.Finish();
    return file;
}

// Nebula's and Kawaks' .dat, blocks of
//   Name=Title
//   Default=0
//   0=Off
//   1=Label,ADDRESS,VALUE[,ADDRESS,VALUE ...]
// numbers in hex, a byte a write, each address as a PC keeps the 68000's words: the two bytes of one changed over
File ReadNebula(const std::string &text) {
    File file;
    Reading reading{file, {}, "", false};
    for (const std::string &line : Lines(text)) {
        const size_t eq = line.find('=');
        if (eq == std::string::npos || line[0] == '[') {
            continue;
        }
        const std::string key = Lower(Trimmed(line.substr(0, eq)));
        if (key == "name") {
            reading.Begin(Trimmed(line.substr(eq + 1)));
            continue;
        }
        if (!reading.open || !reading.why.empty() || key.empty() || !std::all_of(key.begin(), key.end(), [](unsigned char c) { return isdigit(c); })) {
            continue; // (Default)
        }
        std::vector<std::string> fields = Fields(line.substr(eq + 1));
        const std::string label = fields[0];
        fields.erase(fields.begin());
        while (!fields.empty() && fields.back().empty()) {
            fields.pop_back();
        }
        if (fields.empty()) {
            if (atoi(key.c_str()) != 0) {
                reading.why = "the choice " + label + " writes nothing";
            }
            continue;
        }
        std::vector<std::pair<uint64_t, uint64_t>> writes;
        for (size_t n = 0; n < fields.size() && reading.why.empty(); n += 2) {
            uint64_t address, value;
            if (n + 1 >= fields.size() || !WholeNumber(fields[n], 16, address) || !WholeNumber(fields[n + 1], 16, value)) {
                reading.why = "a choice's writes are not address, value: " + line;
            } else {
                writes.emplace_back(address ^ 1, value);
            }
        }
        if (reading.why.empty()) {
            reading.AddChoice(label, writes);
        }
    }
    reading.Finish();
    return file;
}

// MAME's cheat .xml (its documentation's "The new cheat XML format"):
//   <cheat desc="Title"><comment>...</comment>
//     <parameter> <item value="0x01">Label</item> ... </parameter>   (or min="" max="" step="")
//     <script state="on|run|change|off"> <action condition="...">maincpu.pb@FF8000=99</action> </script>
//   </cheat>
// The conditions and actions are its debugger's expressions: C's, with words for the operators XML has no place for
// (BAND, AND, LT, ...), hex numbers unless "#", the memory as SPACE.KIND+SIZE@ADDRESS, and the cheat's own temp0...
namespace {
    struct Element {
        std::string name, text;
        std::map<std::string, std::string> attributes;
        std::vector<Element> children;
    };

    std::string Decoded(const std::string &text) {
        std::string out;
        for (size_t n = 0; n < text.size(); n++) {
            if (text[n] != '&') {
                out += text[n];
                continue;
            }
            const size_t semi = text.find(';', n);
            const std::string entity = semi == std::string::npos ? "" : text.substr(n + 1, semi - n - 1);
            const char *as = entity == "amp" ? "&" : entity == "lt" ? "<" : entity == "gt" ? ">" : entity == "quot" ? "\"" : entity == "apos" ? "'" : nullptr;
            if (as) {
                out += as;
                n = semi;
            } else if (!entity.empty() && entity[0] == '#') {
                const unsigned long code = entity[1] == 'x' ? strtoul(entity.c_str() + 2, nullptr, 16) : strtoul(entity.c_str() + 1, nullptr, 10);
                if (code < 0x80) {
                    out += static_cast<char>(code);
                } else if (code < 0x800) {
                    out += static_cast<char>(0xC0 | (code >> 6));
                    out += static_cast<char>(0x80 | (code & 0x3F));
                } else {
                    out += static_cast<char>(0xE0 | (code >> 12));
                    out += static_cast<char>(0x80 | ((code >> 6) & 0x3F));
                    out += static_cast<char>(0x80 | (code & 0x3F));
                }
                n = semi;
            } else {
                out += '&';
            }
        }
        return out;
    }

    // The document's elements, as a tree under one without a name; false if it is not well formed enough to read
    bool ParseXml(const std::string &text, Element &root, std::string &error) {
        std::vector<Element *> open{&root};
        size_t at = 0;
        while (at < text.size()) {
            const size_t lt = text.find('<', at);
            open.back()->text += Decoded(text.substr(at, (lt == std::string::npos ? text.size() : lt) - at));
            if (lt == std::string::npos) {
                break;
            }
            if (text.compare(lt, 4, "<!--") == 0) {
                const size_t end = text.find("-->", lt);
                at = end == std::string::npos ? text.size() : end + 3;
                continue;
            }
            if (text.compare(lt, 9, "<![CDATA[") == 0) {
                const size_t end = text.find("]]>", lt);
                open.back()->text += text.substr(lt + 9, (end == std::string::npos ? text.size() : end) - lt - 9);
                at = end == std::string::npos ? text.size() : end + 3;
                continue;
            }
            if (text.compare(lt, 2, "<?") == 0 || text.compare(lt, 2, "<!") == 0) {
                const size_t end = text.find('>', lt);
                at = end == std::string::npos ? text.size() : end + 1;
                continue;
            }
            // (a tag's end: the first '>' outside quotes)
            size_t gt = lt + 1;
            for (char quote = 0; gt < text.size() && (quote || text[gt] != '>'); gt++) {
                quote = quote ? (text[gt] == quote ? 0 : quote) : (text[gt] == '"' || text[gt] == '\'' ? text[gt] : 0);
            }
            if (gt >= text.size()) {
                error = "a tag that does not end";
                return false;
            }
            std::string tag = text.substr(lt + 1, gt - lt - 1);
            at = gt + 1;
            if (!tag.empty() && tag[0] == '/') {
                const std::string name = Trimmed(tag.substr(1));
                if (open.size() < 2 || open.back()->name != name) {
                    error = "</" + name + "> closes nothing open";
                    return false;
                }
                open.pop_back();
                continue;
            }
            const bool empty = !tag.empty() && tag.back() == '/';
            if (empty) {
                tag.pop_back();
            }
            Element node;
            size_t n = 0;
            while (n < tag.size() && !isspace(static_cast<unsigned char>(tag[n]))) {
                n++;
            }
            node.name = tag.substr(0, n);
            while (n < tag.size()) {
                while (n < tag.size() && isspace(static_cast<unsigned char>(tag[n]))) {
                    n++;
                }
                const size_t eq = tag.find('=', n);
                if (eq == std::string::npos) {
                    break;
                }
                const std::string key = Trimmed(tag.substr(n, eq - n));
                size_t q = eq + 1;
                while (q < tag.size() && isspace(static_cast<unsigned char>(tag[q]))) {
                    q++;
                }
                if (q >= tag.size() || (tag[q] != '"' && tag[q] != '\'')) {
                    error = "<" + node.name + ">'s " + key + " has no value in quotes";
                    return false;
                }
                const size_t close = tag.find(tag[q], q + 1);
                if (close == std::string::npos) {
                    error = "<" + node.name + ">'s " + key + " does not end";
                    return false;
                }
                node.attributes[key] = Decoded(tag.substr(q + 1, close - q - 1));
                n = close + 1;
            }
            open.back()->children.push_back(node);
            if (!empty) {
                open.push_back(&open.back()->children.back());
            }
        }
        if (open.size() != 1) {
            error = "<" + open.back()->name + "> is not closed";
            return false;
        }
        return true;
    }


    // An expression read: Read() throws, as a string, what it has that cannot be done here
    class Reader {
      public:
        Reader(const std::string &text, size_t &temps) : m_text(Trimmed(text)), m_temps(temps) {}

        Expression Read() {
            Binary(0);
            Space();
            if (m_at < m_text.size()) {
                throw NotUnderstood();
            }
            return std::move(m_nodes);
        }

      private:
        struct Operator {
            const char *text; // (a longer one before one it begins with)
            Node::Op op;
            int rank; // (the higher, the tighter)
        };

        std::string NotUnderstood() const { return "\"" + m_text + "\" is not understood"; }

        void Space() {
            while (m_at < m_text.size() && isspace(static_cast<unsigned char>(m_text[m_at]))) {
                m_at++;
            }
        }
        static bool IsWord(char c) { return isalnum(static_cast<unsigned char>(c)) || c == '_'; }
        // The word here ("" for none), not yet passed
        std::string Word() const {
            size_t end = m_at;
            while (end < m_text.size() && IsWord(m_text[end])) {
                end++;
            }
            return Lower(m_text.substr(m_at, end - m_at));
        }
        bool Passed(char c) {
            Space();
            if (m_at < m_text.size() && m_text[m_at] == c) {
                m_at++;
                return true;
            }
            return false;
        }
        int Add(Node node) {
            if (m_nodes.size() > 1000) {
                throw std::string("an expression too long to be a cheat's");
            }
            m_nodes.push_back(node);
            return static_cast<int>(m_nodes.size()) - 1;
        }
        int Add(Node::Op op, int a, int b = -1) {
            Node node;
            node.op = op;
            node.a = a;
            node.b = b;
            return Add(node);
        }

        // (the operator here of `rank` or tighter, passed)
        const Operator *NextOperator(int rank) {
            static const Operator kOperators[] = {
                {"||", Node::Or, 1},      {"&&", Node::And, 2},     {"==", Node::Eq, 6},     {"!=", Node::Ne, 6},     {"<<", Node::Shl, 8},
                {">>", Node::Shr, 8},     {"<=", Node::Le, 7},      {">=", Node::Ge, 7},     {"<", Node::Lt, 7},      {">", Node::Gt, 7},
                {"=", Node::Assign, 0},   {"|", Node::BitOr, 3},    {"^", Node::BitXor, 4},  {"&", Node::BitAnd, 5},  {"+", Node::Add, 9},
                {"-", Node::Sub, 9},      {"*", Node::Mul, 10},     {"/", Node::Div, 10},    {"%", Node::Mod, 10},    {"or", Node::Or, 1},
                {"and", Node::And, 2},    {"bor", Node::BitOr, 3},  {"bxor", Node::BitXor, 4}, {"band", Node::BitAnd, 5}, {"eq", Node::Eq, 6},
                {"ne", Node::Ne, 6},      {"lt", Node::Lt, 7},      {"le", Node::Le, 7},     {"gt", Node::Gt, 7},     {"ge", Node::Ge, 7},
                {"lshift", Node::Shl, 8}, {"rshift", Node::Shr, 8}, {"lor", Node::Or, 1},    {"land", Node::And, 2}};
            Space();
            const std::string word = Word();
            for (const Operator &one : kOperators) {
                const std::string text = one.text;
                if (word.empty() ? m_text.compare(m_at, text.size(), text) == 0 : word == text) {
                    if (one.rank < rank) {
                        return nullptr;
                    }
                    m_at += text.size();
                    return &one;
                }
            }
            return nullptr;
        }

        int Binary(int rank) {
            if (++m_depth > 100) {
                throw NotUnderstood();
            }
            int left = Unary();
            while (const Operator *next = NextOperator(rank)) {
                if (next->op == Node::Assign) {
                    const Node::Op to = m_nodes[static_cast<size_t>(left)].op;
                    if (to != Node::Memory && to != Node::Temp) {
                        throw NotUnderstood();
                    }
                    left = Add(next->op, left, Binary(0));
                } else {
                    left = Add(next->op, left, Binary(next->rank + 1));
                }
            }
            m_depth--;
            return left;
        }

        int Unary() {
            Space();
            for (const auto &[c, op] : {std::pair{'!', Node::Not}, std::pair{'~', Node::BitNot}, std::pair{'-', Node::Negate}}) {
                if (m_at < m_text.size() && m_text[m_at] == c) {
                    m_at++;
                    return Deeper(op);
                }
            }
            const std::string word = Word();
            if (word == "not" || word == "lnot" || word == "bnot") {
                m_at += word.size();
                return Deeper(word == "bnot" ? Node::BitNot : Node::Not);
            }
            return Operand();
        }
        int Deeper(Node::Op op) {
            if (++m_depth > 100) {
                throw NotUnderstood();
            }
            const int of = Unary();
            m_depth--;
            return Add(op, of);
        }

        int Number(uint64_t value) {
            Node node;
            node.number = value;
            return Add(node);
        }

        int Operand() {
            if (Passed('(')) {
                const int inside = Binary(0);
                if (!Passed(')')) {
                    throw NotUnderstood();
                }
                return inside;
            }
            const char first = m_at < m_text.size() ? m_text[m_at] : 0;
            if (first == '#' || first == '$' || first == ':') {
                m_at++; // (a decimal number, a hex one, the machine's own before a processor's name)
            }
            const std::string word = Word();
            if (word.empty()) {
                throw NotUnderstood();
            }
            m_at += word.size();
            uint64_t value;
            if (first == '#' || first == '$') {
                if (!WholeNumber(word, first == '#' ? 10 : 16, value)) {
                    throw NotUnderstood();
                }
                return Number(value);
            }
            const char next = m_at < m_text.size() ? m_text[m_at] : 0;
            if (next == '.') {
                m_at++;
                const std::string kind = Word();
                m_at += kind.size();
                return Memory(word, kind);
            }
            if (next == '@') {
                return Memory("maincpu", word);
            }
            if (word == "param") {
                return Add(Node::Param, -1);
            }
            if (word == "frame") {
                return Add(Node::Frame, -1);
            }
            if (word == "tobcd" || word == "frombcd") {
                if (next != '(') {
                    throw NotUnderstood();
                }
                return Add(word == "tobcd" ? Node::ToBcd : Node::FromBcd, Operand());
            }
            if (word.rfind("temp", 0) == 0 && WholeNumber(word.substr(4), 10, value) && value < kMostTemps) {
                Node node;
                node.op = Node::Temp;
                node.number = value;
                m_temps = std::max(m_temps, static_cast<size_t>(value) + 1);
                return Add(node);
            }
            if (!WholeNumber(word, 16, value)) {
                throw "\"" + word + "\" in \"" + m_text + "\" is not understood";
            }
            return Number(value);
        }

        // "maincpu.pb@10A83A", from the @
        int Memory(const std::string &space, const std::string &kind) {
            if (!Passed('@')) {
                throw NotUnderstood();
            }
            if (space != "maincpu") {
                throw "it changes " + (space == "audiocpu" ? std::string("the sound processor's") : space + "'s") + " memory";
            }
            const size_t size = kind.empty() ? std::string::npos : std::string("bw?d???q").find(kind.back());
            if (kind.size() > 2 || size == std::string::npos || kind.back() == '?') {
                throw NotUnderstood();
            }
            // (the processor's memory, however it is reached; the ROM itself, or code as it is decrypted, is not)
            if (kind.size() == 2 && kind[0] != 'p' && kind[0] != 'r') {
                throw std::string("it changes the program, which is translated here and not read from the ROM");
            }
            const int address = Unary();
            if (const Node &at = m_nodes[static_cast<size_t>(address)]; at.op == Node::Number) {
                if (const std::string not_ram = NotWorkRam(at.number); !not_ram.empty()) {
                    throw not_ram;
                }
            }
            Node node;
            node.op = Node::Memory;
            node.size = static_cast<uint8_t>(size + 1);
            node.a = address;
            return Add(node);
        }

        const std::string m_text;
        size_t m_at = 0;
        size_t &m_temps;
        int m_depth = 0;
        Expression m_nodes;
    };

    // A number as MAME's cheat parameters have it: "0x" or "$" hex, else decimal ("#" or not)
    bool ParameterNumber(std::string text, uint64_t &value) {
        text = Trimmed(text);
        const bool hex = text.rfind("0x", 0) == 0 || text.rfind("0X", 0) == 0 || text.rfind("$", 0) == 0;
        if (hex) {
            text.erase(0, text[0] == '$' ? 1 : 2);
        } else if (text.rfind("#", 0) == 0) {
            text.erase(0, 1);
        }
        return WholeNumber(text, hex ? 16 : 10, value);
    }

    // The choices a <parameter> gives: its items, or min to max
    std::vector<Choice> ReadParameter(const Element &parameter) {
        std::vector<Choice> choices;
        auto get = [](const Element &of, const char *key, uint64_t &value) {
            const auto it = of.attributes.find(key);
            return it != of.attributes.end() && ParameterNumber(it->second, value);
        };
        for (const Element &item : parameter.children) {
            if (item.name == "item") {
                uint64_t value;
                if (!get(item, "value", value)) {
                    throw std::string("one of its choices has no number");
                }
                const std::string label = Trimmed(item.text);
                choices.push_back({label.empty() ? std::to_string(value) : label, value});
            }
        }
        if (choices.empty()) {
            uint64_t min = 0, max = 0, step = 1;
            if ((parameter.attributes.count("min") && !get(parameter, "min", min)) || !get(parameter, "max", max) ||
                (parameter.attributes.count("step") && !get(parameter, "step", step)) || !step || max < min) {
                throw std::string("its choices are neither items nor a range");
            }
            if ((max - min) / step >= kMostChoices) {
                throw "it has more than " + std::to_string(kMostChoices) + " choices";
            }
            for (uint64_t n = 0; n <= (max - min) / step; n++) {
                choices.push_back({std::to_string(min + n * step), min + n * step});
            }
        }
        return choices;
    }

    Step ReadAction(const Element &action, size_t &temps) {
        Step step;
        if (action.attributes.count("count")) {
            throw std::string("an action made several times over");
        }
        if (const auto it = action.attributes.find("condition"); it != action.attributes.end()) {
            step.when = Reader(it->second, temps).Read();
        }
        for (const std::string &one : Fields(action.text)) {
            if (!one.empty()) {
                step.what.push_back(Reader(one, temps).Read());
            }
        }
        return step;
    }

    void ReadMameCheat(const Element &element, File &file) {
        Cheat cheat;
        const auto desc = element.attributes.find("desc");
        cheat.title = desc == element.attributes.end() ? "" : Trimmed(desc->second);
        bool scripts = false;
        try {
            for (const Element &child : element.children) {
                if (child.name == "comment") {
                    cheat.description = Trimmed(child.text);
                } else if (child.name == "parameter") {
                    cheat.choices = ReadParameter(child);
                } else if (child.name == "script") {
                    scripts = true;
                    const auto it = child.attributes.find("state");
                    const std::string state = it == child.attributes.end() ? "run" : it->second;
                    std::vector<Step> *steps = state == "run" ? &cheat.run : state == "on" ? &cheat.on : state == "change" ? &cheat.change : state == "off" ? &cheat.off : nullptr;
                    if (!steps) {
                        throw "a script for \"" + state + "\"";
                    }
                    for (const Element &action : child.children) {
                        if (action.name == "action") {
                            steps->push_back(ReadAction(action, cheat.temps));
                        }
                    }
                }
            }
            if (!scripts) {
                return; // (a heading, or a line between cheats)
            }
            if (cheat.on.empty() && cheat.run.empty() && cheat.change.empty()) {
                throw std::string("it does nothing as it is switched on");
            }
        } catch (const std::string &why) {
            file.skipped.push_back((cheat.title.empty() ? "(a cheat without a name)" : cheat.title) + ": " + why);
            return;
        }
        if (cheat.choices.empty()) {
            cheat.choices.push_back({"On", 0});
        }
        file.cheats.push_back(std::move(cheat));
    }

    void Collect(const Element &element, File &file) {
        for (const Element &child : element.children) {
            if (child.name == "cheat") {
                ReadMameCheat(child, file);
            } else {
                Collect(child, file);
            }
        }
    }
} // namespace

File ReadMame(const std::string &text) {
    File file;
    Element root;
    std::string error;
    if (!ParseXml(text, root, error)) {
        file.skipped.push_back("the file: " + error);
        return file;
    }
    Collect(root, file);
    return file;
}

namespace {
    // What an expression is worked out with
    struct With {
        uint8_t *ram;
        uint64_t *temps;
        uint64_t param, frame;
    };

    bool InWorkRam(uint64_t address) {
        return NotWorkRam(address).empty();
    }

    uint64_t ToBcd(uint64_t value) {
        uint64_t bcd = 0;
        for (int shift = 0; shift < 64 && value; shift += 4, value /= 10) {
            bcd |= value % 10 << shift;
        }
        return bcd;
    }

    uint64_t FromBcd(uint64_t bcd) {
        uint64_t value = 0;
        for (int shift = 60; shift >= 0; shift -= 4) {
            value = value * 10 + (bcd >> shift & 0xF);
        }
        return value;
    }

    uint64_t Value(const Expression &e, int at, const With &with) {
        const Node &n = e[static_cast<size_t>(at)];
        switch (n.op) {
        case Node::Number: return n.number;
        case Node::Param: return with.param;
        case Node::Frame: return with.frame;
        case Node::Temp: return with.temps[n.number];
        case Node::Memory: {
            // (an address worked out, a pointer followed, that is not in the work RAM: 0 read, nothing written)
            const uint64_t address = Value(e, n.a, with);
            uint64_t value = 0;
            for (unsigned i = 0; i < n.size; i++) {
                value = value << 8 | (InWorkRam(address + i) ? with.ram[(address + i) & 0xFFFF] : 0);
            }
            return value;
        }
        case Node::Assign: {
            const Node &to = e[static_cast<size_t>(n.a)];
            const uint64_t value = Value(e, n.b, with);
            if (to.op == Node::Temp) {
                with.temps[to.number] = value;
                return value;
            }
            const uint64_t address = Value(e, to.a, with);
            for (unsigned i = 0; i < to.size; i++) {
                if (InWorkRam(address + i)) {
                    with.ram[(address + i) & 0xFFFF] = static_cast<uint8_t>(value >> 8 * (to.size - 1 - i));
                }
            }
            return value;
        }
        case Node::And: return Value(e, n.a, with) && Value(e, n.b, with);
        case Node::Or: return Value(e, n.a, with) || Value(e, n.b, with);
        default: break;
        }
        const uint64_t a = Value(e, n.a, with), b = n.b < 0 ? 0 : Value(e, n.b, with);
        switch (n.op) {
        case Node::Not: return !a;
        case Node::BitNot: return ~a;
        case Node::Negate: return 0 - a;
        case Node::ToBcd: return ToBcd(a);
        case Node::FromBcd: return FromBcd(a);
        case Node::Mul: return a * b;
        case Node::Div: return b ? a / b : 0;
        case Node::Mod: return b ? a % b : 0;
        case Node::Add: return a + b;
        case Node::Sub: return a - b;
        case Node::Shl: return b < 64 ? a << b : 0;
        case Node::Shr: return b < 64 ? a >> b : 0;
        case Node::Lt: return a < b;
        case Node::Le: return a <= b;
        case Node::Gt: return a > b;
        case Node::Ge: return a >= b;
        case Node::Eq: return a == b;
        case Node::Ne: return a != b;
        case Node::BitAnd: return a & b;
        case Node::BitXor: return a ^ b;
        case Node::BitOr: return a | b;
        default: return 0;
        }
    }

    void Make(const std::vector<Step> &steps, int choice, const With &with) {
        for (const Step &step : steps) {
            if ((step.choice && step.choice != choice) || (!step.when.empty() && !Value(step.when, static_cast<int>(step.when.size()) - 1, with))) {
                continue;
            }
            for (const Expression &e : step.what) {
                Value(e, static_cast<int>(e.size()) - 1, with);
            }
        }
    }
} // namespace

std::vector<Cheat> ReadFolders(const std::vector<std::filesystem::path> &folders, const std::string &set, std::vector<std::string> &log) {
    struct Kind {
        const char *extension, *emulator;
        File (*read)(const std::string &);
    };
    std::vector<Cheat> all;
    std::set<std::string> titles;
    for (const Kind &kind : {Kind{".ini", "FinalBurn Neo", ReadFbneo}, Kind{".dat", "Nebula", ReadNebula}, Kind{".xml", "MAME", ReadMame}}) {
        for (const std::filesystem::path &folder : folders) {
            const std::string name = set + kind.extension;
            std::ifstream in(folder / name, std::ios::binary);
            if (folder.empty() || !in) {
                continue;
            }
            const std::string text((std::istreambuf_iterator<char>(in)), {});
            File file = kind.read(text.rfind("\xEF\xBB\xBF", 0) == 0 ? text.substr(3) : text);
            log.push_back(name + ": " + std::to_string(file.cheats.size()) + " cheats, " + std::to_string(file.skipped.size()) + " left out");
            for (const std::string &why : file.skipped) {
                log.push_back(name + ": left out: " + why);
            }
            std::set<std::string> here;
            for (Cheat &cheat : file.cheats) {
                here.insert(cheat.title);
                if (titles.count(cheat.title)) {
                    cheat.title += std::string(" (") + kind.emulator + ")";
                }
                if (cheat.description.empty()) {
                    cheat.description = "From " + name + ", " + kind.emulator + "'s.";
                }
                all.push_back(std::move(cheat));
            }
            titles.merge(here);
            break;
        }
    }
    return all;
}

void InPlay::Set(std::vector<Cheat> cheats) {
    m_cheats = std::move(cheats);
    m_tempsAt.clear();
    m_before.clear();
    m_now = {};
    m_now.chosen.assign(m_cheats.size(), 0);
    size_t temps = 0;
    for (const Cheat &cheat : m_cheats) {
        m_tempsAt.push_back(temps);
        temps += cheat.temps;
    }
    m_now.temps.assign(temps, 0);
}

void InPlay::BeforeFrame(uint8_t *ram, uint64_t frame, const std::vector<int> &chosen) {
    // (a frame run before: the cheats as they were before it. One longer ago, a state loaded or a rewind, has them go on
    // as they are)
    const auto again = std::find_if(m_before.begin(), m_before.end(), [frame](const State &s) { return s.frame == frame; });
    if (again != m_before.end()) {
        m_now = *again;
        m_before.erase(again, m_before.end());
    } else if (!m_before.empty() && m_before.back().frame > frame) {
        m_before.clear();
    }
    m_now.frame = frame;
    m_before.push_back(m_now);
    if (m_before.size() > kFramesKept) {
        m_before.pop_front();
    }
    for (size_t i = 0; i < m_cheats.size(); i++) {
        const Cheat &cheat = m_cheats[i];
        int now = i < chosen.size() ? chosen[i] : 0;
        if (now < 0 || now > static_cast<int>(cheat.choices.size())) {
            now = 0;
        }
        int &before = m_now.chosen[i];
        With with{ram, m_now.temps.data() + m_tempsAt[i], 0, frame};
        if (now != before) {
            if (now == 0) {
                with.param = cheat.choices[static_cast<size_t>(before) - 1].param;
                Make(cheat.off, before, with);
            } else {
                with.param = cheat.choices[static_cast<size_t>(now) - 1].param;
                if (before == 0 || (cheat.run.empty() && cheat.change.empty())) {
                    Make(cheat.on, now, with);
                }
                Make(cheat.change, now, with);
            }
            before = now;
        }
        if (now != 0) {
            with.param = cheat.choices[static_cast<size_t>(now) - 1].param;
            Make(cheat.run, now, with);
        }
    }
}

} // namespace neogecomp::cheats
