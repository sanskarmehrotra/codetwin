#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        int n;
        string s;
        cin >> n >> s;

        int open = 0, close = 0;
        for (char c : s) {
            if (c == '(')
                open++;
            else
                close++;
        }

        if (open != close) {
            cout << -1 << '\n';
            continue;
        }

        vector<int> pref(n);
        int bal = 0;
        int mn = 0, mx = 0;

        for (int i = 0; i < n; i++) {
            bal += (s[i] == '(' ? 1 : -1);
            pref[i] = bal;
            mn = min(mn, bal);
            mx = max(mx, bal);
        }

        if (mn >= 0 || mx <= 0) {
            cout << 1 << '\n';
            for (int i = 0; i < n; i++) {
                cout << 1 << (i + 1 == n ? '\n' : ' ');
            }
            continue;
        }

        cout << 2 << '\n';

        bal = 0;
        vector<int> color(n);

        for (int i = 0; i < n; i++) {
            bal += (s[i] == '(' ? 1 : -1);

            if (bal > 0)
                color[i] = 1;
            else if (bal < 0)
                color[i] = 2;
            else
                color[i] = (s[i] == '(' ? 2 : 1);
        }

        for (int i = 0; i < n; i++) {
            cout << color[i] << (i + 1 == n ? '\n' : ' ');
        }
    }

    return 0;
}
