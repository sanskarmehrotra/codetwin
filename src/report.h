#pragma once
#include "index.h"

// ---------------------------------------------------------------------------
// Day 4: turn matching fingerprints into readable line ranges
// ---------------------------------------------------------------------------
// Each shared fingerprint covers k tokens in file A and k tokens in file B.
// Convert those tokens to line numbers, then MERGE nearby matches
// (classic "merge intervals") into blocks like:   A lines 12-40  <->  B lines 8-35

struct LineBlock {
    int aStart, aEnd, bStart, bEnd;
    int lines() const { return aEnd - aStart + 1; }
};

vector<LineBlock> matchingBlocks(const vector<Token>& ta, const vector<Fingerprint>& fa,
                                 const vector<Token>& tb, const vector<Fingerprint>& fb,
                                 const unordered_set<uint64_t>& ignored, int k, int gap = 2) {
    // hash -> positions in B
    unordered_map<uint64_t, vector<int>> inB;
    for (auto& f : fb) if (!ignored.count(f.hash)) inB[f.hash].push_back(f.pos);

    // every matching (A range, B range) in lines
    vector<LineBlock> m;
    for (auto& f : fa) {
        if (ignored.count(f.hash)) continue;
        auto it = inB.find(f.hash);
        if (it == inB.end()) continue;
        int aS = ta[f.pos].line, aE = ta[f.pos + k - 1].line;
        for (int pb : it->second)
            m.push_back({aS, aE, tb[pb].line, tb[pb + k - 1].line});
    }
    sort(m.begin(), m.end(), [](const LineBlock& x, const LineBlock& y) {
        return x.aStart != y.aStart ? x.aStart < y.aStart : x.bStart < y.bStart;
    });

    // merge: extend the current block if the next match is close in BOTH files
    vector<LineBlock> blocks;
    for (auto& x : m) {
        if (!blocks.empty()) {
            auto& b = blocks.back();
            bool nearA = x.aStart <= b.aEnd + gap;
            bool nearB = x.bStart <= b.bEnd + gap && x.bEnd >= b.bStart - gap;
            if (nearA && nearB) {
                b.aEnd = max(b.aEnd, x.aEnd);
                b.bStart = min(b.bStart, x.bStart);
                b.bEnd = max(b.bEnd, x.bEnd);
                continue;
            }
        }
        blocks.push_back(x);
    }
    sort(blocks.begin(), blocks.end(), [](const LineBlock& x, const LineBlock& y) { return x.lines() > y.lines(); });
    return blocks;
}
