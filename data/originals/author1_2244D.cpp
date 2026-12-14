#include <bits/stdc++.h>
using namespace std;
#define ll long long
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        int n, m;
        cin >> n >> m;

        vector<ll> a(n + 1), pref(n + 1, 0);

        for (int i = 1; i <= n; i++) {
            cin >> a[i];
            pref[i] = pref[i - 1] + a[i];
        }

        vector<int> b(m);
        for (int i = 0; i < m; i++)
            cin >> b[i];

        sort(b.begin(), b.end());

        ll ans = 0;
        int prev = 0;

        for (int x : b) {
            ll seg = pref[x] - pref[prev];
            ans += llabs(seg);
            prev = x;
        }

        ans += pref[n] - pref[prev]; // tail segment

        cout << ans << '\n';
    }

    return 0;
}
