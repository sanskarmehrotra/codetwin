#include <bits/stdc++.h>
using namespace std;
#define ll long long

// first index with a[i] >= x
int lowerBound(const vector<ll>& a, ll x) {
    int lo = 0, hi = a.size();
    while (lo < hi) {
        int mid = (lo + hi) / 2;
        if (a[mid] < x) lo = mid + 1;
        else hi = mid;
    }
    return lo;
}

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int n, q; cin >> n >> q;
    vector<ll> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];
    sort(a.begin(), a.end());
    while (q--) {
        ll x; cin >> x;
        int p = lowerBound(a, x);
        cout << (p < n && a[p] == x ? "YES" : "NO") << '\n';
    }
    return 0;
}
