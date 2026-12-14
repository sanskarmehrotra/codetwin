#include <bits/stdc++.h>
using namespace std;

int main() {
    int n; cin >> n;
    vector<pair<int,int>> movies(n);
    for (auto &m : movies) cin >> m.second >> m.first;  // store (end, start)
    sort(movies.begin(), movies.end());
    int watched = 0, freeAt = 0;
    for (auto &[end, start] : movies) {
        if (start >= freeAt) {
            watched++;
            freeAt = end;
        }
    }
    cout << watched << endl;
}
