#include <bits/stdc++.h>
using namespace std;

bool balanced(const string &s) {
    stack<char> st;
    for (char ch : s) {
        if (ch == '(' || ch == '[' || ch == '{') st.push(ch);
        else {
            if (st.empty()) return false;
            char open = st.top(); st.pop();
            if ((ch == ')' && open != '(') || (ch == ']' && open != '[') || (ch == '}' && open != '{'))
                return false;
        }
    }
    return st.empty();
}

int main() {
    int t; cin >> t;
    while (t--) {
        string s; cin >> s;
        cout << (balanced(s) ? "YES" : "NO") << "\n";
    }
}
