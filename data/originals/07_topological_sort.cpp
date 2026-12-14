#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    int n, m;
    cin >> n >> m;
    vector<vector<int>> out(n + 1);
    vector<int> indeg(n + 1, 0);
    while (m--) {
        int a, b;
        cin >> a >> b;
        out[a].push_back(b);
        indeg[b]++;
    }
    queue<int> ready;
    for (int v = 1; v <= n; v++)
        if (indeg[v] == 0) ready.push(v);
    vector<int> order;
    while (!ready.empty()) {
        int v = ready.front(); ready.pop();
        order.push_back(v);
        for (int w : out[v])
            if (--indeg[w] == 0) ready.push(w);
    }
    if ((int)order.size() < n) { cout << "IMPOSSIBLE"; return 0; }
    for (int v : order) cout << v << ' ';
}
