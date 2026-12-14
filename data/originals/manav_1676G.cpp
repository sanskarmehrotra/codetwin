#include <bits/stdc++.h>
#define ll long long
#define vect vector
const ll M = 1000000007;
using namespace std;
int f(int x, unordered_map<int, unordered_set<int>> &d, string &s, vect<int> &ans) {
    int value;
    if (s[x - 1] == 'W') {
        value = 1;
    } else {
        value = -1;
    }
    if (d[x].size() == 0) {
        ans[x] += value;
        return value;
    }
    // sset=d[x];
    for (auto p : d[x]) {
        value += f(p, d, s, ans);
    }
    ans[x] += value;
    return value;
}
void solve() {
    int n;
    cin >> n;
    vect<int> a(n - 1);
    for (auto &x : a)
        cin >> x;
    string s;
    cin >> s;
    unordered_map<int, unordered_set<int>> d;
    for (int i = 0; i < n - 1; i++) {
        d[a[i]].insert(i + 2);
    }
    vect<int> ans(n + 1, 0);
    ans[1] = f(1, d, s, ans);
    int count = -1;
    for (auto x : ans) {
        // cout<<x<<' ';
        if (x == 0) {
            count++;
        }
    }
    cout << count << '\n';
}
int main() {
    ios_base::sync_with_stdio(false); // for fast i/o
    cin.tie(NULL);
    int t;
    cin >> t;
    while (t--) {
        solve();
    }
}
