#include <bits/stdc++.h>
using namespace std;
#define ll long long

void solve() {
    ll x;
    cin >> x;

    int k = to_string(x).size();

    ll y = 1;
    for (int i = 0; i < k; i++)
        y *= 10;
    y += 1;

    cout << y << endl;
}

int main() {

    int t;
    cin >> t;

    while (t--) {
        solve();
    }
}
