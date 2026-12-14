#include <bits/stdc++.h>
using namespace std;

#define ll long long
const long long MOD = 998244353;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        int n;
        string s;
        cin >> n >> s;

        ll ans = 1;
        bool ok = true;

        for (int p = 0; p < 2; p++) {
            int start = -1;

            for (int i = p, t = 0; i < n; i += 2, t++) {
                if (s[i] == '?')
                    continue;

                int bit = s[i] - '0';
                int need = bit ^ (t & 1);

                if (start == -1)
                    start = need;
                else if (start != need) {
                    ok = false;
                    break;
                }
            }

            if (!ok)
                break;

            if (start == -1)
                ans = (ans * 2) % MOD;
        }

        cout << (ok ? ans : 0) << '\n';
    }

    return 0;
}
