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
#define loop(i, a, c) for (ll i = a; i < c; i++)
#define rof(i, a, c) for (ll i = a; i > c; i--)
#define trav(x, a) for (auto &x : a)
#define sz(x) (ll) x.size()
#define srt(a) sort((a).begin(), (a).end())
#define rsrt(a) sort((a).begin(), (a).end(), greater<ll>())
#define pb push_back
#define pob pop_back
#define YES cout << "YES\n"
#define NO cout << "NO\n"
#define umll unordered_map<ll, ll>
#define usll unordered_set<ll>
#define mll map<ll, ll>
#define sll set<ll>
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
const ll M = 1e9 + 7;

// --- PROBLEM LOGIC ---
void solve() {
    ll n;
    cin >> n;
    string s;
    cin >> s;
    if (n == 1) {
        cout << 0 << '\n';
        return;
    }
    ll c0 = 0, c1 = 0;
    ll e0 = 0, e1 = 0;
    loop(i, 0, n - 1) {
        if (s[i] == s[i + 1]) {
            if (s[i] == '0')
                c0++;
            else
                c1++;
        }
    }
    if (s[0] == '0')
        e0++;
    if (s[n - 1] == '0')
        e0++;
    e1 = 2 - e0;
    if (abs(c0 - c1) <= 1) {
        cout << c0 + c1 << '\n';
        return;
    }
    if ((c0 - c1 == 2) && e1 > 0) {
        cout << c0 + c1 + 1 << '\n';
        return;
    }
    if ((c0 - c1 == 3) && e1 == 2) {
        cout << c0 + c1 + 2 << '\n';
        return;
    }
    if ((c1 - c0 == 2) && e0 > 0) {
        cout << c0 + c1 + 1 << '\n';
        return;
    }
    if ((c1 - c0 == 3) && e0 == 2) {
        cout << c0 + c1 + 2 << '\n';
        return;
    }
    cout << -1 << '\n';
    // if()
    // cout<<c0<<' '<<c1<<'\n';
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
