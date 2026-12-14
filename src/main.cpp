#include "winnow.h"
namespace fs = std::filesystem;

// Day 3: compare files using winnowed fingerprints.
// Usage:
//   ./codetwin data/examples                 compare all .cpp files in a folder
//   ./codetwin a.cpp b.cpp c.cpp             compare specific files
// Options:
//   --k 10        tokens per k-gram (default 10)
//   --w 5         winnowing window size (default 5)
//   --top 15      how many most-similar pairs to show (default 15)
//   --all         use ALL k-gram hashes instead of fingerprints (Day 2 mode, for comparison)
//   --tokens      also print each file's tokens
//   --trace       show every step for every file (tokens -> hashes -> fingerprints -> matches)

struct File {
    string name;
    vector<Token> tokens;
    vector<uint64_t> grams;        // distinct k-gram hashes (Day 2)
    vector<Fingerprint> fp;        // winnowed fingerprints (Day 3)
    vector<uint64_t> fpSet;        // distinct fingerprint hashes
};

int main(int argc, char* argv[]) {
    int k = 10, w = 5, top = 15;
    bool showTokens = false, useAll = false, trace = false;
    vector<string> paths;
    for (int i = 1; i < argc; i++) {
        string a = argv[i];
        if (a == "--k" && i + 1 < argc) k = stoi(argv[++i]);
        else if (a == "--w" && i + 1 < argc) w = stoi(argv[++i]);
        else if (a == "--top" && i + 1 < argc) top = stoi(argv[++i]);
        else if (a == "--all") useAll = true;
        else if (a == "--tokens") showTokens = true;
        else if (a == "--trace") trace = true;
        else paths.push_back(a);
    }
    if (paths.empty()) {
        cout << "Usage: ./codetwin <folder or files...> [--k 10] [--w 5] [--top 15] [--all] [--tokens] [--trace]\n";
        return 0;
    }

    // Collect .cpp files (folders are scanned, sorted by name)
    vector<string> files;
    for (auto& p : paths) {
        if (fs::is_directory(p)) {
            vector<string> inDir;
            for (auto& e : fs::directory_iterator(p))
                if (e.path().extension() == ".cpp") inDir.push_back(e.path().string());
            sort(inDir.begin(), inDir.end());
            files.insert(files.end(), inDir.begin(), inDir.end());
        } else files.push_back(p);
    }

    Vocab vocab;
    vector<File> F;
    long long totalGrams = 0, totalFp = 0;
    for (auto& path : files) {
        try {
            File f;
            f.name = fs::path(path).filename().string();
            f.tokens = tokenize(readFile(path), vocab);
            auto hashes = kgramHashes(f.tokens, k);
            f.grams = toSet(hashes);
            f.fp = winnow(hashes, w);
            f.fpSet = fingerprintSet(f.fp);
            totalGrams += hashes.size();
            totalFp += f.fp.size();
            F.push_back(f);
        } catch (exception& e) {
            cerr << "Error: " << e.what() << "\n";
            return 1;
        }
    }

    // --trace: walk through the cycle for every file, then every pair
    if (trace) {
        auto shortH = [](uint64_t h) { return to_string(h % 100000); };   // last 5 digits, easier to read
        for (auto& f : F) {
            cout << "==================== " << f.name << " ====================\n";
            cout << "STEP 1  Tokenize      -> " << f.tokens.size() << " tokens. First 12:\n        ";
            for (int i = 0; i < (int)f.tokens.size() && i < 12; i++) cout << vocab.text[f.tokens[i].type] << ' ';
            auto hashes = kgramHashes(f.tokens, k);
            cout << "\nSTEP 2  Rolling hash  -> " << hashes.size() << " hashes (one per " << k << "-token window). First 6:\n        ";
            for (int i = 0; i < (int)hashes.size() && i < 6; i++) cout << "..." << shortH(hashes[i]) << ' ';
            cout << "\nSTEP 3  Winnow        -> keep the smallest in each window of " << w << "\n";
            cout << "STEP 4  Fingerprints  -> " << f.fp.size() << " kept out of " << hashes.size()
                 << " (" << (hashes.empty() ? 0 : 100 * f.fp.size() / hashes.size()) << "%). First 6 (hash @ line):\n        ";
            for (int i = 0; i < (int)f.fp.size() && i < 6; i++)
                cout << "..." << shortH(f.fp[i].hash) << " @ line " << f.tokens[f.fp[i].pos].line << "   ";
            cout << "\n\n";
        }
        cout << "==================== COMPARE EVERY PAIR ====================\n";
        for (int a = 0; a < (int)F.size(); a++)
            for (int b = a + 1; b < (int)F.size(); b++) {
                size_t common = intersectionSize(F[a].fpSet, F[b].fpSet);
                cout << F[a].name << " vs " << F[b].name << ": " << common << " shared fingerprints out of "
                     << min(F[a].fpSet.size(), F[b].fpSet.size()) << " -> "
                     << (int)(100 * containment(F[a].fpSet, F[b].fpSet)) << "% similar\n";
                int shown = 0;
                for (auto& fa : F[a].fp) {                 // show a few matches with their line numbers
                    if (shown == 3) break;
                    for (auto& fb : F[b].fp)
                        if (fa.hash == fb.hash) {
                            cout << "        match ..." << shortH(fa.hash) << ":  line " << F[a].tokens[fa.pos].line
                                 << " in " << F[a].name << "  =  line " << F[b].tokens[fb.pos].line << " in " << F[b].name << "\n";
                            shown++;
                            break;
                        }
                }
            }
        cout << "\n";
    }

    if (showTokens)
        for (auto& f : F) {
            cout << "== " << f.name << " (" << f.tokens.size() << " tokens)\n";
            for (auto& t : f.tokens) cout << vocab.text[t.type] << ' ';
            cout << "\n\n";
        }

    // Score every pair
    struct Pair { int a, b; double jac, con; };
    vector<Pair> pairs;
    for (int a = 0; a < (int)F.size(); a++)
        for (int b = a + 1; b < (int)F.size(); b++) {
            auto& A = useAll ? F[a].grams : F[a].fpSet;
            auto& B = useAll ? F[b].grams : F[b].fpSet;
            pairs.push_back({a, b, jaccard(A, B), containment(A, B)});
        }
    sort(pairs.begin(), pairs.end(), [](const Pair& x, const Pair& y) { return x.con > y.con; });

    cout << F.size() << " files, k = " << k << ", w = " << w
         << "  (any shared block of " << w + k - 1 << "+ tokens is always detected)\n";
    cout << "Mode: " << (useAll ? "all k-gram hashes" : "winnowed fingerprints")
         << ".  Kept " << totalFp << " fingerprints out of " << totalGrams << " hashes ("
         << (totalGrams ? 100 * totalFp / totalGrams : 0) << "%)\n\n";

    printf("%-22s %-22s %10s %12s\n", "File A", "File B", "Jaccard", "Containment");
    for (int i = 0; i < (int)pairs.size() && i < top; i++) {
        auto& p = pairs[i];
        printf("%-22s %-22s %9.0f%% %11.0f%%\n", F[p.a].name.c_str(), F[p.b].name.c_str(),
               100 * p.jac, 100 * p.con);
    }
}
