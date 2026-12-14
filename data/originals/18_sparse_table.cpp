#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, q;
    scanf("%d%d", &n, &q);
    int LOG = 1;
    while ((1 << LOG) <= n) LOG++;
    vector<vector<int>> sp(LOG, vector<int>(n));
    for (int i = 0; i < n; i++) scanf("%d", &sp[0][i]);
    for (int k = 1; k < LOG; k++)
        for (int i = 0; i + (1 << k) <= n; i++)
            sp[k][i] = min(sp[k - 1][i], sp[k - 1][i + (1 << (k - 1))]);
    vector<int> lg(n + 1, 0);
    for (int i = 2; i <= n; i++) lg[i] = lg[i / 2] + 1;
    while (q--) {
        int l, r;
        scanf("%d%d", &l, &r);
        l--; r--;
        int k = lg[r - l + 1];
        printf("%d\n", min(sp[k][l], sp[k][r - (1 << k) + 1]));
    }
}
