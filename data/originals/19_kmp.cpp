#include <bits/stdc++.h>
using namespace std;

vector<int> prefixFunction(const string &s) {
    int n = s.size();
    vector<int> pi(n, 0);
    for (int i = 1; i < n; i++) {
        int j = pi[i - 1];
        while (j > 0 && s[i] != s[j]) j = pi[j - 1];
        if (s[i] == s[j]) j++;
        pi[i] = j;
    }
    return pi;
}

int main() {
    string text, pat;
    cin >> text >> pat;
    string combined = pat + "#" + text;
    vector<int> pi = prefixFunction(combined);
    int count = 0;
    for (int i = pat.size() + 1; i < (int)combined.size(); i++)
        if (pi[i] == (int)pat.size()) count++;
    cout << count << "\n";
}
