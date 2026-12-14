#include "report.h"
namespace fs = std::filesystem;

// CodeTwin: structural code plagiarism detector.
// Usage:
//   ./codetwin <folder or files...> [options]
// Options:
//   --template FILE   ignore code that appears in this file (default: data/template.cpp if it exists)
//   --no-template     don't use a template file
//   --maxdf 0.2       ignore fingerprints found in more than this fraction of files (boilerplate)
//   --threshold 40    only list pairs at or above this similarity % (default 40)
//   --top 15          show at most this many pairs (default 15)
//   --k 10 --w 5      k-gram size and winnowing window
//   --trace           show every step for every file

struct File {
    string name;
    vector<Token> tokens;
    vector<Fingerprint> fp;
    vector<uint64_t> fpSet;
};

int main(int argc, char* argv[]) {
    int k = 10, w = 5, top = 15;
    double maxDf = 0.2, threshold = 40;
    string templatePath = "data/template.cpp";
    bool useTemplate = true, trace = false;
    vector<string> paths;
    for (int i = 1; i < argc; i++) {
        string a = argv[i];
        if (a == "--k" && i + 1 < argc) k = stoi(argv[++i]);
        else if (a == "--w" && i + 1 < argc) w = stoi(argv[++i]);
        else if (a == "--top" && i + 1 < argc) top = stoi(argv[++i]);
        else if (a == "--maxdf" && i + 1 < argc) maxDf = stod(argv[++i]);
        else if (a == "--threshold" && i + 1 < argc) threshold = stod(argv[++i]);
        else if (a == "--template" && i + 1 < argc) templatePath = argv[++i];
        else if (a == "--no-template") useTemplate = false;
        else if (a == "--trace") trace = true;
        else paths.push_back(a);
    }
    if (paths.empty()) {
        cout << "Usage: ./codetwin <folder or files...> [--template FILE] [--no-template] [--maxdf 0.2]\n"
                "                  [--threshold 40] [--top 15] [--k 10] [--w 5] [--trace]\n";
        return 0;
    }

    // 1. collect .cpp files (folders are scanned, sorted by name)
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

    // 2. tokenize -> rolling hash -> winnow, for every file
    Vocab vocab;
    vector<File> F;
    for (auto& path : files) {
        try {
            File f;
            f.name = fs::path(path).filename().string();
            f.tokens = tokenize(readFile(path), vocab);
            f.fp = winnow(kgramHashes(f.tokens, k), w);
            f.fpSet = fingerprintSet(f.fp);
            F.push_back(f);
        } catch (exception& e) {
            cerr << "Error: " << e.what() << "\n";
            return 1;
        }
    }

    // 3. template hashes (ALL k-grams of the template, so nothing from it can match)
    vector<uint64_t> templateHashes;
    bool templateLoaded = false;
    if (useTemplate && fs::exists(templatePath)) {
        templateHashes = kgramHashes(tokenize(readFile(templatePath), vocab), k);
        templateLoaded = true;
    }

    // 4. build corpus (boilerplate removed) + inverted index
    vector<vector<uint64_t>> rawSets;
    for (auto& f : F) rawSets.push_back(f.fpSet);
    Corpus corpus = buildCorpus(rawSets, templateHashes, maxDf);
    auto shared = sharedCounts(corpus);

    // 5. score: shared / smaller file's (filtered) fingerprint count
    struct Pair { int a, b, common; double score; };
    vector<Pair> pairs;
    for (auto& [ab, common] : shared) {
        auto [a, b] = ab;
        size_t smaller = min(corpus.fpSets[a].size(), corpus.fpSets[b].size());
        if (smaller == 0) continue;
        pairs.push_back({a, b, common, 100.0 * common / smaller});
    }
    sort(pairs.begin(), pairs.end(), [](const Pair& x, const Pair& y) { return x.score > y.score; });

    if (trace) {
        for (int i = 0; i < (int)F.size(); i++)
            cout << F[i].name << ": " << F[i].tokens.size() << " tokens, " << F[i].fpSet.size()
                 << " fingerprints, " << corpus.fpSets[i].size() << " left after removing boilerplate\n";
        cout << "\n";
    }

    // 6. report
    long long allPairs = (long long)F.size() * (F.size() - 1) / 2;
    cout << F.size() << " files  |  " << allPairs << " possible pairs, " << shared.size()
         << " share at least one fingerprint (only these were compared)\n";
    cout << "Template: " << (templateLoaded ? templatePath : string("none"))
         << "  |  ignored " << corpus.ignoredByTemplate << " template + "
         << corpus.ignoredByFrequency << " common (in >" << (int)(maxDf * 100) << "% of files) fingerprints\n\n";

    int shown = 0;
    for (auto& p : pairs) {
        if (p.score < threshold || shown == top) break;
        shown++;
        printf("%3.0f%%  %s  <->  %s   (%d shared fingerprints)\n", p.score,
               F[p.a].name.c_str(), F[p.b].name.c_str(), p.common);
        auto blocks = matchingBlocks(F[p.a].tokens, F[p.a].fp, F[p.b].tokens, F[p.b].fp, corpus.ignored, k);
        for (int i = 0; i < (int)blocks.size() && i < 3; i++)
            printf("        lines %d-%d  <->  lines %d-%d\n", blocks[i].aStart, blocks[i].aEnd,
                   blocks[i].bStart, blocks[i].bEnd);
    }
    if (shown == 0) cout << "No pairs at or above " << threshold << "% similarity.\n";

    // a short look below the threshold, so you can see the scores aren't hidden
    int below = 0;
    for (auto& p : pairs)
        if (p.score < threshold && below < 3) {
            if (below == 0) cout << "\nHighest pairs below the threshold:\n";
            printf("%3.0f%%  %s  <->  %s\n", p.score, F[p.a].name.c_str(), F[p.b].name.c_str());
            below++;
        }
}
