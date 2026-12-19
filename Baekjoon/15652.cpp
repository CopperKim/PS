#include <iostream>
#include <vector> 

using namespace std;

void recursive(int n, int m, int c, vector<int> &V) {
    if (m == 0) {
        for(int i=0; i<V.size(); i++) cout << V[i] << " "; 
        cout << endl; 
        return; 
    }
    for(int i=c; i<=n; i++) {
        V.push_back(i); 
        recursive(n, m-1, i, V); 
        V.pop_back(); 
    }
}

int main() {
    int n, m; cin >> n >> m; 
    vector<int> V(0); 
    recursive(n, m, 1, V); 
}