#include <bits/stdc++.h> 

using namespace std;

int binom[53][53]; 

void initBinom() {
    binom[0][0] = 1;
    binom[1][0] = 1; 
    binom[1][1] = 1; 

    for(int i=2; i<=52; i++) {
        binom[i][0] = 1; 
        binom[i][i] = 1; 
        for(int j=1; j<i; j++) {
            binom[i][j] = (binom[i-1][j-1] + binom[i-1][j]) % 10007; 

            // cout << binom[i][j] << ' '; 
        }
        // cout << '\n'; 
    }
}

int main() {
    int N; cin >> N; 
    
    initBinom(); 

    int result = 0; 

    for(int i=1; 4*i <= N; i++) {
        int temp = (binom[13][i] * binom[52 - 4 * i][N - 4 * i]) % 10007; 
        if (i % 2) result += temp; 
        else result -= temp; 
        result %= 10007; 
    }

    cout << (result + 10007) % 10007; 
    return 0; 
}