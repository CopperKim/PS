#include <bits/stdc++.h>

using namespace std; 

class Trie {
public: 
    bool isEnd = false; 
    map<string, Trie> child; 

    void insert(const vector<string> &s, int idx) {
        if (idx == s.size()) {
            isEnd = true; 
            return; 
        }

        child[s[idx]].insert(s, idx+1); 
    }

    void traverse(int depth) {
        for(auto& [key, value] : child) {
            for(int i=0; i<depth; i++) cout << "--"; 
            cout << key << '\n'; 
            if (!isEnd) value.traverse(depth+1); 
        }
    }
}; 

int main() {
    int N; cin >> N; 
    string input; 
    Trie t; 

    for(int i=0; i<N; i++) {
        int K; cin >> K; 
        vector<string> S; 
        for(int j=0; j<K; j++) {
            cin >> input; 
            S.push_back(input); 
        }
        t.insert(S, 0); 
    }

    t.traverse(0); 
}