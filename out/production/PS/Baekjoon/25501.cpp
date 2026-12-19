#include <iostream>
#include <utility> 
#include <string.h>

using namespace std; 

int c; 

int recursion(const char *s, int l, int r){
    c++; 
    if(l >= r) return 1;
    else if(s[l] != s[r]) return 0;
    else return recursion(s, l+1, r-1);
}

int isPalindrome(const char *s){
    return recursion(s, 0, strlen(s)-1);
}

int main(){
    int n; cin >> n; 
    for(int i=0; i<n; i++) {
        c = 0; 
        char S[1005]; cin >> S; 
        cout << isPalindrome(S) << " " << c << endl; 
    }
}