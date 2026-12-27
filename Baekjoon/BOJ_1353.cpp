#include <bits/stdc++.h>

using namespace std;

int main() {
    long long S, P; cin >> S >> P; 
    if (S == P) {
        cout << 1 ; 
        return 0; 
    }

    for(long long n = 2; n<=30; n++) {
        if (pow(S, n) >= pow(n, n) * P) {
            cout << n; 
            return 0; 
        }
    }
    
    cout << -1; 
    return 0; 
}