#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    cin >> s;
    int n = s.length(), bestStart = 0, bestLen = 1;
    auto expand = [&](int lo, int hi) {
        while (lo >= 0 && hi < n && s[lo] == s[hi]) { lo--; hi++; }
        int len = hi - lo - 1;
        if (len > bestLen) { bestLen = len; bestStart = lo + 1; }
    };
    for (int c = 0; c < n; c++) {
        expand(c, c);
        expand(c, c + 1);
    }
    cout << s.substr(bestStart, bestLen) << endl;
}
