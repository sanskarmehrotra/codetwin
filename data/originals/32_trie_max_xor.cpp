#include <bits/stdc++.h>
using namespace std;

struct Node { int nxt[2] = {-1, -1}; };
vector<Node> trie(1);

void insertNum(int x) {
    int cur = 0;
    for (int b = 29; b >= 0; b--) {
        int bit = (x >> b) & 1;
        if (trie[cur].nxt[bit] == -1) {
            trie[cur].nxt[bit] = trie.size();
            trie.emplace_back();
        }
        cur = trie[cur].nxt[bit];
    }
}

int bestXor(int x) {
    int cur = 0, res = 0;
    for (int b = 29; b >= 0; b--) {
        int want = ((x >> b) & 1) ^ 1;
        if (trie[cur].nxt[want] != -1) { res |= (1 << b); cur = trie[cur].nxt[want]; }
        else cur = trie[cur].nxt[want ^ 1];
    }
    return res;
}

int main() {
    int n; cin >> n;
    vector<int> a(n);
    for (int &x : a) cin >> x;
    insertNum(a[0]);
    int ans = 0;
    for (int i = 1; i < n; i++) { ans = max(ans, bestXor(a[i])); insertNum(a[i]); }
    cout << ans << "\n";
}
