#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;

    string s;
    cin >> s;

    vector<int> pref(n);
    vector<int> suff(n);
    set<int> s1;
    set<int> s2;
    int max1 = 0;
    for (int i = 0; i < s.size(); i++) {
        s1.insert(s[i]);
        pref[i] = s1.size();
    }
    for (int i = s.size() - 1; i >= 0; i--) {
        s2.insert(s[i]);
        suff[i] = s2.size();
    }
    for (int i = 0; i < s.size() - 1; i++) {
        max1 = max(max1, pref[i] + suff[i + 1]);
    }
    cout << max1 << endl;
    return;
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
