#include <bits/stdc++.h>
using namespace std;

/* Dave's "own" solution: same code as bob, new names and comments */
int main()
{
    int howMany;
    cin >> howMany;            // number of values

    long long answer = 0;      // running total

    for (int k = 0; k < howMany; k++) { int item; cin >> item; answer += item; }

    cout << answer;
}
