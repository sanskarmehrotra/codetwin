#include <bits/stdc++.h>

using namespace std;
#define ll long long

void solve() {
    int n;
    cin >> n;
    vector<ll> a(n + 2, 0), b(n + 2, 0);
    for (int i = 1; i <= n; i++)
        cin >> a[i];
    for (int i = 1; i <= n; i++)
        cin >> b[i];

    vector<ll> c(n + 2, 0);
    for (int i = 1; i <= n; i++) {
        ll d = b[i] - a[i];
        if (i % 2 == 1) {
            c[i] = -d;
        } else {
            c[i] = d;
        }
    }
    c[n + 1] = 0;
    ll R = 0;
    for (int i = 1; i <= n + 1; i++) {
        if (i % 2 == 0) {
            R += c[i] - c[i - 1];
        }

        if (R < 0 || R < c[i]) {
            cout << "NO\n";
            return;
        }
    }

    cout << "YES\n";
}

int main() {

    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int t;
    cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}
