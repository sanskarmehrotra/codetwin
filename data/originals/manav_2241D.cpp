#include <bits/stdc++.h>
using namespace std;

// --- TYPE ALIASES ---
#define ll long long
#define vi vector<int>
#define vb vector<bool>
#define vvi vector<vi>
#define vll vector<ll>
#define vvll vector<vll>
#define pi pair<int, int>
#define vpi vector<pi>

// --- MACROS FOR SPEED ---
#define all(x) x.begin(), x.end()
#define loop(i, a, c) for (int i = a; i < c; i++)
#define rof(i, a, c) for (int i = a; i >= c; i--)
#define trav(a, x) for (auto &a : x)
#define sz(x) (int)x.size()
#define srt(a) sort((a).begin(), (a).end())
#define pb push_back
#define pob pop_back
#define YES cout << "YES\n"
#define NO cout << "NO\n"
#define umii unordered_map<int, int>
#define usi unordered_set<int>
#define mii map<int, int>
#define si set<int>
#define input(arr) \
    loop(i, 0, sz(arr)) { cin >> arr[i]; }
#define input1(arr) \
    loop(i, 1, sz(arr)) { cin >> arr[i]; }
#define MAX(arr) *max_element(all(arr))
#define MIN(arr) *min_element(all(arr))
#define debug(x) cout << #x << " : " << x << "\n";

// Imp results :
// ceil -> ceil(a/b)=floor((a+b-1)/b)= (a+b-1)/b

// --- CONSTANTS ---
const ll INF = 1e18;

// --- PROBLEM LOGIC ---
void solve() {
    ll n;
    cin >> n;
    vll a(n);
    input(a);
    vll b(n);
    input(b);
    for (ll i = n - 1; i > 0; i--) {
        if (a[i] > b[i])
            a[i - 1] += a[i] - b[i];
    }
    if (a[0] > b[0])
        NO;
    else
        YES;
}

// --- MAIN FUNCTION & FAST I/O ---
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    int t = 1;
    cin >> t; // Comment out if the problem has only 1 test case
    while (t--)
        solve();
    return 0;
}
