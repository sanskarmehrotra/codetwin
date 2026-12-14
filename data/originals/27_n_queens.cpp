#include <bits/stdc++.h>
using namespace std;

int N, solutions = 0;
vector<bool> colUsed, diag1, diag2;

void place(int row) {
    if (row == N) { solutions++; return; }
    for (int c = 0; c < N; c++) {
        if (colUsed[c] || diag1[row + c] || diag2[row - c + N - 1]) continue;
        colUsed[c] = diag1[row + c] = diag2[row - c + N - 1] = true;
        place(row + 1);
        colUsed[c] = diag1[row + c] = diag2[row - c + N - 1] = false;
    }
}

int main() {
    cin >> N;
    colUsed.assign(N, false);
    diag1.assign(2 * N, false);
    diag2.assign(2 * N, false);
    place(0);
    cout << solutions << endl;
}
