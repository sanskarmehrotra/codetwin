#pragma once
#include <bits/stdc++.h>
using namespace std;

// One token: what kind it is (a small integer) and which line it came from.
struct Token {
    int type;   // id from the Vocab (e.g. "ID" -> 0, "int" -> 5, "+" -> 9)
    int line;   // 1-based line number in the original file
};

// Maps each normalized token text ("ID", "NUM", "int", "+=", ...) to a small integer.
// Shared by all files, so the same token always gets the same number.
struct Vocab {
    unordered_map<string, int> id;
    vector<string> text;

    int get(const string& s) {
        auto it = id.find(s);
        if (it != id.end()) return it->second;
        int k = text.size();
        id[s] = k;
        text.push_back(s);
        return k;
    }
};

// Words kept exactly as written. Everything else that looks like a name becomes "ID".
//  - C++ keywords: they are the structure of the code.
//  - Common standard-library names: a copier rarely changes these, so they are useful signal.
static const unordered_set<string> KEEP = {
    // keywords
    "alignas","alignof","and","asm","auto","bool","break","case","catch","char","class","const",
    "constexpr","continue","default","delete","do","double","else","enum","explicit","extern",
    "false","float","for","friend","goto","if","inline","int","long","mutable","namespace","new",
    "noexcept","not","nullptr","operator","or","private","protected","public","register","return",
    "short","signed","sizeof","static","struct","switch","template","this","throw","true","try",
    "typedef","typename","union","unsigned","using","virtual","void","volatile","while","xor",
    // standard library
    "std","cin","cout","cerr","endl","printf","scanf","puts","getline","string","vector","pair",
    "map","set","multiset","unordered_map","unordered_set","queue","deque","stack",
    "priority_queue","array","bitset","sort","reverse","min","max","swap","abs","lower_bound",
    "upper_bound","unique","accumulate","iota","fill","memset","push_back","pop_back",
    "emplace_back","push","pop","front","back","top","begin","end","size","empty","insert",
    "erase","count","find","first","second","make_pair","greater","less","mt19937"
};

// Multi-character operators, longest first, so ">>=" is matched before ">>" and ">".
static const vector<string> OPS = {
    ">>=", "<<=", "->*", "...", "::", "->", "++", "--", "<<", ">>", "<=", ">=", "==", "!=",
    "&&", "||", "+=", "-=", "*=", "/=", "%=", "&=", "|=", "^="
};

// Turn source code into normalized tokens.
// Renaming variables, changing spacing or editing comments does NOT change the result.
vector<Token> tokenize(const string& code, Vocab& vocab) {
    vector<Token> out;
    int n = code.size(), i = 0, line = 1;
    bool lineStart = true;   // only whitespace seen so far on this line?

    auto isIdStart = [](char c) { return isalpha((unsigned char)c) || c == '_'; };
    auto isIdChar  = [](char c) { return isalnum((unsigned char)c) || c == '_'; };

    while (i < n) {
        char c = code[i];

        // 1. whitespace (track lines)
        if (c == '\n') { line++; i++; lineStart = true; continue; }
        if (isspace((unsigned char)c)) { i++; continue; }

        // 2. preprocessor line: #include, #define ... (skip, it's template)
        if (c == '#' && lineStart) {
            while (i < n && code[i] != '\n') {
                if (code[i] == '\\' && i + 1 < n && code[i + 1] == '\n') { line++; i++; } // line continuation
                i++;
            }
            continue;
        }
        lineStart = false;

        // 3. comments
        if (c == '/' && i + 1 < n && code[i + 1] == '/') {
            while (i < n && code[i] != '\n') i++;
            continue;
        }
        if (c == '/' && i + 1 < n && code[i + 1] == '*') {
            i += 2;
            while (i + 1 < n && !(code[i] == '*' && code[i + 1] == '/')) { if (code[i] == '\n') line++; i++; }
            i += 2;
            continue;
        }

        // 4. string or char literal -> "STR"
        if (c == '"' || c == '\'') {
            int startLine = line;
            char q = c; i++;
            while (i < n && code[i] != q) {
                if (code[i] == '\\') i++;          // skip escaped char like \" or \n
                else if (code[i] == '\n') line++;
                i++;
            }
            i++;                                    // closing quote
            out.push_back({vocab.get("STR"), startLine});
            continue;
        }

        // 5. number -> "NUM"   (123, 1e9, 1e+9, 0x1F, 3.14, 1'000, 10LL)
        if (isdigit((unsigned char)c) || (c == '.' && i + 1 < n && isdigit((unsigned char)code[i + 1]))) {
            while (i < n) {
                char d = code[i];
                if (isalnum((unsigned char)d) || d == '.' || d == '\'') i++;
                else if ((d == '+' || d == '-') && (code[i - 1] == 'e' || code[i - 1] == 'E')) i++;
                else break;
            }
            out.push_back({vocab.get("NUM"), line});
            continue;
        }

        // 6. identifier or keyword
        if (isIdStart(c)) {
            int j = i;
            while (j < n && isIdChar(code[j])) j++;
            string word = code.substr(i, j - i);
            out.push_back({vocab.get(KEEP.count(word) ? word : "ID"), line});
            i = j;
            continue;
        }

        // 7. operator / punctuation (longest match first)
        bool matched = false;
        for (const string& op : OPS) {
            if (code.compare(i, op.size(), op) == 0) {
                out.push_back({vocab.get(op), line});
                i += op.size();
                matched = true;
                break;
            }
        }
        if (!matched) {
            out.push_back({vocab.get(string(1, c)), line});
            i++;
        }
    }
    return out;
}

// Read a whole file into a string.
string readFile(const string& path) {
    ifstream in(path, ios::binary);
    if (!in) throw runtime_error("Cannot open " + path);
    stringstream ss;
    ss << in.rdbuf();
    return ss.str();
}
