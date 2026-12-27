#include <bits/stdc++.h>

using namespace std;

int main() {
    int L; cin >> L; 
    string S; cin >> S; 

    vector<int> LPS(L+1, 0); 

    int i=0; 

    for(int j=1; j<L; j++) {
        while(i > 0 && S[i] != S[j]) {
            i = LPS[i-1]; 
        }

        if (S[i] == S[j]) i ++; 

        LPS[j] = i; 
    }

    cout << L - LPS[L-1] << '\n'; 
}