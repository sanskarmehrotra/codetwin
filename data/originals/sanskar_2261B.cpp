#include <iostream>
#include <vector>
#include <algorithm>
#include <map>
#include <set>
#include <queue>
#include <stack>
#include <string>
#include <cmath>
#include <climits>
#include <cstring>
#include <unordered_map>
#include <numeric>
#include <cmath>
#include <tuple>
#include <bitset>
#include <iomanip>
#include <iterator>
using namespace std;
using ll = long long;
void solve() {
    int n;
    cin >> n;
    ll maxi = -1;
    ll mini = 2e18;
    for (int i = 0; i < n; ++i) {
        ll x;
        cin >> x;
        if (x > maxi)
            maxi = x;
        if (x < mini)
            mini = x;
    }
    ll ans = maxi;
    for (int i = 30; i >= 0; i--) {
        if ((maxi >> i) & 1) {
            ll a = ((maxi >> (i + 1)) << (i + 1));
            ll b = (1LL << i) - 1;
            ll temp = a | b;
            if (mini <= temp) {
                ans = maxi | b;
                break;
            }
        }
    }
    cout << ans << endl;
}
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int t;
    if (cin >> t) {
        while (t--) {
            solve();
        }
    }
    return 0;
}
