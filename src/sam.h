#pragma once
#include "tokenizer.h"

// ---------------------------------------------------------------------------
// Day 5: suffix automaton -> longest common token block between two files
// ---------------------------------------------------------------------------
// A suffix automaton (SAM) of sequence A is a small graph (at most 2|A| states)
// that recognises every substring of A. Walking file B through it tells us, at
// each position of B, the longest piece ending there that also occurs in A.
// Build: O(|A|), walk: O(|B|). Brute force DP would be O(|A| * |B|).
//
// We run it on token TYPES (ID, NUM, keywords...), so renamed variables still match.

struct SuffixAutomaton {
    struct State {
        int len = 0, link = -1, firstEnd = 0;   // firstEnd = end index in A of the first occurrence
        map<int, int> next;
    };
    vector<State> st;
    int last = 0;

    explicit SuffixAutomaton(const vector<int>& a) {
        st.reserve(2 * a.size() + 2);
        st.push_back(State());
        for (int i = 0; i < (int)a.size(); i++) extend(a[i], i);
    }

    void extend(int c, int pos) {
        int cur = st.size();
        st.push_back(State());
        st[cur].len = st[last].len + 1;
        st[cur].firstEnd = pos;
        int p = last;
        while (p != -1 && !st[p].next.count(c)) { st[p].next[c] = cur; p = st[p].link; }
        if (p == -1) st[cur].link = 0;
        else {
            int q = st[p].next[c];
            if (st[p].len + 1 == st[q].len) st[cur].link = q;
            else {                                   // split q: make a clone
                int clone = st.size();
                st.push_back(st[q]);
                st[clone].len = st[p].len + 1;
                while (p != -1 && st[p].next.count(c) && st[p].next[c] == q) { st[p].next[c] = clone; p = st[p].link; }
                st[q].link = st[cur].link = clone;
            }
        }
        last = cur;
    }
};

struct CommonBlock {
    int len = 0;          // length in tokens
    int aStart = 0, bStart = 0;   // token index where the block starts in A and in B
};

// Longest contiguous run of tokens that appears in both A and B.
CommonBlock longestCommonBlock(const vector<int>& a, const vector<int>& b) {
    CommonBlock best;
    if (a.empty() || b.empty()) return best;
    SuffixAutomaton sam(a);
    int v = 0, l = 0;
    for (int i = 0; i < (int)b.size(); i++) {
        int c = b[i];
        while (v != 0 && !sam.st[v].next.count(c)) { v = sam.st[v].link; l = sam.st[v].len; }
        auto it = sam.st[v].next.find(c);
        if (it != sam.st[v].next.end()) { v = it->second; l++; }
        else { v = 0; l = 0; }
        if (l > best.len) {
            best.len = l;
            best.bStart = i - l + 1;
            best.aStart = sam.st[v].firstEnd - l + 1;
        }
    }
    return best;
}

vector<int> tokenTypes(const vector<Token>& t) {
    vector<int> r;
    r.reserve(t.size());
    for (auto& x : t) r.push_back(x.type);
    return r;
}
