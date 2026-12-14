#include <iostream>
using namespace std;

long long gcd_(long long a, long long b) {
    while (b) { long long t = a % b; a = b; b = t; }
    return a;
}

int main() {
    int tests;
    cin >> tests;
    while (tests--) {
        long long a, b;
        cin >> a >> b;
        long long g = gcd_(a, b);
        cout << g << " " << a / g * b << "\n";
    }
    return 0;
}
