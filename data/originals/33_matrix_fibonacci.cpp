#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef vector<vector<ll>> Mat;
const ll M = 1e9 + 7;

Mat mul(const Mat &A, const Mat &B) {
    Mat C(2, vector<ll>(2, 0));
    for (int i = 0; i < 2; i++)
        for (int k = 0; k < 2; k++)
            for (int j = 0; j < 2; j++)
                C[i][j] = (C[i][j] + A[i][k] * B[k][j]) % M;
    return C;
}

int main() {
    ll n; cin >> n;
    Mat result = {{1, 0}, {0, 1}}, base = {{1, 1}, {1, 0}};
    while (n > 0) {
        if (n & 1) result = mul(result, base);
        base = mul(base, base);
        n >>= 1;
    }
    cout << result[0][1] << endl;
}
