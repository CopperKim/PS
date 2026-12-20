#include <bits/stdc++.h>

using namespace std;

int main() {

    int N, K, D; cin >> N >> K >> D; 
    vector<pair<int, array<bool, 31>>> algs(N); 

    int input; 

    for(int i=0; i<N; i++) {
        int M, d; cin >> M >> d; 
        array<bool, 31> alg = {}; 
        for(int j=0; j<M; j++) {
            cin >> input; 
            alg[input] = true; 
        }
        algs[i] = {d, alg}; 
    }

    sort(algs.begin(), algs.end(), [](const pair<int, array<bool, 31>> &a, const pair<int, array<bool, 31>> &b) {
        return a.first < b.first; 
    }); 

    int i = 0, j = -1; 
    int maxEff = 0; 
    int group[31] = {}; 
    while(1) {
        if (i == N) break; 

        if (j == -1 || j + 1 < N && (algs[j+1].first - algs[i].first <= D)) {
            j ++; 
            for(int k = 1; k <= K; k++) {
                if (algs[j].second[k]) group[k] ++; 
            }
        } else {
            for(int k = 1; k <= K; k++) {
                if (algs[i].second[k]) group[k] --; 
            }
            i ++; 
        }

        int someKnow = 0, allKnow = 0; 
        for(int k = 1; k<=K; k++) {
            if (group[k] != 0) someKnow ++; 
            if (group[k] == j-i+1) allKnow ++; 
        }
        maxEff = max(maxEff, (j - i + 1) * (someKnow - allKnow)); 
    }

    cout << maxEff; 
}