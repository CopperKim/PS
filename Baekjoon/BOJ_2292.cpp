#include <iostream>

using namespace std;

int main() {
    int n; cin >> n;  
    int l = 1; 

    if (n == 1) {
        cout << 1; 
        return 0; 
    }

    while(1) {
        if (1 + 3 * l * (l-1) < n && n <= 1 + 3 * l * (l+1)) {
            cout << l + 1 << endl; 
            return 0; 
        }
        l ++; 
    }
}