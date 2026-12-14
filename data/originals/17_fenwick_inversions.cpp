#include <bits/stdc++.h>
using namespace std;

struct BIT {
    int n; vector<int> f;
    BIT(int n) : n(n), f(n + 1, 0) {}
    void add(int i, int d) { for (; i <= n; i += i & -i) f[i] += d; }
    int sum(int i) { int s = 0; for (; i > 0; i -= i & -i) s += f[i]; return s; }
};

int main() {
    int n; cin >> n;
    vector<int> a(n);
    for (int &x : a) cin >> x;
    vector<int> sorted_a = a;
    sort(sorted_a.begin(), sorted_a.end());
    sorted_a.erase(unique(sorted_a.begin(), sorted_a.end()), sorted_a.end());
    BIT bit(sorted_a.size());
    long long inversions = 0;
    for (int i = n - 1; i >= 0; i--) {
        int r = lower_bound(sorted_a.begin(), sorted_a.end(), a[i]) - sorted_a.begin() + 1;
        inversions += bit.sum(r - 1);
        bit.add(r, 1);
    }
    cout << inversions << endl;
}
