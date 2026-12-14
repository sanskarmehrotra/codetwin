#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    void solve() {
        int n;
        cin >> n;

        vector<long long> a(n);
        long long sum = 0;

        for (int i = 0; i < n; i++) {
            cin >> a[i];
            sum += a[i];
        }

        long long pref = 0;
        long long ans = 1;

        for (int i = 0; i < n - 1; i++) {
            pref += a[i];
            ans = max(ans, gcd(sum, pref));
        }

        cout << ans << '\n';
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        Solution().solve();
    }

    return 0;
}
