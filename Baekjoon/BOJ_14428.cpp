#include <bits/stdc++.h>

#define MAX 1000000005

using namespace std;

vector<int> inputs, seg; 

void init(int start, int end, int idx) {
    if (start == end) {
        seg[idx] = start; 
        return; 
    }

    int mid = (start + end) / 2; 
    init(start, mid, 2*idx); 
    init(mid+1, end, 2*idx+1); 

    seg[idx] = inputs[seg[2*idx]] <= inputs[seg[2*idx+1]] ? seg[2*idx] : seg[2*idx + 1]; 
}

void update(int start, int end, int idx, int query, int newValue) {
    if (start == end) {
        inputs[start] = newValue; 
        return; 
    }

    int mid = (start + end) / 2; 

    if (query <= mid) {
        update(start, mid, 2*idx, query, newValue); 
    } else {
        update(mid+1, end, 2*idx+1, query, newValue); 
    }

    seg[idx] = inputs[seg[2*idx]] <= inputs[seg[2*idx+1]] ? seg[2*idx] : seg[2*idx + 1]; 
}

int find(int start, int end, int idx, int qstart, int qend) {
    if (qend < start || qstart > end) {
        return 0; 
    }

    if (start >= qstart && end <= qend) {
        return seg[idx]; 
    }

    int mid = (start + end) / 2; 
    int f1 = find(start, mid, 2*idx, qstart, qend), 
    f2 = find(mid+1, end, 2*idx+1, qstart, qend); 
    return inputs[f1] <= inputs[f2] ? f1 : f2; 
}

int main() {
    ios::sync_with_stdio(false); 
    cin.tie(nullptr); 

    int n; cin >> n; 

    inputs = vector<int>(n+1, 0); 
    inputs[0] = MAX; 
    seg = vector<int>(4*n+1, 0); 

    for(int i=1; i<=n; i++) {  
        cin >> inputs[i]; 
    }

    init(1, n, 1); 

    int q; cin >> q; 

    for(int i=0; i<q; i++) {
        int a, b, c; cin >> a >> b >> c; 

        if (a == 1) {
            update(1, n, 1, b, c); 
        } else {
            cout << find(1, n, 1, b, c) << '\n'; 
        }
    }
}