#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, target;
    cin >> n >> target;
    vector<int> a(n);
    for (auto &x : a) cin >> x;
    unordered_map<int, int> seen;
    for (int i = 0; i < n; i++) {
        int need = target - a[i];
        if (seen.count(need)) {
            cout << seen[need] + 1 << " " << i + 1 << "\n";
            return 0;
        }
        seen[a[i]] = i;
    }
    cout << "IMPOSSIBLE\n";
}
