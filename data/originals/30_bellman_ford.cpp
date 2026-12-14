#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

struct Edge { int from, to; ll w; };

int main() {
    int n, m;
    cin >> n >> m;
    vector<Edge> E(m);
    for (auto &e : E) cin >> e.from >> e.to >> e.w;
    vector<ll> dist(n + 1, 0);
    vector<int> par(n + 1, -1);
    int changed = -1;
    for (int it = 0; it < n; it++) {
        changed = -1;
        for (auto &e : E)
            if (dist[e.from] + e.w < dist[e.to]) {
                dist[e.to] = dist[e.from] + e.w;
                par[e.to] = e.from;
                changed = e.to;
            }
    }
    if (changed == -1) { cout << "NO\n"; return 0; }
    for (int i = 0; i < n; i++) changed = par[changed];
    vector<int> cycle;
    for (int v = changed;; v = par[v]) {
        cycle.push_back(v);
        if (v == changed && cycle.size() > 1) break;
    }
    reverse(cycle.begin(), cycle.end());
    cout << "YES\n";
    for (int v : cycle) cout << v << " ";
}
