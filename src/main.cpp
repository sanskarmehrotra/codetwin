#include "hashing.h"
namespace fs = std::filesystem;

// Day 2: compare every pair of files with k-gram hashes.
// Usage:
//   ./codetwin data/examples                 compare all .cpp files in a folder
//   ./codetwin a.cpp b.cpp c.cpp             compare specific files
// Options:
//   --k 10        tokens per k-gram (default 10)
//   --top 15      how many most-similar pairs to show (default 15)
//   --tokens      also print each file's tokens (Day 1 view)

struct File {
    string name;
    vector<Token> tokens;
    vector<uint64_t> grams;   // distinct k-gram hashes
};

int main(int argc, char* argv[]) {
    int k = 10, top = 15;
    bool showTokens = false;
    vector<string> paths;
    for (int i = 1; i < argc; i++) {
        string a = argv[i];
        if (a == "--k" && i + 1 < argc) k = stoi(argv[++i]);
        else if (a == "--top" && i + 1 < argc) top = stoi(argv[++i]);
        else if (a == "--tokens") showTokens = true;
        else paths.push_back(a);
    }
    if (paths.empty()) {
        cout << "Usage: ./codetwin <folder or files...> [--k 10] [--top 15] [--tokens]\n";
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
    for (auto& path : files) {
        try {
            File f;
            f.name = fs::path(path).filename().string();
            f.tokens = tokenize(readFile(path), vocab);
            f.grams = toSet(kgramHashes(f.tokens, k));
            F.push_back(f);
        } catch (exception& e) {
            cerr << "Error: " << e.what() << "\n";
            return 1;
        }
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
        for (int b = a + 1; b < (int)F.size(); b++)
            pairs.push_back({a, b, jaccard(F[a].grams, F[b].grams), containment(F[a].grams, F[b].grams)});

    sort(pairs.begin(), pairs.end(), [](const Pair& x, const Pair& y) { return x.con > y.con; });

    cout << F.size() << " files, k = " << k << ", " << pairs.size() << " pairs\n\n";
    printf("%-22s %-22s %10s %12s\n", "File A", "File B", "Jaccard", "Containment");
    for (int i = 0; i < (int)pairs.size() && i < top; i++) {
        auto& p = pairs[i];
        printf("%-22s %-22s %9.0f%% %11.0f%%\n", F[p.a].name.c_str(), F[p.b].name.c_str(),
               100 * p.jac, 100 * p.con);
    }
}
