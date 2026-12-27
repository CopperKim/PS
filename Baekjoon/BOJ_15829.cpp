#include <iostream>
#include <vector> 
#include <string> 
#include <algorithm> 

using namespace std; 

int main() {
    int n; cin >> n; 
    string S; cin >> S; 

    long long result = 0; 

    for(int i=n-1; i>=0; i--) {
        result = (result * 31 + (S[i] - 'a' + 1)) % 1234567891; 
    }

    cout << result << endl; 

    return 0; 
}