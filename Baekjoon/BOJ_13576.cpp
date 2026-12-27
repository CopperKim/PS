#include <bits/stdc++.h>

using namespace std;

int main() {
    ios::sync_with_stdio(false); 
    cin.tie(nullptr); 
    
    string S; cin >> S; 
    vector<int> LPS(S.length()+1, 0); 
    // LPS[i] -> [0, i] 까지 substring 에서 [0, l] 가 prefix 이며 동시에 suffix 인 
    // 최대 substring 의 길이 l (즉 index + 1).  

    int i=0; 
    
    for(int j = 1; j<S.length(); j++) {
        while (i > 0 && S[i] != S[j]) {
            i = LPS[i-1]; 
        }

        if (S[i] == S[j]) {
            i++; 
        } 

        LPS[j] = i; 
    }

    vector<int> result, cnt(S.length()+1, 1); 
    
    for(int len = S.length(); len > 0; len--) {
        int shorter = LPS[len-1]; 
        if (shorter > 0) {
            cnt[shorter] += cnt[len]; 
        }
    }

    for(int len = S.length(); len > 0; len = LPS[len-1]) {
        result.push_back(len); 
    }
    
    cout << result.size() << '\n'; 

    reverse(result.begin(), result.end()); 

    for(int len : result) {
        cout << len << ' ' << cnt[len] << '\n'; 
    }
}