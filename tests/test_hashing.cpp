// Unit tests for k-gram rolling hashes and similarity.
// Build & run from the repo root:
//   g++ -std=c++17 -O2 tests/test_hashing.cpp -o test_hash && ./test_hash
#include "../src/hashing.h"

int passed = 0, failed = 0;
#define CHECK(cond, name) do { if (cond) passed++; else { failed++; cout << "FAIL: " << name << "\n"; } } while (0)

Vocab V;
vector<Token> T(const string& code) { return tokenize(code, V); }

// Hash computed from scratch (no rolling), to check the rolling version against.
uint64_t directHash(const vector<Token>& t, int start, int k) {
    uint64_t h = 0;
    for (int i = start; i < start + k; i++) h = h * BASE + (t[i].type + 1);
    return h;
}

int main() {
    auto t = T("int a = b + c * d - e / f ; return a ;");

    // rolling hash == direct hash at every position
    {
        int k = 4;
        auto h = kgramHashes(t, k);
        bool ok = h.size() == t.size() - k + 1;
        for (int i = 0; ok && i < (int)h.size(); i++) ok = h[i] == directHash(t, i, k);
        CHECK(ok, "rolling hash matches direct hash at every position");
    }

    CHECK(kgramHashes(T("int a ;"), 10).empty(), "file shorter than k gives no hashes");
    CHECK(kgramHashes(t, (int)t.size()).size() == 1, "k == length gives exactly one hash");

    // the same k-gram gets the same hash wherever it appears
    {
        auto x = T("x = y + 1 ; foo ( ) ;");
        auto y = T("while ( 1 ) { } x = y + 1 ;");
        auto hx = toSet(kgramHashes(x, 5)), hy = toSet(kgramHashes(y, 5));
        CHECK(intersectionSize(hx, hy) >= 1, "shared 5-gram found at different positions");
    }

    // similarity scores
    {
        auto a = toSet(kgramHashes(T("int s = 0; for (int i = 0; i < n; i++) s += a[i];"), 5));
        auto b = toSet(kgramHashes(T("int tot = 0; for (int j = 0; j < m; j++) tot += v[j];"), 5));
        auto c = toSet(kgramHashes(T("string s; cin >> s; reverse(s.begin(), s.end()); cout << s;"), 5));
        CHECK(jaccard(a, b) == 1.0, "renamed copy has Jaccard 1.0");
        CHECK(containment(a, b) == 1.0, "renamed copy has containment 1.0");
        CHECK(jaccard(a, c) < 0.2, "unrelated code has low Jaccard");
    }

    // containment beats Jaccard when a small file is copied into a big one
    {
        string part = "int s = 0; for (int i = 0; i < n; i++) s += a[i]; cout << s;";
        auto small = toSet(kgramHashes(T(part), 5));
        auto big = toSet(kgramHashes(T(part + " vector<int> v(n); sort(v.begin(), v.end()); "
                                           "for (auto x : v) cout << x << ' '; map<int,int> m; m[1] = 2;"), 5));
        CHECK(containment(small, big) == 1.0, "small file fully contained in big file");
        CHECK(jaccard(small, big) < 0.6, "Jaccard is lower for the same situation");
    }

    // the example files
    {
        int k = 10;
        auto A = toSet(kgramHashes(T(readFile("data/examples/alice.cpp")), k));
        auto B = toSet(kgramHashes(T(readFile("data/examples/bob.cpp")), k));
        auto C = toSet(kgramHashes(T(readFile("data/examples/charlie.cpp")), k));
        CHECK(jaccard(A, B) == 1.0, "alice vs bob = 100%");
        CHECK(containment(A, C) < 0.3, "alice vs charlie is low");
    }

    cout << "\n" << passed << " passed, " << failed << " failed\n";
    return failed ? 1 : 0;
}
