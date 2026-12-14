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

    // A small group of copiers must never look like "boilerplate": if 3 of 4 files
    // share code, that is a cheating group, not a common idiom. So a fingerprint
    // is only "common" when it is in more than MIN_COMMON_FILES files too.
    const int MIN_COMMON_FILES = 5;
    int limit = max(MIN_COMMON_FILES, (int)(maxDf * n));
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
// For each file a: walk its fingerprints, look each one up in the index, and add 1
// to count[b] for every later file b in that bucket. A plain array + a "touched" list
// makes this much faster than a map keyed by (a, b).
struct SharedPair { int a, b, count; };

vector<SharedPair> sharedCounts(const Corpus& c) {
    int n = c.fpSets.size();
    unordered_map<uint64_t, vector<int>> index;      // hash -> files containing it (increasing order)
    for (int f = 0; f < n; f++)
        for (auto h : c.fpSets[f]) index[h].push_back(f);

    vector<SharedPair> result;
    vector<int> count(n, 0), touched;
    for (int a = 0; a < n; a++) {
        for (auto h : c.fpSets[a]) {
            const auto& files = index[h];
            // files are sorted: only look at files after a, so each pair is counted once
            for (auto it = upper_bound(files.begin(), files.end(), a); it != files.end(); ++it) {
                if (count[*it]++ == 0) touched.push_back(*it);
            }
        }
        for (int b : touched) { result.push_back({a, b, count[b]}); count[b] = 0; }
        touched.clear();
    }
    return result;
}
