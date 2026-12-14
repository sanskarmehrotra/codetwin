#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    long long target;
    cin >> n >> target;
    vector<long long> w(n);
    for (int i = 0; i < n; i++) cin >> w[i];
    int count = 0;
    for (int mask = 0; mask < (1 << n); mask++) {
        long long s = 0;
        for (int b = 0; b < n; b++)
            if (mask >> b & 1) s += w[b];
        if (s == target) count++;
    }
    cout << count << "\n";
    return 0;
}
