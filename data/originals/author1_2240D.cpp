#include <bits/stdc++.h>
using namespace std;
#define ll long long

void solve() {
    int n, d;
    cin >> n >> d;

    vector<ll> a(n);
    for (int i = 0; i < n; i++)
        cin >> a[i];

    vector<ll> ext(3 * n);
    for (int i = 0; i < 3 * n; i++) {
        ext[i] = a[i % n];
    }

    vector<ll> pref(3 * n + 1, 0);
    for (int i = 0; i < 3 * n; i++) {
        pref[i + 1] = pref[i] + ext[i];
    }

    ll ans = 0;

    for (int i = 0; i < n; i++) {
        int center = i + n;

        ll windowSum =
            pref[center + d + 1] - pref[center - d];

        ll coeff = (2 * d + 1) * a[i] - windowSum;

        if (coeff > 0)
            ans += coeff;
    }

    cout << ans << endl;
}

int main() {

    int t;
    cin >> t;

    while (t--) {
        solve();
    }

    return 0;
}
