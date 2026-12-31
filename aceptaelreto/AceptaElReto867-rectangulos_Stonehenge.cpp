#include <iostream>
#include <vector>
#include <algorithm>
#include <set>

using namespace std;

#define int long long
#define pi pair<int,int>

void prnt(pi a){
    cout << "(" << a.first << ", " << a.second << ")\n";
}

bool bySec(const pi & a, const pi & b){
    return pi(a.second, a.first) < pi(b.second, b.first);
}

int area(pi A, pi B, pi C){
    int ux = B.first - A.first, uy = B.second - A.second; // paralelogram u, v (cross product)
    int vx = C.first - A.first, vy = C.second - A.second;
    return abs(ux * vy - vx * uy);
}

bool solve(){
    int N; 
    if (!(cin >> N)) return false;

    vector<pi> points(4*N);
    for (pi & x : points){
        cin >> x.first >> x.second;
    }

    vector<pi> X, Y;
    X = Y = points;
    sort(X.begin(), X.end());
    sort(Y.begin(), Y.end(), bySec);

    set<pi> used;

    int ix=0, jx=4*N-1, iy=0, jy=4*N-1;
    for (int i=0; i<N; ++i){ // im sorry
        while (used.count(X[ix])){
            ++ix;
        }
        used.insert(X[ix]);
        ++ix;

        while (used.count(X[jx])){
            --jx;
        }
        used.insert(X[jx]);
        --jx;

        while (used.count(Y[iy])){
            ++iy;
        }
        used.insert(Y[iy]);
        ++iy;

        while (used.count(Y[jy])){
            --jy;
        }
        used.insert(Y[jy]);
        --jy;
    }

    pi A = X[ix-1], B = Y[iy-1], C = Y[jy+1];
    int res = area(A,B,C);
    
    cout << res << '\n';
    return true;
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    while (solve());
    return 0;
}