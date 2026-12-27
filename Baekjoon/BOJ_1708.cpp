#include <iostream>
#include <vector>
#include <utility>
#include <algorithm>
#define ll long long
#define Point pair<ll, ll>
#define x first 
#define y second
#define MAX 40001

using namespace std;

int N; 
vector<Point> p;

ll CCW(Point p1, Point p2, Point origin) {
// origin이 p[0] 인 경우, p2가 p1보다 반시계방향에 있는 경우 양수를 반환함.
    return (p1.x-origin.x)*(p2.y-origin.y)-(p1.y-origin.y)*(p2.x-origin.x);
}

bool compareY(Point p1, Point p2) {
    if (p1.y == p2.y) return p1.x < p2.x;
    return p1.y < p2.y;
}

bool compareCCW(Point p1, Point p2) {
    ll ccw = CCW(p1, p2, p[0]);
    if (ccw == 0) return compareY(p1, p2);
    return ccw > 0;
}

int main() {
    cin >> N;
    p.resize(N);
    for(auto& [X, Y] : p) cin >> X >> Y;

    sort(p.begin(), p.end(), compareY);
    sort(p.begin()+1, p.end(), compareCCW);

    // for(auto [a, b] : p) cout << a << ' ' << b << '\n';

    vector<Point> V;
    V.push_back(p[0]);
    V.push_back(p[1]);

    for(int i=2;i<N;i++) {
        while(V.size() >= 2) {
            Point p1 = V.back();
            V.pop_back();
            Point p2 = V.back();

            if (CCW(p1, p[i], p2) > 0) {
                V.push_back(p1);
                break;
            }
        }
        V.push_back(p[i]);
    }

    cout << V.size();
}