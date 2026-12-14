#pragma once
#include <bits/stdc++.h>
using namespace std;

// ---------------------------------------------------------------------------
// Day 5: DSU (union-find) -> plagiarism groups
// ---------------------------------------------------------------------------
// If A~B and B~C are both flagged, A, B and C belong to ONE group (maybe one
// source shared by three students). Union every flagged pair, then read groups.
// Path compression + union by size: almost O(1) per operation.

struct DSU {
    vector<int> parent, sz;
    explicit DSU(int n) : parent(n), sz(n, 1) { iota(parent.begin(), parent.end(), 0); }
    int find(int x) {
        while (parent[x] != x) { parent[x] = parent[parent[x]]; x = parent[x]; }
        return x;
    }
    bool unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return false;
        if (sz[a] < sz[b]) swap(a, b);
        parent[b] = a;
        sz[a] += sz[b];
        return true;
    }
    // groups with at least 2 members, biggest first, members in increasing order
    vector<vector<int>> groups() {
        map<int, vector<int>> g;
        for (int i = 0; i < (int)parent.size(); i++) g[find(i)].push_back(i);
        vector<vector<int>> r;
        for (auto& [root, members] : g) if (members.size() >= 2) r.push_back(members);
        sort(r.begin(), r.end(), [](auto& x, auto& y) { return x.size() != y.size() ? x.size() > y.size() : x < y; });
        return r;
    }
};
