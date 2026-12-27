#include <bits/stdc++.h> 

#define MAX 1000000007 

using namespace std; 

long long twoPowers[300005]; 
void fillTwoPowers(int N) {
    twoPowers[0] = 1; 
    for(int i=1; i <= N; i++) {
        twoPowers[i] = twoPowers[i-1] * 2 % MAX;  
    }
}

int main() {
    ios::sync_with_stdio(false); 
    cin.tie(nullptr); 

    int N; cin >> N; 
    long long input; 
    vector<long long> inputs; 
    for(int i=0; i<N; i++) {
        cin >> input; inputs.push_back(input); 
    }

    fillTwoPowers(N); 
    sort(inputs.begin(), inputs.end());
    
    long long result = 0; 

    for(int i=0; i<N; i++) {
        result += (twoPowers[i] - twoPowers[N-i-1]) * inputs[i] % MAX; 
        result %= MAX; 
    }

    cout << (result + MAX) % MAX; 
}