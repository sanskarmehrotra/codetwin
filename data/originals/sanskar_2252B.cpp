#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    string s;
    cin >> s;

    int c0 = 0, c1 = 0;
    for (char ch : s) {
        if (ch == '0')
            c0++;
        else
            c1++;
    }

    int D = c0 - c1;

    vector<vector<int>> dp(2, vector<int>(2, -1e9));

    for (char ch : s) {
        int x = ch - '0';
        auto ndp = dp;

        ndp[x][x] = max(ndp[x][x], 1);

        for (int st = 0; st < 2; st++) {
            if (dp[st][1 - x] > 0) {
                ndp[st][x] =
                    max(ndp[st][x], dp[st][1 - x] + 1);
            }
        }

        dp.swap(ndp);
    }

    int best = -1;

    if (abs(D - 1) <= 1)
        best = max(best, dp[0][0]);

    if (abs(D) <= 1)
        best = max(best, max(dp[0][1], dp[1][0]));

    if (abs(D + 1) <= 1)
        best = max(best, dp[1][1]);

    if (best < 0) {
        cout << -1 << '\n';
    } else {
        cout << n - best << '\n';
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--)
        solve();
}
