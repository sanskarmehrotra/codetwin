#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        long long n, k;
        cin >> n >> k;

        long long D = k ^ n;

        long long m = n - 1;
        int b = 0;
        while ((1LL << b) <= m)
            b++;

        if (D >= (1LL << b)) {
            cout << "NO\n";
            continue;
        }

        vector<int> R;
        vector<int> inR(n, 0);

        for (int bit = 0; bit < b; bit++) {
            if ((D >> bit) & 1) {
                int x = 1 << bit;
                R.push_back(x);
                inR[x] = 1;
            }
        }

        vector<int> p;

        for (int x = (int)n - 1; x >= 0; x--) {
            if (!inR[x])
                p.push_back(x);
        }

        sort(R.begin(), R.end());
        for (int x : R)
            p.push_back(x);

        cout << "YES\n";
        for (int i = 0; i < (int)n; i++) {
            if (i)
                cout << ' ';
            cout << p[i];
        }
        cout << '\n';
    }

    return 0;
}
