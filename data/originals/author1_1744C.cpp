#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;

    char c;
    cin >> c;

    string s;
    cin >> s;

    string k = s + s;
    int m = 2 * n;
    int ans = 0;
    int l = 0, r = 0;
    for (int i = m - 1; i >= 0; i--) {
        if (k[i] == 'g') {
            l = i;
        }
        if (k[i] == c) {
            r = i;
            ans = max(ans, l - r);
        }
    }

    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--)
        solve();

    return 0;
}
