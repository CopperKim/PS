#include <bits/stdc++.h>

using namespace std;

int N, M; 
vector<vector<int>> G, G_r; 
vector<bool> visited, visited_r; 
vector<int> popOrder, SCC; 

int neg(int node) {
    if (node <= N) return node+N; 
    else return node-N; 
}

void dfs(int node) {
    if (visited[node]) return; 
    visited[node] = true; 

    for(auto next: G[node]) {
        dfs(next); 
    }

    popOrder.push_back(node); 
    return; 
}

void dfs_r(int rep, int node) {
    if (visited_r[node]) return; 
    visited_r[node] = true; 
    SCC[node] = rep; 

    for(auto next: G_r[node]) {
        dfs_r(rep, next); 
    }

    return; 
}

int main() {
    cin >> N >> M; 

    G = vector<vector<int>>(2*N + 1); 
    G_r = vector<vector<int>>(2*N + 1);  
    visited = vector<bool>(2*N+1, false); 
    visited_r = vector<bool>(2*N+1, false); 
    SCC = vector<int>(2*N+1, 0); 

    for(int i=0; i<M; i++) {
        int a, c, e; char b, d, f; cin >> a >> b >> c >> d >> e >> f; 
        // a, c, e 의 색이 각각 b, d, f \in \{R, B\} (R 이 true, B 가 false 라 하자) -> 이들 중 적어도 2개가 맞아야 한다. 
        if (b == 'B') a = neg(a); 
        if (d == 'B') c = neg(c); 
        if (f == 'B') e = neg(e); 

        G[neg(a)].push_back(c); G_r[c].push_back(neg(a)); 
        G[neg(c)].push_back(a); G_r[a].push_back(neg(c)); 
        G[neg(c)].push_back(e); G_r[e].push_back(neg(c)); 
        G[neg(e)].push_back(c); G_r[c].push_back(neg(e)); 
        G[neg(e)].push_back(a); G_r[a].push_back(neg(e)); 
        G[neg(a)].push_back(e); G_r[e].push_back(neg(a)); 
    }

    for(int i=1; i<=2*N; i++) dfs(i);  

    reverse(popOrder.begin(), popOrder.end()); 

    int cnt = 0; 

    for(int i=0; i<2*N; i++) {
        if (!visited_r[popOrder[i]]) {
            dfs_r(++cnt, popOrder[i]); 
        }
    }

    string ans; 

    for(int i=1; i<=N; i++) {
        if (SCC[i] == SCC[neg(i)]) {
            cout << "-1"; 
            return 0; 
        }

        ans += (SCC[i] > SCC[neg(i)]) ? 'R' : 'B' ; 
    }

    cout << ans; 

    return 0; 
}