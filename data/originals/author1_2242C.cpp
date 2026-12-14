#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n, k;
    cin >> n >> k;

    vector<int> a(n);
    for (int i = 0; i < n; i++)
        cin >> a[i];

    vector<int> cnt;
    for (int i = 0; i < n;) {
        int j = i;
        while (j < n && a[j] == a[i])
            j++;
        cnt.push_back(j - i);
        i = j;
    }

    sort(cnt.begin(), cnt.end());

    int m = cnt.size();

    vector<long long> sufSum(m + 1, 0);
    for (int i = m - 1; i >= 0; i--) {
        sufSum[i] = sufSum[i + 1] + cnt[i];
    }

    int ans = 0;

    for (int i = 0; i < m;) {
        int r = cnt[i];

        int pos = i;
        long long C = sufSum[pos];
        int s = m - pos;

        long long diff = (long long)k - C;

        if (diff % s == 0) {
            long long y = diff / s;
            if (y >= -(long long)(r - 1))
                ans++;
        }

        while (i < m && cnt[i] == r)
            i++;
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
