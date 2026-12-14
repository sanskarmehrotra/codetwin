#include <bits/stdc++.h>
using namespace std;

const int LOG = 18;
int up[200005][LOG], depth_[200005];
vector<int> children[200005];

void dfs(int v, int p) {
    up[v][0] = p;
    for (int k = 1; k < LOG; k++) up[v][k] = up[up[v][k - 1]][k - 1];
    for (int c : children[v]) { depth_[c] = depth_[v] + 1; dfs(c, v); }
}

int lca(int a, int b) {
    if (depth_[a] < depth_[b]) swap(a, b);
    int diff = depth_[a] - depth_[b];
    for (int k = 0; k < LOG; k++) if (diff >> k & 1) a = up[a][k];
    if (a == b) return a;
    for (int k = LOG - 1; k >= 0; k--)
        if (up[a][k] != up[b][k]) { a = up[a][k]; b = up[b][k]; }
    return up[a][0];
}

int main() {
    int n, q; scanf("%d %d", &n, &q);
    for (int v = 2; v <= n; v++) { int p; scanf("%d", &p); children[p].push_back(v); }
    dfs(1, 1);
    while (q--) { int a, b; scanf("%d %d", &a, &b); printf("%d\n", lca(a, b)); }
}
