#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    vector<int> a(n);

    for (int i = 0; i < n; i++)
        cin >> a[i];

    vector<int> col, len;

    for (int x : a) {
        if (col.empty() || col.back() != x) {
            col.push_back(x);
            len.push_back(1);
        } else {
            len.back()++;
        }
    }

    int m = (int)col.size();

    for (int i = 0; i + 1 < m; i++) {
        if (len[i] > 1 && len[i + 1] > 1) {
            cout << m + 2 << '\n';
            return;
        }
    }

    for (int i = 0; i < m; i++) {
        if (len[i] <= 1)
            continue;

        bool ok = false;

        if (i + 1 < m) {
            if (i + 2 >= m || col[i + 2] != col[i])
                ok = true;
        }

        if (i > 0) {
            if (i < 2 || col[i - 2] != col[i])
                ok = true;
        }

        if (ok) {
            cout << m + 1 << '\n';
            return;
        }
    }

    cout << m << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        solve();
    }

    return 0;
}
