#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int n;
vector<ll> tree;

void update(int node, int l, int r, int pos, ll val) {
    if (l == r) { tree[node] = val; return; }
    int mid = (l + r) / 2;
    if (pos <= mid) update(2 * node, l, mid, pos, val);
    else update(2 * node + 1, mid + 1, r, pos, val);
    tree[node] = tree[2 * node] + tree[2 * node + 1];
}

ll query(int node, int l, int r, int ql, int qr) {
    if (qr < l || r < ql) return 0;
    if (ql <= l && r <= qr) return tree[node];
    int mid = (l + r) / 2;
    return query(2 * node, l, mid, ql, qr) + query(2 * node + 1, mid + 1, r, ql, qr);
}

int main() {
    int q;
    cin >> n >> q;
    tree.assign(4 * n, 0);
    for (int i = 1; i <= n; i++) { ll x; cin >> x; update(1, 1, n, i, x); }
    while (q--) {
        int type; cin >> type;
        if (type == 1) { int k; ll u; cin >> k >> u; update(1, 1, n, k, u); }
        else { int a, b; cin >> a >> b; cout << query(1, 1, n, a, b) << "\n"; }
    }
}
