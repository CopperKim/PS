#include <bits/stdc++.h>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    deque<int> dq; 
    vector<int> A; 

    int N, L; cin >> N >> L; 

    for(int i=0; i<N; i++) {
        int input; cin >> input; 

        A.push_back(input); 
    }

    for(int i=0; i<N; i++) {
        if (!dq.empty() && dq.front() <= i - L) dq.pop_front(); 

        while(!dq.empty() && A[dq.back()] >= A[i]) dq.pop_back(); 

        dq.push_back(i); 

        cout << A[dq.front()] << ' '; 
    }
}