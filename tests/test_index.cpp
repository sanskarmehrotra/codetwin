// Unit tests for the inverted index, boilerplate removal and line ranges.
// Build & run from the repo root:
//   g++ -std=c++17 -O2 tests/test_index.cpp -o test_index && ./test_index
#include "../src/report.h"

int passed = 0, failed = 0;

// sharedCounts as a map (a, b) -> count, to make the checks easy to read
map<pair<int,int>, int> sharedMap(const Corpus& c) {
    map<pair<int,int>, int> m;
    for (auto& p : sharedCounts(c)) m[{p.a, p.b}] = p.count;
    return m;
}
#define CHECK(cond, name) do { if (cond) passed++; else { failed++; cout << "FAIL: " << name << "\n"; } } while (0)

const int K = 10, W = 5;
Vocab V;
vector<Token> T(const string& code) { return tokenize(code, V); }
vector<Fingerprint> FP(const vector<Token>& t) { return winnow(kgramHashes(t, K), W); }

int main() {
    // --- inverted index gives the same counts as comparing every pair directly ---
    {
        mt19937 rng(5);
        vector<vector<uint64_t>> sets(25);
        for (auto& s : sets) {
            for (int i = 0; i < 40; i++) s.push_back(rng() % 300);   // small range -> many overlaps
            s = toSet(s);
        }
        Corpus c = buildCorpus(sets, {}, 1.0);                        // maxDf 1.0 = ignore nothing
        auto shared = sharedMap(c);
        bool ok = true;
        for (int a = 0; a < 25 && ok; a++)
            for (int b = a + 1; b < 25 && ok; b++) {
                int brute = intersectionSize(sets[a], sets[b]);
                int fast = shared.count({a, b}) ? shared[{a, b}] : 0;
                ok = brute == fast;
            }
        CHECK(ok, "inverted index counts == brute-force pair counts (300 pairs)");
    }

    // --- template removal ---
    {
        string tmpl = "int main() { ios::sync_with_stdio(false); cin.tie(nullptr); int t; cin >> t; while (t--) solve(); return 0; }";
        string a = "void solve() { int n; cin >> n; vector<int> v(n); for (auto &x : v) cin >> x; sort(v.begin(), v.end()); cout << v[0]; } " + tmpl;
        string b = "void solve() { string s; cin >> s; map<char,int> m; for (char c : s) m[c]++; cout << m.size() << endl; } " + tmpl;
        auto ta = T(a), tb = T(b);
        vector<vector<uint64_t>> sets = {fingerprintSet(FP(ta)), fingerprintSet(FP(tb))};
        Corpus without = buildCorpus(sets, {}, 1.0);
        Corpus with = buildCorpus(sets, kgramHashes(T(tmpl), K), 1.0);
        int before = intersectionSize(without.fpSets[0], without.fpSets[1]);
        int after = intersectionSize(with.fpSets[0], with.fpSets[1]);
        cout << "  template test: shared fingerprints " << before << " -> " << after << "\n";
        CHECK(before > 0, "different problems sharing a template look similar WITHOUT template removal");
        // a k-gram that straddles the edge of the template ("; } int main ( ) ...") can survive,
        // so we only require that almost all of the shared fingerprints disappear
        CHECK(after <= 2 && after * 4 <= before, "...and almost nothing is shared once the template is removed");
        CHECK(with.ignoredByTemplate > 0, "template fingerprints are counted as ignored");
    }

    // --- frequency filter: a hash in most files is ignored, a hash in just 2 files is kept ---
    {
        vector<vector<uint64_t>> sets;
        for (int i = 0; i < 10; i++) sets.push_back({1000, (uint64_t)i});   // 1000 is in every file
        sets[3].push_back(7777); sets[8].push_back(7777);                    // 7777 in only two files
        for (auto& s : sets) s = toSet(s);
        Corpus c = buildCorpus(sets, {}, 0.2);
        CHECK(c.ignored.count(1000), "hash in every file is ignored as boilerplate");
        CHECK(!c.ignored.count(7777), "hash shared by only two files is kept");
        auto shared = sharedMap(c);
        CHECK((shared.size() == 1 && shared[{3, 8}] == 1), "only the real shared pair (3, 8) is counted");
    }

    // --- line ranges: a copied block is reported at the right lines ---
    {
        string block =
            "for (int i = 0; i < n; i++) {\n"
            "    if (a[i] > best) best = a[i];\n"
            "    total += a[i] * i;\n"
            "}\n"
            "cout << best << ' ' << total;\n";
        string a = "int x;\nint y;\nint z;\n" + block;                     // block starts on line 4
        string b = "string s;\n\n\n\n\n\n" + block + "return 0;\n";         // block starts on line 7
        auto ta = T(a), tb = T(b);
        auto fa = FP(ta), fb = FP(tb);
        auto blocks = matchingBlocks(ta, fa, tb, fb, {}, K);
        CHECK(!blocks.empty(), "copied block produces a matching range");
        if (!blocks.empty()) {
            auto& bl = blocks[0];
            CHECK(bl.aStart >= 4 && bl.aEnd <= 8, "range in A lies inside lines 4-8");
            CHECK(bl.bStart >= 7 && bl.bEnd <= 11, "range in B lies inside lines 7-11");
            CHECK(bl.aStart - 4 == bl.bStart - 7, "both ranges start at the same place in the block");
        }
    }

    cout << "\n" << passed << " passed, " << failed << " failed\n";
    return failed ? 1 : 0;
}
