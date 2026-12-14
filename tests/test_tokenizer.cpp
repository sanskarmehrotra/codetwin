// Unit tests for the tokenizer.
// Build & run from the repo root:
//   g++ -std=c++17 -O2 tests/test_tokenizer.cpp -o test_run && ./test_run
#include "../src/tokenizer.h"

int passed = 0, failed = 0;
#define CHECK(cond, name) do { if (cond) passed++; else { failed++; cout << "FAIL: " << name << "\n"; } } while (0)

Vocab V;
string norm(const string& code) {                 // tokens as one readable string
    string s;
    for (auto& t : tokenize(code, V)) s += V.text[t.type] + " ";
    return s;
}
bool sameTokens(const string& a, const string& b) { return norm(a) == norm(b); }

int main() {
    // renaming, spacing, comments
    CHECK(sameTokens("int sum = a + b;", "int   total=x+y ;"), "renaming + spacing ignored");
    CHECK(sameTokens("x = 1; // set x", "y = 2;"), "comments and numbers ignored");
    CHECK(sameTokens("/* block\n comment */ int a;", "int b;"), "block comments ignored");
    CHECK(norm("int total = 5;") == "int ID = NUM ; ", "basic normalization");

    // literals
    CHECK(norm("cout << \"hi \\\" there\";") == "cout << STR ; ", "string with escaped quote");
    CHECK(norm("char c = 'a';") == "char ID = STR ; ", "char literal");
    CHECK(norm("x = 1e9 + 0x1F + 3.14 + 1'000 + 10LL;") == "ID = NUM + NUM + NUM + NUM + NUM ; ", "number formats");
    CHECK(norm("x = 1e+9;") == "ID = NUM ; ", "exponent with sign");

    // preprocessor lines skipped
    CHECK(norm("#include <bits/stdc++.h>\n#define ll long long\nint a;") == "int ID ; ", "#include and #define skipped");
    CHECK(norm("#define F(x) \\\n  (x*x)\nint a;") == "int ID ; ", "multi-line #define skipped");

    // operators: longest match
    CHECK(norm("a >>= b;") == "ID >>= ID ; ", ">>= is one token");
    CHECK(norm("a<<b>>c") == "ID << ID >> ID ", "<< and >>");
    CHECK(norm("i++; --j;") == "ID ++ ; -- ID ; ", "++ and --");

    // kept library names
    CHECK(norm("vector<int> v; sort(v.begin(), v.end());")
          == "vector < int > ID ; sort ( ID . begin ( ) , ID . end ( ) ) ; ", "library names kept");

    // line numbers
    {
        auto t = tokenize("int a;\n\n  a = 5;", V);
        CHECK(t.size() == 7 && t[0].line == 1 && t[3].line == 3, "line numbers tracked");
        auto u = tokenize("/* a\n b */ x;", V);
        CHECK(!u.empty() && u[0].line == 2, "line count through block comment");
    }

    // the example files
    {
        string A = readFile("data/examples/alice.cpp");
        string B = readFile("data/examples/bob.cpp");
        string C = readFile("data/examples/charlie.cpp");
        CHECK(sameTokens(A, B), "alice and bob have identical tokens");
        CHECK(!sameTokens(A, C), "alice and charlie differ");
    }

    cout << "\n" << passed << " passed, " << failed << " failed\n";
    return failed ? 1 : 0;
}
