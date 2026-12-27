#include <bits/stdc++.h>

#define x first 
#define y second 
#define MAX 10006; 

using namespace std;

typedef long long ll; 
typedef pair<ll, ll> p; 

int CCW(p a, p b, p o) {
    ll ccw = (a.x - o.x) * (b.y - o.y) - (a.y - o.y) * (b.x - o.x); 
    if (ccw == 0) return 0; 
    if (ccw > 0) return 1; 
    return -1; 
}

bool compare(p a, p b) {
    return (a.x == b.x && a.y == b.y); 
}

bool compareY(p a, p b) {
    if (a.y == b.y) return (a.x < b.x);
    return (a.y < b.y); 
}

bool compareCCW(vector<p> &vec, p a, p b) {
    ll ccw = CCW(a, b, vec[0]); 
    if (ccw == 0) return compareY(a, b); 
    return (ccw > 0); 
}

void createHull(int num, vector<p> points, vector<p> &hull) {
    hull.push_back(points[0]); 
    if (num >= 2) hull.push_back(points[1]); 
    
    for(int i=2; i<num; i++) {
        while(hull.size() >= 2) {
            p p1 = hull.back(); 
            hull.pop_back(); 
            p p2 = hull.back(); 

            if (CCW(p1, points[i], p2) > 0) {
                hull.push_back(p1); 
                break; 
            }
        }

        hull.push_back(points[i]); 
    }
}

bool cross(p a, p b, p c, p d) {
    ll ab = CCW(a, b, c) * CCW(a, b, d); 
    ll cd = CCW(c, d, a) * CCW(c, d, b); 

    if (ab == 0 && cd == 0) {
        if (a > b) swap(a, b); 
        if (c > d) swap(c, d); 

        return a <= d && c <= b; 
    }

    return ab <= 0 && cd <= 0; 
}

bool inside(const vector<p>& hull, p point) {
    int n = hull.size();

    if (n < 3) return false;

    for(int i=0; i<n; i++) {
        if (CCW(hull[i], hull[(i+1)%n], point) < 0)
            return false;
    }

    return true;
}

void func() {
    int N, M; cin >> N >> M; 
    vector<p> white, black; 
    
    for(int i=0; i<N; i++) {
        int a, b; cin >> a >> b; 
        white.push_back({a, b}); 
    }
    for(int i=0; i<M; i++) {
        int a, b; cin >> a >> b; 
        black.push_back({a, b}); 
    }

    vector<p> whiteHull, blackHull; 

    sort(white.begin(), white.end(), compareY); 
    sort(white.begin() + 1, white.end(), [&](p a, p b) {
    return compareCCW(white, a, b);
    }); 
    createHull(N, white, whiteHull); 

    sort(black.begin(), black.end(), compareY); 
    sort(black.begin() + 1, black.end(), [&](p a, p b) {
    return compareCCW(black, a, b);
    }); 
    createHull(M, black, blackHull); 

    int n = whiteHull.size(); 
    int m = blackHull.size(); 

    for(int i=0; i<n; i++) {
        for(int j=0; j<m; j++) {
            if (cross(whiteHull[i], whiteHull[(i+1)%n], blackHull[j], blackHull[(j+1)%m])) {
                cout << "NO\n" ; 
                return; 
            }
        }
    }

    if (inside(whiteHull, blackHull[0]) ||
        inside(blackHull, whiteHull[0])) {
        cout << "NO\n";
        return;
    }

    cout << "YES\n"; 
    return; 
}

int main() {
    ios::sync_with_stdio(false); 
    cin.tie(nullptr); 

    int T; cin >> T; 
    while(T--) {
        func(); 
    }
}