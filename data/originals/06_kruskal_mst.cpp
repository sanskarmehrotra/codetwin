#include <bits/stdc++.h>
using namespace std;

struct DSU {
    vector<int> parent, sz;
    DSU(int n) : parent(n), sz(n, 1) { iota(parent.begin(), parent.end(), 0); }
    int find(int x) { return parent[x] == x ? x : parent[x] = find(parent[x]); }
    bool unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return false;
        if (sz[a] < sz[b]) swap(a, b);
        parent[b] = a; sz[a] += sz[b];
        return true;
    }
};

int main() {
    int n, m; cin >> n >> m;
    vector<array<long long, 3>> edges(m);
    for (auto &e : edges) cin >> e[1] >> e[2] >> e[0];
    sort(edges.begin(), edges.end());
    DSU d(n + 1);
    long long cost = 0; int used = 0;
    for (auto &e : edges)
        if (d.unite(e[1], e[2])) { cost += e[0]; used++; }
    if (used != n - 1) cout << "IMPOSSIBLE\n";
    else cout << cost << "\n";
}
