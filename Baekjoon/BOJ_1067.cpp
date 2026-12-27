#include <bits/stdc++.h>

using namespace std;

typedef long long ll; 
typedef complex<double> cd; 

const double PI = acos(-1.0);

void FFT(vector<cd> &sig) { // sig is length d, where d is power of 2. 
    double N = sig.size(); 

    if (N == 1) {
        return; 
    }

    vector<cd> even, odd; 
    for(int i=0; i<N; i++) {
        if (i % 2 == 0) even.push_back(sig[i]); 
        else odd.push_back(sig[i]); 
    }
    FFT(even); FFT(odd); 

    double theta = 2 * PI / N; 
    cd W = {1, 0}, step = {cos(theta), -sin(theta)}; 

    for(int k=0; k<N/2; k++) {
        sig[k] = even[k] + W * odd[k]; 
        sig[k + N/2] = even[k] - W * odd[k]; 
        W *= step; 
    }
}

void IFFT(vector<cd> &amp) {
    double N = amp.size(); 
    for(auto& x : amp) x = conj(x); 
    FFT(amp); 
    for(auto& x : amp) x = conj(x) / N; 
}


int main() {
    int N; cin >> N; 
    int d = 1; while(d < 2*N) d *= 2; 

    vector<cd> a(d), b(d); 

    for(int i=0; i<N; i++) {
        cin >> a[i]; 
    }
    for(int i=N; i<2*N; i++) a[i] = a[i-N];
    for(int i=0; i<N; i++) {
        cin >> b[i]; 
    }

    reverse(b.begin(), b.begin()+N); 

    FFT(a); FFT(b); 
    vector<cd> elem_mult(d); 
    for(int i=0; i<d; i++) elem_mult[i] = a[i] * b[i]; 
    IFFT(elem_mult); 

    double m = 0; 
    for(int i=N-1; i<2*N-1; i++) {
        m = max(m, elem_mult[i].real()); 
    }

    cout << llround(m); 

}