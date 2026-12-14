#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    cin >> n >> m;
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < m; i++) {
        int a, b; cin >> a >> b;
        adj[a].push_back(b); adj[b].push_back(a);
    }
    vector<int> color(n + 1, 0);
    for (int s = 1; s <= n; s++) {
        if (color[s]) continue;
        color[s] = 1;
        queue<int> q; q.push(s);
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (int v : adj[u]) {
                if (!color[v]) { color[v] = 3 - color[u]; q.push(v); }
                else if (color[v] == color[u]) { cout << "IMPOSSIBLE\n"; return 0; }
            }
        }
    }
    for (int i = 1; i <= n; i++) cout << color[i] << " ";
    cout << "\n";
}
