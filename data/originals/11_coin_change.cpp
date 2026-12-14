#include <bits/stdc++.h>
using namespace std;
const int MOD = 1e9 + 7;

int main() {
    int n, x;
    cin >> n >> x;
    vector<int> coins(n);
    for (int &c : coins) cin >> c;
    vector<int> ways(x + 1, 0);
    ways[0] = 1;
    for (int c : coins)
        for (int s = c; s <= x; s++)
            ways[s] = (ways[s] + ways[s - c]) % MOD;
    cout << ways[x] << "\n";
}
