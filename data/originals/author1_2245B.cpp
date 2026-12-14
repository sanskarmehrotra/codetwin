#include <bits/stdc++.h>
using namespace std;

#define ll long long

void solve() {
    int n;
    ll c;
    cin >> n >> c;

    vector<ll> g;
    ll ans = 0;

    for (int i = 0; i < n; i++) {
        ll x;
        cin >> x;

        ans += x - c;

        g.push_back(max(0LL, c - x));
    }

    sort(g.begin(), g.end(), greater<ll>());

    int need = n / 2;
    for (int i = 0; i < need; i++) {
        ans += g[i];
    }

    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--)
        solve();

    return 0;
}
