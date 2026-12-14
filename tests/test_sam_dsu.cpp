// Unit tests for the suffix automaton (longest common block) and DSU (groups).
// Build & run from the repo root:
//   g++ -std=c++17 -O2 tests/test_sam_dsu.cpp -o test_sam_dsu && ./test_sam_dsu
#include "../src/sam.h"
#include "../src/dsu.h"
#include "../src/index.h"

int passed = 0, failed = 0;
#define CHECK(cond, name) do { if (cond) passed++; else { failed++; cout << "FAIL: " << name << "\n"; } } while (0)

// O(n*m) dynamic programming answer, to check the suffix automaton against
int bruteLCS(const vector<int>& a, const vector<int>& b) {
    int best = 0;
    vector<int> prev(b.size() + 1, 0), cur(b.size() + 1, 0);
    for (size_t i = 1; i <= a.size(); i++) {
        for (size_t j = 1; j <= b.size(); j++) {
            cur[j] = a[i - 1] == b[j - 1] ? prev[j - 1] + 1 : 0;
            best = max(best, cur[j]);
        }
        swap(prev, cur);
    }
    return best;
}

int main() {
    // --- suffix automaton: small hand example ---
    {
        vector<int> a = {1, 2, 3, 4, 5, 6}, b = {9, 3, 4, 5, 9};
        auto cb = longestCommonBlock(a, b);
        CHECK(cb.len == 3, "LCS of {1..6} and {9,3,4,5,9} is 3");
        CHECK(cb.aStart == 2 && cb.bStart == 1, "block starts at A[2], B[1]");
    }
    {
        CHECK(longestCommonBlock({1, 2, 3}, {4, 5, 6}).len == 0, "nothing shared -> 0");
        CHECK(longestCommonBlock({}, {1, 2}).len == 0, "empty file -> 0");
        vector<int> same = {7, 7, 1, 7, 7, 7};
        CHECK(longestCommonBlock(same, same).len == 6, "file vs itself -> whole file");
    }

    // --- suffix automaton == brute force on 500 random pairs, and positions really match ---
    {
        mt19937 rng(11);
        bool lenOk = true, posOk = true;
        for (int it = 0; it < 500; it++) {
            int n = rng() % 60, m = rng() % 60, alpha = 2 + rng() % 4;   // small alphabet -> long repeats
            vector<int> a(n), b(m);
            for (auto& x : a) x = rng() % alpha;
            for (auto& x : b) x = rng() % alpha;
            auto cb = longestCommonBlock(a, b);
            if (cb.len != bruteLCS(a, b)) lenOk = false;
            for (int k = 0; k < cb.len && posOk; k++)
                if (a[cb.aStart + k] != b[cb.bStart + k]) posOk = false;
        }
        CHECK(lenOk, "suffix automaton length == brute-force DP (500 random pairs)");
        CHECK(posOk, "reported positions really are identical in A and B");
    }

    // --- suffix automaton on real code: renamed copy keeps the whole body ---
    {
        Vocab v;
        auto a = tokenTypes(tokenize("int main(){int n;cin>>n;long long s=0;for(int i=0;i<n;i++){int x;cin>>x;s+=x;}cout<<s;}", v));
        auto b = tokenTypes(tokenize("int main(){int cnt;cin>>cnt;long long tot=0;for(int j=0;j<cnt;j++){int y;cin>>y;tot+=y;}cout<<tot;}", v));
        CHECK(longestCommonBlock(a, b).len == (int)a.size(), "renamed copy: identical block covers the whole file");
    }

    // --- DSU groups ---
    {
        DSU d(7);
        d.unite(0, 1); d.unite(1, 2);        // chain 0-1-2 -> one group of 3
        d.unite(4, 5);
        CHECK(d.find(0) == d.find(2), "A~B and B~C puts A and C in the same group");
        CHECK(!d.unite(0, 2), "uniting an existing group returns false");
        auto g = d.groups();
        CHECK(g.size() == 2, "two groups (3 and 6 stay alone)");
        CHECK((g[0] == vector<int>{0, 1, 2}), "biggest group first: {0,1,2}");
        CHECK((g[1] == vector<int>{4, 5}), "second group: {4,5}");
    }
    {
        DSU d(100000);
        for (int i = 1; i < 100000; i++) d.unite(i - 1, i);   // long chain: must stay fast
        CHECK(d.groups().size() == 1 && d.groups()[0].size() == 100000, "100000-long chain becomes one group");
    }

    // --- regression: a small group of copiers is NOT treated as boilerplate ---
    {
        vector<vector<uint64_t>> sets = {{1, 2, 3}, {1, 2, 3}, {1, 2, 3}, {50, 60}};   // 3 of 4 files share code
        Corpus c = buildCorpus(sets, {}, 0.2);
        CHECK(c.ignored.empty(), "3 copies out of 4 files are kept, not ignored");
    }

    cout << "\n" << passed << " passed, " << failed << " failed\n";
    return failed ? 1 : 0;
}
