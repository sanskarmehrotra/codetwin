#include <bits/stdc++.h>
using namespace std;

mt19937 rng(12345);

int kth(vector<int> v, int k) {
    while (true) {
        int pivot = v[rng() % v.size()];
        vector<int> lo, eq, hi;
        for (int x : v) {
            if (x < pivot) lo.push_back(x);
            else if (x == pivot) eq.push_back(x);
            else hi.push_back(x);
        }
        if (k < (int)lo.size()) v = lo;
        else if (k < (int)(lo.size() + eq.size())) return pivot;
        else { k -= lo.size() + eq.size(); v = hi; }
    }
}

int main() {
    int n, k;
    cin >> n >> k;
    vector<int> v(n);
    for (int &x : v) cin >> x;
    cout << kth(v, k - 1) << "\n";
}
