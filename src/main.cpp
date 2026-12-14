#include "tokenizer.h"

// Day 1: print the tokens of each file, and say whether files have identical token sequences.
// Usage: ./codetwin file1.cpp [file2.cpp ...]
int main(int argc, char* argv[]) {
    if (argc < 2) {
        cout << "Usage: ./codetwin file1.cpp [file2.cpp ...]\n";
        return 0;
    }

    Vocab vocab;
    vector<vector<Token>> all;
    for (int f = 1; f < argc; f++) {
        try {
            all.push_back(tokenize(readFile(argv[f]), vocab));
        } catch (exception& e) {
            cerr << "Error: " << e.what() << "\n";
            return 1;
        }
    }

    for (int f = 0; f < (int)all.size(); f++) {
        cout << "== " << argv[f + 1] << "  (" << all[f].size() << " tokens)\n";
        int lastLine = -1;
        for (auto& t : all[f]) {
            if (t.line != lastLine) {           // one output line per source line
                if (lastLine != -1) cout << "\n";
                cout << setw(4) << t.line << " | ";
                lastLine = t.line;
            }
            cout << vocab.text[t.type] << " ";
        }
        cout << "\n\n";
    }

    // Compare every pair of files: identical token sequences?
    for (int a = 0; a < (int)all.size(); a++)
        for (int b = a + 1; b < (int)all.size(); b++) {
            bool same = all[a].size() == all[b].size();
            for (int k = 0; same && k < (int)all[a].size(); k++)
                same = all[a][k].type == all[b][k].type;
            cout << argv[a + 1] << "  vs  " << argv[b + 1] << ":  "
                 << (same ? "IDENTICAL token sequence" : "different") << "\n";
        }
}
