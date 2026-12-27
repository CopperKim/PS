#include <bits/stdc++.h>

using namespace std;

int find(vector<int> &disjoint, int node) {
    if (disjoint[node] == node) return node; 

    return disjoint[node] = find(disjoint, disjoint[node]);  
}

void merge(vector<int> &disjoint, int node1, int node2) {
    node1 = find(disjoint, node1); 
    node2 = find(disjoint, node2); 

    disjoint[node1] = node2; 
}

int main() {
    ios::sync_with_stdio(false); 
    cin.tie(nullptr); 

    int N, Q; cin >> N >> Q; 
    int input; 
    vector<int> disjoint(N+1); 
    vector<int> ref(N+1); 
    ref[1] = 1; 
    for(int i=2; i<=N; i++) {
        cin >> input; 
        ref[i] = input; 
    }

    for(int i=1; i<=N; i++) disjoint[i] = i; 

    vector<pair<int, pair<int, int>>> query; 

    for(int i=0; i<Q + N - 1; i++) {
        int type; cin >> type; 
        if (type == 0) {
            cin >> input; 
            query.push_back({input, {0, 0}}); 
        } else {
            int a, b; cin >> a >> b; 
            query.push_back({0, {a, b}}); 
        }
    }

    reverse(query.begin(), query.end()); 

    vector<bool> ans; 

    for(auto iter : query) {
        if (iter.first != 0) {
            merge(disjoint, iter.first, ref[iter.first]); 
        } else {
            ans.push_back((find(disjoint, iter.second.first) == find(disjoint, iter.second.second))); 
        }
    }

    reverse(ans.begin(), ans.end()); 

    for(bool b : ans) {
        if (b) cout << "YES\n"; 
        else cout << "NO\n"; 
    }
}