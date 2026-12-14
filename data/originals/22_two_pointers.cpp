#include <bits/stdc++.h>
using namespace std;
#define ll long long

int main() {
    int n; ll k;
    cin >> n >> k;
    vector<ll> a(n);
    for (auto &v : a) cin >> v;
    ll windowSum = 0;
    int left = 0, longest = 0;
    for (int right = 0; right < n; right++) {
        windowSum += a[right];
        while (windowSum > k) windowSum -= a[left++];
        longest = max(longest, right - left + 1);
    }
    cout << longest << '\n';
}
