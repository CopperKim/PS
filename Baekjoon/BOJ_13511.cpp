#include <bits/stdc++.h>

using namespace std;

vector<vector<pair<int, long long>>> tree;
vector<pair<int, long long>> parent; 
vector<int> depth; 

pair<int, long long> LCA[100005][20]; 

void dfs(int node, int pnode) {
    for(auto [next, weight] : tree[node]) {
        if (next == pnode) continue; 
        
        parent[next] = {node, weight}; 
        depth[next] = depth[node] + 1; 

        dfs(next, node); 
    }
}

// node 의 위로 depth 만큼의 weight 를 리턴한다. 
// depth = 10010(2) -> LCA 로 2^1 과 2^4 만큼 올리면 된다. 
// 일단 depth 는 0이 아니라고 가정한다. 
pair<int, long long> NodeAndWeightForDepth(int node, int depth) {
    long long result = 0; 
    int d = 0; // 2진법 표현 상 현재 계산하는 자리가 d 번째 자리

    while(depth) {
        if (depth & 1) {
            result += LCA[node][d].second; 
            node = LCA[node][d].first; 
        }
        
        d ++; 
        depth >>= 1; 
    }

    return {node, result}; 
}

// u 와 v 의 depth 가 같은 상황에서 사용. 
pair<int, long long> LCAandWeightSum(int u, int v) {
    if (u == v) return {u, 0}; 

    long long result = 0; 

    int d = 0; 

    for(int i=19; i>=0; i--) {
        if (LCA[u][i].first != LCA[v][i].first) {
            result += LCA[u][i].second + LCA[v][i].second; 
            u = LCA[u][i].first; 
            v = LCA[v][i].first; 
        }
    }

    return {LCA[u][0].first, result + LCA[u][0].second + LCA[v][0].second}; 
}



long long W(int u, int v) {
    if (depth[u] < depth[v]) swap(u, v); 
    // u > v

    int diff = depth[u] - depth[v]; 
    auto [uu, w] = NodeAndWeightForDepth(u, diff); 
    auto res = LCAandWeightSum(uu, v).second; 

    return w + res; 
}

int kth(int u, int v, int k) {
    int a = u, b = v; 
    if (depth[a] < depth[b]) swap(a, b); 
    a = NodeAndWeightForDepth(a, depth[a] - depth[b]).first; 
    int lca = LCAandWeightSum(a, b).first; 

    int d1 = depth[u] - depth[lca], d2 = depth[v] - depth[lca]; 

    k--; 

    if (k == d1) return lca; 
    else if (k < d1) {
        return NodeAndWeightForDepth(u, k).first; 
    } else {
        return NodeAndWeightForDepth(v, d1 + d2 - k).first; 
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int N; cin >> N; 

    tree = vector<vector<pair<int, long long>>>(N+1, vector<pair<int, long long>>()); 
    parent = vector<pair<int, long long>>(N+1, {0, 0}); 
    depth = vector<int>(N+1, 0); 

    for(int i=0; i<N-1; i++) {
        int a, b, w; cin >> a >> b >> w; 
        tree[a].push_back({b, w}); 
        tree[b].push_back({a, w}); 
    }

    parent[1] = {1, 0}; 
    depth[1] = 0; 
    dfs(1, 0); 

    // for(int i=1; i<=N; i++) cout << "{" << parent[i].first << ", " << parent[i].second << "}, "; 
    // cout << '\n'; 

    int tp = 1; 

    for(int i=1; i <= N; i++) {
        LCA[i][0] = parent[i]; 
    }

    for(int i=1; tp <= N; i++) {
        tp *= 2; 
        for(int j=1; j<=N; j++) {
            auto [n1, w1] = LCA[j][i-1]; 
            auto [n2, w2] = LCA[LCA[j][i-1].first][i-1]; 
            LCA[j][i] = {n2, w1 + w2}; 
        }
    }

    // for(int i=0; i<10; i++) {
    //     for(int j=1; j<=N; j++) {
    //         cout << '{' << LCA[j][i].first << ", " << LCA[j][i].second << "}, "; 
    //     }
    //     cout << '\n'; 
    // }

    int M; cin >> M;

    for(int i=0; i<M; i++) {
        int a; cin >> a; 

        if (a == 1) {
            int b, c; cin >> b >> c; 
            cout << W(b, c) << '\n'; 
        } else {
            int b, c, d; cin >> b >> c >> d; 
            cout << kth(b, c, d) << '\n'; 
        }
    }
}