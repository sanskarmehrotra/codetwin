#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;

    if (n % 2 == 0) {
        cout << n / 2 << " " << n / 2 << endl;
        return;
    }

    int c = 1;

    for (int i = 2; 1LL * i * i <= n; i++) {
        if (n % i == 0) {
            c = n / i;
            break;
        }
    }

    cout << c << " " << n - c << endl;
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
