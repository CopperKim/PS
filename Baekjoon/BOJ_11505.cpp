#include <bits/stdc++.h>

using namespace std; 

#define MAX 1000000007 

void fillseg(vector<long long> &ref, vector<long long> &seg, int start, int end, int idx) {
    // start == end -> start 저장. 
    // idx 자리에 start ~ end 까지의 연산을 저장한다. 
    // idx 자리의 값은 idx*2 와 idx*2 + 1 의 값의 곱이다. 
    // 이때 idx*2 의 값은 start ~ mid, idx*2 + 1 의 값은 mid + 1 ~ end. 
    
    if (start == end) {
        seg[idx] = ref[start] % MAX;
        return; 
    }

    long long mid = (start + end) / 2; 

    fillseg(ref, seg, start, mid, 2*idx); 
    fillseg(ref, seg, mid+1, end, 2*idx+1); 

    seg[idx] = seg[2*idx] * seg[2*idx+1] % MAX; 
}

void change(vector<long long> &seg, int start, int end, int idx, long long target, long long newValue) {
    if (start == end) {
        seg[idx] = newValue % MAX; 
        return; 
    }

    int mid = (start + end) / 2; 

    if (target <= mid) {
        change(seg, start, mid, 2*idx, target, newValue); 
    } else {
        change(seg, mid+1, end, 2*idx+1, target, newValue); 
    }

    seg[idx] = seg[2*idx] * seg[2*idx+1] % MAX; 
}

long long find(vector<long long> &seg, int start, int end, int idx, int qstart, int qend) {
    if (start >= qstart && qend >= end) return seg[idx]; 
    if (qend < start || qstart > end) return 1; 

    long long mid = (start + end) / 2; 
    long long a = find(seg, start, mid, 2*idx, qstart, qend), b = find(seg, mid+1, end, 2*idx + 1, qstart, qend); 
    return (a * b) % MAX; 
}

int main() {
    ios::sync_with_stdio(false); 
    cin.tie(nullptr); 

    long long N, M, K; cin >> N >> M >> K; 

    vector<long long> inputs(N+1), seg(4*N+1); 

    for(long long i=1; i<=N; i++) {
        cin >> inputs[i]; 
    }

    fillseg(inputs, seg, 1, N, 1); 

    for(long long i=0; i<M+K; i++) {
        long long a, b, c; cin >> a >> b >> c; 

        if (a == 1) {
            change(seg, 1, N, 1, b, c); 
        } else {
            cout << find(seg, 1, N, 1, b, c) << '\n'; 
        }
    }
}