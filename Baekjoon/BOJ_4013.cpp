#include <bits/stdc++.h>

using namespace std;

vector<vector<int>> G, G_r; 
vector<bool> visited, visited_r; 
vector<int> popOrder; 
vector<int> SCC; 
vector<int> money; 
vector<vector<int>> DAG; 

void dfs(int node) {
    if (visited[node]) return; 
    visited[node] = true; 

    for(auto next : G[node]) {
        dfs(next); 
    }
    popOrder.push_back(node); 
} 

void dfs_r(int rep, int node) {
    if (visited_r[node]) return; 
    visited_r[node] = true; 

    SCC[node] = rep; 

    for(auto next : G_r[node]) {
        dfs_r(rep, next); 
    }
}

int main() {
    int N, M; cin >> N >> M; 

    G = vector<vector<int>>(N+1); 
    G_r = vector<vector<int>>(N+1); 
    visited = vector<bool>(N+1, false); 
    visited_r = vector<bool>(N+1, false); 
    SCC = vector<int>(N+1); 

    for(int i=1; i<=M; i++) {
        int a, b; cin >> a >> b; 
        G[a].push_back(b); 
        G_r[b].push_back(a); 
    }

    for(int i=1; i<=N; i++) dfs(i); 

    reverse(popOrder.begin(), popOrder.end()); 

    int cnt = 0; 
    
    for(int i=0; i<N; i++) {
        if (visited_r[popOrder[i]]) continue; 
        dfs_r(++cnt, popOrder[i]); 
    } 
    
    DAG = vector<vector<int>>(cnt+1); 
    money = vector<int>(cnt+1, 0); 

    for(int i=1; i<=N; i++) {
        int input; cin >> input; 
        money[SCC[i]] += input; 
        for(auto next : G[i]) {
            if (SCC[i] == SCC[next]) continue; 
            DAG[SCC[i]].push_back(SCC[next]); 
        }
    }

    int S, P; cin >> S >> P; 
    vector<int> restaurants; 
    for(int i=0; i<P; i++) {
        int input; cin >> input; 
        restaurants.push_back(SCC[input]); 
    }

    vector<int> dp(cnt+1, -1); 

    dp[SCC[S]] = money[SCC[S]]; 

    for(int i=1; i<=cnt; i++) {
        if (dp[i] == -1) continue; 

        for(auto next: DAG[i]) {
            dp[next] = max(dp[next], dp[i] + money[next]); 
        }
    }

    int res = 0; 
    for(auto r : restaurants) res = max(res, dp[r]); 

    cout << res; 
}