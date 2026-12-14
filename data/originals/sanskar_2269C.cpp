#include <bits/stdc++.h>
using namespace std;

using ll = long long;

void solve() {
    int n, k;
    cin >> n >> k;

    vector<ll> v(n);
    ll sum = 0;

    for (int i = 0; i < n; i++) {
        cin >> v[i];
    }

    vector<ll> m;

    while (m.size() <= n - k) {
        if (v[k - 1] > v[v.size() - k]) {
            m.push_back(v[k - 1]);
            v.erase(v.begin() + k - 1);
        } else {
            m.push_back(v[v.size() - k]);
            v.erase(v.begin() + v.size() - k);
        }
    }

    for (ll x : m) {
        sum += x;
    }

    cout << sum << '\n';
}

int main() {
    int t;
    cin >> t;

    while (t--) {
        solve();
    }

    return 0;
}
