#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;

    int d;
    cin >> d;

    vector<int> v(n);
    for (int i = 0; i < n; i++) {
        cin >> v[i];
    }

    sort(v.begin(), v.end(), greater<int>());

    long long m = 0;
    int cnt = 0;

    for (int i = 0; i < n; i++) {
        m += (long long)(d / v[i] + 1);

        if (m <= n) {
            cnt++;
        } else {
            cout << cnt << '\n';
            return;
        }
    }

    cout << cnt << '\n';
    return;
}

int main() {
    solve();

    return 0;
}
