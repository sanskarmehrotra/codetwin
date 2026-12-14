#pragma once
#include "hashing.h"

// ---------------------------------------------------------------------------
// Day 3: Winnowing (Schleimer, Wilkerson & Aiken, 2003 — the idea behind MOSS)
// ---------------------------------------------------------------------------
// Slide a window of w consecutive k-gram hashes over the file.
// In each window keep the MINIMUM hash (the rightmost one if there is a tie).
// Record it only when the chosen position changes.
//
// Guarantee: if two files share a run of at least  t = w + k - 1  tokens,
// they share at least one fingerprint. (That run contains a full window of w
// identical hashes, and both files pick the same minimum from it.)

struct Fingerprint {
    uint64_t hash;
    int pos;          // index of the k-gram = index of its first token
};

// Sliding-window minimum with a monotonic deque: O(n) total.
vector<Fingerprint> winnow(const vector<uint64_t>& h, int w) {
    vector<Fingerprint> fp;
    int n = h.size();
    if (n == 0) return fp;
    if (n < w) {                                   // shorter than one window: take its min once
        int best = 0;
        for (int i = 1; i < n; i++) if (h[i] <= h[best]) best = i;
        fp.push_back({h[best], best});
        return fp;
    }

    deque<int> dq;   // indices; their hashes are increasing from front to back
    for (int i = 0; i < n; i++) {
        // ">=" pops equal values too, so the RIGHTMOST minimum survives
        while (!dq.empty() && h[dq.back()] >= h[i]) dq.pop_back();
        dq.push_back(i);
        if (dq.front() <= i - w) dq.pop_front();   // front slid out of the window [i-w+1, i]

        if (i >= w - 1) {                          // a full window is ready
            int m = dq.front();
            if (fp.empty() || fp.back().pos != m) fp.push_back({h[m], m});
        }
    }
    return fp;
}

// Distinct fingerprint hashes of a file, sorted (for set comparisons).
vector<uint64_t> fingerprintSet(const vector<Fingerprint>& fp) {
    vector<uint64_t> v;
    for (auto& f : fp) v.push_back(f.hash);
    return toSet(v);
}
