#include <bits/stdc++.h>

#define MAX 1000000005

using namespace std;

vector<int> seg; 

void update(int start, int end, int idx, int query, int newValue) {
    if (start == end) {
        seg[idx] = 1; 
        return; 
    }

    int mid = (start + end) / 2; 

    if (query <= mid) {
        update(start, mid, 2*idx, query, newValue); 
    } else {
        update(mid+1, end, 2*idx+1, query, newValue); 
    }

    seg[idx] = seg[idx*2] + seg[idx*2 + 1]; 
}

int findSeg(int start, int end, int idx, int qstart, int qend) {
    if (qend < start || qstart > end) {
        return 0;  
    }

    if (start >= qstart && end <= qend) {
        return seg[idx]; 
    }

    int mid = (start + end) / 2; 
    return findSeg(start, mid, 2*idx, qstart, qend) + findSeg(mid+1, end, 2*idx+1, qstart, qend); 
}

int main() {
    ios::sync_with_stdio(false); 
    cin.tie(nullptr); 

    int n; cin >> n; 

    seg = vector<int>(4*n+1, 0); 

    vector<int> A(n+1, 0), pos(1000001, 0); 
    vector<bool> check(n+1, false); 

    for(int i=1; i<=n; i++) {  
        cin >> A[i]; 
    }

    for(int i=1; i<=n; i++) {  
        int id;
        cin >> id;
        pos[id] = i;
    }

    long long result = 0; 

    for(int i=1; i<=n; i++) {
        int q = pos[A[i]];

        result += findSeg(1, n, 1, q+1, n); 
        update(1, n, 1, q, 1); 
    }

    cout << result; 
}
