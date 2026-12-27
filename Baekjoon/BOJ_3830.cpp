#include <bits/stdc++.h>

using namespace std;

pair<long long, long long> disjoint[100005]; 
// {상위 node, (상위 node 의 무게 - 자기 무게)} 를 저장. 
// initial value : {자기자신, 0}

pair<long long, long long> find(long long node) {
    if (node == disjoint[node].first) {
        return disjoint[node]; 
    }

    pair<long long, long long> r = find(disjoint[node].first); 
    return disjoint[node] = {r.first, r.second + disjoint[node].second}; 
}

void merge(long long node1, long long node2, long long w) {
    pair<long long, long long> p1 = find(node1), p2 = find(node2); 
    // 두 p 의 second 멤버가 둘다 0이어야 함. 현재 얘네가 root 이므로 

    // p2 가 p1 보다 w 만큼 무겁다 -> p1 을 바꾸자. 그러면 p1 에 저장될 값은 {p2.first, w}. 
    if (p1.first != p2.first) disjoint[p1.first] = {p2.first, w + p2.second - p1.second}; 
}

void func(long long N, long long M) {
    for(long long i=1; i<=N; i++) {
        disjoint[i] = {i, 0}; 
    }

    for(long long i=1; i<=M; i++) {
        char c; cin >> c; 

        if (c == '!') {
            long long a, b, w; cin >> a >> b >> w; // b 가 a 보다 w 그람 무겁다. 
            merge(a, b, w); 

            // for(long long i=1; i<=N; i++) cout << "{" << disjoint[i].first << ", " << disjoint[i].second << "}, "; 
            // cout << '\n'; 
        } else {
            long long a, b; cin >> a >> b; // b 가 a 보다 얼마나 무거운지 출력하라. 
            if (find(a).first == find(b).first) cout << -(disjoint[b].second - disjoint[a].second) << '\n'; 
            else cout << "UNKNOWN\n"; 
        }
    }
}

int main() {
    ios::sync_with_stdio(false); 
    cin.tie(nullptr); 

    while(1) {
        long long N, M; cin >> N >> M; 
        if (N == 0 && M == 0) return 0;
        func(N, M); 
    }
}