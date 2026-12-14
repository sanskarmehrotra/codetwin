#pragma once
#include "winnow.h"

// ---------------------------------------------------------------------------
// Day 4: inverted index + boilerplate removal
// ---------------------------------------------------------------------------
// Instead of comparing every pair of files (n^2 pairs x fingerprints each),
// build   fingerprint hash -> list of files that contain it
// and only count pairs that actually share a bucket.
//
// Boilerplate removal: a fingerprint is IGNORED if
//   (a) it also appears in the template file (e.g. your contest template), or
//   (b) it appears in more than maxDf of all files (e.g. "while(t--) solve();"
//       that almost everyone writes). Such code proves nothing about copying.

struct Corpus {
    vector<vector<uint64_t>> fpSets;      // distinct fingerprint hashes per file (after filtering)
    unordered_set<uint64_t> ignored;      // hashes treated as boilerplate
    int ignoredByTemplate = 0, ignoredByFrequency = 0;
};

// rawSets[i] = distinct fingerprint hashes of file i.
// templateHashes = ALL k-gram hashes of the template file (empty if none).
Corpus buildCorpus(const vector<vector<uint64_t>>& rawSets,
                   const vector<uint64_t>& templateHashes, double maxDf) {
    Corpus c;
    int n = rawSets.size();

    // (a) template: anything that appears in the template is ignored
    unordered_set<uint64_t> tmpl(templateHashes.begin(), templateHashes.end());

    // (b) document frequency: in how many files does each fingerprint appear?
    unordered_map<uint64_t, int> df;
    for (auto& s : rawSets)
        for (auto h : s) df[h]++;

    int limit = max(2, (int)(maxDf * n));            // never treat a pair-only match as boilerplate
    for (auto& [h, cnt] : df) {
        if (tmpl.count(h)) { c.ignored.insert(h); c.ignoredByTemplate++; }
        else if (n >= 4 && cnt > limit) { c.ignored.insert(h); c.ignoredByFrequency++; }
    }

    for (auto& s : rawSets) {
        vector<uint64_t> kept;
        for (auto h : s) if (!c.ignored.count(h)) kept.push_back(h);
        c.fpSets.push_back(kept);                    // still sorted and distinct
    }
    return c;
}

// Inverted index: count shared fingerprints for every pair that shares at least one.
// Returns map (a, b) -> shared count, with a < b.
map<pair<int,int>, int> sharedCounts(const Corpus& c) {
    unordered_map<uint64_t, vector<int>> index;      // hash -> files containing it
    for (int f = 0; f < (int)c.fpSets.size(); f++)
        for (auto h : c.fpSets[f]) index[h].push_back(f);

    map<pair<int,int>, int> shared;
    for (auto& [h, files] : index)
        for (size_t i = 0; i < files.size(); i++)
            for (size_t j = i + 1; j < files.size(); j++)
                shared[{files[i], files[j]}]++;      // files[] is in increasing order
    return shared;
}
