#include <bits/stdc++.h>
using namespace std;

#define ll long long

void solve() {
    int n;
    cin >> n;

    vector<ll> v(n + 1);

    for (int i = 1; i <= n; i++) {
        cin >> v[i];
    }

    vector<int> prefL(n + 1, 0), prefM(n + 1, 0);

    for (int i = 1; i <= n; i++) {
        prefL[i] = prefL[i - 1] + (v[i] == 1 ? 1 : -1);
        prefM[i] = prefM[i - 1] + (v[i] == 3 ? -1 : 1);
    }

    vector<int> sufMax(n + 2, INT_MIN);

    for (int i = n - 1; i >= 1; i--) {
        sufMax[i] = max(sufMax[i + 1], prefM[i]);
    }

    for (int i = 1; i <= n - 2; i++) {
        if (prefL[i] >= 0 && sufMax[i + 1] >= prefM[i]) {
            cout << "YES\n";
            return;
        }
    }

    cout << "NO\n";
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        solve();
    }

    return 0;
}
