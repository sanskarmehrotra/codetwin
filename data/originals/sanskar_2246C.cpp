#include <bits/stdc++.h>
using namespace std;
#define ll long long
static const ll MOD = 1000000007LL;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    int MAXN = 200000;
    vector<ll> pw(MAXN + 1, 1);

    for (int i = 1; i <= MAXN; i++) {
        pw[i] = (pw[i - 1] * 2) % MOD;
    }

    while (T--) {
        int n;
        cin >> n;

        vector<ll> a(n);
        for (int i = 0; i < n; i++)
            cin >> a[i];

        int m = 0;
        while (m < n && a[m] == -1)
            m++;

        vector<pair<ll, int>> groups;

        for (int i = m; i < n;) {
            int j = i;
            while (j < n && a[j] == a[i])
                j++;
            groups.push_back({a[i], j - i});
            i = j;
        }

        int P = n - m;
        int g = (int)groups.size();

        ll C0 = pw[P - g];

        int q = 0;
        for (int i = 0; i + 1 < g; i++) {
            if (groups[i + 1].first == groups[i].first + 1)
                q++;
        }

        ll C1 = (C0 * q) % MOD;

        ll E, O;

        if (m == 0) {
            E = 1;
            O = 0;
        } else {
            E = O = pw[m - 1];
        }

        ll ans = (E * C0 + O * C1) % MOD;
        cout << ans << '\n';
    }

    return 0;
}
