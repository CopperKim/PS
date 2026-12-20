#include <bits/stdc++.h> 

using namespace std; 

vector<int> tree[250001];
int parent[250001];

void dfs(int cur, int prev) {

    parent[cur] = prev;

    for (int next : tree[cur]) {
        if (next == prev) continue;
        dfs(next, cur);
    }
}

int disjoint[250001]; 

int find(int idx) {
    if (disjoint[idx] == idx) return idx; 
    return (disjoint[idx] = find(disjoint[idx])); 
}

void merge(int idx1, int idx2) {
    idx1 = find(idx1); 
    idx2 = find(idx2); 
    disjoint[idx1] = idx2; 
    return; 
}

int main() {

    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int input; 

    int N; cin >> N; 

    for(int i=0; i<N-1; i++) {
        int a, b; cin >> a >> b; 
        tree[a].push_back(b); 
        tree[b].push_back(a); 
    }

    dfs(1, 0); 

    int Q; cin >> Q; 
    
    vector<bool> exists(N+1, false); 
    vector<int> ds(N+1, 0); 

    for(int i=0; i<Q; i++) {

        int K; cin >> K; 
        vector<int> S; 

        for(int j=0; j<K; j++) {
            cin >> input; 
            S.push_back(input); 
            disjoint[input] = input; 
            exists[input] = true; 
        }

        for(int node: S) {
            if (exists[node] && exists[parent[node]]) merge(node, parent[node]); 
        }
        for(int node: S) ds[find(node)]++; 

        long long result = 0;
        for(int node: S) {
            result += (long long)(ds[node]) * (ds[node]-1) / 2; 
        }

        cout << result << "\n"; 

        for(int node: S) {
            exists[node] = false; 
            ds[node] = 0; 
        }
    }
}