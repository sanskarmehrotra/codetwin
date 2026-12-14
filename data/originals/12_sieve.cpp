#include <bits/stdc++.h>
using namespace std;

int main() {
    int N;
    cin >> N;
    vector<bool> composite(N + 1, false);
    vector<int> primes;
    for (int i = 2; i <= N; i++) {
        if (composite[i]) continue;
        primes.push_back(i);
        for (long long j = 1LL * i * i; j <= N; j += i) composite[j] = true;
    }
    cout << primes.size() << "\n";
    for (int p : primes) cout << p << " ";
    cout << "\n";
}
