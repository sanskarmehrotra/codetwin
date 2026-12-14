#pragma once
#include "tokenizer.h"

// ---------------------------------------------------------------------------
// Day 2: rolling hash of k-grams (runs of k consecutive tokens)
// ---------------------------------------------------------------------------
// Polynomial hash of k tokens t0..t(k-1):
//     h = t0*B^(k-1) + t1*B^(k-2) + ... + t(k-1)      (mod 2^64)
// Sliding one token to the right is O(1):
//     h' = (h - t0*B^(k-1)) * B + t_k
// Using uint64_t means overflow does "mod 2^64" for free.

const uint64_t BASE = 1000003;   // a large odd base

// One hash per position: hashes[i] = hash of tokens i .. i+k-1.
vector<uint64_t> kgramHashes(const vector<Token>& tokens, int k) {
    int n = tokens.size();
    vector<uint64_t> hashes;
    if (n < k) return hashes;                     // file shorter than one k-gram

    uint64_t h = 0, topPower = 1;                 // topPower = BASE^(k-1)
    for (int i = 0; i < k; i++) {
        h = h * BASE + (tokens[i].type + 1);      // +1 so token id 0 still counts
        if (i > 0) topPower *= BASE;
    }
    hashes.push_back(h);

    for (int i = k; i < n; i++) {
        h -= (tokens[i - k].type + 1) * topPower; // drop the oldest token
        h = h * BASE + (tokens[i].type + 1);      // add the newest token
        hashes.push_back(h);
    }
    return hashes;
}

// Sorted list of distinct hashes = the "set" of k-grams in a file.
vector<uint64_t> toSet(vector<uint64_t> v) {
    sort(v.begin(), v.end());
    v.erase(unique(v.begin(), v.end()), v.end());
    return v;
}

// |A ∩ B| for two sorted, distinct lists (two pointers, O(|A| + |B|)).
size_t intersectionSize(const vector<uint64_t>& A, const vector<uint64_t>& B) {
    size_t i = 0, j = 0, common = 0;
    while (i < A.size() && j < B.size()) {
        if (A[i] == B[j]) { common++; i++; j++; }
        else if (A[i] < B[j]) i++;
        else j++;
    }
    return common;
}

// Jaccard similarity: |A ∩ B| / |A ∪ B|  (1.0 = identical sets)
double jaccard(const vector<uint64_t>& A, const vector<uint64_t>& B) {
    if (A.empty() && B.empty()) return 1.0;
    size_t common = intersectionSize(A, B);
    return (double)common / (A.size() + B.size() - common);
}

// Containment: |A ∩ B| / min(|A|, |B|)  — "how much of the smaller file appears in the other"
double containment(const vector<uint64_t>& A, const vector<uint64_t>& B) {
    if (A.empty() || B.empty()) return 0.0;
    return (double)intersectionSize(A, B) / min(A.size(), B.size());
}
