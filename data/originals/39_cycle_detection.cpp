#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> g;
vector<int> state;  // 0 = unvisited, 1 = on stack, 2 = done

bool hasCycle(int u) {
    state[u] = 1;
    for (int v : g[u]) {
        if (state[v] == 1) return true;
        if (state[v] == 0 && hasCycle(v)) return true;
    }
    state[u] = 2;
    return false;
}

int main() {
    int n, m; cin >> n >> m;
    g.assign(n + 1, {});
    state.assign(n + 1, 0);
    for (int i = 0; i < m; i++) { int a, b; cin >> a >> b; g[a].push_back(b); }
    bool cyc = false;
    for (int v = 1; v <= n && !cyc; v++)
        if (state[v] == 0) cyc = hasCycle(v);
    puts(cyc ? "CYCLE" : "ACYCLIC");
}
