// Unit tests for winnowing.
// Build & run from the repo root:
//   g++ -std=c++17 -O2 tests/test_winnow.cpp -o test_winnow && ./test_winnow
#include "../src/winnow.h"

int passed = 0, failed = 0;
#define CHECK(cond, name) do { if (cond) passed++; else { failed++; cout << "FAIL: " << name << "\n"; } } while (0)

// Brute-force winnowing: for every window, scan it for the rightmost minimum. O(n * w).
vector<Fingerprint> bruteWinnow(const vector<uint64_t>& h, int w) {
    vector<Fingerprint> fp;
    int n = h.size();
    if (n == 0) return fp;
    if (n < w) w = n;
    for (int s = 0; s + w <= n; s++) {
        int best = s;
        for (int i = s; i < s + w; i++) if (h[i] <= h[best]) best = i;
        if (fp.empty() || fp.back().pos != best) fp.push_back({h[best], best});
    }
    return fp;
}

bool sameFp(const vector<Fingerprint>& a, const vector<Fingerprint>& b) {
    if (a.size() != b.size()) return false;
    for (size_t i = 0; i < a.size(); i++)
        if (a[i].hash != b[i].hash || a[i].pos != b[i].pos) return false;
    return true;
}

vector<Token> randomTokens(mt19937& rng, int n, int alphabet) {
    vector<Token> t(n);
    for (int i = 0; i < n; i++) t[i] = {(int)(rng() % alphabet), i + 1};
    return t;
}

int main() {
    // the worked example from our explanation: hashes of a 3-token toy, w = 4
    {
        vector<uint64_t> h = {123, 234, 345, 451, 512, 123, 232, 326, 264, 645};
        auto fp = winnow(h, 4);
        vector<pair<uint64_t,int>> expect = {{123, 0}, {234, 1}, {123, 5}, {232, 6}};
        bool ok = fp.size() == expect.size();
        for (size_t i = 0; ok && i < fp.size(); i++) ok = fp[i].hash == expect[i].first && fp[i].pos == expect[i].second;
        CHECK(ok, "worked example: fingerprints 123@0, 234@1, 123@5, 232@6");
    }

    // ties: the RIGHTMOST minimum is chosen
    {
        auto fp = winnow({5, 5, 5, 5}, 4);
        CHECK(fp.size() == 1 && fp[0].pos == 3, "tie picks rightmost minimum");
    }

    CHECK(winnow({}, 4).empty(), "empty input gives no fingerprints");
    CHECK(winnow({7, 3}, 4).size() == 1, "input shorter than a window gives one fingerprint");

    // deque version == brute force on many random inputs
    {
        mt19937 rng(1);
        bool ok = true;
        for (int it = 0; it < 2000 && ok; it++) {
            int n = rng() % 60, w = 1 + rng() % 8;
            vector<uint64_t> h(n);
            for (auto& x : h) x = rng() % 10;      // small values -> many ties
            ok = sameFp(winnow(h, w), bruteWinnow(h, w));
        }
        CHECK(ok, "monotonic deque matches brute force on 2000 random inputs");
    }

    // THE GUARANTEE: a shared block of w + k - 1 tokens is always detected
    {
        mt19937 rng(2);
        int k = 10, w = 5, t = w + k - 1, misses = 0;
        for (int it = 0; it < 1000; it++) {
            auto block = randomTokens(rng, t, 40);
            auto a = randomTokens(rng, rng() % 100, 40);
            auto b = randomTokens(rng, rng() % 100, 40);
            a.insert(a.begin() + (a.empty() ? 0 : rng() % a.size()), block.begin(), block.end());
            b.insert(b.begin() + (b.empty() ? 0 : rng() % b.size()), block.begin(), block.end());
            auto fa = fingerprintSet(winnow(kgramHashes(a, k), w));
            auto fb = fingerprintSet(winnow(kgramHashes(b, k), w));
            if (intersectionSize(fa, fb) == 0) misses++;
        }
        CHECK(misses == 0, "shared 14-token block always detected (1000 random trials)");
    }

    // density: winnowing keeps roughly 2 / (w + 1) of the hashes
    {
        mt19937 rng(3);
        vector<uint64_t> h(100000);
        for (auto& x : h) x = rng();
        double density = (double)winnow(h, 5).size() / h.size();
        CHECK(density > 0.28 && density < 0.39, "keeps about 1/3 of hashes when w = 5");
    }

    // the example files still match perfectly
    {
        Vocab V;
        int k = 10, w = 5;
        auto A = fingerprintSet(winnow(kgramHashes(tokenize(readFile("data/examples/alice.cpp"), V), k), w));
        auto B = fingerprintSet(winnow(kgramHashes(tokenize(readFile("data/examples/bob.cpp"), V), k), w));
        CHECK(!A.empty() && A == B, "alice and bob have identical fingerprints");
    }

    cout << "\n" << passed << " passed, " << failed << " failed\n";
    return failed ? 1 : 0;
}
