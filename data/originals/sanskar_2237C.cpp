#include <bits/stdc++.h>
using namespace std;
#define ll long long

void solve() {
    int n;
    cin >> n;
    vector<ll> v(n);
    // vector<int>ans(n);
    for (int i = 0; i < n; i++) {
        cin >> v[i];
    }
    for (int i = 1; i < n; i++) {
        if (v[i - 1] > v[i]) {
            ll temp = v[i - 1];
            v[i - 1] = v[i];
            v[i] = temp + v[i];
        }
    }
    cout << v.back() << endl;
}

int main() {
    int t;
    cin >> t;
    while (t--) {
        solve();
    }
}
